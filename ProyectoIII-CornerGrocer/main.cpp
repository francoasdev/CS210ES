// Desarrollador: Franco Zapata
// Fecha: 13 de diciembre de 2026
// Propósito: Corner Grocer (Proyecto III). Analiza el registro de compras del
// día: al iniciar crea el respaldo frequency.dat y luego muestra un menú para
// buscar un artículo, listar las frecuencias, ver el histograma o salir.

#include <exception>  // std::exception, para atrapar cualquier error
#include <iostream>   // std::cin, std::cout, std::cerr
#include <stdexcept>  // std::invalid_argument, std::out_of_range
#include <string>     // std::string, std::getline, std::stoi

#include "rastreador_articulos.h"  // Clase RastreadorArticulos

namespace {

// Archivos de entrada y de respaldo que indica el enunciado
const std::string ARCHIVO_ENTRADA = "CS210_Project_Three_Input_File.txt";
const std::string ARCHIVO_RESPALDO = "frequency.dat";

// Opciones del menú
const int OPCION_BUSCAR = 1;
const int OPCION_LISTA = 2;
const int OPCION_HISTOGRAMA = 3;
const int OPCION_SALIR = 4;

// Lee una línea completa. Devuelve false si la entrada terminó (por ejemplo,
// Ctrl+Z), para que el programa salga en lugar de repetir el menú sin fin.
bool leerLinea(std::string& t_linea) {
    return static_cast<bool>(std::getline(std::cin, t_linea));
}

void mostrarMenu() {
    std::cout << "\n===== Corner Grocer Item Tracker =====\n"
              << OPCION_BUSCAR << ". Search for an item\n"
              << OPCION_LISTA << ". Print the frequency of all items\n"
              << OPCION_HISTOGRAMA << ". Print the histogram of all items\n"
              << OPCION_SALIR << ". Exit\n"
              << "Enter your choice (" << OPCION_BUSCAR << "-" << OPCION_SALIR << "): ";
}

// Convierte la línea en una opción del menú. Devuelve 0 si no es un entero
// del 1 al 4; se exige que toda la línea sea el número ("2a" o "2.5" no valen).
int convertirOpcion(const std::string& t_linea) {
    try {
        std::size_t caracteresLeidos = 0;
        const int opcion = std::stoi(t_linea, &caracteresLeidos);
        if (caracteresLeidos == t_linea.size() && opcion >= OPCION_BUSCAR &&
            opcion <= OPCION_SALIR) {
            return opcion;
        }
    } catch (const std::invalid_argument&) {
        // La línea no empieza con un número: se trata como opción inválida
    } catch (const std::out_of_range&) {
        // Número demasiado grande para un int: también es inválido
    }
    return 0;
}

// Opción 1: pide un artículo y muestra cuántas veces se compró
void buscarArticulo(const RastreadorArticulos& t_rastreador) {
    std::cout << "Enter the item to search for: ";
    std::string articulo;
    if (!leerLinea(articulo)) {
        return;
    }
    std::cout << articulo << " was purchased "
              << t_rastreador.obtenerFrecuencia(articulo) << " time(s).\n";
}

}  // namespace

int main() { 
    try {
        // Antes del menú, sin intervención del usuario: contar y respaldar
        RastreadorArticulos rastreador;
        rastreador.cargarRegistro(ARCHIVO_ENTRADA);
        rastreador.guardarRespaldo(ARCHIVO_RESPALDO);

        bool continuar = true;
        while (continuar) {
            mostrarMenu();
            std::string linea;
            if (!leerLinea(linea)) {
                break;
            }
            std::cout << '\n';

            switch (convertirOpcion(linea)) {
                case OPCION_BUSCAR:
                    buscarArticulo(rastreador);
                    break;
                case OPCION_LISTA:
                    rastreador.imprimirFrecuencias();
                    break;
                case OPCION_HISTOGRAMA:
                    rastreador.imprimirHistograma();
                    break;
                case OPCION_SALIR:
                    std::cout << "Goodbye!\n";
                    continuar = false;
                    break;
                default:
                    std::cout << "Invalid choice. Please enter a number from "
                              << OPCION_BUSCAR << " to " << OPCION_SALIR << ".\n";
                    break;
            }
        }
    } catch (const std::exception& error) {
        // Error de archivos: el programa termina con un mensaje, no con un fallo
        std::cerr << "\nError: " << error.what() << "\n";
        return 1;
    }
    return 0;
}
