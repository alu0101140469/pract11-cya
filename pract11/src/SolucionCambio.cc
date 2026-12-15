/**
 * @file SolucionCambio.cc
 * @brief Implementacion de la clase SolucionCambio.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 */

#include "SolucionCambio.h"

#include <limits>
#include <sstream>
#include <stdexcept>

/**
 * @brief Construye una entrada de la solucion.
 * @param moneda Denominacion monetaria.
 * @param cantidad Numero de unidades de la denominacion.
 */
ElementoCambio::ElementoCambio(const Moneda& moneda, std::uint64_t cantidad)
    : moneda(moneda), cantidad(cantidad) {
}

/**
 * @brief Agrega unidades de una denominacion a la solucion.
 * @param moneda Denominacion que se incorpora.
 * @param cantidad Numero de unidades (por defecto una).
 * @throws std::overflow_error Si el contador total o el de la denominacion
 *         excederia el rango.
 */
void SolucionCambio::agregar(const Moneda& moneda, std::uint64_t cantidad) {
  if (cantidad == 0) {
    return;
  }
  // Comprobamos que no se desborde el contador total ni el de la denominacion.
  const std::uint64_t maximo = std::numeric_limits<std::uint64_t>::max();

  if (cantidad > maximo - numeroTotal_) {
    throw std::overflow_error(
        "El numero total de unidades es demasiado grande.");
  }

  // Si la ultima entrada es de la misma denominacion, sumamos las cantidades.
  if (!elementos_.empty() &&
      elementos_.back().moneda.getValorCentimos() ==
          moneda.getValorCentimos()) {

    // Comprobamos que no se desborde el contador de la denominacion.
    if (cantidad > maximo - elementos_.back().cantidad) {
      throw std::overflow_error(
          "El numero de unidades de una denominacion es demasiado grande.");
    }

    // Sumamos la cantidad a la ultima entrada.
    elementos_.back().cantidad += cantidad;
  } else {
    // Creamos una nueva entrada para la denominacion.
    elementos_.push_back(ElementoCambio(moneda, cantidad));
  }

  // Actualizamos el contador total.
  numeroTotal_ += cantidad;
}

/** @brief Devuelve el numero total de monedas y billetes de la solucion. */
std::uint64_t SolucionCambio::getNumeroTotal() const {
  return numeroTotal_;
}

/**
 * @brief Genera la solucion en formato de texto.
 * @param agrupada Si es true muestra cantidades como "2×2€", y si es false
 *                 repite la etiqueta de cada unidad.
 * @return Texto separado por comas, sin llaves.
 */
std::string SolucionCambio::formatear(bool agrupada) const {
  std::ostringstream salida;
  bool primera = true;

  // Recorremos las entradas de la solucion.
  for (std::size_t i = 0; i < elementos_.size(); ++i) {
    const ElementoCambio& elemento = elementos_[i];

    // Si no es la primera entrada, añadimos una coma y un espacio.
    if (!primera) {
      salida << ", ";
    }

    primera = false;

    // Formateamos la entrada segun el modo agrupado o no.
    if (agrupada) {
      if (elemento.cantidad > 1) {
        salida << elemento.cantidad << "×";
      }

      salida << elemento.moneda.getEtiqueta();
    } else {
    // Repetimos la etiqueta de cada unidad.
      for (std::uint64_t unidad = 0;
           unidad < elemento.cantidad;
           ++unidad) {

        if (unidad > 0) {
          salida << ", ";
        }

        salida << elemento.moneda.getEtiqueta();
      }
    }
  }

  // Devolvemos el texto generado.
  return salida.str();
}