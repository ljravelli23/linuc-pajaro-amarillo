/**
 * @file process_generator.cpp
 * @brief Conjuntos predefinidos y procesos aleatorios.
 * @author Andrés Rosas
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Utils/process_generator.h"

#include <cstddef>
#include <random>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

Proceso crearProceso(std::string id, int llegada, int rafaga, int prioridad) {
    Proceso p;
    p.id = std::move(id);
    p.llegada = llegada;
    p.rafaga = rafaga;
    p.prioridad = prioridad;
    return p;
}

}

std::vector<Proceso> conjuntoPredefinido(int numero) {
    switch (numero) {
        case 1:
            return {
                crearProceso("P1", 0, 8, 3),
                crearProceso("P2", 1, 4, 1),
                crearProceso("P3", 2, 9, 4),
                crearProceso("P4", 3, 5, 2),
            };
        case 2:
            return {
                crearProceso("P1", 0, 10, 2),
                crearProceso("P2", 2, 3, 1),
                crearProceso("P3", 4, 6, 3),
                crearProceso("P4", 6, 1, 1),
                crearProceso("P5", 8, 4, 2),
            };
        case 3:
            return {
                crearProceso("P1", 0, 4, 4),
                crearProceso("P2", 1, 6, 3),
                crearProceso("P3", 1, 2, 2),
                crearProceso("P4", 4, 2, 3),
                crearProceso("P5", 16, 1, 2),
            };
        default:
            throw std::invalid_argument(
                "Conjunto predefinido inválido: use 1, 2 o 3.");
    }
}

std::vector<Proceso> ejemploDeClase() {
    return {
        crearProceso("P1", 0, 7, 1),
        crearProceso("P2", 2, 4, 1),
        crearProceso("P3", 4, 1, 1),
        crearProceso("P4", 5, 4, 1),
    };
}

std::vector<Proceso> generarAleatorios(
    int cantidad,
    unsigned int semilla,
    int llegadaMax,
    int rafagaMin,
    int rafagaMax,
    int prioridadMax) {
    if (cantidad < 1) {
        throw std::invalid_argument("La cantidad de procesos debe ser >= 1.");
    }
    if (llegadaMax < 0) {
        throw std::invalid_argument("La llegada máxima debe ser >= 0.");
    }
    if (rafagaMin < 1 || rafagaMax < rafagaMin) {
        throw std::invalid_argument("Rango de ráfaga inválido (1 <= min <= max).");
    }
    if (prioridadMax < 0) {
        throw std::invalid_argument("La prioridad máxima debe ser >= 0.");
    }

    std::mt19937 rng(semilla);
    std::uniform_int_distribution<int> distLlegada(0, llegadaMax);
    std::uniform_int_distribution<int> distRafaga(rafagaMin, rafagaMax);
    std::uniform_int_distribution<int> distPrioridad(0, prioridadMax);

    std::vector<Proceso> procesos;
    procesos.reserve(static_cast<std::size_t>(cantidad));

    for (int i = 0; i < cantidad; ++i) {
        procesos.push_back(crearProceso(
            "P" + std::to_string(i + 1),
            distLlegada(rng),
            distRafaga(rng),
            distPrioridad(rng)));
    }

    return procesos;
}

