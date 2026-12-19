# Informe de robustez · LinUC Pájaro Amarillo

## Entorno y compilación
- Entorno: Ubuntu 24.04.1 LTS (VirtualBox), CMake, GoogleTest (`ctest`).
- Script de compilación: `./build.sh` y `./build.sh --sin-pruebas`.

## Pruebas de CLI y teclado
- Argumentos inválidos / ayuda: registrar salida y código de salida observados en `build/linuc`.
- Entrada vacía / EOF (`\n`): verificar que el programa no se cuelga ni aborta sin mensaje.
- Selección fuera de rango (`99`, `0`): documentar el rechazo o reintento esperado.

## Validación de instalación y estado de pruebas
- Pruebas de catálogo CSV (`tests/test_csv.cpp`): dependen de que los archivos de `test/csv-archivos` estén presentes en el árbol/merge final.
- Pendiente aguas arriba: parser CSV completo en `Utils/file_handler.*`.
