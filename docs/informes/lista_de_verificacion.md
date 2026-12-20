# Lista de verificación · Interfaz Qt 6 · LinUC Pájaro Amarillo

- **Responsable:** Andrés Rosas
- **Pruebas ejecutadas por:** Luigi Ravelli
- **Entorno:** Ubuntu 24.04 LTS (WSL 2) · GCC 13.3.0 · Qt 6.4.2 · versión del commit `3641cfb`, compilada desde cero con `./build.sh`
- **Alcance:** ventana principal en Qt 6 (cuatro pestañas, menú Archivo, validaciones, simulación, comparación y exportación CSV).

Marcar `[x]` únicamente después de ejecutar y comprobar cada punto en la versión compilada (`./build/linuc`).

## A. Arranque, menú y compilación
- [x] `./build.sh` compila sin errores ni advertencias y todas las pruebas de `ctest` aprueban.
- [x] Sin Qt 6, `./build.sh` informa que no se generó `build/linuc`.
- [x] `./build/linuc` abre la ventana con el ejemplo de clase (4 procesos) cargado.
- [x] `./build/linuc tests/conjuntos/conjunto1.csv` abre la ventana con el Conjunto 1 cargado.
- [x] `./build/linuc --help` imprime el uso y sale con código `0`.
- [x] `./build/linuc --opcion-mala` muestra error en `stderr` y sale con código `2`.
- [x] Menú **Archivo → Abrir CSV…** (`Ctrl+O`), **Guardar procesos como CSV…** (`Ctrl+S`), **Exportar simulación a CSV…**, **Exportar comparación a CSV…** y **Salir** (`Ctrl+Q`) funcionan correctamente.

## B. Pestaña 1 · Procesos
- [x] El desplegable **Conjunto** carga Conjunto 1, Conjunto 2, Conjunto 3 y Ejemplo de clase.
- [x] **Generar aleatorios** con la misma cantidad y semilla produce siempre exactamente los mismos procesos.
- [x] **Abrir CSV…** carga `conjunto1.csv`, `conjunto2.csv`, `conjunto3.csv` y `ejemplo_clase.csv`.
- [x] **Abrir CSV…** acepta `punto_y_coma.csv`, `utf8_bom.csv`, `crlf.csv` y `espacios_y_lineas_vacias.csv`.
- [x] Al abrir un CSV inválido (`multiples_errores.csv`), muestra todos los errores con su número de línea y conserva los procesos anteriores en la tabla.
- [x] **Agregar proceso** añade una fila con el siguiente ID libre (`P5`, `P6`, …).
- [x] Editar celdas con doble clic cambia el origen a `editados a mano`.
- [x] **Borrar seleccionados** elimina solo las filas marcadas; si no hay selección, avisa en la barra de estado.
- [x] **Vaciar** deja la tabla en 0 filas y actualiza el contador a `No hay procesos cargados.`
- [x] **Guardar CSV…** escribe un archivo válido que vuelve a cargar sin cambios.
- [x] La validación al pulsar **Simular** o **Comparar los 8** detecta tabla vacía, ID vacío, ID repetido, texto/decimal, llegada negativa, ráfaga 0 y prioridad negativa.

## C. Pestaña 2 · Simular un algoritmo
- [x] El campo **Quantum** está deshabilitado para FCFS, SJF, SRTF y Prioridades, y habilitado solo para Round Robin (rango 1 a 1000).
- [x] Cada uno de los 6 algoritmos ejecuta y actualiza título, diagrama de Gantt, tabla, resumen y bitácora.
- [x] El diagrama de Gantt muestra colores consistentes por ID, escala si el tiempo es largo y muestra la CPU ociosa en gris (`ociosa`) en el Conjunto 3.
- [x] La tabla por proceso muestra la fila `Promedio` en negrita con 2 decimales y punto decimal.
- [x] La casilla **Mostrar la bitácora** oculta y muestra el panel correctamente.
- [x] El botón **Exportar CSV…** inicia deshabilitado y se habilita tras simular; el archivo exportado incluye la tabla y el resumen.

## D. Pestaña 3 · Comparar todos
- [x] **Comparar los 8** muestra las 8 configuraciones en el orden esperado.
- [x] En el Conjunto 1 resalta **SRTF** y **Prioridades con desalojo** como empate (`← mejor`, `6.50 u.t.`).
- [x] En el Conjunto 3 resalta **SRTF** (`2.20 u.t.`) y muestra uso de CPU `88.24 %`.
- [x] El desplegable **Barras de** cambia correctamente entre espera, retorno y respuesta promedio.
- [x] El botón **Exportar CSV…** inicia deshabilitado y se habilita tras comparar; el archivo exportado incluye las 8 filas y la conclusión.

## E. Pestaña 4 · Ayuda y ventana
- [x] La pestaña **Ayuda** muestra guía de uso, formato CSV, reglas de simulación, fórmulas y criterio del mejor algoritmo.
- [x] En ventana reducida (por ejemplo 900 × 650), las áreas con desplazamiento permiten acceder a todos los controles sin texto cortado.
- [x] Cerrar con la X o `Ctrl+Q` termina el proceso limpio, sin mensajes de error.

## Resultado del recorrido

**32 de 32 puntos comprobados, sin fallas.**

- **Compilación:** `./build.sh` terminó con código 0, 0 advertencias y 42/42 pruebas. En una copia aparte con `-DCMAKE_DISABLE_FIND_PACKAGE_Qt6=ON`, `./build.sh --sin-pruebas` avisó que no se generó `build/linuc` e indicó el paquete a instalar.
- **Línea de comandos:** `--help` salió con código 0; `--opcion-mala` y `uno.csv dos.csv` salieron con código 2 y su mensaje en `stderr`; sin argumentos y con `conjunto1.csv`, el programa arrancó sin errores.
- **Ventana:** cada punto se ejecutó con eventos de ratón y teclado (Qt Test) sobre la ventana compilada: clics en botones y pestañas, doble clic en las celdas, atajos de teclado y los diálogos de abrir y guardar archivos. Los atajos `Ctrl+O`, `Ctrl+S` y `Ctrl+Q` se confirmaron en Ubuntu con WSLg.
- **Valores observados:** en el Conjunto 1, la espera promedio fue `8.75` (FCFS), `7.75` (SJF), `6.50` (SRTF), `12.75` (RR q=2) y `6.50` (Prioridades con desalojo), con empate marcado en verde; en el Conjunto 3, SRTF `2.20`, uso de CPU `88.24 %` y bloque «ociosa» de 14 a 16.
- **Ventana reducida:** a 900 × 650 las cuatro pestañas se revisaron en captura; las pestañas 1 a 3 se desplazan y ningún control queda cortado.
