/**
 * @file interface.h
 * @brief Ventana principal de la interfaz gráfica (Qt 6): cargar, simular y comparar.
 * @author Alfredo Gruber
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#pragma once

#include <vector>

#include <QMainWindow>
#include <QString>

#include "Core/metrics.h"
#include "Core/process.h"

class QCheckBox;
class QComboBox;
class QLabel;
class QPlainTextEdit;
class QSpinBox;
class QTabWidget;
class QTableWidget;
class QWidget;
class VistaBarras;
class VistaGantt;

/**
 * La ventana del simulador. Tiene cuatro pestañas:
 *   1. Procesos: cargar los conjuntos 1, 2 y 3, el ejemplo de clase o procesos
 *      aleatorios, y ver, agregar, editar y borrar procesos.
 *   2. Simular un algoritmo: Gantt, tabla por proceso, resumen y bitácora.
 *   3. Comparar todos: las 8 configuraciones, las barras y la conclusión.
 *   4. Ayuda: las reglas y las fórmulas.
 */
class VentanaPrincipal : public QMainWindow {
public:
    explicit VentanaPrincipal(QWidget* padre = nullptr);

    /**
     * Pone estos procesos en la tabla de la pestaña 1.
     * @param origen de dónde salieron, para mostrarlo: «conjunto 1», «ejemplo de clase»…
     */
    void cargarProcesos(const std::vector<Proceso>& procesos, const QString& origen);

private:
    // Las pestañas.
    QWidget* pestanaProcesos();
    QWidget* pestanaSimular();
    QWidget* pestanaComparar();
    QWidget* pestanaAyuda();

    // Pestaña 1.
    void cargarPredefinido();
    void crearAleatorios();
    void agregarProceso();
    void borrarSeleccionados();
    void vaciarProcesos();
    void agregarFila(const QString& id, int llegada, int rafaga, int prioridad);
    void actualizarCargados();
    bool leerProcesos(std::vector<Proceso>& procesos);

    // Pestañas 2 y 3.
    void cambiarAlgoritmo();
    void simular();
    void comparar();
    void redibujarBarras();

    QTabWidget* pestanas_ = nullptr;

    // Pestaña 1: procesos.
    QComboBox* comboConjunto_ = nullptr;
    QSpinBox* spinCantidad_ = nullptr;
    QSpinBox* spinSemilla_ = nullptr;
    QTableWidget* tablaProcesos_ = nullptr;
    QLabel* etiquetaCargados_ = nullptr;
    QString origen_;

    // Pestaña 2: simular.
    QComboBox* comboAlgoritmo_ = nullptr;
    QLabel* etiquetaQuantum_ = nullptr;
    QSpinBox* spinQuantum_ = nullptr;
    QCheckBox* casillaBitacora_ = nullptr;
    QLabel* tituloResultado_ = nullptr;
    VistaGantt* vistaGantt_ = nullptr;
    QTableWidget* tablaResultado_ = nullptr;
    QLabel* resumen_ = nullptr;
    QPlainTextEdit* bitacora_ = nullptr;

    // Pestaña 3: comparar.
    QComboBox* comboMetrica_ = nullptr;
    QTableWidget* tablaComparacion_ = nullptr;
    VistaBarras* vistaBarras_ = nullptr;
    QLabel* conclusion_ = nullptr;
    std::vector<FilaComparacion> ultimaComparacion_;
};
