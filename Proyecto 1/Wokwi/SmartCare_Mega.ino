/*
 * SmartCare - Sistema de Llamado de Enfermería (3 Consultorios)
 * Universidad de San Carlos de Guatemala - Organización Computacional (Grupo 03)
 * Microcontrolador: Arduino Mega 2560
 * Versión: 1.1 (corrección de buzzer, tiempo al escalar, relé seguro y cola de dispensador)
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

// ============================================================================
// 1. INTERRUPTORES DE MODO (CAMBIAR AL PASAR DE WOKWI A LAS PLACAS REALES)
// ============================================================================
// En Wokwi: false (botones conectados a GND usando INPUT_PULLUP)
// En PCB real: true (las botoneras del auxiliar traen pull-down de 10k -> HIGH)
const bool BOTONES_ACTIVO_HIGH = false;

// En Wokwi: true (potenciómetro en A0 simula 15 C a 50 C)
// En PCB real: false (usa la fórmula real del LM35: 10 mV / °C)
const bool MODO_SIMULACION_TEMP = true;

// Si tu módulo de relé se activa con LOW en lugar de HIGH, cámbialo a false
const bool RELE_ACTIVO_HIGH = true;

// ============================================================================
// 2. MAPA DE PINES DEL ARDUINO MEGA
// ============================================================================
const uint8_t NUM_SALAS = 3;

// Botones por consultorio: { Llamada, Emergencia, Atendido }
const uint8_t PIN_BOTONES[NUM_SALAS][3] = {
  {22, 23, 24}, // Consultorio 1
  {25, 26, 27}, // Consultorio 2
  {28, 29, 30}  // Consultorio 3
};

// LEDs de estado en estación de enfermería (C1, C2, C3)
const uint8_t PIN_LEDS[NUM_SALAS] = {31, 32, 33};

// Sensores
const uint8_t PIN_PROXIMIDAD = 34; // Placa proximidad (DATA -> HIGH al detectar)
const uint8_t PIN_TEMP_AN    = A0; // Placa temperatura (TEMP-A / LM35)
const uint8_t PIN_TEMP_DI    = 35; // Placa temperatura (DATA -> HIGH si >38 C)

// Actuadores y alertas
const uint8_t PIN_BUZZER     = 8;
const uint8_t PIN_SERVO      = 11;
const uint8_t PIN_RELE_SERVO = 12;

// Motor paso a paso 28BYJ-48 con driver ULN2003A (IN1, IN2, IN3, IN4)
const uint8_t PIN_STEPPER[4] = {40, 41, 42, 43};

// ============================================================================
// 3. CONSTANTES DE TIEMPO Y ESTRUCTURAS DE DATOS
// ============================================================================
const unsigned long DEBOUNCE_MS      = 50;   // Antirrebote mecánico
const unsigned long INTERVALO_LCD_MS = 250;  // Refresco de pantalla
const unsigned long INTERVALO_SNS_MS = 500;  // Lectura de temperatura y proximidad
const uint8_t MAX_HISTORIAL          = 80;   // Eventos guardados en RAM (buffer circular)
const uint8_t MAX_DISP_PENDIENTES    = 5;    // Máximo de ciclos en espera para dispensador

enum TipoBoton { BTN_LLAMADA = 0, BTN_EMERGENCIA = 1, BTN_ATENDIDO = 2 };

enum TipoEvento : uint8_t {
  EV_LLAMADA,
  EV_EMERGENCIA,
  EV_ESCALA_EMERG,
  EV_ATENDIDO,
  EV_PRESENCIA,
  EV_ALERTA_TEMP
};

struct EstadoBoton {
  bool estable;
  bool ultimaLectura;
  unsigned long ultimoCambioMs;
};

struct ItemCola {
  uint8_t sala;                    // 1, 2 o 3
  bool esEmergencia;               // true = Emergencia, false = Llamada normal
  unsigned long tiempoLlegadaMs;   // Tiempo real desde la primera llamada
  unsigned long tiempoPrioridadMs; // Tiempo en su nivel actual (desempate)
};

struct RegistroHistorial {
  uint8_t sala;                    // 1..3 (0 si es evento de sensor)
  TipoEvento tipo;
  unsigned long tiempoSistemaSeg;
  uint16_t esperaSeg;              // Solo aplica para EV_ATENDIDO
};

// Estados de la máquina no bloqueante del dispensador
enum EstadoDispensador {
  DISP_INACTIVO,
  DISP_STEPPER,
  DISP_RELE_ON,
  DISP_SERVO_ABRIR,
  DISP_SERVO_CERRAR
};

// Secuencia de paso completo (4 pasos) para motor 28BYJ-48 + ULN2003A
const uint8_t SEQ_STEPPER[4][4] = {
  {1, 1, 0, 0},
  {0, 1, 1, 0},
  {0, 0, 1, 1},
  {1, 0, 0, 1}
};

// ============================================================================
// 4. VARIABLES GLOBALES DEL SISTEMA
// ============================================================================
LiquidCrystal_I2C lcd(0x27, 20, 4);
Servo servoDispensador;

EstadoBoton botones[NUM_SALAS][3];

ItemCola cola[NUM_SALAS];
uint8_t cantCola = 0;

RegistroHistorial historial[MAX_HISTORIAL];
uint8_t totalHistorial = 0;
uint8_t indiceHistorial = 0;

// Sensores
float tempActualC = 24.0;
bool alertaTempActiva = false;
bool presenciaActiva = false;

// Temporizadores no bloqueantes
unsigned long ultimoLcdMs = 0;
unsigned long ultimoSensorMs = 0;
unsigned long ultimoBuzzerMs = 0;
unsigned long ultimoParpadeoMs = 0;
bool estadoParpadeo = false;

// Estado limpio del buzzer
uint8_t faseBuzzer = 0;
bool buzzerActivo = false;
bool buzzerModoEmerg = false;
bool primerPulsoBuzzer = true;

// Variables del dispensador
EstadoDispensador estadoDisp = DISP_INACTIVO;
unsigned long dispTiempoMs = 0;
int pasosRestantes = 0;
uint8_t pasoIndice = 0;
uint8_t dispPendientes = 0;

// Buffer de comandos UART
char cmdBuffer[32];
uint8_t cmdIdx = 0;

// ============================================================================
// 5. DECLARACIÓN DE FUNCIONES
// ============================================================================
void leerBotones(unsigned long ahora);
void manejarPulsacion(uint8_t salaIdx, uint8_t tipoBtn, unsigned long ahora);
int buscarEnCola(uint8_t sala);
void ordenarCola();
void registrarHistorial(uint8_t sala, TipoEvento tipo, uint16_t esperaSeg, unsigned long ahora);

void actualizarSensores(unsigned long ahora);
void actualizarLeds(unsigned long ahora);
void actualizarBuzzer(unsigned long ahora);
void actualizarLcd(unsigned long ahora);

void solicitarDispensador(unsigned long ahora);
void arrancarCicloDispensador(unsigned long ahora);
void actualizarDispensador(unsigned long ahora);
void apagarBobinasStepper();

void procesarUart(unsigned long ahora);
void ejecutarComando(const char* cmd, unsigned long ahora);
void imprimirEstado(unsigned long ahora);
void imprimirHistorial();

// ============================================================================
// 6. SETUP Y LOOP PRINCIPAL (SIN DELAY EN EJECUCIÓN)
// ============================================================================
void setup() {
  Serial.begin(9600);

  for (uint8_t s = 0; s < NUM_SALAS; s++) {
    for (uint8_t b = 0; b < 3; b++) {
      pinMode(PIN_BOTONES[s][b], BOTONES_ACTIVO_HIGH ? INPUT : INPUT_PULLUP);
      botones[s][b] = {false, false, 0};
    }
    pinMode(PIN_LEDS[s], OUTPUT);
    digitalWrite(PIN_LEDS[s], LOW);
  }

  pinMode(PIN_PROXIMIDAD, INPUT);
  pinMode(PIN_TEMP_DI, INPUT);

  pinMode(PIN_BUZZER, OUTPUT);
  noTone(PIN_BUZZER);

  pinMode(PIN_RELE_SERVO, OUTPUT);
  digitalWrite(PIN_RELE_SERVO, RELE_ACTIVO_HIGH ? LOW : HIGH);

  // Mantener señal del servo en LOW mientras el relé esté apagado
  pinMode(PIN_SERVO, OUTPUT);
  digitalWrite(PIN_SERVO, LOW);

  for (uint8_t i = 0; i < 4; i++) {
    pinMode(PIN_STEPPER[i], OUTPUT);
    digitalWrite(PIN_STEPPER[i], LOW);
  }

  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("SMARTCARE  INICIANDO");
  lcd.setCursor(0, 2);
  lcd.print("GRUPO 03 - USAC");

  Serial.println(F("========================================"));
  Serial.println(F("  SMARTCARE LISTO - CONSOLA UART (9600) "));
  Serial.println(F("  Comandos: ESTADO, HISTORIAL, DISPENSAR"));
  Serial.println(F("========================================"));

  actualizarSensores(millis());
  delay(800); // Único delay permitido: solo en la pantalla de arranque
  lcd.clear();
}

void loop() {
  unsigned long ahora = millis();

  leerBotones(ahora);
  actualizarSensores(ahora);
  actualizarLeds(ahora);
  actualizarBuzzer(ahora);
  actualizarDispensador(ahora);
  actualizarLcd(ahora);
  procesarUart(ahora);
}

// ============================================================================
// 7. LECTURA DE BOTONES (ANTIRREBOTE + DETECCIÓN DE FLANCO + 0 DUPLICADOS)
// ============================================================================
void leerBotones(unsigned long ahora) {
  for (uint8_t s = 0; s < NUM_SALAS; s++) {
    for (uint8_t b = 0; b < 3; b++) {
      int lecturaRaw = digitalRead(PIN_BOTONES[s][b]);
      bool presionado = BOTONES_ACTIVO_HIGH ? (lecturaRaw == HIGH) : (lecturaRaw == LOW);

      if (presionado != botones[s][b].ultimaLectura) {
        botones[s][b].ultimoCambioMs = ahora;
        botones[s][b].ultimaLectura = presionado;
      }

      if ((ahora - botones[s][b].ultimoCambioMs) >= DEBOUNCE_MS) {
        if (presionado != botones[s][b].estable) {
          botones[s][b].estable = presionado;

          if (botones[s][b].estable) {
            manejarPulsacion(s, b, ahora);
          }
        }
      }
    }
  }
}

void manejarPulsacion(uint8_t salaIdx, uint8_t tipoBtn, unsigned long ahora) {
  uint8_t numSala = salaIdx + 1;
  int pos = buscarEnCola(numSala);

  if (tipoBtn == BTN_LLAMADA) {
    if (pos != -1) {
      Serial.print(F("[IGNORADO] C"));
      Serial.print(numSala);
      Serial.println(F(" ya esta en cola (sin duplicados)."));
      return;
    }
    cola[cantCola++] = {numSala, false, ahora, ahora};
    ordenarCola();
    registrarHistorial(numSala, EV_LLAMADA, 0, ahora);
  }
  else if (tipoBtn == BTN_EMERGENCIA) {
    if (pos != -1) {
      if (cola[pos].esEmergencia) {
        Serial.print(F("[IGNORADO] C"));
        Serial.print(numSala);
        Serial.println(F(" ya tiene emergencia activa."));
        return;
      } else {
        // Escala a emergencia conservando el tiempo de espera original
        cola[pos].esEmergencia = true;
        cola[pos].tiempoPrioridadMs = ahora;
        ordenarCola();
        registrarHistorial(numSala, EV_ESCALA_EMERG, 0, ahora);
        return;
      }
    }
    cola[cantCola++] = {numSala, true, ahora, ahora};
    ordenarCola();
    registrarHistorial(numSala, EV_EMERGENCIA, 0, ahora);
  }
  else if (tipoBtn == BTN_ATENDIDO) {
    if (pos == -1) {
      Serial.print(F("[AVISO] C"));
      Serial.print(numSala);
      Serial.println(F(" no tenia llamadas pendientes."));
      return;
    }

    uint16_t esperaSeg = (uint16_t)((ahora - cola[pos].tiempoLlegadaMs) / 1000UL);

    for (uint8_t i = pos; i + 1 < cantCola; i++) {
      cola[i] = cola[i + 1];
    }
    cantCola--;

    registrarHistorial(numSala, EV_ATENDIDO, esperaSeg, ahora);
    solicitarDispensador(ahora);
  }
}

int buscarEnCola(uint8_t sala) {
  for (uint8_t i = 0; i < cantCola; i++) {
    if (cola[i].sala == sala) return i;
  }
  return -1;
}

bool tieneMayorPrioridad(const ItemCola& a, const ItemCola& b) {
  if (a.esEmergencia != b.esEmergencia) {
    return a.esEmergencia;
  }
  return a.tiempoPrioridadMs < b.tiempoPrioridadMs;
}

void ordenarCola() {
  for (uint8_t i = 0; i < cantCola; i++) {
    for (uint8_t j = i + 1; j < cantCola; j++) {
      if (tieneMayorPrioridad(cola[j], cola[i])) {
        ItemCola tmp = cola[i];
        cola[i] = cola[j];
        cola[j] = tmp;
      }
    }
  }
}

void registrarHistorial(uint8_t sala, TipoEvento tipo, uint16_t esperaSeg, unsigned long ahora) {
  unsigned long tSeg = ahora / 1000UL;

  historial[indiceHistorial] = {sala, tipo, tSeg, esperaSeg};
  indiceHistorial = (indiceHistorial + 1) % MAX_HISTORIAL;
  if (totalHistorial < MAX_HISTORIAL) totalHistorial++;

  char buf[24];
  snprintf(buf, sizeof(buf), "[%02lu:%02lu] ", tSeg / 60UL, tSeg % 60UL);
  Serial.print(buf);

  switch (tipo) {
    case EV_LLAMADA:
      Serial.print(F("EVENTO: C")); Serial.print(sala); Serial.println(F(" -> LLAMADA NORMAL"));
      break;
    case EV_EMERGENCIA:
      Serial.print(F("EVENTO: C")); Serial.print(sala); Serial.println(F(" -> !!! EMERGENCIA !!!"));
      break;
    case EV_ESCALA_EMERG:
      Serial.print(F("EVENTO: C")); Serial.print(sala); Serial.println(F(" -> ESCALO A EMERGENCIA"));
      break;
    case EV_ATENDIDO:
      Serial.print(F("EVENTO: C")); Serial.print(sala);
      Serial.print(F(" -> ATENDIDO (espera total: "));
      snprintf(buf, sizeof(buf), "%02u:%02u)", esperaSeg / 60, esperaSeg % 60);
      Serial.println(buf);
      break;
    case EV_PRESENCIA:
      Serial.println(F("SENSOR: Personal detectado por sensor de proximidad"));
      break;
    case EV_ALERTA_TEMP:
      Serial.print(F("ALERTA: Temperatura alta detectada ("));
      Serial.print((int)tempActualC);
      Serial.println(F(" C)"));
      break;
  }
}

// ============================================================================
// 8. SENSORES (LM35 + PROXIMIDAD)
// ============================================================================
void actualizarSensores(unsigned long ahora) {
  if (ahora - ultimoSensorMs < INTERVALO_SNS_MS) return;
  ultimoSensorMs = ahora;

  int lecturaAdc = analogRead(PIN_TEMP_AN);
  if (MODO_SIMULACION_TEMP) {
    tempActualC = 15.0 + (lecturaAdc / 1023.0) * 35.0;
  } else {
    tempActualC = (lecturaAdc * 5.0 / 1023.0) * 100.0;
  }

  bool nuevaAlertaTemp = (digitalRead(PIN_TEMP_DI) == HIGH) ||
                         (MODO_SIMULACION_TEMP && tempActualC >= 38.0);
  if (nuevaAlertaTemp && !alertaTempActiva) {
    registrarHistorial(0, EV_ALERTA_TEMP, 0, ahora);
  }
  alertaTempActiva = nuevaAlertaTemp;

  bool nuevaPresencia = (digitalRead(PIN_PROXIMIDAD) == HIGH);
  if (nuevaPresencia && !presenciaActiva) {
    registrarHistorial(0, EV_PRESENCIA, 0, ahora);
  }
  presenciaActiva = nuevaPresencia;
}

// ============================================================================
// 9. SEÑALIZACIÓN: LEDS, BUZZER Y LCD 20x4
// ============================================================================
void actualizarLeds(unsigned long ahora) {
  if (ahora - ultimoParpadeoMs >= 250) {
    ultimoParpadeoMs = ahora;
    estadoParpadeo = !estadoParpadeo;
  }

  for (uint8_t s = 0; s < NUM_SALAS; s++) {
    int pos = buscarEnCola(s + 1);
    if (pos == -1) {
      digitalWrite(PIN_LEDS[s], LOW);
    } else if (cola[pos].esEmergencia) {
      digitalWrite(PIN_LEDS[s], estadoParpadeo ? HIGH : LOW);
    } else {
      digitalWrite(PIN_LEDS[s], HIGH);
    }
  }
}

void actualizarBuzzer(unsigned long ahora) {
  if (cantCola == 0) {
    if (buzzerActivo) {
      noTone(PIN_BUZZER);
      buzzerActivo = false;
      buzzerModoEmerg = false;
      faseBuzzer = 0;
      primerPulsoBuzzer = true;
    }
    return;
  }

  bool esEmerg = cola[0].esEmergencia;

  // Reinicio limpio si acaba de activarse o si cambió entre Emergencia y Normal
  if (!buzzerActivo || esEmerg != buzzerModoEmerg) {
    noTone(PIN_BUZZER);
    buzzerActivo = true;
    buzzerModoEmerg = esEmerg;
    faseBuzzer = 0;
    primerPulsoBuzzer = true;
    ultimoBuzzerMs = ahora;
  }

  if (esEmerg) {
    if (primerPulsoBuzzer || (ahora - ultimoBuzzerMs >= 220)) {
      primerPulsoBuzzer = false;
      ultimoBuzzerMs = ahora;
      if (faseBuzzer == 0) tone(PIN_BUZZER, 1400);
      else if (faseBuzzer == 1) tone(PIN_BUZZER, 950);
      else noTone(PIN_BUZZER);
      faseBuzzer = (faseBuzzer + 1) % 3;
    }
  } else {
    unsigned long ciclo = ahora - ultimoBuzzerMs;
    if (faseBuzzer == 0 && (primerPulsoBuzzer || ciclo >= 2000)) {
      primerPulsoBuzzer = false;
      ultimoBuzzerMs = ahora;
      tone(PIN_BUZZER, 700);
      faseBuzzer = 1;
    } else if (faseBuzzer == 1 && ciclo >= 180) {
      noTone(PIN_BUZZER);
      ultimoBuzzerMs = ahora;
      faseBuzzer = 0;
    }
  }
}

void actualizarLcd(unsigned long ahora) {
  if (ahora - ultimoLcdMs < INTERVALO_LCD_MS) return;
  ultimoLcdMs = ahora;

  char linea[24];

  snprintf(linea, sizeof(linea), "SMARTCARE %2u EN COLA", cantCola);
  lcd.setCursor(0, 0);
  lcd.print(linea);

  for (uint8_t fila = 0; fila < 2; fila++) {
    lcd.setCursor(0, fila + 1);
    if (fila < cantCola) {
      unsigned long seg = (ahora - cola[fila].tiempoLlegadaMs) / 1000UL;
      unsigned long mins = seg / 60UL;
      if (mins > 99) mins = 99;
      const char* etiqueta = cola[fila].esEmergencia ? "EMERG." : "LLAMADA";
      snprintf(linea, sizeof(linea), "%u C%u %-9s %02lu:%02lu",
               fila + 1, cola[fila].sala, etiqueta, mins, seg % 60UL);
      lcd.print(linea);
    } else if (fila == 0 && cantCola == 0) {
      lcd.print("SIN LLAMADAS ACTIVAS");
    } else {
      lcd.print("                    ");
    }
  }

  int tempEnt = (int)tempActualC;
  if (tempEnt < 0) tempEnt = 0;
  if (tempEnt > 99) tempEnt = 99;

  const char* estadoExtra = "     ";
  if (alertaTempActiva && presenciaActiva) estadoExtra = "!38 P";
  else if (alertaTempActiva)               estadoExtra = "[>38]";
  else if (presenciaActiva)                estadoExtra = "PRES ";

  snprintf(linea, sizeof(linea), "TEMP SALA:%2d C %s", tempEnt, estadoExtra);
  lcd.setCursor(0, 3);
  lcd.print(linea);
}

// ============================================================================
// 10. DISPENSADOR NO BLOQUEANTE (CON COLA DE CICLOS Y RELÉ SEGURO)
// ============================================================================
void solicitarDispensador(unsigned long ahora) {
  if (estadoDisp == DISP_INACTIVO) {
    arrancarCicloDispensador(ahora);
  } else if (dispPendientes < MAX_DISP_PENDIENTES) {
    dispPendientes++;
    Serial.print(F("[DISPENSADOR] Ciclo en cola (pendientes: "));
    Serial.print(dispPendientes);
    Serial.println(F(")"));
  }
}

void arrancarCicloDispensador(unsigned long ahora) {
  Serial.println(F("[DISPENSADOR] Iniciando ciclo de entrega de insumos..."));
  estadoDisp = DISP_STEPPER;
  pasosRestantes = 256; // Ajustar según el ángulo real de tu mecanismo (2048 = 1 vuelta)
  dispTiempoMs = ahora;
}

void actualizarDispensador(unsigned long ahora) {
  switch (estadoDisp) {
    case DISP_INACTIVO:
      break;

    case DISP_STEPPER:
      if (ahora - dispTiempoMs >= 4) {
        dispTiempoMs = ahora;
        if (pasosRestantes > 0) {
          for (uint8_t i = 0; i < 4; i++) {
            digitalWrite(PIN_STEPPER[i], SEQ_STEPPER[pasoIndice][i]);
          }
          pasoIndice = (pasoIndice + 1) % 4;
          pasosRestantes--;
        } else {
          apagarBobinasStepper();
          digitalWrite(PIN_RELE_SERVO, RELE_ACTIVO_HIGH ? HIGH : LOW);
          estadoDisp = DISP_RELE_ON;
          dispTiempoMs = ahora;
        }
      }
      break;

    case DISP_RELE_ON:
      if (ahora - dispTiempoMs >= 150) {
        servoDispensador.attach(PIN_SERVO);
        servoDispensador.write(90);
        estadoDisp = DISP_SERVO_ABRIR;
        dispTiempoMs = ahora;
      }
      break;

    case DISP_SERVO_ABRIR:
      if (ahora - dispTiempoMs >= 1000) {
        servoDispensador.write(0);
        estadoDisp = DISP_SERVO_CERRAR;
        dispTiempoMs = ahora;
      }
      break;

    case DISP_SERVO_CERRAR:
      if (ahora - dispTiempoMs >= 600) {
        servoDispensador.detach();
        digitalWrite(PIN_SERVO, LOW);
        digitalWrite(PIN_RELE_SERVO, RELE_ACTIVO_HIGH ? LOW : HIGH);

        Serial.println(F("[DISPENSADOR] Ciclo completado."));
        if (dispPendientes > 0) {
          dispPendientes--;
          arrancarCicloDispensador(ahora);
        } else {
          estadoDisp = DISP_INACTIVO;
        }
      }
      break;
  }
}

void apagarBobinasStepper() {
  for (uint8_t i = 0; i < 4; i++) {
    digitalWrite(PIN_STEPPER[i], LOW);
  }
}

// ============================================================================
// 11. CONSOLA SERIAL UART (ESTADO, HISTORIAL, DISPENSAR, AYUDA)
// ============================================================================
void procesarUart(unsigned long ahora) {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\r') continue;

    if (c == '\n') {
      cmdBuffer[cmdIdx] = '\0';
      if (cmdIdx > 0) {
        ejecutarComando(cmdBuffer, ahora);
      }
      cmdIdx = 0;
    } else if (cmdIdx < sizeof(cmdBuffer) - 1) {
      if (c >= 'a' && c <= 'z') c -= 32;
      cmdBuffer[cmdIdx++] = c;
    }
  }
}

void ejecutarComando(const char* cmd, unsigned long ahora) {
  if (strcmp(cmd, "ESTADO") == 0) {
    imprimirEstado(ahora);
  } else if (strcmp(cmd, "HISTORIAL") == 0) {
    imprimirHistorial();
  } else if (strcmp(cmd, "DISPENSAR") == 0) {
    solicitarDispensador(ahora);
  } else if (strcmp(cmd, "AYUDA") == 0) {
    Serial.println(F("Comandos disponibles: ESTADO | HISTORIAL | DISPENSAR | AYUDA"));
  } else {
    Serial.print(F("Comando no reconocido: "));
    Serial.println(cmd);
  }
}

void imprimirEstado(unsigned long ahora) {
  Serial.println(F("\n--- ESTADO ACTUAL SMARTCARE ---"));
  Serial.print(F("Temperatura sala: "));
  Serial.print((int)tempActualC);
  Serial.print(F(" C | Alerta >38C: "));
  Serial.println(alertaTempActiva ? F("SI") : F("NO"));
  Serial.print(F("Sensor presencia: "));
  Serial.println(presenciaActiva ? F("DETECTADO") : F("LIBRE"));
  Serial.print(F("Dispensador:      "));
  Serial.print(estadoDisp == DISP_INACTIVO ? F("LISTO") : F("EN OPERACION"));
  if (dispPendientes > 0) {
    Serial.print(F(" (pendientes: "));
    Serial.print(dispPendientes);
    Serial.print(F(")"));
  }
  Serial.println();
  Serial.print(F("En cola:          "));
  Serial.println(cantCola);

  for (uint8_t i = 0; i < cantCola; i++) {
    unsigned long seg = (ahora - cola[i].tiempoLlegadaMs) / 1000UL;
    char buf[36];
    snprintf(buf, sizeof(buf), "  #%u -> Consultorio %u (%s) %02lu:%02lu",
             i + 1, cola[i].sala,
             cola[i].esEmergencia ? "EMERGENCIA" : "LLAMADA",
             seg / 60UL, seg % 60UL);
    Serial.println(buf);
  }
  Serial.println(F("-------------------------------\n"));
}

void imprimirHistorial() {
  Serial.println(F("\n--- HISTORIAL DE EVENTOS ---"));
  if (totalHistorial == 0) {
    Serial.println(F("(Sin eventos registrados)"));
  } else {
    uint8_t inicio = (totalHistorial < MAX_HISTORIAL) ? 0 : indiceHistorial;
    for (uint8_t i = 0; i < totalHistorial; i++) {
      uint8_t idx = (inicio + i) % MAX_HISTORIAL;
      const RegistroHistorial& r = historial[idx];

      char buf[24];
      snprintf(buf, sizeof(buf), "%2u) [%02lu:%02lu] ",
               i + 1, r.tiempoSistemaSeg / 60UL, r.tiempoSistemaSeg % 60UL);
      Serial.print(buf);

      switch (r.tipo) {
        case EV_LLAMADA:      Serial.print(F("C")); Serial.print(r.sala); Serial.println(F(" LLAMADA")); break;
        case EV_EMERGENCIA:   Serial.print(F("C")); Serial.print(r.sala); Serial.println(F(" EMERGENCIA")); break;
        case EV_ESCALA_EMERG: Serial.print(F("C")); Serial.print(r.sala); Serial.println(F(" ESCALO A EMERGENCIA")); break;
        case EV_ATENDIDO:
          Serial.print(F("C")); Serial.print(r.sala);
          snprintf(buf, sizeof(buf), " ATENDIDO (espera %02u:%02u)", r.esperaSeg / 60, r.esperaSeg % 60);
          Serial.println(buf);
          break;
        case EV_PRESENCIA:    Serial.println(F("PRESENCIA DETECTADA")); break;
        case EV_ALERTA_TEMP:  Serial.println(F("ALERTA TEMPERATURA >38 C")); break;
      }
    }
  }
  Serial.println(F("----------------------------\n"));
}