# Práctica 2 – Sección E: Diseño de PCB – Grupo 03

Contador síncrono ascendente 0-9 con flip-flops JK, reloj 555 a 0.5 Hz. Hecho en Proteus 8.13.

## Archivos

| Punto de la rúbrica | Archivo |
|---|---|
| E.1 Esquemático con footprints | `P2_G03_PCB_Contador.pdsprj`, `capturas/01_esquematico.png` |
| E.2 Layout, plano de tierra, ruteo | `P2_G03_PCB_Contador.pdsprj`, `capturas/03_layout_PCB.jpg` |
| E.3 Gerber, NC Drill, DRC | `gerber/` (para el fabricante: `P2_G03_Gerber_fabricacion.zip`), `capturas/04_layout_DRC_sin_errores.jpg` |
| E.4 Capturas y BOM | `capturas/`, `P2_G03_BOM.pdf` |

## Diseño lógico

- J0 = K0 = 1
- J1 = /Q3 · Q0, K1 = Q0
- J2 = K2 = Q1 · Q0
- J3 = Q2 · Q1 · Q0, K3 = Q0
- Alarma = Q3 · Q0 (LED rojo y buzzer, solo en 9)

Las cuatro compuertas AND salen de un solo 74LS08. Los estados no válidos regresan solos a la secuencia: 10→11→4, 12→13→4, 14→15→0.

## Reloj 555

f = 1.44 / ((R1 + 2·R2)·C1) = 1.44 / ((10k + 20k)·100 µF) = 0.48 Hz (objetivo 0.5 Hz, −4 %).

## Placa

- 99.1 × 81.3 mm, 2 capas, 36 componentes de agujero pasante, 3 vías, 142 agujeros.
- Alimentación a 25 th (0.64 mm), con tramos angostos de 12 th donde hace falta; señales a 12 th (0.30 mm); separación mínima 10 th (0.25 mm).
- Plano de tierra (GND) en las dos caras.
- El contorno de la placa está en la capa `Mechanical 1`.

## Footprints que hay que comparar con las piezas reales antes de fabricar

- DS1: display de 7 segmentos de 0.56", **ánodo común**, pines 1=E 2=D 3=COM 4=C 5=DP 6=B 7=A 8=COM 9=F 10=G.
- Q1: 2N2222A metálico TO-18 (1=E, 2=B, 3=C). Las versiones plásticas TO-92 pueden traer otro orden de pines.
- BZ1: buzzer activo de 5 V, 12 mm de diámetro, 7.6 mm entre pines.
- SW1: pulsador 6×6 mm de 4 pines.
- J1: bornera de 2 pines, 5.08 mm. 1 = +5 V, 2 = GND.

## Verificación

- ERC: sin errores. DRC: sin errores. Conexiones pendientes: 0.
- Pre-Production Check de Proteus: 18 de 18 pruebas pasadas.
- Simulación: cuenta 0-9 y vuelve a 0, la alarma enciende solo en 9 y el reset lleva a 0.
