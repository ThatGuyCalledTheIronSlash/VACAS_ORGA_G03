<h1 align="center"> 
<img align="center" src="https://portal.usac.edu.gt/wp-content/uploads/2022/08/escudo-color-USAC-2022.png" alt="Logo USAC" height="100" width="100"/>
<img align="center" src="https://dtt-ecys.org/static/build/images/ecys/logo-ecys-fiusac-min.png" alt="Logo ECYS" height="100" width="400"/> 
<img align="center" src="https://ingenieria.usac.app/res/drawable/logo-192x192.png" alt="Logo FIUSAC" height="100" width="100"/>
</h1>

<h1 align="center">Facultad de Ingeniería</h1>

<h2 align="center">Herramientas & Tecnologías:</h2>
<p align="center">
  <a href="https://www.labcenter.com/" target="_blank" rel="noreferrer"> <img src="https://img.icons8.com/color/48/electronics.png" alt="proteus" width="40" height="40"/> </a>
  <a href="https://www.tinkercad.com/circuits" target="_blank" rel="noreferrer"> <img src="https://img.icons8.com/color/48/electrical.png" alt="tinkercad" width="40" height="40"/> </a>
  <a href="https://www.kicad.org/" target="_blank" rel="noreferrer"> <img src="https://img.icons8.com/color/48/circuit.png" alt="kicad" width="40" height="40"/> </a>
  <a href="https://github.com" target="_blank" rel="noreferrer"> <img src="https://www.vectorlogo.zone/logos/github/github-icon.svg" alt="git" width="40" height="40"/> </a> 
</p>

<h1 align="center" style="color:red;">P2_ORGA_G03</h1>

<h1 align="center" style="color:red;">Contadores Síncronos y ALU: Módulo de Control de Inventario</h1>

<p align="center">
  <img src="https://img.shields.io/badge/Curso-Organizaci%C3%B3n_Computacional-1F3D6E?style=flat" alt="Curso">
  <img src="https://img.shields.io/badge/Simulaci%C3%B3n-Proteus_8_Pro-006699?style=flat" alt="Proteus">
  <img src="https://img.shields.io/badge/Validaci%C3%B3n-Tinkercad_Circuits-F57C00?style=flat" alt="Tinkercad">
  <img src="https://img.shields.io/badge/PCB-2_Capas_%2B_Gerber-314CB0?style=flat" alt="PCB">
  <img src="https://img.shields.io/badge/L%C3%B3gica-TTL_74LS-4CAF50?style=flat" alt="TTL">
  <img src="https://img.shields.io/badge/Reloj-NE555_0.5_Hz-795548?style=flat" alt="NE555">
  <img src="https://img.shields.io/badge/USAC-Ingenieria-green?style=flat" alt="USAC">
  <img src="https://img.shields.io/badge/Secci%C3%B3n-N_|_Grupo_3-blueviolet?style=flat" alt="Grupo">
</p>

<p align="center">
  <a href="https://drive.google.com/drive/folders/1ZAHBxgbtBRL6tY0DtD_YOUK5Dni405qe?usp=sharing" target="_blank" rel="noreferrer"><img src="https://img.shields.io/badge/Video-Pendiente_de_subir-EA4335?style=for-the-badge&logo=googledrive&logoColor=white" alt="Video"></a>
</p>

# Práctica No. 2 - Contadores Síncronos y Unidad Aritmética (ALU)

> **Universidad de San Carlos de Guatemala**  
> **Facultad de Ingeniería**  
> **Escuela de Ingeniería en Ciencias y Sistemas**  
> **Organización Computacional (964) - Vacaciones de Diciembre 2026**  
> **Sección N - Grupo 3**  
> **Ingeniero:** Carlos Amilcar Lozano Reyes  
> **Tutor / Auxiliar:** Josué Antonio Cux Barrientos  
>
> **Estudiante:** Gueslim Jhoans Fernández Rivera (201700900)  
> **Estudiante:** David Antonio Meza Silva (202500708)  
> **Estudiante:** Brandon Augusto Gramajo Paniagua (202504449)  
> **Estudiante:** José Daniel Tejaxún Xicón (202504673)  
> **Estudiante:** José Andrés Díaz Maldonado (202505653)  
> **Estudiante:** Diego Arturo López Chutan (202307806)

# Módulo de Control de Inventario

Este repositorio contiene el diseño, la simulación, el trazado de PCB y el montaje físico de la **Práctica No. 2** para el Grupo 03. El proyecto integra dos subsistemas con lógica digital discreta: un **contador síncrono ascendente de 4 bits (0–9)** con flip-flops JK (`74LS73`), reloj astable `NE555` a **0.5 Hz**, decodificador `74LS47` (ánodo común), reinicio manual y alarma visual/sonora en el estado 9 mediante transistor `2N2222A`; y una **Unidad Aritmético-Lógica (ALU)** en Proteus para operar dos entradas de 4 bits (0–9) en suma, resta y multiplicación, con comparación y selector de salida[cite: 74, 75, 77, 78].

## Características Principales

- **Contador síncrono autocorrectivo (0–9):** diseñado con flip-flops JK (`74LS73`) y mapas de Karnaugh, reduciendo la lógica de transición y alarma a un único `74LS08` con retorno automático desde estados no usados (10–15)[cite: 75, 76, 77].
- **Reloj calibrado a 0.5 Hz:** configuración astable del `NE555` con $C_1 = 100\ \mu\text{F}$ (0.507 Hz en montaje físico con $R_1 = 12\text{ k}\Omega$, $R_2 = 8.2\text{ k}\Omega$; 0.480 Hz en referencia PCB con $R_1 = R_2 = 10\text{ k}\Omega$), dentro de la tolerancia de ±20%[cite: 77].
- **Alarma en estado límite 9:** detección por compuertas con activación de LED rojo y buzzer de 5 V a través de un transistor `2N2222A`[cite: 74, 77].
- **Validación en Tinkercad y montaje físico:** prueba preliminar en protoboard virtual y ensamblaje físico alimentado a 5 V con reinicio asíncrono ($\overline{\text{CLR}}$)[cite: 77, 78, 85].
- **Diseño de PCB de dos capas:** esquemático, layout con plano de tierra, vista 3D, BOM (36 componentes) y archivos Gerber/NC Drill en `P2_G03_PCB_Contador.pdsprj`[cite: 74, 78, 80, 81, 82].
- **ALU modular en Proteus:** bloques para suma (0–18), resta en complemento a dos (-9 a +9), multiplicación (0–81), comparador (`74LS85`) y selector `S` (`74LS157`) con salida decimal en displays de 7 segmentos[cite: 74, 78].

## Estructura del Repositorio

```text
.
├── P2_ORGA_G03/
│   ├── Documentacion/          # Informe técnico de la práctica
│   │   └── P2_G03.pdf          # Documento entregable (Sección C)
│   ├── Proteus/                # Simulación de la ALU
│   │   └── P2_G03_ALU.pdsprj   # Proyecto único de Proteus 8 Professional
│   ├── PCB/                    # Diseño de placa del contador
│   │   ├── P2_G03_PCB_Contador.pdsprj
│   │   └── gerber/             # Archivos Gerber y NC Drill
│   ├── Tinkercad/              # Validación preliminar en protoboard
│   ├── fotografias/            # Evidencia del montaje físico, PCB y capturas
│   └── README.md               # Este archivo
