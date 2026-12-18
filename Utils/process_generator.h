/**
 * @file process_generator.h
 * @brief Conjuntos predefinidos y procesos aleatorios.
 * @author Andrés Rosas
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <vector>

#include "Core/process.h"

std::vector<Proceso> conjuntoPredefinido(int numero);

std::vector<Proceso> ejemploDeClase();

std::vector<Proceso> generarAleatorios(
    int cantidad,
    unsigned int semilla = 42,
    int llegadaMax = 15,
    int rafagaMin = 1,
    int rafagaMax = 12,
    int prioridadMax = 5);
