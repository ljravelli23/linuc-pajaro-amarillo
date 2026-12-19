/**
 * @file test_metricas.cpp
 * @brief Fórmulas, redondeo a 2 decimales, CPU ociosa y empates.
 * @author Alfredo Gruber
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include <gtest/gtest.h>

#include <stdexcept>
#include <string>
#include <vector>

#include "Core/metrics.h"
#include "Utils/process_generator.h"
#include "util_pruebas.h"

namespace {

// La fila de un proceso. Si no está, la prueba falla.
const MetricasProceso& filaDe(const std::vector<MetricasProceso>& filas, const std::string& id) {
    for (const MetricasProceso& m : filas) {
        if (m.id == id) return m;
    }
    throw std::out_of_range("No hay métricas del proceso " + id);
}

// Una fila de comparación armada a mano: n procesos con esa suma de esperas.
FilaComparacion fila(const std::string& algoritmo, int n, int sumaEspera) {
    FilaComparacion f;
    f.algoritmo = algoritmo;
    f.m.n = n;
    f.m.sumaEspera = sumaEspera;
    f.m.esperaPromedio = static_cast<double>(sumaEspera) / n;
    return f;
}

// Ejemplo de clase con SRTF. En clase dio TF 16, 7, 5 y 11.
ResultadoSimulacion ejemploDeClaseSrtf() {
    return crearPlanificador(Algoritmo::SRTF)->simular(ejemploDeClase());
}

}  // namespace

// TTR = TF - llegada, TE = TTR - ráfaga y TR = inicio - llegada, proceso por proceso.
TEST(Metricas, PorProcesoEjemploDeClase) {
    const std::vector<MetricasProceso> filas = calcularPorProceso(ejemploDeClaseSrtf());
    ASSERT_EQ(filas.size(), 4u);

    const MetricasProceso& p1 = filaDe(filas, "P1");
    EXPECT_EQ(p1.inicio, 0);  EXPECT_EQ(p1.fin, 16);
    EXPECT_EQ(p1.retorno, 16); EXPECT_EQ(p1.espera, 9); EXPECT_EQ(p1.respuesta, 0);

    const MetricasProceso& p2 = filaDe(filas, "P2");
    EXPECT_EQ(p2.inicio, 2);  EXPECT_EQ(p2.fin, 7);
    EXPECT_EQ(p2.retorno, 5);  EXPECT_EQ(p2.espera, 1); EXPECT_EQ(p2.respuesta, 0);

    const MetricasProceso& p3 = filaDe(filas, "P3");
    EXPECT_EQ(p3.inicio, 4);  EXPECT_EQ(p3.fin, 5);
    EXPECT_EQ(p3.retorno, 1);  EXPECT_EQ(p3.espera, 0); EXPECT_EQ(p3.respuesta, 0);

    const MetricasProceso& p4 = filaDe(filas, "P4");
    EXPECT_EQ(p4.inicio, 7);  EXPECT_EQ(p4.fin, 11);
    EXPECT_EQ(p4.retorno, 6);  EXPECT_EQ(p4.espera, 2); EXPECT_EQ(p4.respuesta, 2);
}

// Las filas salen ordenadas por ID como lo haría una persona: P2 antes que P10.
TEST(Metricas, FilasOrdenadasPorId) {
    const ResultadoSimulacion r = crearPlanificador(Algoritmo::FCFS)->simular(
        procesos({{"P10", 0, 1, 1}, {"P2", 1, 1, 1}, {"P1", 2, 1, 1}}));
    const std::vector<MetricasProceso> filas = calcularPorProceso(r);
    ASSERT_EQ(filas.size(), 3u);
    EXPECT_EQ(filas[0].id, "P1");
    EXPECT_EQ(filas[1].id, "P2");
    EXPECT_EQ(filas[2].id, "P10");
}

// Promedios, throughput y uso de CPU del ejemplo de clase: 7.00, 3.00, 0.50, 0.25 y 100 %.
TEST(Metricas, SistemaEjemploDeClase) {
    const MetricasSistema s = calcularSistema(ejemploDeClaseSrtf());
    EXPECT_EQ(s.n, 4);
    EXPECT_EQ(s.tiempoTotal, 16);
    EXPECT_EQ(s.tiempoOcupado, 16);
    EXPECT_EQ(s.sumaEspera, 12);
    EXPECT_DOUBLE_EQ(s.retornoPromedio, 7.0);
    EXPECT_DOUBLE_EQ(s.esperaPromedio, 3.0);
    EXPECT_DOUBLE_EQ(s.respuestaPromedio, 0.5);
    EXPECT_DOUBLE_EQ(s.throughput, 0.25);
    EXPECT_DOUBLE_EQ(s.usoCpu, 100.0);
}

// CPU ociosa en medio: P1 corre de 0 a 2, la CPU espera hasta 5 y P2 corre de 5 a 8.
TEST(Metricas, CpuOciosaEnMedio) {
    const ResultadoSimulacion r = crearPlanificador(Algoritmo::FCFS)->simular(
        procesos({{"P1", 0, 2, 1}, {"P2", 5, 3, 1}}));
    const MetricasSistema s = calcularSistema(r);
    EXPECT_EQ(s.tiempoTotal, 8);
    EXPECT_EQ(s.tiempoOcupado, 5);
    EXPECT_EQ(r.tiempoOcioso, 3);
    EXPECT_DOUBLE_EQ(s.usoCpu, 62.5);
    EXPECT_DOUBLE_EQ(s.throughput, 0.25);
    EXPECT_DOUBLE_EQ(s.esperaPromedio, 0.0);
    EXPECT_DOUBLE_EQ(s.retornoPromedio, 2.5);
}

// CPU ociosa al inicio: el tiempo total se cuenta desde t = 0, no desde la primera llegada.
TEST(Metricas, CpuOciosaAlInicio) {
    const ResultadoSimulacion r = crearPlanificador(Algoritmo::FCFS)->simular(
        procesos({{"P1", 3, 2, 1}}));
    const MetricasSistema s = calcularSistema(r);
    EXPECT_EQ(s.tiempoTotal, 5);
    EXPECT_DOUBLE_EQ(s.usoCpu, 40.0);
    EXPECT_DOUBLE_EQ(s.throughput, 0.2);
}

// Sin procesos no se divide entre 0: todo queda en 0.
TEST(Metricas, SinProcesos) {
    const MetricasSistema s = calcularSistema(ResultadoSimulacion{});
    EXPECT_EQ(s.n, 0);
    EXPECT_DOUBLE_EQ(s.esperaPromedio, 0.0);
    EXPECT_DOUBLE_EQ(s.usoCpu, 0.0);
    EXPECT_DOUBLE_EQ(s.throughput, 0.0);
}

// Todo se muestra con 2 decimales, con las mitades hacia arriba.
TEST(Metricas, RedondeoADosDecimales) {
    EXPECT_DOUBLE_EQ(redondear2(2.0 / 3.0), 0.67);
    EXPECT_DOUBLE_EQ(redondear2(0.125), 0.13);
    EXPECT_DOUBLE_EQ(redondear2(4.75), 4.75);
    EXPECT_EQ(conDosDecimales(7.0), "7.00");
    EXPECT_EQ(conDosDecimales(2.0 / 3.0), "0.67");
    EXPECT_EQ(conDosDecimales(1.0 / 3.0), "0.33");
    EXPECT_EQ(conDosDecimales(62.5), "62.50");
}

// Las 8 configuraciones, en orden, con el ejemplo de clase. Las esperas de FCFS,
// SJF, SRTF y RR q=2 se calcularon a mano: 19, 16, 12 y 20 (4.75, 4.00, 3.00 y 5.00).
TEST(Metricas, CompararTodosEjemploDeClase) {
    const std::vector<FilaComparacion> filas = compararTodos(ejemploDeClase());
    ASSERT_EQ(filas.size(), 8u);
    EXPECT_EQ(filas[0].algoritmo, "FCFS");
    EXPECT_EQ(filas[1].algoritmo, "SJF");
    EXPECT_EQ(filas[2].algoritmo, "SRTF");
    EXPECT_EQ(filas[3].algoritmo, "Round Robin (q=2)");
    EXPECT_EQ(filas[4].algoritmo, "Round Robin (q=4)");
    EXPECT_EQ(filas[5].algoritmo, "Round Robin (q=6)");
    EXPECT_EQ(filas[6].algoritmo, "Prioridades sin desalojo");
    EXPECT_EQ(filas[7].algoritmo, "Prioridades con desalojo");

    EXPECT_EQ(filas[0].m.sumaEspera, 19);
    EXPECT_EQ(filas[1].m.sumaEspera, 16);
    EXPECT_EQ(filas[2].m.sumaEspera, 12);
    EXPECT_EQ(filas[3].m.sumaEspera, 20);
    for (const FilaComparacion& f : filas) {
        EXPECT_EQ(f.m.n, 4) << f.algoritmo;
        EXPECT_DOUBLE_EQ(f.m.usoCpu, 100.0) << f.algoritmo;
    }

    const Conclusion c = elegirMejor(filas);
    ASSERT_EQ(c.mejores.size(), 1u);
    EXPECT_EQ(c.mejores[0], "SRTF");
    EXPECT_DOUBLE_EQ(c.espera, 3.0);
}

// Un solo mejor: la conclusión lo nombra con su espera promedio.
TEST(Metricas, ConclusionUnSoloMejor) {
    const Conclusion c = elegirMejor({fila("A", 4, 19), fila("B", 4, 16), fila("C", 4, 12)});
    ASSERT_EQ(c.mejores.size(), 1u);
    EXPECT_EQ(c.mejores[0], "C");
    EXPECT_DOUBLE_EQ(c.espera, 3.0);
    EXPECT_EQ(c.texto, "Para este conjunto, el mejor es C, con 3.00 u.t. de espera promedio.");
}

// Empate armado a propósito: A y B tienen la misma suma de esperas.
TEST(Metricas, ConclusionEmpateDeDos) {
    const Conclusion c = elegirMejor({fila("A", 4, 10), fila("B", 4, 10), fila("C", 4, 12)});
    ASSERT_EQ(c.mejores.size(), 2u);
    EXPECT_EQ(c.mejores[0], "A");
    EXPECT_EQ(c.mejores[1], "B");
    EXPECT_EQ(c.texto,
              "Empate: A y B tienen la misma espera promedio (2.50 u.t.); "
              "los dos son los mejores para este conjunto.");
}

// Empate de tres: los nombra a todos.
TEST(Metricas, ConclusionEmpateDeTres) {
    const Conclusion c = elegirMejor({fila("A", 3, 2), fila("B", 3, 2), fila("C", 3, 2)});
    ASSERT_EQ(c.mejores.size(), 3u);
    EXPECT_EQ(c.texto,
              "Empate: A, B y C tienen la misma espera promedio (0.67 u.t.); "
              "los 3 son los mejores para este conjunto.");
}

// Sin filas no hay mejor.
TEST(Metricas, ConclusionSinFilas) {
    const Conclusion c = elegirMejor({});
    EXPECT_TRUE(c.mejores.empty());
    EXPECT_EQ(c.texto, "No hay resultados para comparar.");
}
