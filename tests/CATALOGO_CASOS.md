# Catálogo de casos CSV — LinUC Pájaro Amarillo

Encabezado base: `id,llegada,rafaga,prioridad`.

## `tests/conjuntos/` (válidos)
- `conjunto_1.csv`: llegadas simples en orden creciente con prioridad 1. Esperado: carga válida (3 procesos).
- `conjunto_2.csv`: llegadas desordenadas y empate en `llegada = 3`. Esperado: carga válida (4 procesos).
- `extremos.csv`: ráfaga mínima y valores altos de llegada/ráfaga. Esperado: carga válida (2 procesos).

## `tests/invalidos/` (deben ser rechazados indicando el error)
- `vacio.csv`: archivo de 0 bytes.
- `solo_encabezado.csv`: cabecera sin filas de procesos.
- `columna_faltante.csv`: fila incompleta (falta prioridad).
- `id_duplicado.csv`: repite `P1`.
- `rafaga_cero.csv`: `rafaga = 0`.
- `llegada_negativa.csv`: `llegada = -1`.
- `texto_invalido.csv`: `llegada` no numérica.

## `tests/validos_raros/` (formatos atípicos válidos)
- `punto_y_coma.csv`: delimitador `;`.
- `utf8_bom.csv`: cabecera UTF-8 con BOM.
- `crlf.csv`: saltos de línea Windows (`\r\n`).
