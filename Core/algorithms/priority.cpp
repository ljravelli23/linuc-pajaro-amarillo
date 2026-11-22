/**
 * @file priority.cpp
 * @brief Prioridades, con y sin desalojo (número menor = más prioridad).
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Core/algorithms/priority.h"

Prioridades::Prioridades(bool conDesalojo) : conDesalojo_(conDesalojo) {}

// Primero el número de prioridad menor; si empatan, el que llegó antes; si también, el de menor ID.
bool Prioridades::SaleDespues::operator()(const EnCola& a, const EnCola& b) const {
    if (a.prioridad != b.prioridad) return a.prioridad > b.prioridad;
    if (a.llegada != b.llegada) return a.llegada > b.llegada;
    return idMenor(b.id, a.id);
}

std::string Prioridades::nombre() const {
    return conDesalojo_ ? "Prioridades con desalojo" : "Prioridades sin desalojo";
}

void Prioridades::agregarListo(int i) {
    cola_.push({p_[i].prioridad, p_[i].llegada, p_[i].id, i});
}

bool Prioridades::hayListos() const {
    return !cola_.empty();
}

int Prioridades::sacarSiguiente() {
    const int i = cola_.top().indice;
    cola_.pop();
    return i;
}

std::vector<int> Prioridades::verCola() const {
    auto copia = cola_;
    std::vector<int> orden;
    while (!copia.empty()) {
        orden.push_back(copia.top().indice);
        copia.pop();
    }
    return orden;
}

// Solo con desalojo, y solo si el mejor de la cola tiene una prioridad estrictamente mejor.
bool Prioridades::debeDesalojar(int enCpu) const {
    return conDesalojo_ && !cola_.empty() && cola_.top().prioridad < p_[enCpu].prioridad;
}
