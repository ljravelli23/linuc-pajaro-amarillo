/**
 * @file fcfs.h
 * @brief FCFS: atiende por orden de llegada y no desaloja.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <deque>
#include <string>
#include <vector>

#include "Core/scheduler.h"

/**
 * FCFS (First Come, First Served). La cola de listos es una std::deque: sale
 * siempre el primero que entró y al que está en la CPU no se le interrumpe.
 */
class FCFS : public Planificador {
public:
    /** Devuelve "FCFS". */
    std::string nombre() const override;

protected:
    void agregarListo(int i) override;
    bool hayListos() const override;
    int sacarSiguiente() override;
    std::vector<int> verCola() const override;

private:
    std::deque<int> cola_;  // índices de p_, en el orden en que entraron a la cola
};
