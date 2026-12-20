# LinUC Pájaro Amarillo

Simulador de algoritmos de planificación de CPU con análisis de rendimiento.
Proyecto de **Sistemas Operativos (NRC 15784)** — Universidad Católica Andrés Bello. Profesor: Ing. Gustavo Lara Jr.

## Alcance

- **Algoritmos:** FCFS, SJF no apropiativo, SRTF (SJF expropiativo), Round Robin con quantum configurable y Prioridades (con y sin desalojo).
- **Métricas:** tiempo de retorno, de espera y de respuesta por proceso; promedios, throughput y uso de CPU.
- **Entrada:** procesos creados o editados a mano, conjuntos predefinidos (1, 2, 3 y ejemplo de clase), procesos aleatorios con semilla o archivos CSV (`id,llegada,rafaga,prioridad`).
- **Interfaz:** aplicación gráfica en Qt 6 (Widgets) con cuatro pestañas: Procesos, Simular un algoritmo, Comparar todos y Ayuda.
- **Resultados:** diagrama de Gantt en colores, tabla por proceso, resumen, bitácora paso a paso, tabla comparativa de las 8 configuraciones, gráfico de barras, conclusión automática del mejor algoritmo (menor tiempo de espera promedio) y exportación a CSV.

## Entorno de desarrollo

| Elemento | Selección |
|---|---|
| Sistema operativo | Ubuntu 24.04 LTS (x86_64) |
| Lenguaje | C++17 · GCC/G++ 13.3.0 |
| Compilación | CMake 3.28.3 |
| Interfaz | Qt 6.4.2 (Widgets) |
| Pruebas | GoogleTest 1.14.0 |
| IDE | Visual Studio Code y Google Antigravity |

## Compilación y ejecución

En Ubuntu 24.04 (nativo o WSL 2), instala las dependencias:

```bash
sudo apt update && sudo apt install -y build-essential cmake git libgtest-dev qt6-base-dev libgl1-mesa-dev
```

Compila y corre las pruebas automáticas:

```bash
./build.sh
```

Opciones disponibles: `./build.sh debug` (con símbolos de depuración) y `./build.sh --sin-pruebas` (sin GoogleTest). Si Qt 6 no está instalado, igual se compilan la biblioteca `linuc_core` y las pruebas `pruebas`, sin generar `build/linuc`.

Para abrir la ventana:

```bash
./build/linuc
```

También puedes abrir un CSV directamente al arrancar:

```bash
./build/linuc tests/conjuntos/conjunto1.csv
```

En Windows 11 con WSL 2, la ventana de Ubuntu se abre de forma integrada mediante WSLg.

## Equipo

| Rol | Integrante |
|---|---|
| Director de Orquesta del CPU | Luigi Ravelli |
| Concertino de Interfaz y Métricas | Alfredo Gruber |
| Afinador de Algoritmos | Guillermo Salas |
| Guardián de la Partitura | Miguel Delgado |
| Crítico de Ensayos | Andrés Rosas |

## Estructura

```
Core/       scheduler, process, algorithms/ (fcfs, sjf, round_robin, priority, srtf), metrics
UI/         interface, results_display (Qt 6 Widgets)
Utils/      file_handler, process_generator
tests/      conjuntos de prueba en CSV, catálogo de casos y pruebas unitarias
docs/       plan de acción, anteproyecto, cálculos a mano, informes, manual y presentación
```

## Documentación

- [Plan de acción](docs/PLAN_DE_ACCION.md)
- [Anteproyecto: cronograma y matriz de roles](docs/anteproyecto/)
- [Resultados esperados (18 configuraciones)](docs/calculos/resultados_esperados.md)
- [Catálogo de casos CSV](tests/CATALOGO_CASOS.md)
- [Informes de pruebas](docs/informes/)
- [Manual de usuario](docs/manual/Manual_de_usuario.pdf)
- [Presentación y guion](docs/presentacion/)
