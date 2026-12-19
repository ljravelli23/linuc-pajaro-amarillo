/**
 * @file results_display.cpp
 * @brief Bitácora, tablas, Gantt, barras y colores, en la interfaz gráfica (Qt 6).
 * @author Alfredo Gruber
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "UI/results_display.h"

#include <algorithm>
#include <cctype>
#include <cstddef>

#include <QBrush>
#include <QFont>
#include <QFontMetrics>
#include <QHeaderView>
#include <QLabel>
#include <QPainter>
#include <QPen>
#include <QPlainTextEdit>
#include <QRectF>
#include <QStringList>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QVariant>

namespace {

// Medidas del Gantt, en píxeles.
constexpr int kMargen = 14;
constexpr int kArribaGantt = 8;
constexpr int kAltoBloque = 46;
constexpr int kPixelesMinimosPorUnidad = 12;

// Medidas de las barras, en píxeles.
constexpr int kAltoBarra = 26;
constexpr int kSeparacionBarras = 6;

// Fondo de las filas del mejor algoritmo.
const QColor kVerdeClaro(0xdc, 0xfc, 0xe7);

// El número con 2 decimales, como QString.
QString dos(double valor) {
    return QString::fromStdString(conDosDecimales(valor));
}

// Una celda que no se edita: los números van a la derecha y el texto a la izquierda.
QTableWidgetItem* celda(const QString& texto, bool esNumero) {
    auto* item = new QTableWidgetItem(texto);
    item->setTextAlignment(esNumero ? (Qt::AlignRight | Qt::AlignVCenter)
                                    : (Qt::AlignLeft | Qt::AlignVCenter));
    item->setFlags(Qt::ItemIsEnabled | Qt::ItemIsSelectable);
    return item;
}

void ponerNegrita(QTableWidgetItem* item) {
    QFont f = item->font();
    f.setBold(true);
    item->setFont(f);
}

// Prepara las columnas de una tabla de resultados: la primera se ajusta al
// texto y las demás se reparten el ancho.
void prepararColumnas(QTableWidget* tabla, const QStringList& encabezados) {
    tabla->clear();
    tabla->setColumnCount(static_cast<int>(encabezados.size()));
    tabla->setHorizontalHeaderLabels(encabezados);
    tabla->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabla->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
}

// Alto para que se vean todas las filas sin barra de desplazamiento.
void ajustarAlto(QTableWidget* tabla) {
    const int alto = tabla->horizontalHeader()->sizeHint().height() +
                     tabla->rowCount() * tabla->verticalHeader()->defaultSectionSize() +
                     2 * tabla->frameWidth() + 4;
    tabla->setMinimumHeight(alto);
}

// El promedio que muestran las barras.
double valorDe(const MetricasSistema& m, MetricaBarras metrica) {
    switch (metrica) {
        case MetricaBarras::Espera:    return m.esperaPromedio;
        case MetricaBarras::Retorno:   return m.retornoPromedio;
        case MetricaBarras::Respuesta: return m.respuestaPromedio;
    }
    return m.esperaPromedio;
}

QString tituloDe(MetricaBarras metrica) {
    switch (metrica) {
        case MetricaBarras::Espera:    return "Tiempo de espera promedio (menor es mejor)";
        case MetricaBarras::Retorno:   return "Tiempo de retorno promedio (menor es mejor)";
        case MetricaBarras::Respuesta: return "Tiempo de respuesta promedio (menor es mejor)";
    }
    return QString();
}

}  // namespace

/**
 * Doce colores que se distinguen bien y que dejan leer el texto blanco.
 * El número del ID elige el color: P1 el primero, P2 el segundo, y así.
 */
QColor colorDeProceso(const std::string& id) {
    if (id.empty()) return QColor(0xd1, 0xd5, 0xdb);  // CPU ociosa
    static const QRgb paleta[] = {
        0x2563eb, 0xdc2626, 0x16a34a, 0x9333ea, 0xea580c, 0x0891b2,
        0xdb2777, 0x4d7c0f, 0x7c3aed, 0xb45309, 0x0f766e, 0xbe123c,
    };
    constexpr int kColores = static_cast<int>(sizeof(paleta) / sizeof(paleta[0]));

    int numero = 0;
    bool hayCifras = false;
    unsigned int mezcla = 0;
    for (char c : id) {
        if (std::isdigit(static_cast<unsigned char>(c)) != 0) {
            hayCifras = true;
            numero = (numero * 10 + (c - '0')) % (kColores * 100);
        }
        mezcla = mezcla * 31u + static_cast<unsigned char>(c);
    }
    const int indice = hayCifras ? ((numero - 1) % kColores + kColores) % kColores
                                 : static_cast<int>(mezcla % kColores);
    return QColor::fromRgb(paleta[indice]);
}

// ---------------------------------------------------------------------------
// Gantt

VistaGantt::VistaGantt(QWidget* padre) : QWidget(padre) {
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

/**
 * Guarda los bloques del Gantt y lo vuelve a dibujar.
 */
void VistaGantt::mostrarGantt(const ResultadoSimulacion& r) {
    bloques_ = r.gantt;
    tiempoTotal_ = r.tiempoTotal;
    updateGeometry();
    update();
}

QSize VistaGantt::sizeHint() const {
    return QSize(std::max(600, minimumSizeHint().width()), minimumSizeHint().height());
}

QSize VistaGantt::minimumSizeHint() const {
    const int alto = kArribaGantt + kAltoBloque + 6 + fontMetrics().height() + 8;
    const int ancho = std::min(tiempoTotal_ * kPixelesMinimosPorUnidad, 8000) + 2 * kMargen;
    return QSize(ancho, alto);
}

/**
 * Dibuja los bloques y los tiempos. Un tiempo se salta si queda encima del
 * anterior; el último siempre se dibuja.
 */
void VistaGantt::paintEvent(QPaintEvent* /*evento*/) {
    QPainter p(this);
    p.fillRect(rect(), palette().base());
    if (bloques_.empty() || tiempoTotal_ <= 0) {
        p.setPen(palette().color(QPalette::PlaceholderText));
        p.drawText(rect(), Qt::AlignCenter, "Simula un algoritmo para ver aquí su diagrama de Gantt.");
        return;
    }

    const QFontMetrics fm = fontMetrics();
    const double escala = (width() - 2.0 * kMargen) / tiempoTotal_;
    auto x = [&](int t) { return kMargen + t * escala; };

    // Bloques.
    for (const Bloque& b : bloques_) {
        const QRectF caja(x(b.desde), kArribaGantt, x(b.hasta) - x(b.desde), kAltoBloque);
        p.fillRect(caja, colorDeProceso(b.id));
        p.setPen(QPen(QColor(0x1f, 0x29, 0x37), 1));
        p.drawRect(caja);
        const QString texto = b.id.empty() ? QString("ociosa") : QString::fromStdString(b.id);
        if (fm.horizontalAdvance(texto) + 6 <= caja.width()) {
            p.setPen(b.id.empty() ? QColor(0x1f, 0x29, 0x37) : QColor(Qt::white));
            p.drawText(caja, Qt::AlignCenter, texto);
        }
    }

    // Tiempos debajo de cada frontera.
    std::vector<int> tiempos;
    for (const Bloque& b : bloques_) tiempos.push_back(b.desde);
    tiempos.push_back(tiempoTotal_);

    p.setPen(palette().color(QPalette::Text));
    const int yTexto = kArribaGantt + kAltoBloque + 4;
    const double separacionMinima = fm.horizontalAdvance("0000");
    double ultimaX = -1e9;
    for (std::size_t k = 0; k < tiempos.size(); ++k) {
        const bool esUltimo = k + 1 == tiempos.size();
        const double xt = x(tiempos[k]);
        const bool chocaConElUltimo = !esUltimo && x(tiempoTotal_) - xt < separacionMinima;
        if (!esUltimo && (xt - ultimaX < separacionMinima || chocaConElUltimo)) continue;
        const QString texto = QString::number(tiempos[k]);
        const double ancho = fm.horizontalAdvance(texto) + 4;
        p.drawText(QRectF(xt - ancho / 2, yTexto, ancho, fm.height()), Qt::AlignCenter, texto);
        ultimaX = xt;
    }
}

// ---------------------------------------------------------------------------
// Barras

VistaBarras::VistaBarras(QWidget* padre) : QWidget(padre) {
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
}

/**
 * Guarda las filas de la comparación y vuelve a dibujar las barras.
 */
void VistaBarras::mostrarBarras(const std::vector<FilaComparacion>& filas, MetricaBarras metrica) {
    filas_ = filas;
    metrica_ = metrica;
    updateGeometry();
    update();
}

QSize VistaBarras::sizeHint() const {
    return QSize(600, minimumSizeHint().height());
}

QSize VistaBarras::minimumSizeHint() const {
    const int filas = std::max<int>(1, static_cast<int>(filas_.size()));
    const int alto = fontMetrics().height() + 14 + filas * (kAltoBarra + kSeparacionBarras) + kMargen;
    return QSize(420, alto);
}

/**
 * Una barra por algoritmo, de largo proporcional a su promedio. Las de menor
 * valor van en verde. Los promedios iguales salen de sumas enteras iguales con
 * el mismo n, así que se pueden comparar con ==.
 */
void VistaBarras::paintEvent(QPaintEvent* /*evento*/) {
    QPainter p(this);
    p.fillRect(rect(), palette().base());
    if (filas_.empty()) {
        p.setPen(palette().color(QPalette::PlaceholderText));
        p.drawText(rect(), Qt::AlignCenter, "Compara los algoritmos para ver aquí las barras.");
        return;
    }

    const QFontMetrics fm = fontMetrics();
    QFont negrita = font();
    negrita.setBold(true);

    p.setPen(palette().color(QPalette::Text));
    p.setFont(negrita);
    p.drawText(QRect(kMargen, 4, width() - 2 * kMargen, fm.height() + 4),
               Qt::AlignLeft | Qt::AlignVCenter, tituloDe(metrica_));
    p.setFont(font());

    int anchoNombre = 0;
    double maximo = 0;
    double minimo = valorDe(filas_.front().m, metrica_);
    for (const FilaComparacion& f : filas_) {
        anchoNombre = std::max(anchoNombre, fm.horizontalAdvance(QString::fromStdString(f.algoritmo)));
        maximo = std::max(maximo, valorDe(f.m, metrica_));
        minimo = std::min(minimo, valorDe(f.m, metrica_));
    }

    const int arriba = fm.height() + 14;
    const int xBarra = kMargen + anchoNombre + 12;
    const int anchoEtiqueta = fm.horizontalAdvance("0000.00  ← menor") + 8;
    const double largoMaximo = std::max(40, width() - xBarra - anchoEtiqueta - kMargen);

    for (std::size_t k = 0; k < filas_.size(); ++k) {
        const FilaComparacion& f = filas_[k];
        const double valor = valorDe(f.m, metrica_);
        const bool esMenor = valor == minimo;
        const int y = arriba + static_cast<int>(k) * (kAltoBarra + kSeparacionBarras);

        p.setPen(palette().color(QPalette::Text));
        p.drawText(QRect(kMargen, y, anchoNombre, kAltoBarra), Qt::AlignLeft | Qt::AlignVCenter,
                   QString::fromStdString(f.algoritmo));

        double largo = maximo > 0 ? valor / maximo * largoMaximo : 0;
        if (valor > 0) largo = std::max(largo, 2.0);
        p.fillRect(QRectF(xBarra, y + 3, largo, kAltoBarra - 6),
                   esMenor ? QColor(0x16, 0xa3, 0x4a) : QColor(0x3b, 0x82, 0xf6));

        if (esMenor) p.setFont(negrita);
        p.drawText(QRectF(xBarra + largo + 6, y, anchoEtiqueta, kAltoBarra), Qt::AlignLeft | Qt::AlignVCenter,
                   dos(valor) + (esMenor ? "  ← menor" : ""));
        p.setFont(font());
    }
}

// ---------------------------------------------------------------------------
// Tablas y textos

/**
 * Escribe la bitácora con el formato de clase: «t=2  Llega P2, …».
 */
void mostrarBitacora(QPlainTextEdit* destino, const ResultadoSimulacion& r) {
    QStringList lineas;
    lineas << "Bitácora · " + QString::fromStdString(r.algoritmo);
    for (const Evento& e : r.bitacora) {
        lineas << QString("t=%1").arg(e.t).leftJustified(7) + QString::fromStdString(e.texto);
    }
    destino->setPlainText(lineas.join(QChar('\n')));
}

/**
 * Llena la tabla por proceso. El ID lleva el cuadrito con el color del Gantt.
 */
void mostrarTablaProcesos(QTableWidget* tabla, const std::vector<MetricasProceso>& filas,
                          const MetricasSistema& s) {
    prepararColumnas(tabla, {"Proceso", "Llegada", "Ráfaga", "Prioridad", "Inicio", "TF", "TTR", "TE", "TR"});
    tabla->setRowCount(static_cast<int>(filas.size()) + 1);

    int f = 0;
    for (const MetricasProceso& m : filas) {
        auto* id = celda(QString::fromStdString(m.id), false);
        id->setData(Qt::DecorationRole, QVariant::fromValue(colorDeProceso(m.id)));
        tabla->setItem(f, 0, id);
        const int valores[] = {m.llegada, m.rafaga, m.prioridad, m.inicio, m.fin, m.retorno, m.espera, m.respuesta};
        int columna = 1;
        for (int v : valores) tabla->setItem(f, columna++, celda(QString::number(v), true));
        ++f;
    }

    // Fila de promedios, en negrita.
    tabla->setItem(f, 0, celda("Promedio", false));
    for (int columna = 1; columna <= 5; ++columna) tabla->setItem(f, columna, celda("", true));
    tabla->setItem(f, 6, celda(dos(s.retornoPromedio), true));
    tabla->setItem(f, 7, celda(dos(s.esperaPromedio), true));
    tabla->setItem(f, 8, celda(dos(s.respuestaPromedio), true));
    for (int columna = 0; columna < tabla->columnCount(); ++columna) ponerNegrita(tabla->item(f, columna));
}

/**
 * Escribe los promedios, el throughput y el uso de CPU, con sus cuentas.
 */
void mostrarResumen(QLabel* destino, const MetricasSistema& s) {
    const QString total = QString::number(s.tiempoTotal);
    destino->setText(
        "<b>Promedios:</b> retorno (TTR) " + dos(s.retornoPromedio) +
        " · espera (TE) " + dos(s.esperaPromedio) +
        " · respuesta (TR) " + dos(s.respuestaPromedio) + " u.t.<br>"
        "<b>Throughput:</b> " + QString::number(s.n) + " procesos / " + total + " u.t. = " +
        dos(s.throughput) + " por u.t. (" + dos(s.throughput * 100.0) + " %)<br>"
        "<b>Uso de CPU:</b> " + QString::number(s.tiempoOcupado) + " / " + total + " u.t. = " +
        dos(s.usoCpu) + " %");
}

/**
 * Llena la tabla comparativa. Las filas de los mejores van en verde y dicen «mejor».
 */
void mostrarComparacion(QTableWidget* tabla, const std::vector<FilaComparacion>& filas,
                        const Conclusion& c) {
    prepararColumnas(tabla, {"Algoritmo", "TTR prom.", "TE prom.", "TR prom.", "Uso de CPU", "Throughput", ""});
    tabla->setRowCount(static_cast<int>(filas.size()));

    int f = 0;
    for (const FilaComparacion& fila : filas) {
        const bool esMejor =
            std::find(c.mejores.begin(), c.mejores.end(), fila.algoritmo) != c.mejores.end();
        tabla->setItem(f, 0, celda(QString::fromStdString(fila.algoritmo), false));
        tabla->setItem(f, 1, celda(dos(fila.m.retornoPromedio), true));
        tabla->setItem(f, 2, celda(dos(fila.m.esperaPromedio), true));
        tabla->setItem(f, 3, celda(dos(fila.m.respuestaPromedio), true));
        tabla->setItem(f, 4, celda(dos(fila.m.usoCpu) + " %", true));
        tabla->setItem(f, 5, celda(dos(fila.m.throughput), true));
        tabla->setItem(f, 6, celda(esMejor ? "← mejor" : "", false));
        if (esMejor) {
            for (int columna = 0; columna < tabla->columnCount(); ++columna) {
                tabla->item(f, columna)->setBackground(QBrush(kVerdeClaro));
                ponerNegrita(tabla->item(f, columna));
            }
        }
        ++f;
    }
    ajustarAlto(tabla);
}

/**
 * Escribe la conclusión en negrita.
 */
void mostrarConclusion(QLabel* destino, const Conclusion& c) {
    destino->setText("<b>Conclusión:</b> " + QString::fromStdString(c.texto).toHtmlEscaped());
}
