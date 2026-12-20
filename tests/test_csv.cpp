/**
 * @file test_csv.cpp
 * @brief Pruebas de lectura, validación, guardado y exportación de archivos CSV del catálogo.
 * @author Miguel Delgado
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

#include "Core/metrics.h"
#include "Core/scheduler.h"
#include "Utils/file_handler.h"
#include "Utils/process_generator.h"
#include "util_pruebas.h"

namespace fs = std::filesystem;

namespace {

std::string leerArchivo(const std::string& relativa) {
    const fs::path path = fs::path(LINUC_DIR_PRUEBAS) / relativa;
    std::ifstream in(path, std::ios::binary);
    EXPECT_TRUE(in.is_open()) << "No se pudo abrir: " << path;
    return std::string((std::istreambuf_iterator<char>(in)),
                       std::istreambuf_iterator<char>());
}

void verificarIguales(const std::vector<Proceso>& a, const std::vector<Proceso>& b) {
    ASSERT_EQ(a.size(), b.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        EXPECT_EQ(a[i].id, b[i].id);
        EXPECT_EQ(a[i].llegada, b[i].llegada);
        EXPECT_EQ(a[i].rafaga, b[i].rafaga);
        EXPECT_EQ(a[i].prioridad, b[i].prioridad);
    }
}

bool contieneError(const ResultadoCarga& res, int linea, const std::string& fragmento) {
    for (const ErrorCSV& err : res.errores) {
        if (err.linea == linea && err.mensaje.find(fragmento) != std::string::npos) {
            return true;
        }
    }
    return false;
}

fs::path rutaTemporal(const std::string& nombre) {
    return fs::temp_directory_path() / ("linuc_test_" + nombre);
}

}  // namespace

TEST(CatalogoCSV, ConjuntosOficialesCoincidenConGenerador) {
    const ResultadoCarga c1 = cargarCSV(ruta("conjuntos/conjunto1.csv"));
    ASSERT_TRUE(c1.ok());
    verificarIguales(c1.procesos, conjuntoPredefinido(1));

    const ResultadoCarga c2 = cargarCSV(ruta("conjuntos/conjunto2.csv"));
    ASSERT_TRUE(c2.ok());
    verificarIguales(c2.procesos, conjuntoPredefinido(2));

    const ResultadoCarga c3 = cargarCSV(ruta("conjuntos/conjunto3.csv"));
    ASSERT_TRUE(c3.ok());
    verificarIguales(c3.procesos, conjuntoPredefinido(3));

    const ResultadoCarga clase = cargarCSV(ruta("conjuntos/ejemplo_clase.csv"));
    ASSERT_TRUE(clase.ok());
    verificarIguales(clase.procesos, ejemploDeClase());
}

TEST(CatalogoCSV, ConjuntosAuxiliaresYExtremosCargan) {
    const ResultadoCarga c1 = cargarCSV(ruta("conjuntos/conjunto_1.csv"));
    ASSERT_TRUE(c1.ok());
    ASSERT_EQ(c1.procesos.size(), 3u);
    EXPECT_EQ(c1.procesos[0].id, "P1");
    EXPECT_EQ(c1.procesos[2].rafaga, 8);

    const ResultadoCarga c2 = cargarCSV(ruta("conjuntos/conjunto_2.csv"));
    ASSERT_TRUE(c2.ok());
    ASSERT_EQ(c2.procesos.size(), 4u);
    EXPECT_EQ(c2.procesos[2].llegada, 3);
    EXPECT_EQ(c2.procesos[3].llegada, 3);

    const ResultadoCarga ext = cargarCSV(ruta("conjuntos/extremos.csv"));
    ASSERT_TRUE(ext.ok());
    ASSERT_EQ(ext.procesos.size(), 2u);
    EXPECT_EQ(ext.procesos[1].llegada, 1000);
    EXPECT_EQ(ext.procesos[1].rafaga, 999);
}

TEST(CatalogoCSV, ArchivoInexistenteYDirectorioFallanConMensaje) {
    const ResultadoCarga noExiste = cargarCSV(ruta("invalidos/no_existe.csv"));
    EXPECT_FALSE(noExiste.ok());
    EXPECT_TRUE(noExiste.procesos.empty());
    EXPECT_TRUE(contieneError(noExiste, 0, "No se encontró el archivo"));

    const ResultadoCarga carpeta = cargarCSV(ruta("conjuntos"));
    EXPECT_FALSE(carpeta.ok());
    EXPECT_TRUE(carpeta.procesos.empty());
    EXPECT_TRUE(contieneError(carpeta, 0, "es una carpeta"));
}

TEST(CatalogoCSV, InvalidosSeRechazanConLineaYMotivo) {
    struct Caso {
        const char* archivo;
        int linea;
        const char* fragmento;
    };
    const std::vector<Caso> casos = {
        {"invalidos/vacio.csv", 0, "El archivo está vacío."},
        {"invalidos/solo_encabezado.csv", 0, "El archivo no tiene procesos."},
        {"invalidos/encabezado_incorrecto.csv", 1, "id,llegada,rafaga,prioridad"},
        {"invalidos/columna_faltante.csv", 2, "se esperaban 4 valores y hay 3."},
        {"invalidos/valores_de_mas.csv", 2, "se esperaban 4 valores y hay 5."},
        {"invalidos/id_duplicado.csv", 3, "repetido (ya está en la línea 2)"},
        {"invalidos/sin_id.csv", 2, "falta el ID del proceso."},
        {"invalidos/rafaga_cero.csv", 2, "la ráfaga de P1 debe ser mayor que 0."},
        {"invalidos/llegada_negativa.csv", 2, "la llegada de P1 no puede ser negativa."},
        {"invalidos/prioridad_negativa.csv", 2, "la prioridad de P1 no puede ser negativa."},
        {"invalidos/texto_invalido.csv", 2, "debe ser un número entero (llegó «cero»)."},
        {"invalidos/decimal.csv", 2, "debe ser un número entero (llegó «4.5»)."},
    };

    for (const Caso& caso : casos) {
        const ResultadoCarga r = cargarCSV(ruta(caso.archivo));
        EXPECT_FALSE(r.ok()) << caso.archivo;
        EXPECT_TRUE(r.procesos.empty()) << caso.archivo;
        EXPECT_TRUE(contieneError(r, caso.linea, caso.fragmento))
            << caso.archivo << " no devolvió el error esperado en línea " << caso.linea;
    }
}

TEST(CatalogoCSV, MultiplesErroresSeInformanTodosEnOrden) {
    const ResultadoCarga r = cargarCSV(ruta("invalidos/multiples_errores.csv"));
    EXPECT_FALSE(r.ok());
    EXPECT_TRUE(r.procesos.empty());
    ASSERT_EQ(r.errores.size(), 7u);
    EXPECT_TRUE(contieneError(r, 2, "la llegada de P1 no puede ser negativa."));
    EXPECT_TRUE(contieneError(r, 2, "la ráfaga de P1 debe ser mayor que 0."));
    EXPECT_TRUE(contieneError(r, 3, "repetido (ya está en la línea 2)"));
    EXPECT_TRUE(contieneError(r, 3, "la prioridad de P1 no puede ser negativa."));
    EXPECT_TRUE(contieneError(r, 4, "falta el ID del proceso."));
    EXPECT_TRUE(contieneError(r, 4, "debe ser un número entero (llegó «abc»)."));
    EXPECT_TRUE(contieneError(r, 5, "se esperaban 4 valores y hay 3."));
}

TEST(CatalogoCSV, ValidosRarosCarganCorrectamente) {
    const ResultadoCarga pyc = cargarCSV(ruta("validos_raros/punto_y_coma.csv"));
    ASSERT_TRUE(pyc.ok());
    verificarIguales(pyc.procesos, procesos({{"P1", 0, 5, 1}, {"P2", 1, 2, 1}}));

    const std::string bomRaw = leerArchivo("validos_raros/utf8_bom.csv");
    ASSERT_GE(bomRaw.size(), 3u);
    EXPECT_EQ(static_cast<unsigned char>(bomRaw[0]), 0xEF);
    EXPECT_EQ(static_cast<unsigned char>(bomRaw[1]), 0xBB);
    EXPECT_EQ(static_cast<unsigned char>(bomRaw[2]), 0xBF);
    const ResultadoCarga bom = cargarCSV(ruta("validos_raros/utf8_bom.csv"));
    ASSERT_TRUE(bom.ok());
    verificarIguales(bom.procesos, procesos({{"P1", 0, 4, 1}}));

    EXPECT_NE(leerArchivo("validos_raros/crlf.csv").find("\r\n"), std::string::npos);
    const ResultadoCarga crlf = cargarCSV(ruta("validos_raros/crlf.csv"));
    ASSERT_TRUE(crlf.ok());
    verificarIguales(crlf.procesos, procesos({{"P1", 0, 3, 1}, {"P2", 2, 6, 1}}));

    const ResultadoCarga espacios = cargarCSV(ruta("validos_raros/espacios_y_lineas_vacias.csv"));
    ASSERT_TRUE(espacios.ok());
    verificarIguales(espacios.procesos, procesos({{"P1", 0, 5, 2}, {"P2", 1, 3, 0}}));
}

TEST(CatalogoCSV, ValidarProcesoAplicaMismasReglas) {
    const std::vector<Proceso> existentes = procesos({{"P1", 0, 4, 1}});
    EXPECT_TRUE(validarProceso({"P2", 1, 3, 0}, existentes).empty());
    EXPECT_FALSE(validarProceso({"  ", 0, 1, 0}, existentes).empty());
    EXPECT_FALSE(validarProceso({"P1", 0, 1, 0}, existentes).empty());
    EXPECT_FALSE(validarProceso({"P2", -1, 1, 0}, existentes).empty());
    EXPECT_FALSE(validarProceso({"P2", 0, 0, 0}, existentes).empty());
    EXPECT_FALSE(validarProceso({"P2", 0, 1, -2}, existentes).empty());
}

TEST(CatalogoCSV, GuardarYExportarGeneranArchivosValidos) {
    const std::vector<Proceso> datos = conjuntoPredefinido(3);
    const fs::path archivoProcesos = rutaTemporal("procesos.csv");
    std::string error;

    ASSERT_TRUE(guardarCSV(archivoProcesos.string(), datos, &error)) << error;
    const ResultadoCarga recargado = cargarCSV(archivoProcesos.string());
    ASSERT_TRUE(recargado.ok());
    verificarIguales(recargado.procesos, datos);

    const ResultadoSimulacion sim = crearPlanificador(Algoritmo::SRTF)->simular(datos);
    const fs::path archivoSim = rutaTemporal("simulacion.csv");
    ASSERT_TRUE(exportarResultados(archivoSim.string(), sim, &error)) << error;
    std::ifstream inSim(archivoSim);
    const std::string txtSim((std::istreambuf_iterator<char>(inSim)),
                             std::istreambuf_iterator<char>());
    EXPECT_NE(txtSim.find("algoritmo,id,llegada,rafaga,prioridad,inicio,tf,ttr,te,tr"),
              std::string::npos);
    EXPECT_NE(txtSim.find("uso_cpu_pct,88.24"), std::string::npos);

    const std::vector<FilaComparacion> filas = compararTodos(datos);
    const Conclusion conclusion = elegirMejor(filas);
    const fs::path archivoComp = rutaTemporal("comparacion.csv");
    ASSERT_TRUE(exportarComparacion(archivoComp.string(), filas, conclusion, &error)) << error;
    std::ifstream inComp(archivoComp);
    const std::string txtComp((std::istreambuf_iterator<char>(inComp)),
                              std::istreambuf_iterator<char>());
    EXPECT_NE(txtComp.find("algoritmo,ttr_promedio,te_promedio,tr_promedio,uso_cpu_pct,throughput,mejor"),
              std::string::npos);
    EXPECT_NE(txtComp.find("SRTF,5.20,2.20,1.80,88.24,0.29,Si"), std::string::npos);

    std::error_code ec;
    fs::remove(archivoProcesos, ec);
    fs::remove(archivoSim, ec);
    fs::remove(archivoComp, ec);
}
