/**
 * @file file_handler.h
 * @brief Leer, validar, guardar y exportar archivos CSV.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <string>
#include <vector>

#include "Core/metrics.h"
#include "Core/process.h"
#include "Core/scheduler.h"

/** Un error encontrado al leer o validar un archivo CSV. */
struct ErrorCSV {
    int linea = 0;        // 0 = el archivo completo
    std::string mensaje;
};

/** Resultado de cargar un CSV: o bien procesos válidos, o bien todos los errores. */
struct ResultadoCarga {
    std::vector<Proceso> procesos;  // vacío si hubo errores
    std::vector<ErrorCSV> errores;  // todos, en orden de línea
    bool ok() const { return errores.empty(); }
};

/**
 * Lee y valida un archivo CSV de procesos.
 * Encabezado esperado: id,llegada,rafaga,prioridad.
 * Acepta coma o punto y coma como separador, saltos de línea Windows (CRLF) o Unix (LF),
 * BOM de UTF-8, espacios alrededor de los valores y líneas vacías.
 * Si hay errores, devuelve todos con su número de línea y deja procesos vacío.
 */
ResultadoCarga cargarCSV(const std::string& rutaArchivo);

/**
 * Aplica las mismas reglas del CSV a un proceso escrito a mano.
 * @param p proceso a validar.
 * @param existentes procesos ya cargados, para detectar ID repetido.
 * @return lista de mensajes de error (vacía si el proceso es válido).
 */
std::vector<std::string> validarProceso(const Proceso& p,
                                        const std::vector<Proceso>& existentes = {});

/**
 * Guarda la lista de procesos en formato CSV (encabezado id,llegada,rafaga,prioridad).
 * @param error si no es nulo, recibe la descripción en caso de fallo.
 * @return true si el archivo se escribió correctamente.
 */
bool guardarCSV(const std::string& rutaArchivo,
                const std::vector<Proceso>& procesos,
                std::string* error = nullptr);

/**
 * Exporta a CSV la tabla por proceso y el resumen de una simulación.
 * @param error si no es nulo, recibe la descripción en caso de fallo.
 * @return true si el archivo se escribió correctamente.
 */
bool exportarResultados(const std::string& rutaArchivo,
                        const ResultadoSimulacion& resultado,
                        std::string* error = nullptr);

/**
 * Exporta a CSV la tabla comparativa de los algoritmos y marca los mejores.
 * @param error si no es nulo, recibe la descripción en caso de fallo.
 * @return true si el archivo se escribió correctamente.
 */
bool exportarComparacion(const std::string& rutaArchivo,
                         const std::vector<FilaComparacion>& filas,
                         const Conclusion& conclusion,
                         std::string* error = nullptr);
