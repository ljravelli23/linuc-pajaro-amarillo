# Informe de usabilidad y regresión · LinUC Pájaro Amarillo

- **Responsable:** Andrés Rosas
- **Entorno de ejecución:** Ubuntu 24.04 LTS (WSL 2 / WSLg) · Qt 6.4.2 · GCC 13.3.0 · GoogleTest 1.14.0

## 1. Regresión automatizada ejecutada

Se ejecutó la batería completa tras integrar `Utils/file_handler`, la carga/exportación CSV en Qt 6, la corrección de `build.sh`, la limpieza de advertencias en `test_metricas.cpp` y la ampliación de `test_csv.cpp`:

- **Compilación:** `./build.sh` terminó con código 0 y **0 advertencias** bajo `-Wall -Wextra -Wpedantic`.
- **GoogleTest (`ctest`):** **42/42 pruebas aprobadas** en 0,57 s.
  - `test_algoritmos`: 19/19 (18 configuraciones + ejemplo de clase).
  - `test_coherencia`: 3/3 (conjuntos 1, 2, 3, ejemplo de clase, casos borde y **200 conjuntos aleatorios** con las 8 configuraciones).
  - `test_metricas`: 12/12 (cálculo por proceso, orden natural de ID, CPU ociosa, redondeo y empates).
  - `test_csv`: 8/8 (conjuntos oficiales, auxiliares, extremos, válidos raros, inválidos, múltiples errores, guardado y exportación).
- **Verificación de `build.sh` sin Qt 6:** en copia aislada con `-DCMAKE_DISABLE_FIND_PACKAGE_Qt6=ON`, no anuncia `build/linuc` e indica el comando de instalación de Qt 6.

## 2. Revisión visual de las pantallas reales (WSLg / Qt 6)

Se renderizaron y revisaron las capturas reales de `VentanaPrincipal` guardadas en `docs/manual/capturas/`:

| Captura | Estado | Observaciones |
|---|---|---|
| `01_pestana_procesos.png` | Correcta | La reorganización de **Cargar procesos** en dos filas evita saturar el ancho; `Abrir CSV…` y `Guardar CSV…` quedan visibles y alineados. |
| `02_carga_csv_error.png` | Correcta | Muestra los 7 errores de `multiples_errores.csv` con su número de línea y aclara que se conservan los procesos anteriores. |
| `03_simular_srtf_c1.png` | Correcta | El Gantt, los colores por proceso, la tabla con fila `Promedio`, el resumen y la bitácora se leen sin superposiciones. El campo `Quantum` aparece deshabilitado en SRTF. |
| `04_simular_srtf_c3.png` | Correcta | El bloque gris `ociosa` (14 a 16) y el uso de CPU de `88.24 %` son claramente identificables. |
| `05_comparar_c1.png` | Correcta | Las dos filas empatadas (`SRTF` y `Prioridades con desalojo`, `6.50 u.t.`) aparecen en verde con `← mejor` tanto en la tabla como en las barras y la conclusión. |
| `06_comparar_c3.png` | Correcta | Resalta un único ganador (`SRTF`, `2.20 u.t.`) y muestra `Exportar CSV…` habilitado junto a `Comparar los 8`. |
| `07_pestana_ayuda.png` | Correcta | Incluye instrucciones actualizadas con CSV, reglas, métricas y criterio de desempate. |

## 3. Regresión de casos de usabilidad observados

- **Consistencia de color:** en las capturas del Conjunto 1 y Conjunto 3 cada ID conserva su color fijo (`P1` azul, `P2` rojo, `P3` verde, `P4` morado, `P5` naranja) y la CPU ociosa siempre se pinta en gris.
- **Prevención de pérdida de datos:** un archivo CSV con errores nunca borra ni altera la tabla ya cargada.
- **Prevención de exportación vacía:** los botones `Exportar CSV…` en las pestañas 2 y 3 permanecen deshabilitados hasta que exista una simulación o comparación ejecutada.
- **Privacidad en pantalla:** la barra de estado y el título de carga muestran únicamente el nombre base del archivo (por ejemplo `ejemplo_clase.csv`), evitando exponer rutas locales de usuario.
- **Recorrido de la lista de verificación:** se ejecutaron los 32 puntos de `docs/informes/lista_de_verificacion.md` sobre la versión compilada, con eventos de ratón y teclado, y los 32 se cumplieron.
