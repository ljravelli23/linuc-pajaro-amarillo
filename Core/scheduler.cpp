/**
 * @file scheduler.cpp
 * @brief Clase base Planificador y motor de simulación.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Core/scheduler.h"

#include <algorithm>
#include <cctype>
#include <climits>
#include <cstddef>
#include <set>
#include <stdexcept>
#include <utility>

#include "Core/algorithms/fcfs.h"
#include "Core/algorithms/priority.h"
#include "Core/algorithms/round_robin.h"
#include "Core/algorithms/sjf.h"
#include "Core/algorithms/srtf.h"

namespace {

// Revisa los datos antes de simular (contrato de la sección 9.2 del plan).
void validar(const std::vector<Proceso>& procesos) {
    if (procesos.empty()) throw std::invalid_argument("No hay procesos que simular.");
    std::set<std::string> ids;
    long long ultimaLlegada = 0;
    long long sumaRafagas = 0;
    for (const Proceso& p : procesos) {
        if (p.id.empty()) throw std::invalid_argument("Falta el ID de un proceso.");
        if (!ids.insert(p.id).second) throw std::invalid_argument("El ID " + p.id + " está repetido.");
        if (p.llegada < 0) throw std::invalid_argument("La llegada de " + p.id + " no puede ser negativa.");
        if (p.rafaga <= 0) throw std::invalid_argument("La ráfaga de " + p.id + " debe ser mayor que 0.");
        if (p.prioridad < 0) throw std::invalid_argument("La prioridad de " + p.id + " no puede ser negativa.");
        ultimaLlegada = std::max<long long>(ultimaLlegada, p.llegada);
        sumaRafagas += p.rafaga;
    }
    // El último TF nunca pasa de la última llegada más todas las ráfagas.
    if (ultimaLlegada + sumaRafagas >= INT_MAX) {
        throw std::invalid_argument("Los tiempos son demasiado grandes para simularlos.");
    }
}

// Une los eventos de un instante en una frase: "Termina P3, llega P4, entra P2".
std::string unir(const std::vector<std::string>& eventos) {
    std::string s;
    for (std::size_t k = 0; k < eventos.size(); ++k) {
        if (k > 0) s += ", ";
        s += eventos[k];
    }
    if (!s.empty()) s[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(s[0])));
    return s;
}

}  // namespace

/**
 * El motor de la simulación (sección 9.3 del plan). Es el mismo para todos los
 * algoritmos: avanza de a una unidad de tiempo y, cuando la CPU se libera, le
 * pregunta al algoritmo a quién atender.
 * @param procesos los procesos, con su ID, llegada, ráfaga y prioridad.
 * @return los procesos con su inicio y su fin, el Gantt, la bitácora y los tiempos.
 * @throws std::invalid_argument si no hay procesos o si algún dato no cumple las reglas.
 */
ResultadoSimulacion Planificador::simular(std::vector<Proceso> procesos) {
    validar(procesos);

    // Preparar: restante = ráfaga, estado Nuevo y orden por (llegada, ID).
    for (Proceso& p : procesos) {
        p.restante = p.rafaga;
        p.inicio = -1;
        p.fin = -1;
        p.estado = Estado::Nuevo;
    }
    std::sort(procesos.begin(), procesos.end(), [](const Proceso& a, const Proceso& b) {
        if (a.llegada != b.llegada) return a.llegada < b.llegada;
        return idMenor(a.id, b.id);
    });
    p_ = std::move(procesos);
    while (hayListos()) sacarSiguiente();  // la cola empieza vacía aunque el objeto ya se haya usado

    ResultadoSimulacion r;
    r.algoritmo = nombre();
    const int n = static_cast<int>(p_.size());
    int siguiente = 0;         // el próximo en llegar (p_ está ordenado por llegada)
    int terminados = 0;
    int enCpu = -1;            // el índice del que está en la CPU; -1 = CPU libre
    int usado = 0;             // unidades seguidas que lleva en la CPU, para el quantum
    bool ociosaAntes = false;  // si la CPU estaba ociosa en el instante anterior
    std::vector<std::string> eventos;  // lo que pasa en el instante, para la bitácora

    // Cómo quedan la CPU y la cola, con lo que le falta a cada uno entre paréntesis:
    // "CPU: P2 (2). Cola: P4 (4), P1 (5)."
    auto estado = [&]() {
        std::string s = "CPU: ";
        s += enCpu == -1 ? "ociosa" : p_[enCpu].id + " (" + std::to_string(p_[enCpu].restante) + ")";
        s += ". Cola: ";
        const std::vector<int> cola = verCola();
        if (cola.empty()) s += "vacía";
        for (std::size_t k = 0; k < cola.size(); ++k) {
            if (k > 0) s += ", ";
            s += p_[cola[k]].id + " (" + std::to_string(p_[cola[k]].restante) + ")";
        }
        return s + ".";
    };

    int t = 0;
    for (; terminados < n; ++t) {
        // Llegadas: los que llegan en t pasan a Listo y entran a la cola, en orden de ID.
        while (siguiente < n && p_[siguiente].llegada == t) {
            p_[siguiente].estado = Estado::Listo;
            agregarListo(siguiente);
            eventos.push_back("llega " + p_[siguiente].id);
            ++siguiente;
        }

        // El que está en la CPU: Round Robin revisa el quantum; SRTF y Prioridades
        // con desalojo revisan si hay alguien mejor en la cola.
        if (enCpu != -1) {
            if (quantum() > 0 && usado >= quantum()) {
                if (hayListos()) {
                    // Vuelve al final de la cola, detrás de los que acaban de llegar.
                    eventos.push_back("a " + p_[enCpu].id + " se le vence el quantum y vuelve a la cola");
                    p_[enCpu].estado = Estado::Listo;
                    agregarListo(enCpu);
                    enCpu = -1;
                } else {
                    eventos.push_back("a " + p_[enCpu].id + " se le vence el quantum y sigue, porque la cola está vacía");
                    usado = 0;
                }
            } else if (debeDesalojar(enCpu)) {
                eventos.push_back("desalojan a " + p_[enCpu].id);
                p_[enCpu].estado = Estado::Listo;
                agregarListo(enCpu);
                enCpu = -1;
            }
        }

        // CPU libre: si hay alguien en la cola, el algoritmo elige quién entra.
        if (enCpu == -1 && hayListos()) {
            enCpu = sacarSiguiente();
            usado = 0;
            p_[enCpu].estado = Estado::Ejecutando;
            if (p_[enCpu].inicio == -1) p_[enCpu].inicio = t;
            eventos.push_back("entra " + p_[enCpu].id);
        }

        // Bitácora: una línea en cada instante en el que pasa algo.
        const bool ociosa = enCpu == -1;
        if (!eventos.empty() || (ociosa && !ociosaAntes)) {
            std::string linea = unir(eventos);
            if (!linea.empty()) linea += ". ";
            r.bitacora.push_back({t, linea + estado()});
            eventos.clear();
        }
        ociosaAntes = ociosa;

        // Gantt: se alarga el último bloque si es del mismo proceso, o se abre otro.
        // Si la CPU está ociosa, nada cambia hasta la próxima llegada: el bloque
        // «ociosa» llega hasta ahí y el motor salta a ese instante.
        const std::string quien = ociosa ? "" : p_[enCpu].id;
        const int hasta = ociosa ? p_[siguiente].llegada : t + 1;
        if (!r.gantt.empty() && r.gantt.back().id == quien) {
            r.gantt.back().hasta = hasta;
        } else {
            r.gantt.push_back({t, hasta, quien});
        }
        if (ociosa) {
            r.tiempoOcioso += hasta - t;
            t = hasta - 1;  // el for le suma 1
            continue;
        }

        // Ejecución: corre una unidad.
        --p_[enCpu].restante;
        ++usado;
        if (p_[enCpu].restante == 0) {
            p_[enCpu].fin = t + 1;
            p_[enCpu].estado = Estado::Terminado;
            eventos.push_back("termina " + p_[enCpu].id);  // va en la línea del instante t + 1
            ++terminados;
            enCpu = -1;
        }
    }

    // El último en terminar cierra la bitácora.
    r.bitacora.push_back({t, unir(eventos) + ". Fin de la simulación."});
    r.tiempoTotal = t;
    r.procesos = p_;
    return r;
}

/**
 * Arma el planificador del algoritmo pedido. La consola y la comparación lo usan
 * para no repetir código.
 * @param quantum solo lo usa Round Robin, y debe ser mayor que 0.
 * @throws std::invalid_argument si el quantum de Round Robin no es mayor que 0.
 */
std::unique_ptr<Planificador> crearPlanificador(Algoritmo a, int quantum) {
    switch (a) {
        case Algoritmo::FCFS:                 return std::make_unique<FCFS>();
        case Algoritmo::SJF:                  return std::make_unique<SJF>();
        case Algoritmo::SRTF:                 return std::make_unique<SRTF>();
        case Algoritmo::RoundRobin:           return std::make_unique<RoundRobin>(quantum);
        case Algoritmo::PrioridadSinDesalojo: return std::make_unique<Prioridades>(false);
        case Algoritmo::PrioridadConDesalojo: return std::make_unique<Prioridades>(true);
    }
    throw std::invalid_argument("Algoritmo desconocido.");
}
