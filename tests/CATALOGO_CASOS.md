# Catálogo de casos CSV — LinUC Pájaro Amarillo

Encabezado base: `id,llegada,rafaga,prioridad`.

## `tests/conjuntos/` (válidos)
- `conjunto1.csv`: Conjunto 1 del enunciado (4 procesos). Debe coincidir con `conjuntoPredefinido(1)`.
- `conjunto2.csv`: Conjunto 2 del enunciado (5 procesos). Debe coincidir con `conjuntoPredefinido(2)`.
- `conjunto3.csv`: Conjunto 3 del equipo con llegadas simultáneas, empates y CPU ociosa (5 procesos). Debe coincidir con `conjuntoPredefinido(3)`.
- `ejemplo_clase.csv`: Ejemplo de clase de SJF expropiativo (4 procesos, prioridad 1). Debe coincidir con `ejemploDeClase()`.
- `conjunto_1.csv`: caso auxiliar con llegadas simples en orden creciente (3 procesos).
- `conjunto_2.csv`: caso auxiliar con llegadas desordenadas y empate en `llegada = 3` (4 procesos).
- `extremos.csv`: ráfaga mínima y valores altos de llegada/ráfaga (2 procesos).

## `tests/invalidos/` (deben ser rechazados indicando línea y motivo)
- `vacio.csv`: archivo de 0 bytes (línea 0: «El archivo está vacío.»).
- `solo_encabezado.csv`: cabecera sin filas de procesos (línea 0: «El archivo no tiene procesos.»).
- `encabezado_incorrecto.csv`: encabezado sin la columna `prioridad` (línea 1).
- `columna_faltante.csv`: fila incompleta con 3 valores en vez de 4 (línea 2).
- `valores_de_mas.csv`: fila con 5 valores en vez de 4 (línea 2).
- `id_duplicado.csv`: repite `P1` en la línea 3 (ya estaba en la línea 2).
- `sin_id.csv`: fila sin identificador (línea 2).
- `rafaga_cero.csv`: `rafaga = 0` (línea 2).
- `llegada_negativa.csv`: `llegada = -1` (línea 2).
- `prioridad_negativa.csv`: `prioridad = -2` (línea 2).
- `texto_invalido.csv`: `llegada` no numérica (`cero`, línea 2).
- `decimal.csv`: `rafaga` decimal (`4.5`, línea 2).
- `multiples_errores.csv`: combina 7 errores en las líneas 2 a 5 para comprobar que se informan todos en orden.

## `tests/validos_raros/` (formatos atípicos válidos)
- `punto_y_coma.csv`: delimitador `;` (como exporta Excel en español; 2 procesos).
- `utf8_bom.csv`: cabecera UTF-8 con BOM `EF BB BF` (1 proceso).
- `crlf.csv`: saltos de línea de Windows `\r\n` (2 procesos).
- `espacios_y_lineas_vacias.csv`: espacios alrededor de columnas y valores, más líneas vacías (2 procesos).
