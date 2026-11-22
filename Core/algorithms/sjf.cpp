/**
 * @file sjf.cpp
 * @brief SJF no apropiativo: cuando la CPU se libera, entra el de menor ráfaga.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Core/algorithms/sjf.h"

// Primero la menor ráfaga; si empatan, el que llegó antes; si también, el de menor ID.
bool SJF::SaleDespues::operator()(const EnCola& a, const EnCola& b) const {
    if (a.rafaga != b.rafaga) return a.rafaga > b.rafaga;
    if (a.llegada != b.llegada) return a.llegada > b.llegada;
    return idMenor(b.id, a.id);
}

std::string SJF::nombre() const {
    return "SJF";
}

void SJF::agregarListo(int i) {
    cola_.push({p_[i].rafaga, p_[i].llegada, p_[i].id, i});
}

bool SJF::hayListos() const {
    return !cola_.empty();
}

// Sale el de menor ráfaga.
int SJF::sacarSiguiente() {
    const int i = cola_.top().indice;
    cola_.pop();
    return i;
}

// La priority_queue no se puede recorrer: se saca todo de una copia, en orden.
std::vector<int> SJF::verCola() const {
    auto copia = cola_;
    std::vector<int> orden;
    while (!copia.empty()) {
        orden.push_back(copia.top().indice);
        copia.pop();
    }
    return orden;
}
