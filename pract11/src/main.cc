/**
 * @file main.cc
 * @brief Programa principal de la practica 11.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 *
 * Uso: ./monedas [-e] [-b] [-o] <cantidad>

 Ejemplos:
 Solución básica: ./monedas 7.43
 Solución más elaborada: ./monedas -e 5.34
 Solución más elaborada incluyendo también billetes: ./monedas -e -b 425.34
 Solución más elaborada con algoritmo eficiente: ./monedas -e -o 5.34
 */

#include "CambiadorVoraz.h"
#include "ParserCantidad.h"

#include <cstdint>
#include <exception>
#include <iostream>
#include <string>
#include <vector>

namespace {

/** @brief Opciones reconocidas en la linea de comandos. */
struct Opciones {
  bool extendida;
  bool incluirBilletes;
  bool optimizado;
  std::string cantidad;

  Opciones()
      : extendida(false),
        incluirBilletes(false),
        optimizado(false),
        cantidad() {
  }
};

/** @brief Imprime la sintaxis de uso de la aplicacion. */
void imprimirUso(const char* nombrePrograma) {
  std::cout << "Uso: " << nombrePrograma << " [-e] [-b] [-o] <cantidad>\n"
            << "  -e  Agrupa las unidades de cada denominacion.\n"
            << "  -b  Incluye billetes de 5€, 10€, 20€, 50€, 100€, 200€ y 500€.\n"
            << "  -o  Utiliza el algoritmo alternativo de complejidad O(m).\n"
            << "  -h  Muestra esta ayuda.\n";
}

/**
 * @brief Analiza las opciones y encuentra el unico argumento de cantidad.
 * @param argc Numero de argumentos recibidos.
 * @param argv Argumentos recibidos.
 * @param opciones Estructura que se rellena con las opciones.
 * @param mostrarAyuda Indica si se solicito la ayuda.
 * @param error Mensaje de error cuando el analisis falla.
 * @return true si los argumentos son validos.
 */
bool analizarArgumentos(
    int argc,
    char* argv[],
    Opciones& opciones,
    bool& mostrarAyuda,
    std::string& error) {

  mostrarAyuda = false;
  error.clear();

  for (int i = 1; i < argc; ++i) {

    const std::string argumento(argv[i]);

    // Comprobamos si es una opcion o la cantidad.
    if (argumento == "-h" || argumento == "--help") {
      mostrarAyuda = true;
      return true;

    } else if (argumento == "-e") {
      opciones.extendida = true;

    } else if (argumento == "-b") {
      opciones.incluirBilletes = true;

    } else if (argumento == "-o") {
      opciones.optimizado = true;

    } else if (!argumento.empty() && argumento[0] == '-') {
      error = "Opcion desconocida: " + argumento;
      return false;

    } else if (opciones.cantidad.empty()) {
      opciones.cantidad = argumento;

    } else {
      error = "Debes indicar una unica cantidad.";
      return false;
    }
  }

  if (opciones.cantidad.empty()) {
    error = "Falta la cantidad que se desea cambiar.";
    return false;
  }

  return true;
}

}

/** @brief Ejecuta el calculo y presenta la solucion solicitada. */
int main(int argc, char* argv[]) {

  Opciones opciones;

  bool mostrarAyuda = false;
  std::string error;

  // Analizamos los argumentos de la linea de comandos.
  if (!analizarArgumentos(
          argc, argv, opciones, mostrarAyuda, error)) {

    std::cerr << "Error: " << error << "\n";
    imprimirUso(argv[0]);

    return 1;
  }

  if (mostrarAyuda) {
    imprimirUso(argv[0]);
    return 0;
  }

  std::uint64_t cantidadCentimos = 0;

  if (!ParserCantidad::convertirAEurocentimos(
          opciones.cantidad, cantidadCentimos, error)) {

    std::cerr << "Error: " << error << "\n";
    imprimirUso(argv[0]);

    return 1;
  }

  try {

    // Creamos el conjunto de denominaciones de curso legal.
    const std::vector<Moneda> denominaciones =
        CambiadorVoraz::crearDenominacionesEuro(
            opciones.incluirBilletes);

    // Creamos el cambiador con las denominaciones indicadas.
    const CambiadorVoraz cambiador(denominaciones);

    // Calculamos el cambio con el algoritmo solicitado.
    const SolucionCambio solucion = opciones.optimizado
        ? cambiador.calcularCambioOptimizado(cantidadCentimos)
        : cambiador.calcularCambioVoraz(cantidadCentimos);

    // Presentamos la solucion en el formato solicitado.
    std::cout << "Solución: "
              << solucion.formatear(opciones.extendida)
              << "\n";

    // Presentamos el numero total de monedas y billetes utilizados.
    if (opciones.incluirBilletes) {
      std::cout << "Total billetes o monedas: ";
    } else {
      std::cout << "Total monedas: ";
    }

    std::cout << solucion.getNumeroTotal() << "\n";

  } catch (const std::exception& excepcion) {
    // Capturamos cualquier excepcion lanzada durante el calculo del cambio.
    std::cerr << "Error: " << excepcion.what() << "\n";

    return 1;
  }

  return 0;
}