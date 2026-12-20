// Desarrollador: Franco Zapata
// Fecha: 13 de diciembre de 2026
// Propósito: Declarar la clase RastreadorArticulos, que cuenta cuántas veces
// se compró cada artículo según el registro diario de Corner Grocer
// (Proyecto III).

#ifndef CORNER_GROCER_RASTREADOR_ARTICULOS_H_
#define CORNER_GROCER_RASTREADOR_ARTICULOS_H_

#include <map>     // std::map, para guardar cada artículo con su frecuencia
#include <string>  // std::string, para los nombres de artículos y archivos

class RastreadorArticulos {
public:
    // Lee el archivo de entrada (un artículo por línea) y cuenta cada artículo.
    // Lanza std::runtime_error si el archivo no se puede abrir.
    void cargarRegistro(const std::string& t_nombreArchivo);

    // Escribe cada artículo con su frecuencia en el archivo de respaldo.
    // Lanza std::runtime_error si el archivo no se puede crear.
    void guardarRespaldo(const std::string& t_nombreArchivo) const;

    // Opción 1: veces que se compró el artículo (0 si no aparece)
    int obtenerFrecuencia(const std::string& t_articulo) const;

    // Opción 2: lista de todos los artículos con su frecuencia
    void imprimirFrecuencias() const;

    // Opción 3: histograma, un asterisco por cada compra del artículo
    void imprimirHistograma() const;

private:
    // Clave: nombre del artículo; valor: veces que aparece en el registro.
    // std::map mantiene los artículos en orden alfabético.
    std::map<std::string, int> m_frecuencias;

    // Ancho de la columna de nombres, para alinear listas e histograma
    std::string::size_type anchoColumnaNombres() const;
};

#endif  // CORNER_GROCER_RASTREADOR_ARTICULOS_H_
