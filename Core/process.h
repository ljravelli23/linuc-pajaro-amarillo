/**
 * @file process.h
 * @brief El proceso y sus estados.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <string>

enum class Estado { Nuevo, Listo, Ejecutando, Terminado };

struct Proceso {
    std::string id;           // "P1"; único
    int llegada   = 0;        // >= 0
    int rafaga    = 1;        // >= 1
    int prioridad = 0;        // >= 0; número menor = más prioridad
    // Lo llena el motor durante la simulación:
    int restante  = 0;        // lo que le falta de ráfaga
    int inicio    = -1;       // primer instante en la CPU (-1 = todavía no)
    int fin       = -1;       // TF (-1 = no ha terminado)
    Estado estado = Estado::Nuevo;
};

bool idMenor(const std::string& a, const std::string& b);  // "P2" va antes que "P10"
std::string textoEstado(Estado e);
