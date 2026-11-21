/**
 * @file scheduler.h
 * @brief Clase base Planificador y motor de simulación.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Core/process.h"

struct Bloque { int desde; int hasta; std::string id; };   // id vacío = CPU ociosa
struct Evento { int t; std::string texto; };                // una línea de la bitácora

struct ResultadoSimulacion {
    std::string algoritmo;            // por ejemplo "Round Robin (q=2)"
    std::vector<Proceso> procesos;    // con inicio, fin y estado final
    std::vector<Bloque> gantt;
    std::vector<Evento> bitacora;
    int tiempoTotal  = 0;             // último TF, contado desde t = 0
    int tiempoOcioso = 0;
};

class Planificador {
public:
    virtual ~Planificador() = default;
    ResultadoSimulacion simular(std::vector<Proceso> procesos);  // el motor, igual para todos
    virtual std::string nombre() const = 0;
protected:
    // Lo que cada algoritmo define:
    virtual void agregarListo(int i) = 0;          // el proceso i entra a la cola de listos
    virtual bool hayListos() const = 0;
    virtual int  sacarSiguiente() = 0;             // elige y saca al siguiente
    virtual std::vector<int> verCola() const = 0;  // la cola en orden, para la bitácora
    virtual bool debeDesalojar(int /*enCpu*/) const { return false; }
    virtual int  quantum() const { return 0; }     // 0 = sin quantum
    std::vector<Proceso> p_;                       // los procesos de la simulación en curso
};

enum class Algoritmo { FCFS, SJF, SRTF, RoundRobin, PrioridadSinDesalojo, PrioridadConDesalojo };
std::unique_ptr<Planificador> crearPlanificador(Algoritmo a, int quantum = 0);
