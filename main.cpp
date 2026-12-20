/**
 * @file main.cpp
 * @brief Arranque del programa: abre la ventana del simulador con el ejemplo de clase
 *        o con un archivo CSV indicado por línea de comandos.
 * @author Luigi Ravelli y Alfredo Gruber
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include <iostream>

#include <QApplication>
#include <QString>
#include <QStringList>

#include "UI/interface.h"
#include "Utils/process_generator.h"

int main(int argc, char* argv[]) {
    QApplication aplicacion(argc, argv);
    QApplication::setApplicationName("LinUC Pájaro Amarillo");

    const QStringList args = aplicacion.arguments();
    if (args.size() > 1) {
        const QString primero = args[1];
        if (primero == "--help" || primero == "-h") {
            std::cout << "Uso: linuc [archivo.csv]\n"
                      << "Abre la interfaz gráfica de LinUC Pájaro Amarillo.\n"
                      << "Si se indica un archivo CSV, lo carga al iniciar.\n";
            return 0;
        }
        if (primero.startsWith('-')) {
            std::cerr << "Opción desconocida: " << primero.toStdString() << '\n'
                      << "Uso: linuc [archivo.csv]\n";
            return 2;
        }
        if (args.size() > 2) {
            std::cerr << "Demasiados argumentos.\n"
                      << "Uso: linuc [archivo.csv]\n";
            return 2;
        }
    }

    VentanaPrincipal ventana;
    ventana.cargarProcesos(ejemploDeClase(), "ejemplo de clase");
    ventana.show();

    if (args.size() == 2) {
        ventana.cargarArchivoCSV(args[1], true);
    }
    return aplicacion.exec();
}
