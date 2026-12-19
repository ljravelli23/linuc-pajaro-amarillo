/**
 * @file metrics.h
 * @brief Métricas por proceso y del sistema, comparación y conclusión.
 * @author Alfredo Gruber
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <string>
#include <vector>

#include "Core/process.h"
#include "Core/scheduler.h"

/** Las métricas de un proceso, con las fórmulas de la sección 3 del plan. */
struct MetricasProceso {
    std::string id;
    int llegada   = 0;
    int rafaga    = 0;
    int prioridad = 0;
    int inicio    = 0;   // primera vez en la CPU
    int fin       = 0;   // TF
    int retorno   = 0;   // TTR = TF - llegada
    int espera    = 0;   // TE  = TTR - ráfaga
    int respuesta = 0;   // TR  = inicio - llegada
};

/** Las métricas de toda la simulación. */
struct MetricasSistema {
    int n = 0;               // procesos terminados
    int tiempoTotal = 0;     // último TF, contado desde t = 0
    int tiempoOcupado = 0;   // suma de las ráfagas
    int sumaEspera = 0;      // suma entera de las esperas, para comparar sin redondeo
    double retornoPromedio = 0;
    double esperaPromedio = 0;
    double respuestaPromedio = 0;
    double usoCpu = 0;       // porcentaje
    double throughput = 0;   // procesos por unidad de tiempo
};

/** Una fila de la comparación: el algoritmo y sus métricas. */
struct FilaComparacion {
    std::string algoritmo;
    MetricasSistema m;
};

/** El mejor algoritmo (o los empatados) y el texto de la conclusión. */
struct Conclusion {
    std::vector<std::string> mejores;
    double espera = 0;
    std::string texto;
};

/**
 * TF, TTR, TE y TR de cada proceso, con el inicio y el fin que dejó el motor.
 * @return una fila por proceso, ordenadas por ID (P2 antes que P10).
 */
std::vector<MetricasProceso> calcularPorProceso(const ResultadoSimulacion& r);

/**
 * Promedios, throughput y uso de CPU de una simulación.
 * El tiempo total es el último TF y el tiempo ocupado es la suma de las ráfagas.
 */
MetricasSistema calcularSistema(const ResultadoSimulacion& r);

/**
 * Corre las 8 configuraciones con los mismos procesos: FCFS, SJF, SRTF,
 * Round Robin con q=2, q=4 y q=6, y Prioridades sin y con desalojo.
 * @throws std::invalid_argument si los procesos no cumplen las reglas del motor.
 */
std::vector<FilaComparacion> compararTodos(const std::vector<Proceso>& procesos);

/**
 * Elige el de menor espera promedio. Compara la suma entera de las esperas
 * (n es el mismo en todas las filas), así no hay errores de redondeo.
 * Si hay empate, nombra a todos los empatados.
 */
Conclusion elegirMejor(const std::vector<FilaComparacion>& filas);

/** Redondea a 2 decimales: 2/3 da 0.67. */
double redondear2(double valor);

/** El número con 2 decimales, listo para mostrar: 7 da "7.00". */
std::string conDosDecimales(double valor);
