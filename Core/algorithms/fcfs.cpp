/**
 * @file fcfs.cpp
 * @brief FCFS: atiende por orden de llegada y no desaloja.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Core/algorithms/fcfs.h"

std::string FCFS::nombre() const {
    return "FCFS";
}

// El proceso i entra al final de la cola.
void FCFS::agregarListo(int i) {
    cola_.push_back(i);
}

bool FCFS::hayListos() const {
    return !cola_.empty();
}

// Sale el primero de la cola.
int FCFS::sacarSiguiente() {
    const int i = cola_.front();
    cola_.pop_front();
    return i;
}

std::vector<int> FCFS::verCola() const {
    return std::vector<int>(cola_.begin(), cola_.end());
}
