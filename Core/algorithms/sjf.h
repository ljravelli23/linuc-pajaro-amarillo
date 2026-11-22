/**
 * @file sjf.h
 * @brief SJF no apropiativo: cuando la CPU se libera, entra el de menor ráfaga.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <queue>
#include <string>
#include <vector>

#include "Core/scheduler.h"

/**
 * SJF (Shortest Job First) no apropiativo. La cola de listos es una
 * std::priority_queue ordenada por (ráfaga, llegada, ID): cuando la CPU se
 * libera, sale el de menor ráfaga. Al que está en la CPU no se le interrumpe.
 */
class SJF : public Planificador {
public:
    /** Devuelve "SJF". */
    std::string nombre() const override;

protected:
    void agregarListo(int i) override;
    bool hayListos() const override;
    int sacarSiguiente() override;
    std::vector<int> verCola() const override;

private:
    // Lo que se guarda en la cola: la clave de orden y el índice en p_.
    struct EnCola {
        int rafaga;
        int llegada;
        std::string id;
        int indice;
    };
    // Dice si a sale después que b; así la priority_queue deja arriba al que sale primero.
    struct SaleDespues {
        bool operator()(const EnCola& a, const EnCola& b) const;
    };
    std::priority_queue<EnCola, std::vector<EnCola>, SaleDespues> cola_;
};
