/**
 * @file ParserCantidad.h
 * @brief Declaracion de la clase ParserCantidad.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 */

#ifndef PARSER_CANTIDAD_H_
#define PARSER_CANTIDAD_H_

#include <cstdint>
#include <string>

/**
 * @class ParserCantidad
 * @brief Valida y convierte una cantidad decimal de euros a un entero de centimos.
 */
class ParserCantidad {
 public:
  /**
   * @brief Convierte una cadena de euros a eurocentimos.
   * @param texto Cantidad no negativa, con punto o coma decimal opcional.
   * @param centimos Variable donde se deposita el resultado.
   * @param error Mensaje descriptivo si la conversion no es valida.
   * @return true si la conversion se realiza correctamente.
   * @details Se admiten como maximo dos decimales no nulos, los ceros
   *          adicionales a la derecha son equivalentes (por ejemplo 1.230).
   */
  static bool convertirAEurocentimos(const std::string& texto,
                                     std::uint64_t& centimos,
                                     std::string& error);
};

#endif