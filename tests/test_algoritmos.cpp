/**
 * @file test_algoritmos.cpp
 * @brief Compara el simulador con las 18 hojas a mano y con el ejemplo de clase.
 * @author Guillermo Salas
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include <gtest/gtest.h>

#include "util_pruebas.h"

namespace {

// Conjunto 1 (enunciado): (id, llegada, ráfaga, prioridad)
std::vector<Proceso> conjunto1() {
    return procesos({
        {"P1", 0, 8, 3},
        {"P2", 1, 4, 1},
        {"P3", 2, 9, 4},
        {"P4", 3, 5, 2},
    });
}

// Conjunto 2 (enunciado): (id, llegada, ráfaga, prioridad)
std::vector<Proceso> conjunto2() {
    return procesos({
        {"P1", 0, 10, 2},
        {"P2", 2, 3, 1},
        {"P3", 4, 6, 3},
        {"P4", 6, 1, 1},
        {"P5", 8, 4, 2},
    });
}

// Conjunto 3 (nuestro): llegadas simultáneas, empates y CPU ociosa
std::vector<Proceso> conjunto3() {
    return procesos({
        {"P1", 0, 4, 4},
        {"P2", 1, 6, 3},
        {"P3", 1, 2, 2},
        {"P4", 4, 2, 3},
        {"P5", 16, 1, 2},
    });
}

}  // namespace

// Ejemplo de clase, SJF expropiativo (SRTF). En clase dio TF 16, 7, 5 y 11.
TEST(SRTF, EjemploDeClase) {
    auto r = crearPlanificador(Algoritmo::SRTF)->simular(
        procesos({{"P1", 0, 7, 1}, {"P2", 2, 4, 1}, {"P3", 4, 1, 1}, {"P4", 5, 4, 1}}));
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 16);
    EXPECT_EQ(inicio(r, "P2"), 2);   EXPECT_EQ(fin(r, "P2"), 7);
    EXPECT_EQ(inicio(r, "P3"), 4);   EXPECT_EQ(fin(r, "P3"), 5);
    EXPECT_EQ(inicio(r, "P4"), 7);   EXPECT_EQ(fin(r, "P4"), 11);
}

// --- FCFS ---

TEST(FCFS, Conjunto1) {
    auto r = crearPlanificador(Algoritmo::FCFS)->simular(conjunto1());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 8);
    EXPECT_EQ(inicio(r, "P2"), 8);   EXPECT_EQ(fin(r, "P2"), 12);
    EXPECT_EQ(inicio(r, "P3"), 12);  EXPECT_EQ(fin(r, "P3"), 21);
    EXPECT_EQ(inicio(r, "P4"), 21);  EXPECT_EQ(fin(r, "P4"), 26);
}

TEST(FCFS, Conjunto2) {
    auto r = crearPlanificador(Algoritmo::FCFS)->simular(conjunto2());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 10);
    EXPECT_EQ(inicio(r, "P2"), 10);  EXPECT_EQ(fin(r, "P2"), 13);
    EXPECT_EQ(inicio(r, "P3"), 13);  EXPECT_EQ(fin(r, "P3"), 19);
    EXPECT_EQ(inicio(r, "P4"), 19);  EXPECT_EQ(fin(r, "P4"), 20);
    EXPECT_EQ(inicio(r, "P5"), 20);  EXPECT_EQ(fin(r, "P5"), 24);
}

TEST(FCFS, Conjunto3) {
    auto r = crearPlanificador(Algoritmo::FCFS)->simular(conjunto3());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 4);
    EXPECT_EQ(inicio(r, "P2"), 4);   EXPECT_EQ(fin(r, "P2"), 10);
    EXPECT_EQ(inicio(r, "P3"), 10);  EXPECT_EQ(fin(r, "P3"), 12);
    EXPECT_EQ(inicio(r, "P4"), 12);  EXPECT_EQ(fin(r, "P4"), 14);
    EXPECT_EQ(inicio(r, "P5"), 16);  EXPECT_EQ(fin(r, "P5"), 17);
}

// --- SJF (no apropiativo) ---

TEST(SJF, Conjunto1) {
    auto r = crearPlanificador(Algoritmo::SJF)->simular(conjunto1());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 8);
    EXPECT_EQ(inicio(r, "P2"), 8);   EXPECT_EQ(fin(r, "P2"), 12);
    EXPECT_EQ(inicio(r, "P3"), 17);  EXPECT_EQ(fin(r, "P3"), 26);
    EXPECT_EQ(inicio(r, "P4"), 12);  EXPECT_EQ(fin(r, "P4"), 17);
}

TEST(SJF, Conjunto2) {
    auto r = crearPlanificador(Algoritmo::SJF)->simular(conjunto2());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 10);
    EXPECT_EQ(inicio(r, "P2"), 11);  EXPECT_EQ(fin(r, "P2"), 14);
    EXPECT_EQ(inicio(r, "P3"), 18);  EXPECT_EQ(fin(r, "P3"), 24);
    EXPECT_EQ(inicio(r, "P4"), 10);  EXPECT_EQ(fin(r, "P4"), 11);
    EXPECT_EQ(inicio(r, "P5"), 14);  EXPECT_EQ(fin(r, "P5"), 18);
}

TEST(SJF, Conjunto3) {
    auto r = crearPlanificador(Algoritmo::SJF)->simular(conjunto3());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 4);
    EXPECT_EQ(inicio(r, "P2"), 8);   EXPECT_EQ(fin(r, "P2"), 14);
    EXPECT_EQ(inicio(r, "P3"), 4);   EXPECT_EQ(fin(r, "P3"), 6);
    EXPECT_EQ(inicio(r, "P4"), 6);   EXPECT_EQ(fin(r, "P4"), 8);
    EXPECT_EQ(inicio(r, "P5"), 16);  EXPECT_EQ(fin(r, "P5"), 17);
}

// --- Round Robin q=2 ---

TEST(RoundRobinQ2, Conjunto1) {
    auto r = crearPlanificador(Algoritmo::RoundRobin, 2)->simular(conjunto1());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 22);
    EXPECT_EQ(inicio(r, "P2"), 2);   EXPECT_EQ(fin(r, "P2"), 12);
    EXPECT_EQ(inicio(r, "P3"), 4);   EXPECT_EQ(fin(r, "P3"), 26);
    EXPECT_EQ(inicio(r, "P4"), 8);   EXPECT_EQ(fin(r, "P4"), 23);
}

TEST(RoundRobinQ2, Conjunto2) {
    auto r = crearPlanificador(Algoritmo::RoundRobin, 2)->simular(conjunto2());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 24);
    EXPECT_EQ(inicio(r, "P2"), 2);   EXPECT_EQ(fin(r, "P2"), 9);
    EXPECT_EQ(inicio(r, "P3"), 6);   EXPECT_EQ(fin(r, "P3"), 22);
    EXPECT_EQ(inicio(r, "P4"), 9);   EXPECT_EQ(fin(r, "P4"), 10);
    EXPECT_EQ(inicio(r, "P5"), 12);  EXPECT_EQ(fin(r, "P5"), 20);
}

TEST(RoundRobinQ2, Conjunto3) {
    auto r = crearPlanificador(Algoritmo::RoundRobin, 2)->simular(conjunto3());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 8);
    EXPECT_EQ(inicio(r, "P2"), 2);   EXPECT_EQ(fin(r, "P2"), 14);
    EXPECT_EQ(inicio(r, "P3"), 4);   EXPECT_EQ(fin(r, "P3"), 6);
    EXPECT_EQ(inicio(r, "P4"), 8);   EXPECT_EQ(fin(r, "P4"), 10);
    EXPECT_EQ(inicio(r, "P5"), 16);  EXPECT_EQ(fin(r, "P5"), 17);
}

// --- Prioridades sin desalojo ---

TEST(PrioridadSinDesalojo, Conjunto1) {
    auto r = crearPlanificador(Algoritmo::PrioridadSinDesalojo)->simular(conjunto1());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 8);
    EXPECT_EQ(inicio(r, "P2"), 8);   EXPECT_EQ(fin(r, "P2"), 12);
    EXPECT_EQ(inicio(r, "P3"), 17);  EXPECT_EQ(fin(r, "P3"), 26);
    EXPECT_EQ(inicio(r, "P4"), 12);  EXPECT_EQ(fin(r, "P4"), 17);
}

TEST(PrioridadSinDesalojo, Conjunto2) {
    auto r = crearPlanificador(Algoritmo::PrioridadSinDesalojo)->simular(conjunto2());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 10);
    EXPECT_EQ(inicio(r, "P2"), 10);  EXPECT_EQ(fin(r, "P2"), 13);
    EXPECT_EQ(inicio(r, "P3"), 18);  EXPECT_EQ(fin(r, "P3"), 24);
    EXPECT_EQ(inicio(r, "P4"), 13);  EXPECT_EQ(fin(r, "P4"), 14);
    EXPECT_EQ(inicio(r, "P5"), 14);  EXPECT_EQ(fin(r, "P5"), 18);
}

TEST(PrioridadSinDesalojo, Conjunto3) {
    auto r = crearPlanificador(Algoritmo::PrioridadSinDesalojo)->simular(conjunto3());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 4);
    EXPECT_EQ(inicio(r, "P2"), 6);   EXPECT_EQ(fin(r, "P2"), 12);
    EXPECT_EQ(inicio(r, "P3"), 4);   EXPECT_EQ(fin(r, "P3"), 6);
    EXPECT_EQ(inicio(r, "P4"), 12);  EXPECT_EQ(fin(r, "P4"), 14);
    EXPECT_EQ(inicio(r, "P5"), 16);  EXPECT_EQ(fin(r, "P5"), 17);
}

// --- Prioridades con desalojo ---

TEST(PrioridadConDesalojo, Conjunto1) {
    auto r = crearPlanificador(Algoritmo::PrioridadConDesalojo)->simular(conjunto1());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 17);
    EXPECT_EQ(inicio(r, "P2"), 1);   EXPECT_EQ(fin(r, "P2"), 5);
    EXPECT_EQ(inicio(r, "P3"), 17);  EXPECT_EQ(fin(r, "P3"), 26);
    EXPECT_EQ(inicio(r, "P4"), 5);   EXPECT_EQ(fin(r, "P4"), 10);
}

TEST(PrioridadConDesalojo, Conjunto2) {
    auto r = crearPlanificador(Algoritmo::PrioridadConDesalojo)->simular(conjunto2());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 14);
    EXPECT_EQ(inicio(r, "P2"), 2);   EXPECT_EQ(fin(r, "P2"), 5);
    EXPECT_EQ(inicio(r, "P3"), 18);  EXPECT_EQ(fin(r, "P3"), 24);
    EXPECT_EQ(inicio(r, "P4"), 6);   EXPECT_EQ(fin(r, "P4"), 7);
    EXPECT_EQ(inicio(r, "P5"), 14);  EXPECT_EQ(fin(r, "P5"), 18);
}

TEST(PrioridadConDesalojo, Conjunto3) {
    auto r = crearPlanificador(Algoritmo::PrioridadConDesalojo)->simular(conjunto3());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 14);
    EXPECT_EQ(inicio(r, "P2"), 3);   EXPECT_EQ(fin(r, "P2"), 9);
    EXPECT_EQ(inicio(r, "P3"), 1);   EXPECT_EQ(fin(r, "P3"), 3);
    EXPECT_EQ(inicio(r, "P4"), 9);   EXPECT_EQ(fin(r, "P4"), 11);
    EXPECT_EQ(inicio(r, "P5"), 16);  EXPECT_EQ(fin(r, "P5"), 17);
}

// --- SRTF (SJF expropiativo) ---

TEST(SRTF, Conjunto1) {
    auto r = crearPlanificador(Algoritmo::SRTF)->simular(conjunto1());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 17);
    EXPECT_EQ(inicio(r, "P2"), 1);   EXPECT_EQ(fin(r, "P2"), 5);
    EXPECT_EQ(inicio(r, "P3"), 17);  EXPECT_EQ(fin(r, "P3"), 26);
    EXPECT_EQ(inicio(r, "P4"), 5);   EXPECT_EQ(fin(r, "P4"), 10);
}

TEST(SRTF, Conjunto2) {
    auto r = crearPlanificador(Algoritmo::SRTF)->simular(conjunto2());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 24);
    EXPECT_EQ(inicio(r, "P2"), 2);   EXPECT_EQ(fin(r, "P2"), 5);
    EXPECT_EQ(inicio(r, "P3"), 5);   EXPECT_EQ(fin(r, "P3"), 12);
    EXPECT_EQ(inicio(r, "P4"), 6);   EXPECT_EQ(fin(r, "P4"), 7);
    EXPECT_EQ(inicio(r, "P5"), 12);  EXPECT_EQ(fin(r, "P5"), 16);
}

TEST(SRTF, Conjunto3) {
    auto r = crearPlanificador(Algoritmo::SRTF)->simular(conjunto3());
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 6);
    EXPECT_EQ(inicio(r, "P2"), 8);   EXPECT_EQ(fin(r, "P2"), 14);
    EXPECT_EQ(inicio(r, "P3"), 1);   EXPECT_EQ(fin(r, "P3"), 3);
    EXPECT_EQ(inicio(r, "P4"), 6);   EXPECT_EQ(fin(r, "P4"), 8);
    EXPECT_EQ(inicio(r, "P5"), 16);  EXPECT_EQ(fin(r, "P5"), 17);
}
