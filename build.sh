#!/usr/bin/env bash
# Compila LinUC Pájaro Amarillo y corre las pruebas.
#   ./build.sh                 compila en Release y corre las pruebas
#   ./build.sh debug           compila con símbolos de depuración
#   ./build.sh --sin-pruebas   compila sin las pruebas
set -euo pipefail
cd "$(dirname "$0")"

tipo=Release
pruebas=ON
for opcion in "$@"; do
  case "$opcion" in
    debug) tipo=Debug ;;
    --sin-pruebas) pruebas=OFF ;;
    *)
      echo "Opción desconocida: $opcion" >&2
      echo "Uso: ./build.sh [debug] [--sin-pruebas]" >&2
      exit 2
      ;;
  esac
done

cmake -S . -B build -DCMAKE_BUILD_TYPE="$tipo" -DLINUC_PRUEBAS="$pruebas"
cmake --build build -j "$(nproc)"

if [ "$pruebas" = ON ]; then
  ctest --test-dir build --output-on-failure --no-tests=ignore
fi

echo "Listo. El programa es build/linuc"
