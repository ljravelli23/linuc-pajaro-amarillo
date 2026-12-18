/**
 * @file test_coherencia.cpp
 * @brief Revisa las reglas de coherencia en los conjuntos fijos y en conjuntos al azar.
 * @author Andrés Rosas
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include <gtest/gtest.h>

#include <algorithm>
#include <cstddef>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "Core/process.h"
#include "Core/scheduler.h"
#include "Utils/process_generator.h"

namespace {

struct ConfigAlgoritmo {
    Algoritmo tipo;
    int quantum;
    const char* etiqueta;
};

const std::vector<ConfigAlgoritmo> kConfiguraciones = {
    {Algoritmo::FCFS, 0, "FCFS"},
    {Algoritmo::SJF, 0, "SJF"},
    {Algoritmo::SRTF, 0, "SRTF"},
    {Algoritmo::RoundRobin, 2, "RR q=2"},
    {Algoritmo::RoundRobin, 4, "RR q=4"},
    {Algoritmo::RoundRobin, 6, "RR q=6"},
    {Algoritmo::PrioridadSinDesalojo, 0, "Prioridad sin desalojo"},
    {Algoritmo::PrioridadConDesalojo, 0, "Prioridad con desalojo"},
};

void verificarCoherencia(
    const std::vector<Proceso>& entrada,
    const ResultadoSimulacion& res,
    const ConfigAlgoritmo& cfg) {
    ASSERT_FALSE(entrada.empty());
    ASSERT_EQ(res.procesos.size(), entrada.size());

    std::unordered_map<std::string, Proceso> orig;
    int sumaRafagas = 0;
    for (const auto& p : entrada) {
        ASSERT_EQ(orig.count(p.id), 0u) << "ID duplicado en entrada: " << p.id;
        orig.emplace(p.id, p);
        sumaRafagas += p.rafaga;
    }

    std::unordered_map<std::string, Proceso> sim;
    int maxFin = 0;
    for (const auto& p : res.procesos) {
        ASSERT_EQ(orig.count(p.id), 1u) << "ID inesperado en salida: " << p.id;
        ASSERT_EQ(sim.count(p.id), 0u) << "ID duplicado en salida: " << p.id;

        const Proceso& base = orig.at(p.id);
        EXPECT_EQ(p.llegada, base.llegada) << "Llegada alterada en " << p.id;
        EXPECT_EQ(p.rafaga, base.rafaga) << "Ráfaga alterada en " << p.id;
        EXPECT_EQ(p.prioridad, base.prioridad) << "Prioridad alterada en " << p.id;

        EXPECT_EQ(p.estado, Estado::Terminado) << p.id << " no terminó";
        EXPECT_EQ(p.restante, 0) << p.id << " quedó con restante != 0";
        EXPECT_GE(p.inicio, p.llegada) << p.id << " inició antes de llegar";
        EXPECT_GE(p.fin, p.inicio + p.rafaga) << p.id << " terminó demasiado pronto";

        const int ttr = p.fin - p.llegada;
        const int te = ttr - p.rafaga;
        const int tr = p.inicio - p.llegada;
        EXPECT_GE(ttr, p.rafaga);
        EXPECT_GE(te, 0);
        EXPECT_GE(tr, 0);
        EXPECT_LE(tr, te);

        maxFin = std::max(maxFin, p.fin);
        sim.emplace(p.id, p);
    }

    EXPECT_EQ(res.tiempoTotal, maxFin);
    EXPECT_GE(res.tiempoOcioso, 0);
    ASSERT_FALSE(res.gantt.empty());
    EXPECT_EQ(res.gantt.front().desde, 0);
    EXPECT_EQ(res.gantt.back().hasta, res.tiempoTotal);

    std::unordered_map<std::string, int> tiempoEjecutado;
    std::unordered_map<std::string, int> primerInicio;
    std::unordered_map<std::string, int> ultimoFin;
    int sumaOcioso = 0;

    for (std::size_t i = 0; i < res.gantt.size(); ++i) {
        const Bloque& b = res.gantt[i];
        EXPECT_GT(b.hasta, b.desde) << "Bloque vacío o invertido en índice " << i;
        if (i > 0) {
            EXPECT_EQ(b.desde, res.gantt[i - 1].hasta)
                << "Hueco o solapamiento en Gantt en índice " << i;
        }

        if (b.id.empty()) {
            sumaOcioso += (b.hasta - b.desde);
        } else {
            ASSERT_EQ(orig.count(b.id), 1u) << "ID desconocido en Gantt: " << b.id;
            tiempoEjecutado[b.id] += (b.hasta - b.desde);
            if (primerInicio.find(b.id) == primerInicio.end()) {
                primerInicio[b.id] = b.desde;
            }
            ultimoFin[b.id] = b.hasta;
        }
    }

    EXPECT_EQ(sumaOcioso, res.tiempoOcioso);
    EXPECT_EQ(res.tiempoTotal, res.tiempoOcioso + sumaRafagas);

    for (const auto& [id, base] : orig) {
        EXPECT_EQ(tiempoEjecutado[id], base.rafaga)
            << "Tiempo total en Gantt no coincide con la ráfaga de " << id;
        ASSERT_NE(primerInicio.find(id), primerInicio.end());
        EXPECT_EQ(primerInicio.at(id), sim.at(id).inicio);
        EXPECT_EQ(ultimoFin.at(id), sim.at(id).fin);
    }

    const bool noApropiativo = (cfg.tipo == Algoritmo::FCFS ||
                                cfg.tipo == Algoritmo::SJF ||
                                cfg.tipo == Algoritmo::PrioridadSinDesalojo);
    if (noApropiativo) {
        for (const auto& p : res.procesos) {
            EXPECT_EQ(p.fin - p.inicio, p.rafaga)
                << "El algoritmo no apropiativo desalojó a " << p.id;
        }
    }

    if (res.tiempoTotal != res.tiempoOcioso + sumaRafagas || res.tiempoTotal != maxFin) {
        return;
    }

    std::unordered_map<std::string, int> restanteTick;
    for (const auto& p : entrada) {
        restanteTick[p.id] = p.rafaga;
    }

    for (const Bloque& b : res.gantt) {
        if (b.hasta <= b.desde) {
            continue;
        }

        for (int t = b.desde; t < b.hasta; ++t) {
            if (b.id.empty()) {
                for (const auto& q : entrada) {
                    EXPECT_FALSE(q.llegada <= t && restanteTick[q.id] > 0)
                        << "CPU ociosa en t=" << t << " aunque " << q.id << " estaba listo";
                }
                continue;
            }

            const Proceso& enCpu = orig.at(b.id);
            EXPECT_LE(enCpu.llegada, t) << b.id << " ejecutó en t=" << t << " antes de llegar";
            ASSERT_GT(restanteTick[b.id], 0) << b.id << " ejecutó después de terminar";

            if (cfg.tipo == Algoritmo::SRTF) {
                for (const auto& q : entrada) {
                    if (q.id != b.id && q.llegada <= t && restanteTick[q.id] > 0) {
                        EXPECT_LE(restanteTick[b.id], restanteTick[q.id])
                            << "SRTF no desalojó en t=" << t << ": corre " << b.id
                            << " (rest=" << restanteTick[b.id] << "), listo " << q.id
                            << " (rest=" << restanteTick[q.id] << ")";
                    }
                }
            } else if (cfg.tipo == Algoritmo::PrioridadConDesalojo) {
                for (const auto& q : entrada) {
                    if (q.id != b.id && q.llegada <= t && restanteTick[q.id] > 0) {
                        EXPECT_LE(enCpu.prioridad, q.prioridad)
                            << "Prioridad con desalojo falló en t=" << t << ": corre "
                            << b.id << " (prio=" << enCpu.prioridad << "), listo " << q.id
                            << " (prio=" << q.prioridad << ")";
                    }
                }
            } else if (cfg.tipo == Algoritmo::RoundRobin &&
                       t > b.desde && ((t - b.desde) % cfg.quantum == 0)) {
                for (const auto& q : entrada) {
                    EXPECT_FALSE(q.id != b.id && q.llegada <= t && restanteTick[q.id] > 0)
                        << "RR q=" << cfg.quantum << " no rotó a " << b.id
                        << " en t=" << t << " estando listo " << q.id;
                }
            }

            if (noApropiativo && t == sim.at(b.id).inicio) {
                for (const auto& q : entrada) {
                    if (q.id == b.id || q.llegada > t || restanteTick[q.id] <= 0) {
                        continue;
                    }
                    if (cfg.tipo == Algoritmo::FCFS) {
                        const bool mejor = (enCpu.llegada < q.llegada) ||
                                           (enCpu.llegada == q.llegada && idMenor(enCpu.id, q.id));
                        EXPECT_TRUE(mejor)
                            << "FCFS eligió mal en t=" << t << ": " << b.id
                            << " antes que " << q.id;
                    } else if (cfg.tipo == Algoritmo::SJF) {
                        EXPECT_LE(enCpu.rafaga, q.rafaga)
                            << "SJF eligió mal en t=" << t << ": " << b.id
                            << " (raf=" << enCpu.rafaga << ") antes que " << q.id
                            << " (raf=" << q.rafaga << ")";
                    } else if (cfg.tipo == Algoritmo::PrioridadSinDesalojo) {
                        EXPECT_LE(enCpu.prioridad, q.prioridad)
                            << "Prioridad sin desalojo eligió mal en t=" << t << ": "
                            << b.id << " (prio=" << enCpu.prioridad << ") antes que "
                            << q.id << " (prio=" << q.prioridad << ")";
                    }
                }
            }

            --restanteTick[b.id];
            if (restanteTick[b.id] == 0) {
                EXPECT_EQ(t + 1, sim.at(b.id).fin);
            }
        }
    }

    for (const auto& [id, rem] : restanteTick) {
        EXPECT_EQ(rem, 0) << "Proceso incompleto al final del Gantt: " << id;
    }

    EXPECT_FALSE(res.bitacora.empty());
    int prevT = 0;
    for (const auto& ev : res.bitacora) {
        EXPECT_GE(ev.t, 0);
        EXPECT_LE(ev.t, res.tiempoTotal);
        EXPECT_GE(ev.t, prevT) << "Bitácora con timestamps fuera de orden";
        prevT = ev.t;
    }
}

void ejecutarEnTodos(const std::vector<Proceso>& entrada, const std::string& contexto) {
    for (const auto& cfg : kConfiguraciones) {
        SCOPED_TRACE(contexto + " | " + cfg.etiqueta);
        auto plan = crearPlanificador(cfg.tipo, cfg.quantum);
        ASSERT_NE(plan, nullptr);
        ResultadoSimulacion res = plan->simular(entrada);
        verificarCoherencia(entrada, res, cfg);
    }
}

}

TEST(CoherenciaTest, ConjuntosPredefinidosYEjemploDeClase) {
    ejecutarEnTodos(conjuntoPredefinido(1), "Conjunto 1");
    ejecutarEnTodos(conjuntoPredefinido(2), "Conjunto 2");
    ejecutarEnTodos(conjuntoPredefinido(3), "Conjunto 3");
    ejecutarEnTodos(ejemploDeClase(), "Ejemplo de clase");
}

TEST(CoherenciaTest, DoscientosConjuntosAleatorios) {
    for (unsigned int semilla = 1; semilla <= 200; ++semilla) {
        const int cantidad = 1 + static_cast<int>(semilla % 15);
        const int llegadaMax = (semilla % 5 == 0) ? 0 : static_cast<int>((semilla % 4) * 10 + 5);
        const int rafagaMax = (semilla % 3 == 0) ? 4 : 12;
        const int prioridadMax = (semilla % 2 == 0) ? 2 : 5;

        const std::vector<Proceso> procesos =
            generarAleatorios(cantidad, semilla, llegadaMax, 1, rafagaMax, prioridadMax);

        ejecutarEnTodos(
            procesos,
            "semilla=" + std::to_string(semilla) +
                " n=" + std::to_string(cantidad) +
                " llMax=" + std::to_string(llegadaMax) +
                " rMax=" + std::to_string(rafagaMax) +
                " pMax=" + std::to_string(prioridadMax));
    }
}

TEST(CoherenciaTest, CasosBordeYDeterminismo) {
    Proceso unico;
    unico.id = "P1";
    unico.llegada = 20;
    unico.rafaga = 5;
    unico.prioridad = 0;
    ejecutarEnTodos({unico}, "Un solo proceso con inicio tardío");

    const std::vector<Proceso> todosIguales = generarAleatorios(10, 999, 0, 3, 3, 0);
    ejecutarEnTodos(todosIguales, "10 procesos simultáneos con empate total");

    const auto a = generarAleatorios(8, 123, 10, 1, 7, 3);
    const auto b = generarAleatorios(8, 123, 10, 1, 7, 3);
    ASSERT_EQ(a.size(), b.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        EXPECT_EQ(a[i].id, b[i].id);
        EXPECT_EQ(a[i].llegada, b[i].llegada);
        EXPECT_EQ(a[i].rafaga, b[i].rafaga);
        EXPECT_EQ(a[i].prioridad, b[i].prioridad);
    }

    auto plan = crearPlanificador(Algoritmo::SRTF);
    const ResultadoSimulacion r1 = plan->simular(a);
    const ResultadoSimulacion r2 = plan->simular(b);
    EXPECT_EQ(r1.tiempoTotal, r2.tiempoTotal);
    EXPECT_EQ(r1.tiempoOcioso, r2.tiempoOcioso);
    ASSERT_EQ(r1.gantt.size(), r2.gantt.size());
    for (std::size_t i = 0; i < r1.gantt.size(); ++i) {
        EXPECT_EQ(r1.gantt[i].desde, r2.gantt[i].desde);
        EXPECT_EQ(r1.gantt[i].hasta, r2.gantt[i].hasta);
        EXPECT_EQ(r1.gantt[i].id, r2.gantt[i].id);
    }
}
