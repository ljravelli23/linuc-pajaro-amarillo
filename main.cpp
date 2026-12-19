/**
 * @file main.cpp
 * @brief Arranque del programa: abre la ventana del simulador con el ejemplo de clase cargado.
 * @author Luigi Ravelli y Alfredo Gruber
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include <QApplication>

#include "UI/interface.h"
#include "Utils/process_generator.h"

int main(int argc, char* argv[]) {
    QApplication aplicacion(argc, argv);
    QApplication::setApplicationName("LinUC Pájaro Amarillo");

    VentanaPrincipal ventana;
    ventana.cargarProcesos(ejemploDeClase(), "ejemplo de clase");
    ventana.show();
    return aplicacion.exec();
}
