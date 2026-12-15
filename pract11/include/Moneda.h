/**
 * @file Moneda.h
 * @brief Declaracion de la clase Moneda.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 */

#ifndef MONEDA_H_
#define MONEDA_H_

#include <cstdint>
#include <string>

/**
 * @class Moneda
 * @brief Representa una denominacion monetaria expresada en eurocentimos.
 *
 * El valor se almacena como un entero para evitar errores de precision de
 * coma flotante durante el calculo del cambio.
 */
class Moneda {
 public:
  /**
   * @brief Construye una denominacion monetaria.
   * @param valorCentimos Valor de la denominacion en eurocentimos.
   * @param etiqueta Texto que se muestra para esta denominacion.
   * @throws std::invalid_argument Si el valor no es positivo o la etiqueta
   *         esta vacia.
   */
  Moneda(std::uint64_t valorCentimos, const std::string& etiqueta);

  /** @brief Devuelve el valor de la denominacion en eurocentimos. */
  std::uint64_t getValorCentimos() const;

  /** @brief Devuelve la etiqueta de presentacion de la denominacion. */
  const std::string& getEtiqueta() const;

 private:
  /** @brief Valor entero de la denominacion en eurocentimos. */
  std::uint64_t valorCentimos_;

  /** @brief Etiqueta visible, por ejemplo "2€" o "50¢". */
  std::string etiqueta_;
};

#endif