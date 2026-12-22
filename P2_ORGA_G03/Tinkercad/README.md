# Tinkercad: contador síncrono 0–9 (Sección A)

Validación previa del contador en protoboard antes del montaje físico.

| Archivo | Contenido |
|---|---|
| `Protobard en Tinkercad.jpeg` | Captura del montaje en dos protoboards (P1: contador y display; P2: reloj 555, pulsador, alarma). |
| `P2_G03_Contador_0-9_capacitores_100nF.png` / `.brd` | Versión con capacitores de desacoplo de 100 nF. El `.brd` es el export de Tinkercad (formato Eagle). *(rama `P2-Tinkercad-imagenes`)* |

## Diferencias entre Tinkercad y el montaje real

Tinkercad no tiene `74LS47` ni `74LS73` ni `74LS08`. Se usan equivalentes funcionales:

| Montaje real | Tinkercad |
|---|---|
| 74LS73 (2) | 74HC73 |
| 74LS08 | 74HC08 |
| 74LS47 + display ánodo común | CD4511 + display cátodo común |

Al pasar al montaje real hay que cambiar: el display va con el común a **+5 V** (no a GND) y el pin 5 (RBI) del 74LS47 va a **+5 V**.
