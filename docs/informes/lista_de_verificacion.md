# Lista de verificación · Interfaz Qt 6 · LinUC Pájaro Amarillo

- **Responsable:** Andrés Rosas
- **Alcance:** ventana principal en Qt 6 (cuatro pestañas, menú Archivo, validaciones, simulación, comparación y exportación CSV).

Marcar `[x]` únicamente después de ejecutar y comprobar cada punto en la versión compilada (`./build/linuc`).

## A. Arranque, menú y compilación
- [ ] `./build.sh` compila sin errores ni advertencias y todas las pruebas de `ctest` aprueban.
- [ ] Sin Qt 6, `./build.sh` informa que no se generó `build/linuc`.
- [ ] `./build/linuc` abre la ventana con el ejemplo de clase (4 procesos) cargado.
- [ ] `./build/linuc tests/conjuntos/conjunto1.csv` abre la ventana con el Conjunto 1 cargado.
- [ ] `./build/linuc --help` imprime el uso y sale con código `0`.
- [ ] `./build/linuc --opcion-mala` muestra error en `stderr` y sale con código `2`.
- [ ] Menú **Archivo → Abrir CSV…** (`Ctrl+O`), **Guardar procesos como CSV…** (`Ctrl+S`), **Exportar simulación a CSV…**, **Exportar comparación a CSV…** y **Salir** (`Ctrl+Q`) funcionan correctamente.

## B. Pestaña 1 · Procesos
- [ ] El desplegable **Conjunto** carga Conjunto 1, Conjunto 2, Conjunto 3 y Ejemplo de clase.
- [ ] **Generar aleatorios** con la misma cantidad y semilla produce siempre exactamente los mismos procesos.
- [ ] **Abrir CSV…** carga `conjunto1.csv`, `conjunto2.csv`, `conjunto3.csv` y `ejemplo_clase.csv`.
- [ ] **Abrir CSV…** acepta `punto_y_coma.csv`, `utf8_bom.csv`, `crlf.csv` y `espacios_y_lineas_vacias.csv`.
- [ ] Al abrir un CSV inválido (`multiples_errores.csv`), muestra todos los errores con su número de línea y conserva los procesos anteriores en la tabla.
- [ ] **Agregar proceso** añade una fila con el siguiente ID libre (`P5`, `P6`, …).
- [ ] Editar celdas con doble clic cambia el origen a `editados a mano`.
- [ ] **Borrar seleccionados** elimina solo las filas marcadas; si no hay selección, avisa en la barra de estado.
- [ ] **Vaciar** deja la tabla en 0 filas y actualiza el contador a `No hay procesos cargados.`
- [ ] **Guardar CSV…** escribe un archivo válido que vuelve a cargar sin cambios.
- [ ] La validación al pulsar **Simular** o **Comparar los 8** detecta tabla vacía, ID vacío, ID repetido, texto/decimal, llegada negativa, ráfaga 0 y prioridad negativa.

## C. Pestaña 2 · Simular un algoritmo
- [ ] El campo **Quantum** está deshabilitado para FCFS, SJF, SRTF y Prioridades, y habilitado solo para Round Robin (rango 1 a 1000).
- [ ] Cada uno de los 6 algoritmos ejecuta y actualiza título, diagrama de Gantt, tabla, resumen y bitácora.
- [ ] El diagrama de Gantt muestra colores consistentes por ID, escala si el tiempo es largo y muestra la CPU ociosa en gris (`ociosa`) en el Conjunto 3.
- [ ] La tabla por proceso muestra la fila `Promedio` en negrita con 2 decimales y punto decimal.
- [ ] La casilla **Mostrar la bitácora** oculta y muestra el panel correctamente.
- [ ] El botón **Exportar CSV…** inicia deshabilitado y se habilita tras simular; el archivo exportado incluye la tabla y el resumen.

## D. Pestaña 3 · Comparar todos
- [ ] **Comparar los 8** muestra las 8 configuraciones en el orden esperado.
- [ ] En el Conjunto 1 resalta **SRTF** y **Prioridades con desalojo** como empate (`← mejor`, `6.50 u.t.`).
- [ ] En el Conjunto 3 resalta **SRTF** (`2.20 u.t.`) y muestra uso de CPU `88.24 %`.
- [ ] El desplegable **Barras de** cambia correctamente entre espera, retorno y respuesta promedio.
- [ ] El botón **Exportar CSV…** inicia deshabilitado y se habilita tras comparar; el archivo exportado incluye las 8 filas y la conclusión.

## E. Pestaña 4 · Ayuda y ventana
- [ ] La pestaña **Ayuda** muestra guía de uso, formato CSV, reglas de simulación, fórmulas y criterio del mejor algoritmo.
- [ ] En ventana reducida (por ejemplo 900 × 650), las áreas con desplazamiento permiten acceder a todos los controles sin texto cortado.
- [ ] Cerrar con la X o `Ctrl+Q` termina el proceso limpio, sin mensajes de error.
