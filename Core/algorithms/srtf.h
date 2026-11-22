/**
 * @file srtf.h
 * @brief SRTF (SJF expropiativo): desaloja si llega uno con menos ráfaga
 *        que lo que le queda al que está en la CPU.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <queue>
#include <string>
#include <vector>

#include "Core/scheduler.h"

/**
 * SRTF (Shortest Remaining Time First). La cola de listos es una
 * std::priority_queue ordenada por (restante, llegada, ID). Si el mejor de la
 * cola tiene estrictamente menos restante que el de la CPU, lo desaloja.
 *
 * La priority_queue sirve aunque el restante cambie: solo le baja al que está
 * en la CPU, que no está en la cola. Cuando lo desalojan, entra a la cola con
 * su restante nuevo, y los que esperan no cambian.
 */
class SRTF : public Planificador {
public:
    /** Devuelve "SRTF". */
    std::string nombre() const override;

protected:
    void agregarListo(int i) override;
    bool hayListos() const override;
    int sacarSiguiente() override;
    std::vector<int> verCola() const override;
    bool debeDesalojar(int enCpu) const override;

private:
    struct EnCola {
        int restante;
        int llegada;
        std::string id;
        int indice;
    };
    struct SaleDespues {
        bool operator()(const EnCola& a, const EnCola& b) const;
    };
    std::priority_queue<EnCola, std::vector<EnCola>, SaleDespues> cola_;
};
