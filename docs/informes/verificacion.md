# Informe de verificación · LinUC Pájaro Amarillo

- **Responsable:** Guillermo Salas
- **Entorno de ejecución:** Ubuntu 24.04 LTS (WSL 2) · GCC 13.3.0 · CMake 3.28.3 · GoogleTest 1.14.0 · Qt 6.4.2
- **Referencia:** `docs/calculos/resultados_esperados.md` y reglas de la sección 3 de `docs/PLAN_DE_ACCION.md`

## 1. Resumen de verificación automática

Se ejecutó `./build.sh` sobre la versión integrada con `Core/metrics`, `Utils/file_handler` y la interfaz Qt 6.

| Conjunto de pruebas | Pruebas | Resultado | Qué verifica |
|---|---:|---|---|
| `test_algoritmos` | 19 | 19 aprobadas (0 fallidas) | Inicio y TF exactos en las 18 configuraciones de las hojas y en el ejemplo de clase |
| `test_coherencia` | 3 | 3 aprobadas (0 fallidas) | Reglas en los 3 conjuntos, ejemplo de clase, casos borde y 200 conjuntos aleatorios con semilla fija |
| `test_metricas` | 12 | 12 aprobadas (0 fallidas) | Fórmulas por proceso, orden de ID, CPU ociosa, división segura entre 0, redondeo a 2 decimales y empates |
| `test_csv` | 8 | 8 aprobadas (0 fallidas) | Carga, coincidencia con el generador, formatos raros, errores con línea y motivo, guardado y exportación |
| **Total** | **42** | **42 aprobadas (0 fallidas)** | Tiempo total de `ctest`: 0,57 s |

La compilación con `-Wall -Wextra -Wpedantic` terminó sin errores ni advertencias.

## 2. Coincidencia con las 18 configuraciones esperadas

Cada una de las 18 configuraciones (6 algoritmos × 3 conjuntos) más el ejemplo de clase (SRTF: TF 16, 7, 5 y 11) coincidió exactamente con `docs/calculos/resultados_esperados.md` sin ninguna discrepancia:

| Algoritmo | Conjunto 1 (TF) | Conjunto 2 (TF) | Conjunto 3 (TF) | Estado |
|---|---|---|---|---|
| FCFS | 8, 12, 21, 26 | 10, 13, 19, 20, 24 | 4, 10, 12, 14, 17 | Coincide |
| SJF | 8, 12, 26, 17 | 10, 14, 24, 11, 18 | 4, 14, 6, 8, 17 | Coincide |
| Round Robin (q=2) | 22, 12, 26, 23 | 24, 9, 22, 10, 20 | 8, 14, 6, 10, 17 | Coincide |
| Prioridades sin desalojo | 8, 12, 26, 17 | 10, 13, 24, 14, 18 | 4, 12, 6, 14, 17 | Coincide |
| Prioridades con desalojo | 17, 5, 26, 10 | 14, 5, 24, 7, 18 | 14, 9, 3, 11, 17 | Coincide |
| SRTF | 17, 5, 26, 10 | 24, 5, 12, 7, 16 | 6, 14, 3, 8, 17 | Coincide |

### Ejemplo de clase (SRTF)
- P1: inicio 0, TF 16, TTR 16, TE 9, TR 0.
- P2: inicio 2, TF 7, TTR 5, TE 1, TR 0.
- P3: inicio 4, TF 5, TTR 1, TE 0, TR 0.
- P4: inicio 7, TF 11, TTR 6, TE 2, TR 2.
- Promedios: TTR 7,00 · TE 3,00 · TR 0,50 · Throughput 0,25 · Uso de CPU 100,00 %.

## 3. Comparación de las 8 configuraciones (TE promedio)

Round Robin con `q=4` y `q=6` no lleva hoja a mano y queda cubierto por `test_coherencia` y las métricas de comparación:

| Configuración | Conjunto 1 | Conjunto 2 | Conjunto 3 | Ejemplo de clase |
|---|---:|---:|---:|---:|
| FCFS | 8,75 | 8,40 | 4,00 | 4,75 |
| SJF | 7,75 | 6,60 | 2,40 | 4,00 |
| SRTF | **6,50** | **4,00** | **2,20** | **3,00** |
| Round Robin (q=2) | 12,75 | 8,20 | 3,60 | 5,00 |
| Round Robin (q=4) | 11,75 | 9,00 | 4,00 | 4,50 |
| Round Robin (q=6) | 12,00 | 8,00 | 4,00 | 6,25 |
| Prioridades sin desalojo | 7,75 | 7,00 | 3,20 | 4,75 |
| Prioridades con desalojo | **6,50** | 4,80 | 3,40 | 4,75 |
| **Uso de CPU / Tiempo total** | 100,00 % / 26 | 100,00 % / 24 | 88,24 % / 17 | 100,00 % / 16 |

- **Conjunto 1:** empate entre SRTF y Prioridades con desalojo (6,50 u.t. de espera promedio).
- **Conjunto 2:** SRTF (4,00 u.t.).
- **Conjunto 3:** SRTF (2,20 u.t.), con CPU ociosa entre t=14 y t=16 (2 u.t.).
- **Ejemplo de clase:** SRTF (3,00 u.t.).

## 4. Pruebas de coherencia sobre las hojas disponibles

Se encuentra en el repositorio el archivo escaneado `docs/calculos/FCFS_y_SJF.pdf`. En la verificación automática del motor, todas las reglas de coherencia se cumplieron en los 3 conjuntos, el ejemplo de clase y 200 conjuntos aleatorios:
- Ningún proceso inicia antes de su llegada y todos terminan con restante 0.
- Los bloques del Gantt no tienen huecos ni solapamientos y cubren desde t=0 hasta el tiempo total.
- La suma de los bloques de cada proceso coincide con su ráfaga.
- La CPU nunca está ociosa cuando hay procesos listos.
- En cada proceso, `TTR = TE + ráfaga` y `TR ≤ TE`.
- En FCFS, SJF y Prioridades sin desalojo, cada proceso corre sin interrupciones (`TR = TE`).
- El último TF coincide con `suma de ráfagas + tiempo ocioso`.

## 5. Diferencias encontradas

Ninguna diferencia entre `docs/calculos/resultados_esperados.md` y el simulador en las 18 configuraciones ni en el ejemplo de clase.
