/**
 * @file test_algoritmos.cpp
 * @brief Compara el simulador con las 18 hojas a mano y con el ejemplo de clase.
 * @author Guillermo Salas
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include <gtest/gtest.h>

#include "util_pruebas.h"

// Ejemplo de clase, SJF expropiativo (SRTF). En clase dio TF 16, 7, 5 y 11.
TEST(SRTF, EjemploDeClase) {
    auto r = crearPlanificador(Algoritmo::SRTF)->simular(
        procesos({{"P1", 0, 7, 1}, {"P2", 2, 4, 1}, {"P3", 4, 1, 1}, {"P4", 5, 4, 1}}));
    EXPECT_EQ(inicio(r, "P1"), 0);   EXPECT_EQ(fin(r, "P1"), 16);
    EXPECT_EQ(inicio(r, "P2"), 2);   EXPECT_EQ(fin(r, "P2"), 7);
    EXPECT_EQ(inicio(r, "P3"), 4);   EXPECT_EQ(fin(r, "P3"), 5);
    EXPECT_EQ(inicio(r, "P4"), 7);   EXPECT_EQ(fin(r, "P4"), 11);
}
