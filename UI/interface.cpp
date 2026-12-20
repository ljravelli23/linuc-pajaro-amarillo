/**
 * @file interface.cpp
 * @brief Ventana principal de la interfaz gráfica (Qt 6): cargar, simular y comparar.
 * @author Alfredo Gruber y Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "UI/interface.h"

#include <algorithm>
#include <exception>
#include <map>

#include <QAbstractItemView>
#include <QAction>
#include <QCheckBox>
#include <QComboBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFont>
#include <QFontDatabase>
#include <QFrame>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QItemSelectionModel>
#include <QKeySequence>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QModelIndex>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QSignalBlocker>
#include <QSpinBox>
#include <QStatusBar>
#include <QStringList>
#include <QTabWidget>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QTextBrowser>
#include <QVBoxLayout>

#include "Core/scheduler.h"
#include "UI/results_display.h"
#include "Utils/file_handler.h"
#include "Utils/process_generator.h"

namespace {

// Cuántos errores se muestran a la vez, para que el aviso quepa en la pantalla.
constexpr int kErroresVisibles = 15;

// Pone una pestaña dentro de un área con desplazamiento, por si la pantalla es chica.
QWidget* conDesplazamiento(QWidget* contenido) {
    auto* area = new QScrollArea;
    area->setWidgetResizable(true);
    area->setFrameShape(QFrame::NoFrame);
    area->setWidget(contenido);
    return area;
}

// Una tabla de resultados: solo se lee, con filas de colores alternos.
void prepararTablaDeResultados(QTableWidget* tabla) {
    tabla->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabla->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabla->setAlternatingRowColors(true);
    tabla->verticalHeader()->setVisible(false);
}

// Una celda de la tabla de procesos. Los números van a la derecha.
QTableWidgetItem* celdaEditable(const QString& texto, bool esNumero) {
    auto* item = new QTableWidgetItem(texto);
    if (esNumero) item->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    return item;
}

const char* const kAyuda = R"(
<h2>LinUC Pájaro Amarillo · Simulador de planificación de CPU</h2>

<h3>Cómo se usa</h3>
<ol>
  <li><b>Procesos:</b> abre un archivo CSV, carga el Conjunto 1, 2 o 3, el ejemplo de clase o
      procesos aleatorios (la misma semilla da los mismos procesos). También puedes agregar, editar
      con doble clic, borrar y guardar procesos en CSV.</li>
  <li><b>Simular un algoritmo:</b> elige el algoritmo (en Round Robin, el quantum) y pulsa
      «Simular». Se ven el diagrama de Gantt, la tabla por proceso, el resumen y la bitácora, y
      puedes exportar los resultados a CSV.</li>
  <li><b>Comparar todos:</b> corre las 8 configuraciones con los mismos procesos y muestra la
      tabla, las barras y la conclusión del mejor algoritmo, con opción de exportar a CSV.</li>
</ol>

<h3>Formato del archivo CSV</h3>
<p>Encabezado: <code>id,llegada,rafaga,prioridad</code>. También se aceptan separador
<code>;</code> (como guarda Excel en español), saltos de línea de Windows, BOM de UTF-8, espacios
alrededor de los valores y líneas vacías. Si el archivo tiene errores, se muestran todos con su
número de línea y se conservan los procesos que ya estaban cargados.</p>

<h3>Reglas de la simulación</h3>
<ul>
  <li>Una sola CPU, tiempos enteros y cambio de contexto de costo 0.</li>
  <li>Un proceso que llega en el instante <i>t</i> puede usar la CPU desde <i>t</i>.</li>
  <li><b>Desempate:</b> gana el que llegó antes; si llegaron juntos, el de menor ID (P2 antes que P10).</li>
  <li><b>FCFS:</b> por orden de llegada, sin interrupciones.</li>
  <li><b>SJF (no apropiativo):</b> cuando la CPU se libera, entra el de menor ráfaga.</li>
  <li><b>SRTF (SJF expropiativo):</b> el que llega desaloja solo si su ráfaga es
      <i>estrictamente menor</i> que lo que le queda al de la CPU.</li>
  <li><b>Round Robin:</b> cola FIFO y hasta <i>q</i> unidades seguidas. Si al vencer el quantum
      llega otro, el que llega entra primero a la cola. Si la cola está vacía, sigue con un
      quantum nuevo.</li>
  <li><b>Prioridades:</b> el número menor es la prioridad más alta. Con desalojo, el que llega
      desaloja solo si su prioridad es <i>estrictamente</i> mejor.</li>
</ul>

<h3>Métricas</h3>
<ul>
  <li><b>TF:</b> instante en que termina el proceso.</li>
  <li><b>TTR (retorno)</b> = TF − llegada.</li>
  <li><b>TE (espera)</b> = TTR − ráfaga.</li>
  <li><b>TR (respuesta)</b> = primera vez en la CPU − llegada.</li>
  <li><b>Tiempo total:</b> el último TF, contado desde t = 0.</li>
  <li><b>Throughput</b> = procesos terminados ÷ tiempo total.</li>
  <li><b>Uso de CPU</b> = tiempo con la CPU ocupada ÷ tiempo total × 100.</li>
  <li>Todo se muestra con 2 decimales.</li>
</ul>

<h3>Mejor algoritmo</h3>
<p>Es el de menor tiempo de espera promedio. Si hay empate, la conclusión nombra a todos los empatados.</p>
)";

}  // namespace

// ---------------------------------------------------------------------------
// Ventana

/**
 * Arma la ventana con sus cuatro pestañas, el menú Archivo y la barra de estado.
 */
VentanaPrincipal::VentanaPrincipal(QWidget* padre) : QMainWindow(padre) {
    setWindowTitle("LinUC Pájaro Amarillo · Simulador de planificación de CPU");
    resize(1100, 760);

    pestanas_ = new QTabWidget(this);
    pestanas_->addTab(conDesplazamiento(pestanaProcesos()), "1. Procesos");
    pestanas_->addTab(conDesplazamiento(pestanaSimular()), "2. Simular un algoritmo");
    pestanas_->addTab(conDesplazamiento(pestanaComparar()), "3. Comparar todos");
    pestanas_->addTab(pestanaAyuda(), "Ayuda");
    setCentralWidget(pestanas_);

    QMenu* archivo = menuBar()->addMenu("&Archivo");
    QAction* abrir = archivo->addAction("&Abrir CSV…");
    abrir->setShortcut(QKeySequence::Open);
    QAction* guardar = archivo->addAction("&Guardar procesos como CSV…");
    guardar->setShortcut(QKeySequence::Save);
    archivo->addSeparator();
    QAction* exportarSim = archivo->addAction("Exportar &simulación a CSV…");
    QAction* exportarComp = archivo->addAction("Exportar &comparación a CSV…");
    archivo->addSeparator();
    QAction* salir = archivo->addAction("&Salir");
    salir->setShortcut(QKeySequence::Quit);
    connect(abrir, &QAction::triggered, this, [this] { abrirCSV(); });
    connect(guardar, &QAction::triggered, this, [this] { guardarProcesosCSV(); });
    connect(exportarSim, &QAction::triggered, this, [this] { exportarSimulacionCSV(); });
    connect(exportarComp, &QAction::triggered, this, [this] { exportarComparacionCSV(); });
    connect(salir, &QAction::triggered, this, [this] { close(); });

    actualizarCargados();
    statusBar()->showMessage("Listo.");
}

/**
 * Pone los procesos en la tabla sin marcar la tabla como «editada a mano».
 */
void VentanaPrincipal::cargarProcesos(const std::vector<Proceso>& procesos, const QString& origen) {
    {
        const QSignalBlocker bloqueo(tablaProcesos_);
        tablaProcesos_->setRowCount(0);
        for (const Proceso& p : procesos) {
            agregarFila(QString::fromStdString(p.id), p.llegada, p.rafaga, p.prioridad);
        }
    }
    origen_ = origen;
    actualizarCargados();
    statusBar()->showMessage("Se cargaron " + QString::number(procesos.size()) + " procesos (" + origen + ").");
}

/**
 * Lee y valida un CSV. Si hay errores, conserva los procesos que ya estaban
 * cargados y muestra todos los errores con su número de línea.
 */
bool VentanaPrincipal::cargarArchivoCSV(const QString& rutaArchivo, bool mostrarError) {
    const ResultadoCarga res = cargarCSV(rutaArchivo.toStdString());
    if (!res.ok()) {
        QStringList mensajes;
        const int limite = std::min<int>(static_cast<int>(res.errores.size()), kErroresVisibles);
        for (int i = 0; i < limite; ++i) {
            mensajes << QString::fromStdString(res.errores[i].mensaje);
        }
        if (static_cast<int>(res.errores.size()) > kErroresVisibles) {
            mensajes << QString("… y %1 errores más.")
                            .arg(static_cast<int>(res.errores.size()) - kErroresVisibles);
        }
        statusBar()->showMessage("No se cargó el archivo CSV: se conservaron los procesos actuales.");
        if (mostrarError) {
            QMessageBox::warning(
                this, "Error al cargar el CSV",
                "No se cargó ningún proceso. Se conservan los que ya estaban en la tabla.\n\n" +
                    mensajes.join(QChar('\n')));
        }
        return false;
    }

    const QString nombre = QFileInfo(rutaArchivo).fileName();
    cargarProcesos(res.procesos, nombre.isEmpty() ? rutaArchivo : nombre);
    return true;
}

/** Abre el diálogo para elegir un archivo CSV y cargarlo en la tabla. */
void VentanaPrincipal::abrirCSV() {
    const QString rutaArchivo = QFileDialog::getOpenFileName(
        this, "Abrir archivo CSV de procesos", QString(),
        "Archivos CSV (*.csv);;Todos los archivos (*)");
    if (rutaArchivo.isEmpty()) return;
    cargarArchivoCSV(rutaArchivo, true);
}

/** Valida la tabla actual y la guarda en un archivo CSV. */
void VentanaPrincipal::guardarProcesosCSV() {
    std::vector<Proceso> procesos;
    if (!leerProcesos(procesos)) return;

    const QString rutaArchivo = QFileDialog::getSaveFileName(
        this, "Guardar procesos como CSV", "procesos.csv",
        "Archivos CSV (*.csv);;Todos los archivos (*)");
    if (rutaArchivo.isEmpty()) return;

    std::string error;
    if (!guardarCSV(rutaArchivo.toStdString(), procesos, &error)) {
        QMessageBox::warning(this, "No se pudo guardar", QString::fromStdString(error));
        return;
    }
    const QString nombre = QFileInfo(rutaArchivo).fileName();
    statusBar()->showMessage("Procesos guardados en " + (nombre.isEmpty() ? rutaArchivo : nombre) + ".");
}

// ---------------------------------------------------------------------------
// Pestaña 1: procesos

/**
 * Arma la pestaña de procesos: los botones de carga, la tabla editable y los
 * botones para agregar, borrar, vaciar y guardar.
 */
QWidget* VentanaPrincipal::pestanaProcesos() {
    auto* pagina = new QWidget;
    auto* capa = new QVBoxLayout(pagina);

    auto* grupoCargar = new QGroupBox("Cargar procesos");
    auto* capaGrupo = new QVBoxLayout(grupoCargar);

    auto* filaPredefinidos = new QHBoxLayout;
    comboConjunto_ = new QComboBox;
    comboConjunto_->addItem("Conjunto 1 (enunciado)", 1);
    comboConjunto_->addItem("Conjunto 2 (enunciado)", 2);
    comboConjunto_->addItem("Conjunto 3 (nuestro)", 3);
    comboConjunto_->addItem("Ejemplo de clase", 0);
    auto* botonCargar = new QPushButton("Cargar");
    auto* botonAbrirCSV = new QPushButton("Abrir CSV…");
    filaPredefinidos->addWidget(new QLabel("Conjunto:"));
    filaPredefinidos->addWidget(comboConjunto_);
    filaPredefinidos->addWidget(botonCargar);
    filaPredefinidos->addSpacing(24);
    filaPredefinidos->addWidget(botonAbrirCSV);
    filaPredefinidos->addStretch();
    capaGrupo->addLayout(filaPredefinidos);

    auto* filaAleatorios = new QHBoxLayout;
    spinCantidad_ = new QSpinBox;
    spinCantidad_->setRange(1, 50);
    spinCantidad_->setValue(5);
    spinSemilla_ = new QSpinBox;
    spinSemilla_->setRange(0, 999999);
    spinSemilla_->setValue(42);
    auto* botonAleatorios = new QPushButton("Generar aleatorios");
    filaAleatorios->addWidget(new QLabel("Aleatorios:"));
    filaAleatorios->addWidget(spinCantidad_);
    filaAleatorios->addWidget(new QLabel("procesos, semilla"));
    filaAleatorios->addWidget(spinSemilla_);
    filaAleatorios->addWidget(botonAleatorios);
    filaAleatorios->addStretch();
    capaGrupo->addLayout(filaAleatorios);
    capa->addWidget(grupoCargar);

    etiquetaCargados_ = new QLabel;
    QFont negrita = etiquetaCargados_->font();
    negrita.setBold(true);
    etiquetaCargados_->setFont(negrita);
    capa->addWidget(etiquetaCargados_);

    tablaProcesos_ = new QTableWidget(0, 4);
    tablaProcesos_->setHorizontalHeaderLabels({"ID", "Llegada", "Ráfaga", "Prioridad"});
    tablaProcesos_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tablaProcesos_->setSelectionBehavior(QAbstractItemView::SelectRows);
    tablaProcesos_->setAlternatingRowColors(true);
    tablaProcesos_->setMinimumHeight(240);
    capa->addWidget(tablaProcesos_, 1);

    auto* capaBotones = new QHBoxLayout;
    auto* botonAgregar = new QPushButton("Agregar proceso");
    auto* botonBorrar = new QPushButton("Borrar seleccionados");
    auto* botonVaciar = new QPushButton("Vaciar");
    auto* botonGuardarCSV = new QPushButton("Guardar CSV…");
    capaBotones->addWidget(botonAgregar);
    capaBotones->addWidget(botonBorrar);
    capaBotones->addWidget(botonVaciar);
    capaBotones->addStretch();
    capaBotones->addWidget(botonGuardarCSV);
    capa->addLayout(capaBotones);

    auto* nota = new QLabel(
        "Haz doble clic en una celda para editarla. La llegada y la prioridad son enteros desde 0, "
        "y la ráfaga, un entero desde 1. La prioridad menor es la más alta. "
        "También puedes abrir un CSV con encabezado id,llegada,rafaga,prioridad.");
    nota->setWordWrap(true);
    capa->addWidget(nota);

    connect(botonCargar, &QPushButton::clicked, this, [this] { cargarPredefinido(); });
    connect(botonAbrirCSV, &QPushButton::clicked, this, [this] { abrirCSV(); });
    connect(botonAleatorios, &QPushButton::clicked, this, [this] { crearAleatorios(); });
    connect(botonAgregar, &QPushButton::clicked, this, [this] { agregarProceso(); });
    connect(botonBorrar, &QPushButton::clicked, this, [this] { borrarSeleccionados(); });
    connect(botonVaciar, &QPushButton::clicked, this, [this] { vaciarProcesos(); });
    connect(botonGuardarCSV, &QPushButton::clicked, this, [this] { guardarProcesosCSV(); });
    connect(tablaProcesos_, &QTableWidget::itemChanged, this, [this] {
        origen_ = "editados a mano";
        actualizarCargados();
    });
    return pagina;
}

/** Carga el conjunto elegido en la lista (1, 2, 3 o el ejemplo de clase). */
void VentanaPrincipal::cargarPredefinido() {
    const int numero = comboConjunto_->currentData().toInt();
    if (numero == 0) {
        cargarProcesos(ejemploDeClase(), "ejemplo de clase");
    } else {
        cargarProcesos(conjuntoPredefinido(numero), QString("conjunto %1").arg(numero));
    }
}

/** Genera procesos al azar. La misma semilla da los mismos procesos. */
void VentanaPrincipal::crearAleatorios() {
    const int cantidad = spinCantidad_->value();
    const int semilla = spinSemilla_->value();
    try {
        cargarProcesos(generarAleatorios(cantidad, static_cast<unsigned int>(semilla)),
                       QString("%1 aleatorios, semilla %2").arg(cantidad).arg(semilla));
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "No se pudieron generar", QString::fromStdString(e.what()));
    }
}

/** Agrega una fila con el siguiente ID libre (P5, P6…), llegada 0, ráfaga 1 y prioridad 0. */
void VentanaPrincipal::agregarProceso() {
    int numero = tablaProcesos_->rowCount() + 1;
    auto ocupado = [this](const QString& id) {
        for (int f = 0; f < tablaProcesos_->rowCount(); ++f) {
            const QTableWidgetItem* item = tablaProcesos_->item(f, 0);
            if (item != nullptr && item->text().trimmed() == id) return true;
        }
        return false;
    };
    while (ocupado(QString("P%1").arg(numero))) ++numero;

    agregarFila(QString("P%1").arg(numero), 0, 1, 0);
    const int fila = tablaProcesos_->rowCount() - 1;
    tablaProcesos_->scrollToItem(tablaProcesos_->item(fila, 0));
    tablaProcesos_->setCurrentCell(fila, 1);
}

/** Borra las filas seleccionadas. */
void VentanaPrincipal::borrarSeleccionados() {
    std::vector<int> filas;
    for (const QModelIndex& indice : tablaProcesos_->selectionModel()->selectedRows()) {
        filas.push_back(indice.row());
    }
    if (filas.empty()) {
        statusBar()->showMessage("Selecciona las filas que quieres borrar.");
        return;
    }
    // De abajo hacia arriba, para que los números de fila no cambien al borrar.
    std::sort(filas.rbegin(), filas.rend());
    for (int f : filas) tablaProcesos_->removeRow(f);
    origen_ = "editados a mano";
    actualizarCargados();
}

/** Deja la lista vacía. */
void VentanaPrincipal::vaciarProcesos() {
    tablaProcesos_->setRowCount(0);
    origen_.clear();
    actualizarCargados();
}

void VentanaPrincipal::agregarFila(const QString& id, int llegada, int rafaga, int prioridad) {
    const int fila = tablaProcesos_->rowCount();
    tablaProcesos_->insertRow(fila);
    tablaProcesos_->setItem(fila, 0, celdaEditable(id, false));
    tablaProcesos_->setItem(fila, 1, celdaEditable(QString::number(llegada), true));
    tablaProcesos_->setItem(fila, 2, celdaEditable(QString::number(rafaga), true));
    tablaProcesos_->setItem(fila, 3, celdaEditable(QString::number(prioridad), true));
}

/** «Procesos cargados: 4 (ejemplo de clase)». */
void VentanaPrincipal::actualizarCargados() {
    const int n = tablaProcesos_->rowCount();
    if (n == 0) {
        etiquetaCargados_->setText("No hay procesos cargados.");
    } else if (origen_.isEmpty()) {
        etiquetaCargados_->setText(QString("Procesos cargados: %1").arg(n));
    } else {
        etiquetaCargados_->setText(QString("Procesos cargados: %1 (%2)").arg(n).arg(origen_));
    }
}

/**
 * Lee la tabla y revisa cada valor con las reglas del CSV: ID presente y sin
 * repetir, llegada y prioridad enteras desde 0, y ráfaga entera desde 1.
 * Si hay errores, los muestra todos con su número de fila y no devuelve nada.
 * @return true si todos los procesos están bien.
 */
bool VentanaPrincipal::leerProcesos(std::vector<Proceso>& procesos) {
    procesos.clear();
    QStringList errores;
    std::map<QString, int> filaDelId;

    const int filas = tablaProcesos_->rowCount();
    if (filas == 0) {
        errores << "No hay procesos: abre un CSV, carga un conjunto, genera procesos aleatorios "
                   "o agrega procesos en la pestaña 1.";
    }

    auto texto = [this](int f, int c) {
        const QTableWidgetItem* item = tablaProcesos_->item(f, c);
        return item != nullptr ? item->text().trimmed() : QString();
    };

    for (int f = 0; f < filas; ++f) {
        const QString fila = QString::number(f + 1);
        const QString id = texto(f, 0);
        if (id.isEmpty()) {
            errores << QString("Fila %1: falta el ID del proceso.").arg(fila);
        } else if (filaDelId.count(id) > 0) {
            errores << QString("Fila %1: el ID %2 está repetido (ya está en la fila %3).")
                           .arg(fila, id, QString::number(filaDelId[id]));
        } else {
            filaDelId[id] = f + 1;
        }
        const QString nombre = id.isEmpty() ? QString("este proceso") : id;

        // Lee un entero de la columna y revisa que no sea menor que el mínimo.
        auto leer = [&](int columna, const QString& campo, int minimo, const QString& regla, int& destino) {
            const QString valor = texto(f, columna);
            if (valor.isEmpty()) {
                errores << QString("Fila %1: falta %2 de %3.").arg(fila, campo, nombre);
                return;
            }
            bool esEntero = false;
            const int numero = valor.toInt(&esEntero);
            if (!esEntero) {
                errores << QString("Fila %1: %2 de %3 debe ser un número entero (llegó «%4»).")
                               .arg(fila, campo, nombre, valor);
            } else if (numero < minimo) {
                errores << QString("Fila %1: %2 de %3 %4.").arg(fila, campo, nombre, regla);
            } else {
                destino = numero;
            }
        };

        Proceso p;
        p.id = id.toStdString();
        leer(1, "la llegada", 0, "no puede ser negativa", p.llegada);
        leer(2, "la ráfaga", 1, "debe ser mayor que 0", p.rafaga);
        leer(3, "la prioridad", 0, "no puede ser negativa", p.prioridad);
        procesos.push_back(p);
    }

    if (errores.isEmpty()) return true;

    procesos.clear();
    QStringList visibles = errores.mid(0, kErroresVisibles);
    if (errores.size() > kErroresVisibles) {
        visibles << QString("… y %1 errores más.").arg(errores.size() - kErroresVisibles);
    }
    QMessageBox::warning(this, "Hay datos que corregir",
                         "Corrige estos datos en la pestaña 1 y vuelve a intentarlo:\n\n" + visibles.join(QChar('\n')));
    return false;
}

// ---------------------------------------------------------------------------
// Pestaña 2: simular un algoritmo

/**
 * Arma la pestaña de simulación: el algoritmo, el quantum, el Gantt, la tabla
 * por proceso, el resumen y la bitácora.
 */
QWidget* VentanaPrincipal::pestanaSimular() {
    auto* pagina = new QWidget;
    auto* capa = new QVBoxLayout(pagina);

    auto* controles = new QHBoxLayout;
    comboAlgoritmo_ = new QComboBox;
    comboAlgoritmo_->addItem("FCFS", static_cast<int>(Algoritmo::FCFS));
    comboAlgoritmo_->addItem("SJF (no apropiativo)", static_cast<int>(Algoritmo::SJF));
    comboAlgoritmo_->addItem("SRTF (SJF expropiativo)", static_cast<int>(Algoritmo::SRTF));
    comboAlgoritmo_->addItem("Round Robin", static_cast<int>(Algoritmo::RoundRobin));
    comboAlgoritmo_->addItem("Prioridades sin desalojo", static_cast<int>(Algoritmo::PrioridadSinDesalojo));
    comboAlgoritmo_->addItem("Prioridades con desalojo", static_cast<int>(Algoritmo::PrioridadConDesalojo));
    etiquetaQuantum_ = new QLabel("Quantum:");
    spinQuantum_ = new QSpinBox;
    spinQuantum_->setRange(1, 1000);
    spinQuantum_->setValue(2);
    spinQuantum_->setToolTip("Solo para Round Robin: 2, 4, 6 u otro.");
    casillaBitacora_ = new QCheckBox("Mostrar la bitácora");
    casillaBitacora_->setChecked(true);
    auto* botonSimular = new QPushButton("Simular");
    botonExportarSimulacion_ = new QPushButton("Exportar CSV…");
    botonExportarSimulacion_->setEnabled(false);

    controles->addWidget(new QLabel("Algoritmo:"));
    controles->addWidget(comboAlgoritmo_);
    controles->addSpacing(16);
    controles->addWidget(etiquetaQuantum_);
    controles->addWidget(spinQuantum_);
    controles->addSpacing(16);
    controles->addWidget(casillaBitacora_);
    controles->addStretch();
    controles->addWidget(botonExportarSimulacion_);
    controles->addWidget(botonSimular);
    capa->addLayout(controles);

    tituloResultado_ = new QLabel("Elige un algoritmo y pulsa «Simular». Se usan los procesos de la pestaña 1.");
    tituloResultado_->setTextFormat(Qt::RichText);
    capa->addWidget(tituloResultado_);

    vistaGantt_ = new VistaGantt;
    auto* areaGantt = new QScrollArea;
    areaGantt->setWidgetResizable(true);
    areaGantt->setWidget(vistaGantt_);
    areaGantt->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    areaGantt->setFixedHeight(vistaGantt_->minimumSizeHint().height() + 28);
    capa->addWidget(areaGantt);

    tablaResultado_ = new QTableWidget;
    prepararTablaDeResultados(tablaResultado_);
    tablaResultado_->setMinimumHeight(200);
    capa->addWidget(tablaResultado_, 2);

    resumen_ = new QLabel;
    resumen_->setTextFormat(Qt::RichText);
    resumen_->setWordWrap(true);
    capa->addWidget(resumen_);

    bitacora_ = new QPlainTextEdit;
    bitacora_->setReadOnly(true);
    bitacora_->setFont(QFontDatabase::systemFont(QFontDatabase::FixedFont));
    bitacora_->setMinimumHeight(160);
    capa->addWidget(bitacora_, 1);

    connect(comboAlgoritmo_, &QComboBox::currentIndexChanged, this, [this] { cambiarAlgoritmo(); });
    connect(casillaBitacora_, &QCheckBox::toggled, bitacora_, &QWidget::setVisible);
    connect(botonSimular, &QPushButton::clicked, this, [this] { simular(); });
    connect(botonExportarSimulacion_, &QPushButton::clicked, this, [this] { exportarSimulacionCSV(); });
    cambiarAlgoritmo();
    return pagina;
}

/** El quantum solo se puede cambiar con Round Robin. */
void VentanaPrincipal::cambiarAlgoritmo() {
    const bool esRoundRobin =
        comboAlgoritmo_->currentData().toInt() == static_cast<int>(Algoritmo::RoundRobin);
    etiquetaQuantum_->setEnabled(esRoundRobin);
    spinQuantum_->setEnabled(esRoundRobin);
}

/**
 * Simula el algoritmo elegido con los procesos de la pestaña 1 y muestra el
 * Gantt, la tabla, el resumen y la bitácora.
 */
void VentanaPrincipal::simular() {
    std::vector<Proceso> procesos;
    if (!leerProcesos(procesos)) return;

    const auto algoritmo = static_cast<Algoritmo>(comboAlgoritmo_->currentData().toInt());
    try {
        const ResultadoSimulacion r = crearPlanificador(algoritmo, spinQuantum_->value())->simular(procesos);
        const std::vector<MetricasProceso> filas = calcularPorProceso(r);
        const MetricasSistema s = calcularSistema(r);

        const QString nombre = QString::fromStdString(r.algoritmo);
        tituloResultado_->setText("<b>" + nombre.toHtmlEscaped() + "</b> · " + QString::number(s.n) +
                                  " procesos · tiempo total " + QString::number(r.tiempoTotal) +
                                  " u.t. · CPU ociosa " + QString::number(r.tiempoOcioso) + " u.t.");
        vistaGantt_->mostrarGantt(r);
        mostrarTablaProcesos(tablaResultado_, filas, s);
        mostrarResumen(resumen_, s);
        mostrarBitacora(bitacora_, r);
        ultimoResultado_ = r;
        hayResultado_ = true;
        botonExportarSimulacion_->setEnabled(true);
        statusBar()->showMessage("Simulación lista: " + nombre + ".");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "No se pudo simular", QString::fromStdString(e.what()));
    }
}

/** Exporta a CSV el último resultado de simulación. */
void VentanaPrincipal::exportarSimulacionCSV() {
    if (!hayResultado_) {
        QMessageBox::information(this, "Sin resultados",
                                 "Primero ejecuta una simulación en la pestaña 2.");
        return;
    }
    const QString rutaArchivo = QFileDialog::getSaveFileName(
        this, "Exportar resultados de simulación", "simulacion.csv",
        "Archivos CSV (*.csv);;Todos los archivos (*)");
    if (rutaArchivo.isEmpty()) return;

    std::string error;
    if (!exportarResultados(rutaArchivo.toStdString(), ultimoResultado_, &error)) {
        QMessageBox::warning(this, "No se pudo exportar", QString::fromStdString(error));
        return;
    }
    const QString nombre = QFileInfo(rutaArchivo).fileName();
    statusBar()->showMessage("Simulación exportada en " + (nombre.isEmpty() ? rutaArchivo : nombre) + ".");
}

// ---------------------------------------------------------------------------
// Pestaña 3: comparar todos

/**
 * Arma la pestaña de comparación: la tabla de las 8 configuraciones, las
 * barras y la conclusión.
 */
QWidget* VentanaPrincipal::pestanaComparar() {
    auto* pagina = new QWidget;
    auto* capa = new QVBoxLayout(pagina);

    auto* controles = new QHBoxLayout;
    auto* explicacion = new QLabel(
        "Con los procesos de la pestaña 1 corre FCFS, SJF, SRTF, Round Robin con q=2, q=4 y q=6, "
        "y Prioridades sin y con desalojo.");
    explicacion->setWordWrap(true);
    auto* botonComparar = new QPushButton("Comparar los 8");
    botonExportarComparacion_ = new QPushButton("Exportar CSV…");
    botonExportarComparacion_->setEnabled(false);
    controles->addWidget(explicacion, 1);
    controles->addWidget(botonExportarComparacion_);
    controles->addWidget(botonComparar);
    capa->addLayout(controles);

    tablaComparacion_ = new QTableWidget;
    prepararTablaDeResultados(tablaComparacion_);
    tablaComparacion_->setMinimumHeight(120);
    capa->addWidget(tablaComparacion_);

    auto* capaMetrica = new QHBoxLayout;
    comboMetrica_ = new QComboBox;
    comboMetrica_->addItem("Tiempo de espera promedio", static_cast<int>(MetricaBarras::Espera));
    comboMetrica_->addItem("Tiempo de retorno promedio", static_cast<int>(MetricaBarras::Retorno));
    comboMetrica_->addItem("Tiempo de respuesta promedio", static_cast<int>(MetricaBarras::Respuesta));
    capaMetrica->addWidget(new QLabel("Barras de:"));
    capaMetrica->addWidget(comboMetrica_);
    capaMetrica->addStretch();
    capa->addLayout(capaMetrica);

    vistaBarras_ = new VistaBarras;
    capa->addWidget(vistaBarras_);

    conclusion_ = new QLabel;
    conclusion_->setTextFormat(Qt::RichText);
    conclusion_->setWordWrap(true);
    QFont grande = conclusion_->font();
    if (grande.pointSizeF() > 0) grande.setPointSizeF(grande.pointSizeF() * 1.15);
    conclusion_->setFont(grande);
    capa->addWidget(conclusion_);
    capa->addStretch();

    connect(botonComparar, &QPushButton::clicked, this, [this] { comparar(); });
    connect(botonExportarComparacion_, &QPushButton::clicked, this, [this] { exportarComparacionCSV(); });
    connect(comboMetrica_, &QComboBox::currentIndexChanged, this, [this] { redibujarBarras(); });
    return pagina;
}

/**
 * Corre las 8 configuraciones y muestra la tabla, las barras y la conclusión.
 */
void VentanaPrincipal::comparar() {
    std::vector<Proceso> procesos;
    if (!leerProcesos(procesos)) return;

    try {
        ultimaComparacion_ = compararTodos(procesos);
        const Conclusion c = elegirMejor(ultimaComparacion_);
        mostrarComparacion(tablaComparacion_, ultimaComparacion_, c);
        redibujarBarras();
        mostrarConclusion(conclusion_, c);
        botonExportarComparacion_->setEnabled(!ultimaComparacion_.empty());
        statusBar()->showMessage("Comparación lista.");
    } catch (const std::exception& e) {
        QMessageBox::warning(this, "No se pudo comparar", QString::fromStdString(e.what()));
    }
}

/** Exporta a CSV la última tabla comparativa y su conclusión. */
void VentanaPrincipal::exportarComparacionCSV() {
    if (ultimaComparacion_.empty()) {
        QMessageBox::information(this, "Sin comparación",
                                 "Primero pulsa «Comparar los 8» en la pestaña 3.");
        return;
    }
    const QString rutaArchivo = QFileDialog::getSaveFileName(
        this, "Exportar comparación", "comparacion.csv",
        "Archivos CSV (*.csv);;Todos los archivos (*)");
    if (rutaArchivo.isEmpty()) return;

    std::string error;
    if (!exportarComparacion(rutaArchivo.toStdString(), ultimaComparacion_,
                             elegirMejor(ultimaComparacion_), &error)) {
        QMessageBox::warning(this, "No se pudo exportar", QString::fromStdString(error));
        return;
    }
    const QString nombre = QFileInfo(rutaArchivo).fileName();
    statusBar()->showMessage("Comparación exportada en " + (nombre.isEmpty() ? rutaArchivo : nombre) + ".");
}

/** Vuelve a dibujar las barras con la métrica elegida. */
void VentanaPrincipal::redibujarBarras() {
    vistaBarras_->mostrarBarras(ultimaComparacion_,
                                static_cast<MetricaBarras>(comboMetrica_->currentData().toInt()));
}

// ---------------------------------------------------------------------------
// Pestaña 4: ayuda

/** Las reglas, las fórmulas y cómo se usa el programa. */
QWidget* VentanaPrincipal::pestanaAyuda() {
    auto* texto = new QTextBrowser;
    texto->setHtml(QString::fromUtf8(kAyuda));
    return texto;
}
