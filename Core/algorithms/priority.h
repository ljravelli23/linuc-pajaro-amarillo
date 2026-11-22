/**
 * @file priority.h
 * @brief Prioridades, con y sin desalojo (número menor = más prioridad).
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <queue>
#include <string>
#include <vector>

#include "Core/scheduler.h"

/**
 * Prioridades. La cola de listos es una std::priority_queue ordenada por
 * (prioridad, llegada, ID): cuando la CPU se libera, sale el de mejor prioridad.
 * Con desalojo, el mejor de la cola saca al de la CPU solo si su prioridad es
 * estrictamente mejor; con la misma prioridad no lo saca.
 */
class Prioridades : public Planificador {
public:
    /** @param conDesalojo true para la versión con desalojo. */
    explicit Prioridades(bool conDesalojo);

    /** Devuelve "Prioridades sin desalojo" o "Prioridades con desalojo". */
    std::string nombre() const override;

protected:
    void agregarListo(int i) override;
    bool hayListos() const override;
    int sacarSiguiente() override;
    std::vector<int> verCola() const override;
    bool debeDesalojar(int enCpu) const override;

private:
    struct EnCola {
        int prioridad;
        int llegada;
        std::string id;
        int indice;
    };
    struct SaleDespues {
        bool operator()(const EnCola& a, const EnCola& b) const;
    };
    bool conDesalojo_;
    std::priority_queue<EnCola, std::vector<EnCola>, SaleDespues> cola_;
};
