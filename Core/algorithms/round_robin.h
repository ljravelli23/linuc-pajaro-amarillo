/**
 * @file round_robin.h
 * @brief Round Robin con quantum configurable.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <deque>
#include <string>
#include <vector>

#include "Core/scheduler.h"

/**
 * Round Robin. La cola de listos es una std::deque, como en FCFS, pero cada
 * proceso usa la CPU hasta q unidades seguidas. El motor revisa el quantum: si
 * se vence y hay alguien en la cola, el proceso vuelve al final, detrás de los
 * que acaban de llegar; si la cola está vacía, sigue con un quantum nuevo.
 */
class RoundRobin : public Planificador {
public:
    /**
     * @param q el quantum, en unidades de tiempo.
     * @throws std::invalid_argument si q no es mayor que 0.
     */
    explicit RoundRobin(int q);

    /** Devuelve "Round Robin (q=2)", con el quantum que tenga. */
    std::string nombre() const override;

protected:
    void agregarListo(int i) override;
    bool hayListos() const override;
    int sacarSiguiente() override;
    std::vector<int> verCola() const override;
    int quantum() const override;

private:
    int q_;
    std::deque<int> cola_;
};
