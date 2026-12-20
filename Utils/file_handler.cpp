/**
 * @file file_handler.cpp
 * @brief Leer, validar, guardar y exportar archivos CSV.
 * @author Luigi Ravelli
 * Proyecto LinUC Pájaro Amarillo · Sistemas Operativos (NRC 15784) · UCAB
 */
#include "Utils/file_handler.h"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <climits>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>
#include <system_error>

namespace {

namespace fs = std::filesystem;

std::string recortar(const std::string& s) {
    const std::string blancos = " \t\f\v";
    const std::size_t inicio = s.find_first_not_of(blancos);
    if (inicio == std::string::npos) return {};
    const std::size_t fin = s.find_last_not_of(blancos);
    return s.substr(inicio, fin - inicio + 1);
}

std::string aMinusculasAscii(std::string s) {
    for (char& c : s) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    return s;
}

// Quita el BOM de UTF-8 (EF BB BF) si aparece al principio del archivo.
void quitarBomUtf8(std::string& contenido) {
    if (contenido.size() >= 3 &&
        static_cast<unsigned char>(contenido[0]) == 0xEF &&
        static_cast<unsigned char>(contenido[1]) == 0xBB &&
        static_cast<unsigned char>(contenido[2]) == 0xBF) {
        contenido.erase(0, 3);
    }
}

// Separa una línea respetando comillas dobles según RFC 4180 y conservando campos vacíos.
bool separarLineaCSV(const std::string& linea, char separador,
                     std::vector<std::string>& campos) {
    campos.clear();
    std::string actual;
    bool enComillas = false;
    bool campoConComillas = false;
    bool cierreVisto = false;

    for (std::size_t i = 0; i < linea.size(); ++i) {
        const char c = linea[i];
        if (enComillas) {
            if (c == '"') {
                if (i + 1 < linea.size() && linea[i + 1] == '"') {
                    actual.push_back('"');
                    ++i;
                } else {
                    enComillas = false;
                    cierreVisto = true;
                }
            } else {
                actual.push_back(c);
            }
        } else if (c == separador) {
            campos.push_back(recortar(actual));
            actual.clear();
            campoConComillas = false;
            cierreVisto = false;
        } else if (c == '"' && !campoConComillas && recortar(actual).empty()) {
            actual.clear();
            enComillas = true;
            campoConComillas = true;
        } else if (cierreVisto && c != ' ' && c != '\t') {
            return false;
        } else {
            if (!cierreVisto) actual.push_back(c);
        }
    }
    if (enComillas) return false;
    campos.push_back(recortar(actual));
    return true;
}

bool esEncabezadoValido(const std::string& linea, char separador) {
    std::vector<std::string> campos;
    if (!separarLineaCSV(linea, separador, campos) || campos.size() != 4) {
        return false;
    }
    return aMinusculasAscii(campos[0]) == "id" &&
           aMinusculasAscii(campos[1]) == "llegada" &&
           aMinusculasAscii(campos[2]) == "rafaga" &&
           aMinusculasAscii(campos[3]) == "prioridad";
}

// Convierte un texto a entero exacto (sin decimales ni basura al final).
bool parsearEntero(const std::string& texto, int& destino) {
    if (texto.empty()) return false;
    std::size_t inicio = 0;
    bool negativo = false;
    if (texto[0] == '+' || texto[0] == '-') {
        negativo = (texto[0] == '-');
        inicio = 1;
    }
    if (inicio >= texto.size()) return false;
    for (std::size_t i = inicio; i < texto.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(texto[i]))) return false;
    }
    // std::from_chars no acepta signo '+'; se omite el '+' inicial tras validarlo.
    const char* begin = texto.data() + (negativo ? 0 : inicio);
    const char* end = texto.data() + texto.size();
    int valor = 0;
    const auto [ptr, ec] = std::from_chars(begin, end, valor);
    if (ec != std::errc{} || ptr != end) return false;
    destino = valor;
    return true;
}

// Escapa un campo para CSV si contiene separador, comillas o salto de línea.
std::string escaparCSV(const std::string& texto) {
    bool necesitaComillas = false;
    for (char c : texto) {
        if (c == ',' || c == ';' || c == '"' || c == '\n' || c == '\r') {
            necesitaComillas = true;
            break;
        }
    }
    if (!necesitaComillas) return texto;
    std::string salida = "\"";
    for (char c : texto) {
        if (c == '"') salida += "\"\"";
        else salida.push_back(c);
    }
    salida.push_back('"');
    return salida;
}

std::string nombreMostrado(const std::string& rutaArchivo) {
    const fs::path p(rutaArchivo);
    const std::string base = p.filename().string();
    return base.empty() ? rutaArchivo : base;
}

void anotarError(std::string* destino, const std::string& mensaje) {
    if (destino != nullptr) *destino = mensaje;
}

bool esMejor(const Conclusion& conclusion, const std::string& algoritmo) {
    return std::find(conclusion.mejores.begin(), conclusion.mejores.end(), algoritmo) !=
           conclusion.mejores.end();
}

}  // namespace

/**
 * Lee y valida un archivo CSV de procesos. Si hay cualquier error, devuelve
 * la lista completa en orden de línea y deja procesos vacío.
 */
ResultadoCarga cargarCSV(const std::string& rutaArchivo) {
    ResultadoCarga resultado;
    std::error_code ec;
    const fs::path path(rutaArchivo);

    if (!fs::exists(path, ec) || ec) {
        resultado.errores.push_back(
            {0, "No se encontró el archivo «" + nombreMostrado(rutaArchivo) + "»."});
        return resultado;
    }
    if (fs::is_directory(path, ec)) {
        resultado.errores.push_back(
            {0, "La ruta «" + nombreMostrado(rutaArchivo) + "» es una carpeta, no un archivo CSV."});
        return resultado;
    }

    std::ifstream entrada(path, std::ios::binary);
    if (!entrada.is_open()) {
        resultado.errores.push_back(
            {0, "No se pudo abrir el archivo «" + nombreMostrado(rutaArchivo) + "»."});
        return resultado;
    }

    std::string contenido((std::istreambuf_iterator<char>(entrada)),
                          std::istreambuf_iterator<char>());
    quitarBomUtf8(contenido);

    // Separar por líneas conservando su numeración real (soporta CRLF, LF y CR).
    std::vector<std::pair<int, std::string>> lineasNoVacias;
    std::string actual;
    int numLinea = 1;
    for (std::size_t i = 0; i < contenido.size(); ++i) {
        const char c = contenido[i];
        if (c == '\r' || c == '\n') {
            if (c == '\r' && i + 1 < contenido.size() && contenido[i + 1] == '\n') ++i;
            if (!recortar(actual).empty()) {
                lineasNoVacias.push_back({numLinea, actual});
            }
            actual.clear();
            ++numLinea;
        } else {
            actual.push_back(c);
        }
    }
    if (!recortar(actual).empty()) {
        lineasNoVacias.push_back({numLinea, actual});
    }

    if (lineasNoVacias.empty()) {
        resultado.errores.push_back({0, "El archivo está vacío."});
        return resultado;
    }

    const int lineaEncabezado = lineasNoVacias[0].first;
    const std::string& textoEncabezado = lineasNoVacias[0].second;
    char separador = ',';
    if (esEncabezadoValido(textoEncabezado, ',')) {
        separador = ',';
    } else if (esEncabezadoValido(textoEncabezado, ';')) {
        separador = ';';
    } else {
        resultado.errores.push_back(
            {lineaEncabezado,
             "La línea " + std::to_string(lineaEncabezado) +
                 " debe ser: id,llegada,rafaga,prioridad"});
        return resultado;
    }

    if (lineasNoVacias.size() == 1) {
        resultado.errores.push_back({0, "El archivo no tiene procesos."});
        return resultado;
    }

    std::map<std::string, int> lineaDelId;
    long long ultimaLlegada = 0;
    long long sumaRafagas = 0;

    for (std::size_t idx = 1; idx < lineasNoVacias.size(); ++idx) {
        const int nLinea = lineasNoVacias[idx].first;
        const std::string prefijo = "Línea " + std::to_string(nLinea) + ": ";
        std::vector<std::string> campos;

        if (!separarLineaCSV(lineasNoVacias[idx].second, separador, campos)) {
            resultado.errores.push_back(
                {nLinea, prefijo + "hay comillas sin cerrar o mal ubicadas."});
            continue;
        }
        if (campos.size() != 4) {
            resultado.errores.push_back(
                {nLinea, prefijo + "se esperaban 4 valores y hay " +
                             std::to_string(campos.size()) + "."});
            continue;
        }

        const std::string& id = campos[0];
        if (id.empty()) {
            resultado.errores.push_back({nLinea, prefijo + "falta el ID del proceso."});
        } else if (lineaDelId.count(id) > 0) {
            resultado.errores.push_back(
                {nLinea, prefijo + "el ID " + id + " está repetido (ya está en la línea " +
                             std::to_string(lineaDelId[id]) + ")."});
        } else {
            lineaDelId[id] = nLinea;
        }

        const std::string nombre = id.empty() ? "este proceso" : id;
        auto leerCampo = [&](const std::string& texto, const std::string& campo,
                             int minimo, const std::string& regla, int& destino) {
            if (texto.empty()) {
                resultado.errores.push_back(
                    {nLinea, prefijo + "falta " + campo + " de " + nombre + "."});
                return;
            }
            int valor = 0;
            if (!parsearEntero(texto, valor)) {
                resultado.errores.push_back(
                    {nLinea, prefijo + campo + " de " + nombre +
                                 " debe ser un número entero (llegó «" + texto + "»)."});
            } else if (valor < minimo) {
                resultado.errores.push_back(
                    {nLinea, prefijo + campo + " de " + nombre + " " + regla + "."});
            } else {
                destino = valor;
            }
        };

        Proceso p;
        p.id = id;
        leerCampo(campos[1], "la llegada", 0, "no puede ser negativa", p.llegada);
        leerCampo(campos[2], "la ráfaga", 1, "debe ser mayor que 0", p.rafaga);
        leerCampo(campos[3], "la prioridad", 0, "no puede ser negativa", p.prioridad);

        if (p.llegada >= 0 && p.rafaga >= 1) {
            ultimaLlegada = std::max<long long>(ultimaLlegada, p.llegada);
            sumaRafagas += p.rafaga;
        }
        resultado.procesos.push_back(p);
    }

    if (resultado.errores.empty() && ultimaLlegada + sumaRafagas >= INT_MAX) {
        resultado.errores.push_back(
            {0, "Los tiempos son demasiado grandes para simularlos."});
    }

    if (!resultado.errores.empty()) {
        resultado.procesos.clear();
    }
    return resultado;
}

/**
 * Valida un proceso con las mismas reglas que la carga desde CSV.
 */
std::vector<std::string> validarProceso(const Proceso& p,
                                        const std::vector<Proceso>& existentes) {
    std::vector<std::string> errores;
    const std::string id = recortar(p.id);
    const std::string nombre = id.empty() ? "este proceso" : id;

    if (id.empty()) {
        errores.push_back("falta el ID del proceso.");
    } else {
        for (const Proceso& otro : existentes) {
            if (recortar(otro.id) == id) {
                errores.push_back("el ID " + id + " está repetido.");
                break;
            }
        }
    }
    if (p.llegada < 0) {
        errores.push_back("la llegada de " + nombre + " no puede ser negativa.");
    }
    if (p.rafaga < 1) {
        errores.push_back("la ráfaga de " + nombre + " debe ser mayor que 0.");
    }
    if (p.prioridad < 0) {
        errores.push_back("la prioridad de " + nombre + " no puede ser negativa.");
    }
    return errores;
}

/**
 * Guarda la lista de procesos en UTF-8 con saltos de línea LF.
 */
bool guardarCSV(const std::string& rutaArchivo,
                const std::vector<Proceso>& procesos,
                std::string* error) {
    std::ofstream salida(rutaArchivo, std::ios::binary | std::ios::trunc);
    if (!salida.is_open()) {
        anotarError(error, "No se pudo escribir el archivo «" + nombreMostrado(rutaArchivo) + "».");
        return false;
    }

    salida << "id,llegada,rafaga,prioridad\n";
    for (const Proceso& p : procesos) {
        salida << escaparCSV(p.id) << ','
               << p.llegada << ','
               << p.rafaga << ','
               << p.prioridad << '\n';
    }
    salida.flush();
    if (!salida.good()) {
        anotarError(error, "Ocurrió un error al guardar «" + nombreMostrado(rutaArchivo) + "».");
        return false;
    }
    return true;
}

/**
 * Exporta la tabla por proceso y el resumen de una simulación.
 */
bool exportarResultados(const std::string& rutaArchivo,
                        const ResultadoSimulacion& resultado,
                        std::string* error) {
    std::ofstream salida(rutaArchivo, std::ios::binary | std::ios::trunc);
    if (!salida.is_open()) {
        anotarError(error, "No se pudo escribir el archivo «" + nombreMostrado(rutaArchivo) + "».");
        return false;
    }

    const std::vector<MetricasProceso> filas = calcularPorProceso(resultado);
    const MetricasSistema s = calcularSistema(resultado);

    salida << "algoritmo,id,llegada,rafaga,prioridad,inicio,tf,ttr,te,tr\n";
    for (const MetricasProceso& m : filas) {
        salida << escaparCSV(resultado.algoritmo) << ','
               << escaparCSV(m.id) << ','
               << m.llegada << ','
               << m.rafaga << ','
               << m.prioridad << ','
               << m.inicio << ','
               << m.fin << ','
               << m.retorno << ','
               << m.espera << ','
               << m.respuesta << '\n';
    }

    salida << '\n';
    salida << "resumen,valor\n";
    salida << "algoritmo," << escaparCSV(resultado.algoritmo) << '\n';
    salida << "procesos," << s.n << '\n';
    salida << "tiempo_total," << s.tiempoTotal << '\n';
    salida << "tiempo_ocioso," << resultado.tiempoOcioso << '\n';
    salida << "ttr_promedio," << conDosDecimales(s.retornoPromedio) << '\n';
    salida << "te_promedio," << conDosDecimales(s.esperaPromedio) << '\n';
    salida << "tr_promedio," << conDosDecimales(s.respuestaPromedio) << '\n';
    salida << "throughput," << conDosDecimales(s.throughput) << '\n';
    salida << "uso_cpu_pct," << conDosDecimales(s.usoCpu) << '\n';

    salida.flush();
    if (!salida.good()) {
        anotarError(error, "Ocurrió un error al exportar «" + nombreMostrado(rutaArchivo) + "».");
        return false;
    }
    return true;
}

/**
 * Exporta la tabla comparativa de algoritmos, marcando cuál o cuáles resultaron mejores.
 */
bool exportarComparacion(const std::string& rutaArchivo,
                         const std::vector<FilaComparacion>& filas,
                         const Conclusion& conclusion,
                         std::string* error) {
    std::ofstream salida(rutaArchivo, std::ios::binary | std::ios::trunc);
    if (!salida.is_open()) {
        anotarError(error, "No se pudo escribir el archivo «" + nombreMostrado(rutaArchivo) + "».");
        return false;
    }

    salida << "algoritmo,ttr_promedio,te_promedio,tr_promedio,uso_cpu_pct,throughput,mejor\n";
    for (const FilaComparacion& f : filas) {
        salida << escaparCSV(f.algoritmo) << ','
               << conDosDecimales(f.m.retornoPromedio) << ','
               << conDosDecimales(f.m.esperaPromedio) << ','
               << conDosDecimales(f.m.respuestaPromedio) << ','
               << conDosDecimales(f.m.usoCpu) << ','
               << conDosDecimales(f.m.throughput) << ','
               << (esMejor(conclusion, f.algoritmo) ? "Si" : "No") << '\n';
    }
    salida << '\n';
    salida << "conclusion," << escaparCSV(conclusion.texto) << '\n';

    salida.flush();
    if (!salida.good()) {
        anotarError(error, "Ocurrió un error al exportar «" + nombreMostrado(rutaArchivo) + "».");
        return false;
    }
    return true;
}
