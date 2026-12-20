// Desarrollador: Franco Zapata
// Fecha: 13 de diciembre de 2026
// Propósito: Implementar la clase RastreadorArticulos declarada en
// rastreador_articulos.h.

#include "rastreador_articulos.h"

#include <fstream>    // std::ifstream, std::ofstream, para leer y escribir archivos
#include <iomanip>    // std::left, std::setw, para alinear la columna de nombres
#include <iostream>   // std::cout
#include <map>        // std::map
#include <stdexcept>  // std::runtime_error
#include <string>     // std::string

namespace {

// Carácter que representa una compra en el histograma
const char SIMBOLO_HISTOGRAMA = '*';

// Espacios entre la columna de nombres y el número o los asteriscos
const std::string::size_type SEPARACION_COLUMNAS = 2;

}  // namespace

void RastreadorArticulos::cargarRegistro(const std::string& t_nombreArchivo) {
    std::ifstream archivoEntrada(t_nombreArchivo);
    if (!archivoEntrada.is_open()) {
        throw std::runtime_error("Could not open the input file " + t_nombreArchivo + ".");
    }

    // Cada palabra es un artículo comprado. Con >> se descartan los espacios y
    // los saltos de línea de Windows (\r\n), así "Peas" siempre es la misma clave.
    // operator[] crea la clave con valor 0 la primera vez que aparece.
    std::string articulo;
    while (archivoEntrada >> articulo) {
        ++m_frecuencias[articulo];
    }
}

void RastreadorArticulos::guardarRespaldo(const std::string& t_nombreArchivo) const {
    std::ofstream archivoSalida(t_nombreArchivo);
    if (!archivoSalida.is_open()) {
        throw std::runtime_error("Could not create the backup file " + t_nombreArchivo + ".");
    }

    // Mismo formato que la opción 2: "Articulo Frecuencia", uno por línea
    for (const auto& par : m_frecuencias) {
        archivoSalida << par.first << ' ' << par.second << '\n';
    }
}

int RastreadorArticulos::obtenerFrecuencia(const std::string& t_articulo) const {
    // find no agrega el artículo al mapa si no existe, a diferencia de operator[]
    const auto posicion = m_frecuencias.find(t_articulo);
    if (posicion == m_frecuencias.end()) {
        return 0;
    }
    return posicion->second;
}

void RastreadorArticulos::imprimirFrecuencias() const {
    const std::string::size_type ancho = anchoColumnaNombres();
    for (const auto& par : m_frecuencias) {
        std::cout << std::left << std::setw(static_cast<int>(ancho)) << par.first
                  << par.second << '\n';
    }
}

void RastreadorArticulos::imprimirHistograma() const {
    const std::string::size_type ancho = anchoColumnaNombres();
    for (const auto& par : m_frecuencias) {
        // std::string(n, c) arma una cadena con n copias del símbolo
        std::cout << std::left << std::setw(static_cast<int>(ancho)) << par.first
                  << std::string(static_cast<std::string::size_type>(par.second),
                                 SIMBOLO_HISTOGRAMA)
                  << '\n';
    }
}

std::string::size_type RastreadorArticulos::anchoColumnaNombres() const {
    // El nombre más largo define el ancho, para que todo quede alineado
    std::string::size_type nombreMasLargo = 0;
    for (const auto& par : m_frecuencias) {
        if (par.first.size() > nombreMasLargo) {
            nombreMasLargo = par.first.size();
        }
    }
    return nombreMasLargo + SEPARACION_COLUMNAS;
}
