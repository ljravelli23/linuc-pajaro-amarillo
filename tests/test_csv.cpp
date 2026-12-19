/**
 * @file test_csv.cpp
 * @brief Archivos válidos e inválidos del catálogo de casos.
 * @author Miguel Delgado
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>

#include "util_pruebas.h"

namespace fs = std::filesystem;

namespace {

std::string leerArchivo(const std::string& relativa) {
    fs::path ruta = fs::path(LINUC_DIR_PRUEBAS) / relativa;
    std::ifstream in(ruta, std::ios::binary);
    EXPECT_TRUE(in.is_open()) << "No se pudo abrir: " << ruta;
    return std::string((std::istreambuf_iterator<char>(in)),
                       std::istreambuf_iterator<char>());
}

int contarLineasNoVacias(const std::string& contenido) {
    int count = 0;
    std::string linea;
    for (char c : contenido) {
        if (c == '\n') {
            if (!linea.empty() && linea != "\r") ++count;
            linea.clear();
        } else {
            linea.push_back(c);
        }
    }
    if (!linea.empty() && linea != "\r") ++count;
    return count;
}

}  // namespace

TEST(CatalogoCSV, ConjuntosValidosExistenYContienenProcesos) {
    const std::string c1 = leerArchivo("conjuntos/conjunto_1.csv");
    const std::string c2 = leerArchivo("conjuntos/conjunto_2.csv");
    const std::string ext = leerArchivo("conjuntos/extremos.csv");

    EXPECT_EQ(contarLineasNoVacias(c1), 4);  // cabecera + 3 procesos
    EXPECT_EQ(contarLineasNoVacias(c2), 5);  // cabecera + 4 procesos
    EXPECT_EQ(contarLineasNoVacias(ext), 3); // cabecera + 2 procesos
}

TEST(CatalogoCSV, InvalidosCubrenCasosEsperados) {
    const std::string vacio = leerArchivo("invalidos/vacio.csv");
    EXPECT_TRUE(vacio.empty());

    const std::string solo_enc = leerArchivo("invalidos/solo_encabezado.csv");
    EXPECT_EQ(contarLineasNoVacias(solo_enc), 1);

    EXPECT_NE(leerArchivo("invalidos/columna_faltante.csv").find("P1,0,5"), std::string::npos);
    EXPECT_NE(leerArchivo("invalidos/id_duplicado.csv").find("P1,2,3,1"), std::string::npos);
    EXPECT_NE(leerArchivo("invalidos/rafaga_cero.csv").find(",0,"), std::string::npos);
    EXPECT_NE(leerArchivo("invalidos/llegada_negativa.csv").find(",-1,"), std::string::npos);
    EXPECT_NE(leerArchivo("invalidos/texto_invalido.csv").find(",cero,"), std::string::npos);
}

TEST(CatalogoCSV, ValidosRarosConservanFormatos) {
    const std::string pyc = leerArchivo("validos_raros/punto_y_coma.csv");
    EXPECT_NE(pyc.find("id;llegada;rafaga;prioridad"), std::string::npos);

    const std::string bom = leerArchivo("validos_raros/utf8_bom.csv");
    ASSERT_GE(bom.size(), 3u);
    EXPECT_EQ(static_cast<unsigned char>(bom[0]), 0xEF);
    EXPECT_EQ(static_cast<unsigned char>(bom[1]), 0xBB);
    EXPECT_EQ(static_cast<unsigned char>(bom[2]), 0xBF);

    const std::string crlf = leerArchivo("validos_raros/crlf.csv");
    EXPECT_NE(crlf.find("\r\n"), std::string::npos);
}
