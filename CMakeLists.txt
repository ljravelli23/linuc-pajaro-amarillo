# LinUC Pájaro Amarillo · Simulador de planificación de CPU
# Arma tres cosas: la biblioteca linuc_core (Core y Utils), el programa linuc
# y las pruebas (GoogleTest + ctest). Se compila con ./build.sh.
cmake_minimum_required(VERSION 3.16)
project(LinUC VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()
add_compile_options(-Wall -Wextra -Wpedantic)

# Lógica de la simulación: no depende de la interfaz, así se puede probar sola.
add_library(linuc_core STATIC
  Core/process.cpp
  Core/scheduler.cpp
  Core/algorithms/fcfs.cpp
  Core/algorithms/sjf.cpp
  Core/algorithms/srtf.cpp
  Core/algorithms/round_robin.cpp
  Core/algorithms/priority.cpp
  Core/metrics.cpp
  Utils/file_handler.cpp
  Utils/process_generator.cpp
)
target_include_directories(linuc_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

# El programa: la interfaz gráfica con Qt 6 y el arranque.
# Si Qt no está instalado, se compilan igual la biblioteca y las pruebas,
# para que todos puedan correr ./build.sh.
find_package(Qt6 QUIET COMPONENTS Widgets)
if(Qt6_FOUND AND TARGET Qt6::Widgets)
  add_executable(linuc
    main.cpp
    UI/interface.cpp
    UI/results_display.cpp
  )
  target_link_libraries(linuc PRIVATE linuc_core Qt6::Widgets)
else()
  message(WARNING
    "No se encontró Qt 6: se compilan la biblioteca y las pruebas, pero no el programa linuc. "
    "Para la interfaz: sudo apt install -y qt6-base-dev libgl1-mesa-dev")
endif()

# Las pruebas. ./build.sh --sin-pruebas las apaga.
option(LINUC_PRUEBAS "Compilar las pruebas" ON)
if(LINUC_PRUEBAS)
  enable_testing()
  find_package(GTest REQUIRED)
  add_executable(pruebas
    tests/test_algoritmos.cpp
    tests/test_coherencia.cpp
    tests/test_metricas.cpp
    tests/test_csv.cpp
  )
  target_link_libraries(pruebas PRIVATE linuc_core GTest::gtest_main)
  target_compile_definitions(pruebas PRIVATE LINUC_DIR_PRUEBAS="${CMAKE_CURRENT_SOURCE_DIR}/tests")
  include(GoogleTest)
  gtest_discover_tests(pruebas)
endif()
