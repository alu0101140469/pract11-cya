/**
 * @file CambiadorVoraz.cc
 * @brief Implementacion de la clase CambiadorVoraz.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 */

#include "CambiadorVoraz.h"

#include <stdexcept>

/**
 * @brief Construye un cambiador con el conjunto de denominaciones indicado.
 * @param denominaciones Denominaciones candidatas, ordenadas de mayor a menor.
 * @throws std::invalid_argument Si el conjunto esta vacio o no esta ordenado
 *         estrictamente de mayor a menor.
 */
CambiadorVoraz::CambiadorVoraz(
    const std::vector<Moneda>& denominaciones)
    : denominaciones_(denominaciones) {

  // El conjunto de denominaciones no puede estar vacio.
  if (denominaciones_.empty()) {
    throw std::invalid_argument(
        "El conjunto de denominaciones no puede estar vacio.");
  }

  // Se valida el orden en O(m), sin introducir una ordenacion O(m log m).
  for (std::size_t indice = 1;
       indice < denominaciones_.size();
       ++indice) {

    // Comprobamos que la denominacion anterior es estrictamente mayor que la actual.
    if (denominaciones_[indice - 1].getValorCentimos() <=
        denominaciones_[indice].getValorCentimos()) {

      throw std::invalid_argument(
          "Las denominaciones deben estar ordenadas estrictamente de mayor a menor.");
    }
  }
}

/**
 * @brief Crea las denominaciones de curso legal indicadas en la practica.
 * @param incluirBilletes Si es true, incorpora billetes de 5€ a 500€.
 * @return Denominaciones ordenadas de mayor a menor valor.
 */
std::vector<Moneda> CambiadorVoraz::crearDenominacionesEuro(
    bool incluirBilletes) {

  std::vector<Moneda> denominaciones;

  // Incorporamos los billetes de mayor a menor, si se solicita.
  if (incluirBilletes) {
    denominaciones.push_back(Moneda(50000, "500€"));
    denominaciones.push_back(Moneda(20000, "200€"));
    denominaciones.push_back(Moneda(10000, "100€"));
    denominaciones.push_back(Moneda(5000, "50€"));
    denominaciones.push_back(Moneda(2000, "20€"));
    denominaciones.push_back(Moneda(1000, "10€"));
    denominaciones.push_back(Moneda(500, "5€"));
  }

  // Incorporamos las monedas de mayor a menor.
  denominaciones.push_back(Moneda(200, "2€"));
  denominaciones.push_back(Moneda(100, "1€"));
  denominaciones.push_back(Moneda(50, "50¢"));
  denominaciones.push_back(Moneda(20, "20¢"));
  denominaciones.push_back(Moneda(10, "10¢"));
  denominaciones.push_back(Moneda(5, "5¢"));
  denominaciones.push_back(Moneda(2, "2¢"));
  denominaciones.push_back(Moneda(1, "1¢"));

  return denominaciones;
}

/**
 * @brief Calcula el cambio con el algoritmo voraz unidad a unidad.
 * @details El indice solo avanza cuando la denominacion actual deja de ser
 *          factible. Tras seleccionar una moneda, se conserva su posicion,
 *          sin volver al principio del conjunto de candidatos.
 * @param cantidadCentimos Cantidad que se desea cambiar, en eurocentimos.
 * @return Solucion con las denominaciones seleccionadas.
 */
SolucionCambio CambiadorVoraz::calcularCambioVoraz(
    std::uint64_t cantidadCentimos) const {

  SolucionCambio solucion;

  // Inicializamos el resto a cambiar y el indice de la denominacion candidata.
  std::uint64_t resto = cantidadCentimos;
  std::size_t indice = 0;

  // Mientras quede cantidad por cambiar y haya denominaciones candidatas.
  while (resto > 0 && indice < denominaciones_.size()) {

    // Obtenemos la denominacion candidata actual.
    const Moneda& candidata = denominaciones_[indice];

    // Si la denominacion es factible, la incorporamos a la solucion.
    if (candidata.getValorCentimos() <= resto) {

      solucion.agregar(candidata);
      resto -= candidata.getValorCentimos();
      
      // Mantenemos el indice en la misma posicion 
      // para seleccionar otra unidad de la misma denominacion.
    } else {
      ++indice;
    }
  }

  // Si al final queda resto, significa que no se ha podido representar la cantidad.
  if (resto != 0) {
    throw std::logic_error(
        "No se ha podido representar la cantidad solicitada.");
  }

  return solucion;
}

/**
 * @brief Calcula el cambio mediante el algoritmo alternativo O(m).
 * @details Para cada denominacion calcula cantidad = resto / valor y actualiza
 *          el resto con el operador modulo, sin iterar una vez por moneda.
 * @param cantidadCentimos Cantidad que se desea cambiar, en eurocentimos.
 * @return Solucion con el numero de unidades de cada denominacion.
 */
SolucionCambio CambiadorVoraz::calcularCambioOptimizado(
    std::uint64_t cantidadCentimos) const {

  SolucionCambio solucion;

  std::uint64_t resto = cantidadCentimos;

  // Recorremos las denominaciones de mayor a menor.
  for (std::size_t indice = 0;
       indice < denominaciones_.size();
       ++indice) {

    const Moneda& candidata = denominaciones_[indice];

    const std::uint64_t valor = candidata.getValorCentimos();

    const std::uint64_t cantidad = resto / valor;

    // Si la cantidad es mayor que cero, la incorporamos a la solucion y actualizamos el resto.
    if (cantidad > 0) {
      solucion.agregar(candidata, cantidad);
      resto %= valor;
    }
  }

  // Si al final queda resto, significa que no se ha podido representar la cantidad.
  if (resto != 0) {
    throw std::logic_error(
        "No se ha podido representar la cantidad solicitada.");
  }

  return solucion;
}