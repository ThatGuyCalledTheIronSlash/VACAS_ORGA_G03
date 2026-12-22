<h1 align="center"> <img align="center" src="https://portal.usac.edu.gt/wp-content/uploads/2022/08/escudo-color-USAC-2022.png" alt="Logo USAC" height="100" width="100"/> <img align="center" src="https://dtt-ecys.org/static/build/images/ecys/logo-ecys-fiusac-min.png" alt="Logo ECYS" height="100" width="400"/> <img align="center" src="https://ingenieria.usac.app/res/drawable/logo-192x192.png" alt="Logo FIUSAC" height="100" width="100"/> </h1>

<h1 align="center">Facultad de Ingeniería</h1>

<h2 align="center">Herramientas & Tecnologías:</h2> <p align="center"> <a href="https://www.labcenter.com/" target="\_blank" rel="noreferrer"> <img src="https://img.icons8.com/color/48/electronics.png" alt="proteus" width="40" height="40"/> </a> <a href="https://www.tinkercad.com/circuits" target="\_blank" rel="noreferrer"> <img src="https://img.icons8.com/color/48/electrical.png" alt="tinkercad" width="40" height="40"/> </a> <a href="https://github.com" target="\_blank" rel="noreferrer"> <img src="https://www.vectorlogo.zone/logos/github/github-icon.svg" alt="git" width="40" height="40"/> </a> </p>

<h1 align="center" style="color:red;">P2_ORGA_G03</h1>

<h1 align="center" style="color:red;">Contadores Síncronos y Unidad Aritmética (ALU): Módulo de Control de Inventario</h1>

<p align="center"> <img src="https://img.shields.io/badge/Curso-Organizaci%C3%B3n_Computacional-1F3D6E?style=flat" alt="Curso"> <img src="https://img.shields.io/badge/Simulaci%C3%B3n-Proteus_8_Pro-006699?style=flat" alt="Proteus"> <img src="https://img.shields.io/badge/Validaci%C3%B3n-Tinkercad_Circuits-F57C00?style=flat" alt="Tinkercad"> <img src="https://img.shields.io/badge/PCB-2_Capas\_%2B_Gerber-314CB0?style=flat" alt="PCB"> <img src="https://img.shields.io/badge/L%C3%B3gica-TTL_74LS-4CAF50?style=flat" alt="TTL"> <img src="https://img.shields.io/badge/Reloj-NE555_0.5_Hz-795548?style=flat" alt="NE555"> <img src="https://img.shields.io/badge/USAC-Ingenieria-green?style=flat" alt="USAC"> <img src="https://img.shields.io/badge/Secci%C3%B3n-N\_|\_Grupo_3-blueviolet?style=flat" alt="Grupo"> </p>

<p align="center"> <a href="#video-de-la-práctica"><img src="https://img.shields.io/badge/Video-Pendiente_de_Subir-EA4335?style=for-the-badge&logo=googledrive&logoColor=white" alt="Video"></a> </p>

# Práctica No. 2 - Contadores Síncronos y Unidad Aritmética (ALU)

> **Universidad de San Carlos de Guatemala**\
> **Facultad de Ingeniería**\
> **Escuela de Ingeniería en Ciencias y Sistemas**\
> **Organización Computacional (964) - Vacaciones de Diciembre 2026**\
> **Sección N - Grupo 3**\
> **Catedrático:** Ing. Carlos Amilcar Lozano Reyes\
> **Auxiliar / Tutor:** Josué Antonio Cux Barrientos (`JosuCx`)
>
> **Estudiante:** Gueslim Jhoans Fernández Rivera (201700900)\
> **Estudiante:** David Antonio Meza Silva (202500708)\
> **Estudiante:** Brandon Augusto Gramajo Paniagua (202504449)\
> **Estudiante:** José Daniel Tejaxún Xicón (202504673)\
> **Estudiante:** José Andrés Díaz Maldonado (202505653)\
> **Estudiante:** Diego Arturo López Chutan (202307806)

# Módulo de Control de Inventario (Variante Grupo 03)

Este repositorio contiene el diseño, la simulación, el montaje físico en protoboard y el diseño de placa de circuito impreso (PCB) del **Módulo de Control de Inventario** desarrollado únicamente con lógica digital discreta para la Práctica No. 2.

Conforme a la variante asignada al **Grupo 03**, el proyecto integra dos subsistemas:

1. **Sección A — Contador síncrono ascendente (0 a 9) en protoboard:** construido con flip-flops JK (**74LS73**), compuertas AND (**74LS08**), temporizador **NE555** en configuración astable a **0.5 Hz**, decodificador BCD (**74LS47**), display de 7 segmentos de ánodo común, pulsador de reinicio manual (`RESET`) y alarma visual/sonora (LED rojo y buzzer de 5 V conmutados mediante un transistor NPN **2N2222A**) activa únicamente en el estado límite **9**.
2. **Sección B — Unidad Aritmético-Lógica (ALU) en Proteus:** recibe dos operandos de 4 bits (**A** y **B**, de 0 a 9), ejecuta **suma, resta y multiplicación**, incluye un bloque comparador (**74LS85**) con indicadores LED (`A>B`, `A=B`, `A<B`) y un selector **S** para alternar entre el resultado aritmético (`S=0`) y el mayor y menor de A y B (`S=1`, mediante `74LS157`) en displays de 7 segmentos.
3. **Sección E — Diseño de PCB:** esquemático eléctrico completo, trazado de 2 capas con plano de tierra, vista 3D, lista de materiales (BOM) y archivos Gerber / NC Drill del contador síncrono.

## Características Principales

* **Diseño secuencial optimizado:** tabla de estados, tabla de excitación de flip-flops JK y mapas de Karnaugh con estados no usados (10–15) como condiciones de indiferencia. Toda la lógica de transición y la alarma se implementan con un solo integrado **74LS08**.
* **Contador autocorrectivo:** verificación algebraica que demuestra el retorno automático desde cualquier estado no válido (10–15) hacia la secuencia válida en un máximo de **2 pulsos de reloj**.
* **Reloj NE555 calibrado a 0.5 Hz:** con capacitor `C1 = 100 µF` y resistencias comerciales de `12 kΩ` y `8.2 kΩ` en protoboard (`f ≈ 0.507 Hz`, error `+1.4%`), y `10 kΩ / 10 kΩ` en el esquemático PCB (`f = 0.480 Hz`, error `-4.0%`), ambos dentro de la tolerancia de `±20%`.
* **ALU modular en Proteus:** bloques separados para suma, resta en complemento a dos con LED de signo negativo, multiplicación por productos parciales, comparador de magnitud y selección/conversión a BCD.
* **PCB profesional de 2 capas:** incluye desacoplo capacitivo (`100 nF`) por circuito integrado, plano de tierra, serigrafía del Grupo 03, vista 3D y archivos listos para fabricación (Gerber y NC Drill).
* **Validación previa en Tinkercad:** simulación del contador, reloj 555 y etapa de alarma usando `74HC73`, `74HC08` y `CD4511` como equivalente funcional para el montaje visual.

## Estructura del Repositorio

```text
P2_ORGA_G03/
├── README.md
├── Documentacion/          # Informe técnico (P2_G03.pdf)
├── Tinkercad/              # Validación del contador en protoboard
├── Simulacion/             # ALU en Proteus (Practica2_ALU_G3.pdsprj)
└── Proteus/
    └── PCB/                # Esquemático, layout, BOM, netlist
        ├── gerber/         # Gerber y NC Drill
        └── capturas/       # Capturas del esquemático, layout y 3D
```

Cada carpeta tiene su propio `README.md`: [Documentacion](Documentacion/README.md), [Tinkercad](Tinkercad/README.md), [Simulacion](Simulacion/README.md), [Proteus](Proteus/README.md), [PCB](Proteus/PCB/README.md), [gerber](Proteus/PCB/gerber/README.md), [capturas](Proteus/PCB/capturas/README.md).

## Ecuaciones del Contador Síncrono Ascendente (0–9)

Variables de estado: `Q3 Q2 Q1 Q0` (`Q3` es el MSB y `Q0` el LSB). Flip-flops JK (`74LS73`) disparados por flanco negativo con reinicio asíncrono `CLR` activo en bajo.

| Señal | Ecuación reducida | Implementación |
| :---: | :--- | :--- |
| `J0`, `K0` | `J0 = K0 = 1` | Conectadas a +5 V |
| `J1` | `Q3' · Q0` | `U4:A` (74LS08), usando `Q3'` de `U3:B` |
| `K1` | `Q0` | Directo desde `Q0` |
| `J2`, `K2` | `Q1 · Q0` | `U4:B` (74LS08) |
| `J3` | `Q2 · Q1 · Q0` | `U4:C` (74LS08), reutilizando `Q1 · Q0` |
| `K3` | `Q0` | Directo desde `Q0` |
| `Z` (Alarma) | `Q3 · Q0` | `U4:D` (74LS08) → `1 kΩ` → `2N2222A` (LED rojo + buzzer) |

## Módulos de la ALU en Proteus

| Módulo / Operación | Rango de salida | Implementación principal | Visualización |
| :--- | :---: | :--- | :--- |
| **Suma (`A + B`)** | `0 a 18` | Sumador de 4 bits (`74LS83` / `74LS283`) con `C0 = 0` | 2 dígitos decimales |
| **Resta (`A - B`)** | `-9 a +9` | Complemento a dos (`A + B' + 1`); magnitud `\|A - B\|` cuando `A < B` | 1 dígito + LED signo negativo |
| **Multiplicación (`A × B`)** | `0 a 81` | Productos parciales (`74LS08`) sumados en cascada | 2 dígitos decimales |
| **Comparador (`A vs B`)** | `A>B`, `A=B`, `A<B` | Comparador de magnitud de 4 bits (`74LS85`) | 3 LEDs indicadores |
| **Selector `S`** | `S ∈ {0, 1}` | `S=0`: compuertas OR (`74LS32`) e inversores (`74LS04`) encienden solo el display de la operación elegida. `S=1`: se apagan las operaciones y los multiplexores 2 a 1 (`74LS157`) muestran el mayor y el menor | Displays 7 segmentos vía BCD |

## Componentes y Presupuesto

El diseño de PCB contempla **36 componentes** (Rev. 1.0). El gasto real consolidado del grupo para la Práctica 2 fue de **Q 52.00** (reutilizando protoboards, `74LS08`, `2N2222A`, resistencias de `1 kΩ`/`10 kΩ`, capacitores `100 nF`, LED rojo y cableado de la Práctica 1).

| Categoría | Componente | Cantidad (Compra P2) | Cantidad (BOM PCB) |
| :--- | :--- | :---: | :---: |
| Integrados | `NE555` (Temporizador) | 1 | 1 |
| Integrados | `74LS73` / `74LS73A` (Flip-Flop JK) | 2 | 2 |
| Integrados | `74LS08` (Compuerta AND) | — *(reutilizado)* | 1 |
| Integrados | `74LS47` (Decodificador BCD) | 1 | 1 |
| Transistores | `2N2222A` (NPN) | — *(reutilizado)* | 1 |
| Visualización | Display 7 segmentos (ánodo común) | 1 | 1 |
| Visualización | LEDs (verde, amarillo, rojo) | 2 verdes | 3 (ON, reloj, alarma) |
| Audio | Buzzer activo 5 V | — *(reutilizado)* | 1 |
| Resistencias | `330 Ω` (1/4 W) | 8 | 10 |
| Resistencias | `1 kΩ` / `10 kΩ` (1/4 W) | — *(reutilizadas)* | 1 (`1 kΩ`), 3 (`10 kΩ`) |
| Resistencias | `8.2 kΩ` / `12 kΩ` (1/4 W, reloj físico) | 2 c/u | — |
| Capacitores | Electrolítico `100 µF` 16 V | 1 | 2 (`C1`, `C3`) |
| Capacitores | Cerámico `10 nF` (103) | 2 | 1 (`C2`) |
| Capacitores | Cerámico `100 nF` (desacoplo / antirrebotes) | — *(reutilizados)* | 6 (`C4–C9`) |
| Otros | Pulsadores de 4 patas (`RESET`) | 2 | 1 |
| Otros | Bornera 5 V DC (`J1`) | — | 1 |

## Aporte Individual

| Integrante | Carné | Aporte en la Práctica 2 |
| :--- | :---: | :--- |
| Gueslim Jhoans Fernández Rivera | 201700900 | Ensamblaje de protoboard |
| David Antonio Meza Silva | 202500708 | Documentación técnica |
| Brandon Augusto Gramajo Paniagua | 202504449 | Diseño de contador y reloj |
| José Daniel Tejaxún Xicón | 202504673 | ALU: Operación y selector en Proteus |
| José Andrés Díaz Maldonado | 202505653 | ALU: Comparador y visualización en Proteus |
| Diego Arturo López Chutan | 202307806 | Diseño de PCB |

## Cómo Reproducir el Proyecto

### 1. Simulación de la ALU en Proteus

1. Abrir `P2_ORGA_G03/Simulacion/Practica2_ALU_G3.pdsprj` con **Proteus 8 Professional**.
2. Iniciar la simulación.
3. Ingresar valores de **0 a 9** en las entradas **A** y **B** mediante los DIP switches, seleccionar la operación con `S1 S0` (`00` suma, `01` resta, `10` multiplicación) y alternar el selector **S** (`S=0` resultado, `S=1` mayor y menor), verificando los LEDs de comparación y de signo en la resta.

### 2. PCB y Esquemático del Contador

1. Abrir `P2_ORGA_G03/Proteus/PCB/P2_G03_PCB_Contador.pdsprj` en **Proteus 8 Professional**.
2. Revisar el esquemático, el layout de 2 capas con plano de tierra y la vista 3D.
3. Los archivos de fabricación se encuentran en la subcarpeta `gerber/`.

### 3. Montaje físico (Protoboard)

1. Energizar el circuito con una fuente regulada de **5 V DC**.
2. Verificar el parpadeo del LED de reloj (\~0.5 Hz) y el conteo continuo `0 → 9 → 0`.
3. Probar el pulsador `RESET` para comprobar el retorno inmediato a `0`.
4. Confirmar que el LED rojo y el buzzer se activen únicamente al llegar al estado **9**.

## Documento Técnico

El informe completo se encuentra en [`P2_ORGA_G03/Documentacion/P2_G03.pdf`](Documentacion/P2_G03.pdf) e incluye el diseño completo del contador (tablas de estados, excitación JK, mapas de Karnaugh y retorno desde estados 10–15), el cálculo del reloj NE555, la estructura de la ALU, los diagramas de Tinkercad/Proteus/PCB, el BOM, el presupuesto real (**Q 52.00**), las conclusiones, evidencias fotográficas y la bibliografía en normas IEEE.

## Video de la Práctica

El video demostrativo del contador en protoboard y la ALU en Proteus, con la participación de los 6 integrantes, se publicará aquí:

(https://drive.google.com/drive/folders/1yxVJT_laDvLRbR95MzEcjnWg5WtQmlwK)



---

*Práctica desarrollada para el Laboratorio de Organización Computacional, USAC, Vacaciones de Diciembre 2026.*
