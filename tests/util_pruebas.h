/**
 * @file util_pruebas.h
 * @brief Ayudas para escribir las pruebas: procesos(), inicio(), fin() y ruta().
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <initializer_list>
#include <stdexcept>
#include <string>
#include <vector>

#include "Core/scheduler.h"

// Arma los procesos de una prueba. Cada uno es {id, llegada, ráfaga, prioridad}:
//   procesos({{"P1", 0, 7, 1}, {"P2", 2, 4, 1}})
inline std::vector<Proceso> procesos(std::initializer_list<Proceso> lista) {
    return std::vector<Proceso>(lista);
}

// El proceso con ese ID dentro del resultado. Si no está, la prueba falla.
inline const Proceso& procesoDe(const ResultadoSimulacion& r, const std::string& id) {
    for (const Proceso& p : r.procesos) {
        if (p.id == id) return p;
    }
    throw std::out_of_range("El resultado no tiene un proceso " + id);
}

// Primer instante en la CPU y TF de un proceso del resultado.
inline int inicio(const ResultadoSimulacion& r, const std::string& id) { return procesoDe(r, id).inicio; }
inline int fin(const ResultadoSimulacion& r, const std::string& id) { return procesoDe(r, id).fin; }

// Ruta completa de un archivo dentro de tests/, por ejemplo ruta("conjuntos/conjunto1.csv").
inline std::string ruta(const std::string& relativa) {
    return std::string(LINUC_DIR_PRUEBAS) + "/" + relativa;
}
