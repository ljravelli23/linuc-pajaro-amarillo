/**
 * @file metrics.cpp
 * @brief Métricas por proceso y del sistema, comparación y conclusión.
 * @author Alfredo Gruber
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Core/metrics.h"

#include <algorithm>
#include <climits>
#include <cmath>
#include <cstddef>
#include <iomanip>
#include <locale>
#include <sstream>
#include <utility>

namespace {

// Une los nombres como en una frase: "A", "A y B", "A, B y C".
std::string unirNombres(const std::vector<std::string>& nombres) {
    std::string s;
    for (std::size_t k = 0; k < nombres.size(); ++k) {
        if (k > 0) s += (k + 1 == nombres.size()) ? " y " : ", ";
        s += nombres[k];
    }
    return s;
}

}  // namespace

/**
 * TF, TTR, TE y TR de cada proceso (sección 3 del plan):
 * TTR = TF - llegada, TE = TTR - ráfaga y TR = primera vez en la CPU - llegada.
 * @param r el resultado del motor, con el inicio y el fin de cada proceso.
 * @return una fila por proceso, ordenadas por ID.
 */
std::vector<MetricasProceso> calcularPorProceso(const ResultadoSimulacion& r) {
    std::vector<MetricasProceso> filas;
    filas.reserve(r.procesos.size());
    for (const Proceso& p : r.procesos) {
        MetricasProceso m;
        m.id = p.id;
        m.llegada = p.llegada;
        m.rafaga = p.rafaga;
        m.prioridad = p.prioridad;
        m.inicio = p.inicio;
        m.fin = p.fin;
        m.retorno = p.fin - p.llegada;
        m.espera = m.retorno - p.rafaga;
        m.respuesta = p.inicio - p.llegada;
        filas.push_back(m);
    }
    std::sort(filas.begin(), filas.end(), [](const MetricasProceso& a, const MetricasProceso& b) {
        return idMenor(a.id, b.id);
    });
    return filas;
}

/**
 * Promedios, throughput y uso de CPU (sección 3 del plan).
 * Throughput = procesos ÷ tiempo total, y uso de CPU = tiempo ocupado ÷ tiempo total × 100.
 * Si no hay procesos, todo queda en 0, sin dividir entre 0.
 */
MetricasSistema calcularSistema(const ResultadoSimulacion& r) {
    MetricasSistema s;
    const std::vector<MetricasProceso> filas = calcularPorProceso(r);
    s.n = static_cast<int>(filas.size());
    s.tiempoTotal = r.tiempoTotal;

    int sumaRetorno = 0;
    int sumaRespuesta = 0;
    for (const MetricasProceso& m : filas) {
        s.tiempoOcupado += m.rafaga;
        s.sumaEspera += m.espera;
        sumaRetorno += m.retorno;
        sumaRespuesta += m.respuesta;
    }

    if (s.n > 0) {
        s.retornoPromedio = static_cast<double>(sumaRetorno) / s.n;
        s.esperaPromedio = static_cast<double>(s.sumaEspera) / s.n;
        s.respuestaPromedio = static_cast<double>(sumaRespuesta) / s.n;
    }
    if (s.tiempoTotal > 0) {
        s.usoCpu = static_cast<double>(s.tiempoOcupado) / s.tiempoTotal * 100.0;
        s.throughput = static_cast<double>(s.n) / s.tiempoTotal;
    }
    return s;
}

/**
 * Corre las 8 configuraciones con los mismos procesos, en el orden de la tabla
 * comparativa: FCFS, SJF, SRTF, Round Robin q=2, q=4 y q=6, y Prioridades sin
 * y con desalojo.
 * @throws std::invalid_argument si los procesos no cumplen las reglas del motor.
 */
std::vector<FilaComparacion> compararTodos(const std::vector<Proceso>& procesos) {
    const std::vector<std::pair<Algoritmo, int>> configuraciones = {
        {Algoritmo::FCFS, 0},
        {Algoritmo::SJF, 0},
        {Algoritmo::SRTF, 0},
        {Algoritmo::RoundRobin, 2},
        {Algoritmo::RoundRobin, 4},
        {Algoritmo::RoundRobin, 6},
        {Algoritmo::PrioridadSinDesalojo, 0},
        {Algoritmo::PrioridadConDesalojo, 0},
    };

    std::vector<FilaComparacion> filas;
    filas.reserve(configuraciones.size());
    for (const auto& c : configuraciones) {
        const ResultadoSimulacion r = crearPlanificador(c.first, c.second)->simular(procesos);
        filas.push_back({r.algoritmo, calcularSistema(r)});
    }
    return filas;
}

/**
 * El mejor es el de menor espera promedio. Se compara la suma entera de las
 * esperas, así dos promedios iguales nunca se separan por el redondeo.
 * @return los mejores (todos, si hay empate), su espera promedio y el texto.
 */
Conclusion elegirMejor(const std::vector<FilaComparacion>& filas) {
    Conclusion c;
    if (filas.empty()) {
        c.texto = "No hay resultados para comparar.";
        return c;
    }

    int menor = INT_MAX;
    for (const FilaComparacion& f : filas) menor = std::min(menor, f.m.sumaEspera);
    for (const FilaComparacion& f : filas) {
        if (f.m.sumaEspera == menor) {
            if (c.mejores.empty()) c.espera = f.m.esperaPromedio;
            c.mejores.push_back(f.algoritmo);
        }
    }

    const std::string espera = conDosDecimales(c.espera) + " u.t.";
    if (c.mejores.size() == 1) {
        c.texto = "Para este conjunto, el mejor es " + c.mejores[0] + ", con " + espera +
                  " de espera promedio.";
    } else {
        const std::string cuantos = c.mejores.size() == 2
            ? "los dos"
            : "los " + std::to_string(c.mejores.size());
        c.texto = "Empate: " + unirNombres(c.mejores) + " tienen la misma espera promedio (" + espera +
                  "); " + cuantos + " son los mejores para este conjunto.";
    }
    return c;
}

/**
 * Redondea a 2 decimales, con las mitades hacia arriba: 0.125 da 0.13.
 */
double redondear2(double valor) {
    return std::round(valor * 100.0) / 100.0;
}

/**
 * El número con 2 decimales y punto decimal, sin importar el idioma del
 * sistema: 7 da "7.00" y 2/3 da "0.67".
 */
std::string conDosDecimales(double valor) {
    std::ostringstream s;
    s.imbue(std::locale::classic());
    s << std::fixed << std::setprecision(2) << redondear2(valor);
    return s.str();
}
