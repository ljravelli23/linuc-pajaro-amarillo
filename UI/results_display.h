/**
 * @file results_display.h
 * @brief Bitácora, tablas, Gantt, barras y colores, en la interfaz gráfica (Qt 6).
 * @author Alfredo Gruber
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <string>
#include <vector>

#include <QColor>
#include <QSize>
#include <QString>
#include <QWidget>

#include "Core/metrics.h"
#include "Core/scheduler.h"

class QLabel;
class QPaintEvent;
class QPlainTextEdit;
class QTableWidget;

/**
 * El color de cada proceso, siempre el mismo para el mismo ID (P1, P2…).
 * La CPU ociosa (ID vacío) va en gris.
 */
QColor colorDeProceso(const std::string& id);

/**
 * El diagrama de Gantt dibujado: un bloque por tramo con el ID y el color del
 * proceso, «ociosa» en gris y los tiempos debajo. Si el tiempo total es largo,
 * se escala al ancho disponible y, si no cabe, aparece una barra de desplazamiento.
 */
class VistaGantt : public QWidget {
public:
    explicit VistaGantt(QWidget* padre = nullptr);

    /** Dibuja el Gantt de una simulación. */
    void mostrarGantt(const ResultadoSimulacion& r);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* evento) override;

private:
    std::vector<Bloque> bloques_;
    int tiempoTotal_ = 0;
};

/** Qué promedio muestran las barras. */
enum class MetricaBarras { Espera = 0, Retorno = 1, Respuesta = 2 };

/**
 * Barras horizontales con el promedio de cada algoritmo de la comparación.
 * La barra más corta (o las empatadas) va en verde y dice «menor».
 */
class VistaBarras : public QWidget {
public:
    explicit VistaBarras(QWidget* padre = nullptr);

    /** Dibuja las barras de la métrica elegida. */
    void mostrarBarras(const std::vector<FilaComparacion>& filas, MetricaBarras metrica);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* evento) override;

private:
    std::vector<FilaComparacion> filas_;
    MetricaBarras metrica_ = MetricaBarras::Espera;
};

/** La bitácora: una línea por instante con los eventos, la CPU y la cola. */
void mostrarBitacora(QPlainTextEdit* destino, const ResultadoSimulacion& r);

/** Proceso, llegada, ráfaga, prioridad, inicio, TF, TTR, TE y TR, y la fila de promedios. */
void mostrarTablaProcesos(QTableWidget* tabla, const std::vector<MetricasProceso>& filas,
                          const MetricasSistema& s);

/** Promedios con 2 decimales, throughput y uso de CPU. */
void mostrarResumen(QLabel* destino, const MetricasSistema& s);

/** La tabla de las 8 configuraciones, con el mejor marcado. */
void mostrarComparacion(QTableWidget* tabla, const std::vector<FilaComparacion>& filas,
                        const Conclusion& c);

/** El texto final. Si hay empate, nombra a todos. */
void mostrarConclusion(QLabel* destino, const Conclusion& c);
