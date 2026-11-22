/**
 * @file round_robin.cpp
 * @brief Round Robin con quantum configurable.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Core/algorithms/round_robin.h"

#include <stdexcept>

RoundRobin::RoundRobin(int q) : q_(q) {
    if (q <= 0) throw std::invalid_argument("El quantum debe ser un entero mayor que 0.");
}

std::string RoundRobin::nombre() const {
    return "Round Robin (q=" + std::to_string(q_) + ")";
}

void RoundRobin::agregarListo(int i) {
    cola_.push_back(i);
}

bool RoundRobin::hayListos() const {
    return !cola_.empty();
}

int RoundRobin::sacarSiguiente() {
    const int i = cola_.front();
    cola_.pop_front();
    return i;
}

std::vector<int> RoundRobin::verCola() const {
    return std::vector<int>(cola_.begin(), cola_.end());
}

int RoundRobin::quantum() const {
    return q_;
}
