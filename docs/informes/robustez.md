# Informe de robustez · LinUC Pájaro Amarillo

- **Responsable:** Miguel Delgado
- **Pruebas ejecutadas por:** Luigi Ravelli
- **Entorno verificado:** Ubuntu 24.04 LTS (WSL 2) · GCC 13.3.0 · CMake 3.28.3 · Qt 6.4.2 · GoogleTest 1.14.0
- **Módulos evaluados:** `Utils/file_handler`, `main.cpp`, `build.sh` y validación en `UI/interface`

## 1. Compilación y comportamiento sin Qt 6

1. **Con Qt 6 instalado (`./build.sh`):** compila `linuc_core`, `pruebas` y el ejecutable gráfico `build/linuc` sin advertencias bajo `-Wall -Wextra -Wpedantic`. Resultado de `ctest`: **42/42 pruebas aprobadas** en 0,57 s.
2. **Sin Qt 6 (`-DCMAKE_DISABLE_FIND_PACKAGE_Qt6=ON` en copia aislada):** CMake emite el aviso indicando el paquete `qt6-base-dev libgl1-mesa-dev`, compila `linuc_core` y `build.sh` informa explícitamente que **no se generó `build/linuc` por falta de Qt 6** (en lugar de anunciar el ejecutable).

## 2. Pruebas de argumentos de línea de comandos (`build/linuc`)

| Ejecución | Código de salida | Salida observada |
|---|---:|---|
| `./build/linuc --help` | `0` | Muestra `Uso: linuc [archivo.csv]` y descripción |
| `./build/linuc --opcion-mala` | `2` | `Opción desconocida: --opcion-mala` y línea de uso en `stderr` |
| `./build/linuc uno.csv dos.csv` | `2` | `Demasiados argumentos.` y línea de uso en `stderr` |
| `./build/linuc tests/conjuntos/conjunto1.csv` | — | Abre la ventana con los 4 procesos del Conjunto 1 cargados |

## 3. Validación de carga CSV (`tests/test_csv.cpp`)

Se amplió `test_csv.cpp` para ejecutar directamente `cargarCSV`, `validarProceso`, `guardarCSV`, `exportarResultados` y `exportarComparacion` sobre todo el catálogo de `tests/CATALOGO_CASOS.md`.

### Casos válidos oficiales (coincidencia exacta con `Utils/process_generator`)
| Archivo | Procesos | Resultado |
|---|---:|---|
| `tests/conjuntos/conjunto1.csv` | 4 | Aprobado; idéntico a `conjuntoPredefinido(1)` |
| `tests/conjuntos/conjunto2.csv` | 5 | Aprobado; idéntico a `conjuntoPredefinido(2)` |
| `tests/conjuntos/conjunto3.csv` | 5 | Aprobado; idéntico a `conjuntoPredefinido(3)` |
| `tests/conjuntos/ejemplo_clase.csv` | 4 | Aprobado; idéntico a `ejemploDeClase()` |

También cargan sin errores los archivos auxiliares `conjunto_1.csv` (3 procesos), `conjunto_2.csv` (4 procesos) y `extremos.csv` (2 procesos con `llegada = 1000` y `rafaga = 999`), conservados para ampliar la cobertura de casos de borde.

### Casos válidos con formato atípico (`tests/validos_raros/`)
| Archivo | Característica | Resultado |
|---|---|---|
| `punto_y_coma.csv` | Separador `;` (Excel en español) | Aprobado (2 procesos) |
| `utf8_bom.csv` | Cabecera con BOM UTF-8 (`EF BB BF`) | Aprobado (1 proceso) |
| `crlf.csv` | Saltos de línea de Windows (`\r\n`) | Aprobado (2 procesos) |
| `espacios_y_lineas_vacias.csv` | Espacios alrededor de valores y líneas en blanco | Aprobado (2 procesos) |

### Casos inválidos (`tests/invalidos/` y rutas especiales)
En todos los casos se comprobó que `ok()` es `false`, la lista de procesos devuelta queda vacía y se informa el número de línea y motivo exactos:

| Caso | Línea | Mensaje verificado |
|---|---:|---|
| `no_existe.csv` | 0 | `No se encontró el archivo «no_existe.csv».` |
| Ruta de carpeta (`tests/conjuntos`) | 0 | `La ruta «conjuntos» es una carpeta, no un archivo CSV.` |
| `vacio.csv` | 0 | `El archivo está vacío.` |
| `solo_encabezado.csv` | 0 | `El archivo no tiene procesos.` |
| `encabezado_incorrecto.csv` | 1 | `La línea 1 debe ser: id,llegada,rafaga,prioridad` |
| `columna_faltante.csv` | 2 | `Línea 2: se esperaban 4 valores y hay 3.` |
| `valores_de_mas.csv` | 2 | `Línea 2: se esperaban 4 valores y hay 5.` |
| `id_duplicado.csv` | 3 | `Línea 3: el ID P1 está repetido (ya está en la línea 2).` |
| `sin_id.csv` | 2 | `Línea 2: falta el ID del proceso.` |
| `rafaga_cero.csv` | 2 | `Línea 2: la ráfaga de P1 debe ser mayor que 0.` |
| `llegada_negativa.csv` | 2 | `Línea 2: la llegada de P1 no puede ser negativa.` |
| `prioridad_negativa.csv` | 2 | `Línea 2: la prioridad de P1 no puede ser negativa.` |
| `texto_invalido.csv` | 2 | `Línea 2: la llegada de P1 debe ser un número entero (llegó «cero»).` |
| `decimal.csv` | 2 | `Línea 2: la ráfaga de P1 debe ser un número entero (llegó «4.5»).` |
| `multiples_errores.csv` | 2–5 | Reporta los **7 errores** juntos en orden de línea sin detenerse en el primero |

En la interfaz gráfica (`VentanaPrincipal::cargarArchivoCSV`), al fallar un CSV se abre un cuadro de advertencia con los errores (hasta 15 visibles con resumen del excedente) y **se conservan intactos los procesos que ya estaban en la tabla**, como se observa en `docs/manual/capturas/02_carga_csv_error.png`.

## 4. Guardado, exportación y validación manual

- **`validarProceso`:** rechaza ID vacío o en blanco, ID repetido, llegada negativa, ráfaga 0 y prioridad negativa; acepta valores válidos (incluida prioridad 0).
- **`guardarCSV` → `cargarCSV`:** al guardar el Conjunto 3 y volver a leerlo se obtienen exactamente los mismos 5 procesos.
- **`exportarResultados`:** genera el encabezado `algoritmo,id,llegada,rafaga,prioridad,inicio,tf,ttr,te,tr` seguido del bloque de resumen (verificado `uso_cpu_pct,88.24` en Conjunto 3 SRTF).
- **`exportarComparacion`:** genera las 8 filas con `algoritmo,ttr_promedio,te_promedio,tr_promedio,uso_cpu_pct,throughput,mejor` y la conclusión (verificada la fila `SRTF,5.20,2.20,1.80,88.24,0.29,Si`).

## 5. Observaciones

- Ningún caso inválido ni argumento de línea de comandos incorrecto provoca cierres inesperados ni división entre 0.
- La carga con `std::from_chars` rechaza decimales, texto adicional y desbordamientos de entero sin lanzar excepciones.
- La detección automática de `,` o `;` y la limpieza del BOM UTF-8 cubren los archivos generados desde Excel en español en Windows.
