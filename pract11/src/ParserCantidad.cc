/**
 * @file ParserCantidad.cc
 * @brief Implementacion de la clase ParserCantidad.
 * @author Daniel Palenzuela Álvarez alu0101140469
 * @date 15/12/2026
 * Practica 11 Algoritmos Voraces: Cambio de Monedas
 * CyA - Algoritmia, curso 2026-2027
 */

#include "ParserCantidad.h"

#include <limits>

namespace {

/**
 * @brief Comprueba que una cadena no vacia contiene exclusivamente digitos.
 */
bool contieneSoloDigitos(const std::string& texto) {
  if (texto.empty()) {
    return false;
  }

  for (std::size_t i = 0; i < texto.size(); ++i) {
    if (texto[i] < '0' || texto[i] > '9') {
      return false;
    }
  }

  return true;
}

/**
 * @brief Convierte una secuencia de digitos en entero con control de desbordamiento.
 * @param texto Secuencia de digitos.
 * @param valor Resultado de la conversion.
 * @return true si la conversion cabe en uint64_t.
 */
bool convertirEntero(const std::string& texto, std::uint64_t& valor) {
  valor = 0;

  const std::uint64_t maximo =
      std::numeric_limits<std::uint64_t>::max();

  for (std::size_t i = 0; i < texto.size(); ++i) {
    const std::uint64_t digito =
        static_cast<std::uint64_t>(texto[i] - '0');

    if (valor > (maximo - digito) / 10) {
      return false;
    }

    valor = valor * 10 + digito;
  }

  return true;
}

}

/**
 * @brief Convierte una cadena de euros a eurocentimos.
 * @param texto Cantidad no negativa, con punto o coma decimal opcional.
 * @param centimos Variable donde se deposita el resultado.
 * @param error Mensaje descriptivo si la conversion no es valida.
 * @return true si la conversion se realiza correctamente.
 */
bool ParserCantidad::convertirAEurocentimos(
    const std::string& texto,
    std::uint64_t& centimos,
    std::string& error) {

  centimos = 0;
  error.clear();

  // La cadena no puede estar vacia.
  if (texto.empty()) {
    error = "La cantidad esta vacia.";
    return false;
  }

  // Buscamos el separador decimal, si existe.
  const std::size_t separador = texto.find_first_of(".,");

  std::string parteEuros = texto;
  std::string parteCentimos;

  // Si hay separador, separamos la parte entera de la fraccionaria.
  if (separador != std::string::npos) {
    parteEuros = texto.substr(0, separador);
    parteCentimos = texto.substr(separador + 1);

    // La cantidad debe contener al menos un digito.
    if (parteEuros.empty() && parteCentimos.empty()) {
      error = "La cantidad debe contener al menos un digito.";
      return false;
    }

    // No se permite mas de un separador decimal.
    if (texto.find_first_of(".,", separador + 1) != std::string::npos) {
      error = "Utiliza un unico separador decimal (punto o coma).";
      return false;
    }
  }

  // Si la parte entera esta vacia, la consideramos cero.
  if (parteEuros.empty()) {
    parteEuros = "0";
  }

  // Comprobamos que ambas partes contienen solo digitos.
  if (!contieneSoloDigitos(parteEuros)) {
    error = "La parte entera de la cantidad no es valida.";
    return false;
  }

  // Comprobamos que la parte decimal contiene solo digitos y no tiene mas de dos cifras.
  if (!parteCentimos.empty() && !contieneSoloDigitos(parteCentimos)) {
    error = "La parte decimal de la cantidad no es valida.";
    return false;
  }

  // Si la parte decimal tiene mas de dos cifras, comprobamos que las adicionales son ceros.
  if (parteCentimos.size() > 2) {
    for (std::size_t i = 2; i < parteCentimos.size(); ++i) {
      if (parteCentimos[i] != '0') {
        error =
            "La cantidad no puede tener fracciones inferiores a un centimo.";
        return false;
      }
    }

    parteCentimos.resize(2);
  }

  // Si la parte decimal tiene menos de dos cifras, completamos con ceros a la derecha.
  while (parteCentimos.size() < 2) {
    parteCentimos.push_back('0');
  }

  std::uint64_t euros = 0;
  std::uint64_t fraccion = 0;

  // Convertimos ambas partes a enteros, con control de desbordamiento.
  if (!convertirEntero(parteEuros, euros) ||
      !convertirEntero(parteCentimos, fraccion)) {
    error = "La cantidad es demasiado grande.";
    return false;
  }

  // Comprobamos que la conversion a centimos no desborde el rango de uint64_t.
  const std::uint64_t maximo =
      std::numeric_limits<std::uint64_t>::max();

  // euros * 100 + fraccion <= maximo
  if (euros > (maximo - fraccion) / 100) {
    error = "La cantidad es demasiado grande.";
    return false;
  }

  // Calculamos el resultado final en centimos.
  centimos = euros * 100 + fraccion;

  return true;
}