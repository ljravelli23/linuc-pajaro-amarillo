/**
 * @file srtf.cpp
 * @brief SRTF (SJF expropiativo): desaloja si llega uno con menos ráfaga
 *        que lo que le queda al que está en la CPU.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Core/algorithms/srtf.h"

// Primero el menor restante; si empatan, el que llegó antes; si también, el de menor ID.
bool SRTF::SaleDespues::operator()(const EnCola& a, const EnCola& b) const {
    if (a.restante != b.restante) return a.restante > b.restante;
    if (a.llegada != b.llegada) return a.llegada > b.llegada;
    return idMenor(b.id, a.id);
}

std::string SRTF::nombre() const {
    return "SRTF";
}

// Entra con lo que le falta en este momento: mientras espera, eso no cambia.
void SRTF::agregarListo(int i) {
    cola_.push({p_[i].restante, p_[i].llegada, p_[i].id, i});
}

bool SRTF::hayListos() const {
    return !cola_.empty();
}

int SRTF::sacarSiguiente() {
    const int i = cola_.top().indice;
    cola_.pop();
    return i;
}

std::vector<int> SRTF::verCola() const {
    auto copia = cola_;
    std::vector<int> orden;
    while (!copia.empty()) {
        orden.push_back(copia.top().indice);
        copia.pop();
    }
    return orden;
}

// Desaloja solo si el mejor de la cola tiene estrictamente menos restante. Si es igual, no.
bool SRTF::debeDesalojar(int enCpu) const {
    return !cola_.empty() && cola_.top().restante < p_[enCpu].restante;
}
