/**
 * @file process.cpp
 * @brief El proceso y sus estados.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Core/process.h"

#include <cctype>
#include <cstddef>

namespace {

bool esDigito(char c) {
    return std::isdigit(static_cast<unsigned char>(c)) != 0;
}

}  // namespace

/**
 * Compara dos ID como los ordenaría una persona: las cifras se comparan por su
 * valor, así "P2" va antes que "P10". Si dos ID valen lo mismo pero se
 * escriben distinto ("P01" y "P1"), decide el orden alfabético, para que dos
 * ID distintos nunca empaten.
 * @return true si a va antes que b.
 */
bool idMenor(const std::string& a, const std::string& b) {
    std::size_t i = 0;
    std::size_t j = 0;
    while (i < a.size() && j < b.size()) {
        if (esDigito(a[i]) && esDigito(b[j])) {
            std::size_t finA = i;
            std::size_t finB = j;
            while (finA < a.size() && esDigito(a[finA])) ++finA;
            while (finB < b.size() && esDigito(b[finB])) ++finB;
            // Sin los ceros de la izquierda, el número con menos cifras es el menor.
            while (i + 1 < finA && a[i] == '0') ++i;
            while (j + 1 < finB && b[j] == '0') ++j;
            if (finA - i != finB - j) return finA - i < finB - j;
            const int c = a.compare(i, finA - i, b, j, finB - j);
            if (c != 0) return c < 0;
            i = finA;
            j = finB;
        } else {
            if (a[i] != b[j]) {
                return static_cast<unsigned char>(a[i]) < static_cast<unsigned char>(b[j]);
            }
            ++i;
            ++j;
        }
    }
    // Si uno se acabó antes, va primero ("P" antes que "P1").
    if (i < a.size() || j < b.size()) return j < b.size();
    return a < b;
}

/**
 * El nombre del estado, para mostrarlo en pantalla.
 */
std::string textoEstado(Estado e) {
    switch (e) {
        case Estado::Nuevo:      return "Nuevo";
        case Estado::Listo:      return "Listo";
        case Estado::Ejecutando: return "Ejecutando";
        case Estado::Terminado:  return "Terminado";
    }
    return "Desconocido";
}
