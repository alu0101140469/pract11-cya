/**
 * @file  CambiadorVoraz.h
 * @brief Declaracion de la clase CambiadorVoraz.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 */

#ifndef CAMBIADOR_VORAZ_H_
#define CAMBIADOR_VORAZ_H_

#include "Moneda.h"
#include "SolucionCambio.h"

#include <cstdint>
#include <vector>

/**
 * @class CambiadorVoraz
 * @brief Calcula el cambio utilizando denominaciones ordenadas de mayor a menor.
 *
 * Incluye el algoritmo voraz solicitado (seleccion unidad a unidad) y una
 * alternativa que calcula directamente cuantas unidades corresponden a cada
 * denominacion en O(m), siendo m el numero de denominaciones.
 */
class CambiadorVoraz {
 public:
  /**
   * @brief Construye un cambiador con el conjunto de denominaciones indicado.
   * @param denominaciones Denominaciones candidatas, ordenadas de mayor a menor.
   * @throws std::invalid_argument Si el conjunto esta vacio o no esta ordenado
   *         estrictamente de mayor a menor.
   */
  explicit CambiadorVoraz(const std::vector<Moneda>& denominaciones);

  /**
   * @brief Crea las denominaciones de curso legal indicadas en la practica.
   * @param incluirBilletes Si es true, incorpora billetes de 5€ a 500€.
   * @return Denominaciones ordenadas de mayor a menor valor.
   */
  static std::vector<Moneda> crearDenominacionesEuro(bool incluirBilletes);

  /**
   * @brief Calcula el cambio con el algoritmo voraz unidad a unidad.
   * @details El indice solo avanza cuando la denominacion actual deja de ser
   *          factible. Tras seleccionar una moneda, se conserva su posicion,
   *          sin volver al principio del conjunto de candidatos.
   * @param cantidadCentimos Cantidad que se desea cambiar, en eurocentimos.
   * @return Solucion con las denominaciones seleccionadas.
   */
  SolucionCambio calcularCambioVoraz(std::uint64_t cantidadCentimos) const;

  /**
   * @brief Calcula el cambio mediante el algoritmo alternativo O(m).
   * @details Para cada denominacion calcula cantidad = resto / valor y actualiza
   *          el resto con el operador modulo, sin iterar una vez por moneda.
   * @param cantidadCentimos Cantidad que se desea cambiar, en eurocentimos.
   * @return Solucion con el numero de unidades de cada denominacion.
   */
  SolucionCambio calcularCambioOptimizado(
      std::uint64_t cantidadCentimos) const;

 private:
  /** @brief Conjunto de candidatos ordenado por valor descendente. */
  std::vector<Moneda> denominaciones_;
};

#endif