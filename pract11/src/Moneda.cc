/**
 * @file Moneda.cc
 * @brief Implementacion de la clase Moneda.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 */

#include "Moneda.h"

#include <stdexcept>

/**
 * @brief Construye una denominacion monetaria.
 * @param valorCentimos Valor de la denominacion en eurocentimos.
 * @param etiqueta Texto que se muestra para esta denominacion.
 * @throws std::invalid_argument Si el valor no es positivo o la etiqueta
 *         esta vacia.
 */
Moneda::Moneda(std::uint64_t valorCentimos, const std::string& etiqueta)
    : valorCentimos_(valorCentimos), etiqueta_(etiqueta) {
  // El valor debe ser positivo.
  if (valorCentimos_ == 0) {
    throw std::invalid_argument(
        "Una denominacion debe tener valor positivo.");
  }

  // La etiqueta no puede estar vacia.
  if (etiqueta_.empty()) {
    throw std::invalid_argument(
        "La etiqueta de una denominacion no puede estar vacia.");
  }
}

/** @brief Devuelve el valor de la denominacion en eurocentimos. */
std::uint64_t Moneda::getValorCentimos() const {
  return valorCentimos_;
}

/** @brief Devuelve la etiqueta de presentacion de la denominacion. */
const std::string& Moneda::getEtiqueta() const {
  return etiqueta_;
}