/**
 * @file SolucionCambio.h
 * @brief Declaracion de la clase SolucionCambio.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 */

#ifndef SOLUCION_CAMBIO_H_
#define SOLUCION_CAMBIO_H_

#include "Moneda.h"

#include <cstdint>
#include <string>
#include <vector>

/**
 * @struct ElementoCambio
 * @brief Cantidad de unidades utilizadas de una denominacion concreta.
 */
struct ElementoCambio {
  /** @brief Denominacion monetaria utilizada. */
  Moneda moneda;

  /** @brief Numero de unidades de esa denominacion. */
  std::uint64_t cantidad;

  /**
   * @brief Construye una entrada de la solucion.
   * @param moneda Denominacion monetaria.
   * @param cantidad Numero de unidades de la denominacion.
   */
  ElementoCambio(const Moneda& moneda, std::uint64_t cantidad);
};

/**
 * @class SolucionCambio
 * @brief Almacena y presenta el conjunto de monedas o billetes de una solucion.
 *
 * Las entradas se conservan en el orden en que se incorporan, de mayor a 
 * menor denominacion.
 */
class SolucionCambio {
 public:
  /**
   * @brief Incorpora unidades de una denominacion a la solucion.
   * @param moneda Denominacion que se incorpora.
   * @param cantidad Numero de unidades (por defecto una).
   * @throws std::overflow_error Si el contador total o el de la denominacion
   *         excederia el rango.
   */
  void agregar(const Moneda& moneda, std::uint64_t cantidad = 1);

  /** @brief Devuelve el numero total de monedas y billetes de la solucion. */
  std::uint64_t getNumeroTotal() const;

  /**
   * @brief Genera la solucion en formato de texto.
   * @param agrupada Si es true muestra cantidades como "2×2€", y si es false
   *                 repite la etiqueta de cada unidad.
   * @return Texto separado por comas, sin llaves.
   */
  std::string formatear(bool agrupada) const;

 private:
  /** @brief Entradas de la solucion, ordenadas por seleccion voraz. */
  std::vector<ElementoCambio> elementos_;

  /** @brief Suma de las unidades incorporadas a la solucion. */
  std::uint64_t numeroTotal_ = 0;
};

#endif