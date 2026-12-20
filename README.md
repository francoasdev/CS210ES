# CS210 - Lenguajes de programación

Portafolio del curso CS210 de Southern New Hampshire University (SNHU).

Este repositorio reúne el trabajo que elegí presentar del curso, desarrollado
en C++. Su objetivo es mostrar cómo apliqué los temas del curso para escribir
código profesional, seguro, eficiente y bien documentado.

## Contenido

| Carpeta | Proyecto |
| --- | --- |
| [`ProyectoIII-CornerGrocer/`](ProyectoIII-CornerGrocer/) | Proyecto III: programa de seguimiento de artículos para Corner Grocer |

### Archivos del Proyecto III

- `rastreador_articulos.h` y `rastreador_articulos.cpp`: clase `RastreadorArticulos`,
  que cuenta los artículos, crea el respaldo e imprime la lista y el histograma.
- `main.cpp`: menú del programa y validación de la entrada del usuario.
- `CS210_Project_Three_Input_File.txt`: registro de compras del día que lee el programa.

### Cómo compilar y ejecutar

Desde la carpeta `ProyectoIII-CornerGrocer/`, con `g++` (C++17):

```
g++ -std=c++17 -Wall -Wextra -O2 -o corner_grocer main.cpp rastreador_articulos.cpp
./corner_grocer
```

Al iniciar, el programa crea `frequency.dat` y muestra un menú con cuatro
opciones: buscar un artículo, listar las frecuencias, ver el histograma y salir.

## Reflexión

### Resuma el proyecto y qué problema estaba resolviendo

Corner Grocer registra en un archivo de texto cada artículo que vende durante el
día y quería saber con qué frecuencia se compra cada uno para reorganizar su
sección de productos. Escribí un programa en C++ que lee ese registro, cuenta
cuántas veces aparece cada artículo y guarda los resultados en `frequency.dat`
como copia de seguridad. Desde un menú, el usuario puede buscar la frecuencia de
un artículo, ver la lista completa de frecuencias o verla como un histograma de
asteriscos.

### ¿Qué hizo particularmente bien?

Creo que el diseño de la clase es lo más logrado. `RastreadorArticulos` guarda
los conteos en un `std::map` privado y solo deja usarlos a través de sus métodos
públicos, así que ninguna otra parte del programa puede alterarlos. El mapa
resolvió dos problemas a la vez: cuenta cada artículo con una sola instrucción y
mantiene los artículos en orden alfabético sin ordenarlos aparte. También separé
las responsabilidades: la clase maneja los datos y `main.cpp` solo maneja el menú.

### ¿Dónde podría mejorar su código?

La búsqueda distingue mayúsculas de minúsculas, así que "peas" devuelve 0 aunque
"Peas" aparezca 8 veces. Normalizar los nombres al cargarlos y al buscarlos
haría el programa más fácil de usar. También podría pedir el nombre del archivo
o recibirlo como argumento, en lugar de tenerlo fijo, para analizar registros
de otros días. Si los registros crecieran mucho, un `std::unordered_map` haría
las búsquedas más rápidas, aunque habría que ordenar los resultados antes de
imprimirlos. Por último, agregaría pruebas automáticas para la carga y el conteo.

### ¿Qué partes le resultaron más difíciles y cómo lo superó?

Lo más difícil fue validar el menú. Si se lee la opción con `std::cin >> opcion`,
una letra deja `std::cin` en estado de error y el menú se repite sin fin. Para
evitarlo, leo la línea completa con `std::getline` y la convierto con `std::stoi`
dentro de un `try/catch`, comprobando además que toda la línea sea el número.
Otro detalle fue la búsqueda: el operador `[]` del mapa agrega la clave si no
existe, así que buscar un artículo inexistente habría modificado los datos. Por
eso usé `find`, que solo consulta. Para resolver estos problemas me apoyé en la referencia
de cppreference.com, en las advertencias del compilador (`-Wall -Wextra`) y en
los recursos del curso.

### ¿Qué habilidades puede usar en otros proyectos o cursos?

Leer y escribir archivos, elegir la estructura de datos adecuada para el
problema, diseñar clases con encapsulamiento y validar la entrada del usuario
son habilidades que sirven en casi cualquier programa. La idea de contar
frecuencias con un mapa también se aplica a análisis de datos, registros de
servidores o estadísticas en otros lenguajes, como Python o Java.

### ¿Cómo hizo que el programa fuera mantenible, legible y adaptable?

Usé constantes con nombre para los archivos, las opciones del menú y el símbolo
del histograma, así un cambio se hace en un solo lugar. Los nombres de clases,
funciones y variables describen lo que hacen, y los comentarios explican el
porqué de cada decisión. Dividí el código en un archivo de encabezado, su
implementación y `main.cpp`, de modo que la clase se puede reutilizar con otro
menú o en otro programa. Las columnas se ajustan al nombre más largo, así que el
programa sigue alineado aunque cambien los artículos del registro.
