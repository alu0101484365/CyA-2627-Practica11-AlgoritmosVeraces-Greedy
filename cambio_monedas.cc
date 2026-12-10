/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Grado en Ingeniería Informática
 * Asignatura: Computabilidad y Algoritmia
 * Curso: 2º
 * Práctica 1: Contenedores asociativos
 * Autor: Raúl Navarro Cobos
 * Correo: alu0101484365@ull.edu.es
 * Fecha: 10/09/2026
 * Archivo alphabet.cc: programa donde se definen los métodos la clase Alphabet
 * Historial de revisiones:
 *   20/09/2026 - Creación del código
 */ 


#include "cambio_monedas.h"

#include <iostream>
#include <limits>

/**
 * @brief Inicializa el conjunto de monedas y billetes disponibles.
 * @param incluir_billetes Indica si se deben incluir los billetes.
 */ 
CambioMonedas::CambioMonedas(bool incluir_billetes) : incluir_billetes_(incluir_billetes), monedas_{200, 100, 50, 37, 20, 10, 5, 2, 1} {
  if (incluir_billetes) {
    monedas_.insert(monedas_.begin(),{50000, 20000, 10000, 5000, 2137, 2000, 1000, 500});
  }
}

/**
 * @brief Calcula el cambio seleccionando las monedas de mayor
 * valor factible mediante restas sucesivas.
 * @param restante Cantidad de dinero en centimos.
 * @return Lista de grupos de monedas que forman la solucion.
 */
std::list<GrupoMonedas> CambioMonedas::CalcularCambio(long restante) const {
  std::list<GrupoMonedas> solucion;
  for (int moneda : monedas_) {
    long cantidad = 0;
    while (restante >= moneda) {
      restante -= moneda;
      ++cantidad;
    }
    if (cantidad > 0) {
      solucion.push_back({moneda, cantidad});
    }
  }
  return solucion;
}

/**
 * @brief Calcula el cambio mediante divisiones enteras y restos,
 * con una complejidad temporal O(m).
 * @param restante Cantidad de dinero en centimos.
 * @return Lista de grupos de monedas que forman la solucion.
 */
std::list<GrupoMonedas> CambioMonedas::CalcularCambioOptimizado(long restante) const {
  std::list<GrupoMonedas> solucion;
  for (int moneda : monedas_) {
    long cantidad = restante / moneda;
    restante %= moneda;
    if (cantidad > 0) {
      solucion.push_back({moneda, cantidad});
    }
  }
  return solucion;
}

/**
 * @brief Convierte una cantidad de euros a centimos sin utilizar
 * numeros en coma flotante.
 * @param cantidad Cadena de texto con la cantidad de euros.
 * @return Cantidad en centimos o -1 si la entrada no es valida.
 */
long CambioMonedas::ConvertirCentimos(std::string cantidad) const {
  if (cantidad.empty() || cantidad == ".") {
    return -1;
  }
  auto punto = cantidad.find('.');
  if (punto == std::string::npos) {
    cantidad += "00";
  } else {
    auto decimales = cantidad.size() - punto - 1;
    if (decimales > 2) {
      return -1;
    }
    cantidad.erase(punto, 1);
    cantidad.append(2 - decimales, '0');
  }
  long centimos = 0;
  for (char cifra : cantidad) {
    if (cifra < '0' || cifra > '9') {
      return -1;
    }
    int digito = cifra - '0';
    // if (centimos > (std::numeric_limits<long>::max() - digito) / 10) return -1;
    centimos = centimos * 10 + digito;
  }
  return centimos;
}

/**
 * @brief Convierte el valor de una moneda a su representacion en euros o centimos.
 * @param moneda Valor de la moneda en centimos.
 * @return Cadena de texto con el valor y su simbolo monetario.
 */
std::string CambioMonedas::FormatearMoneda(int moneda) const {
  if (moneda >= 100) {
    int euros = moneda / 100;
    int centimos = moneda % 100;
    if (centimos == 0) {
      return std::to_string(euros) + "€";
    }
    if (centimos < 10) {
      return std::to_string(euros) + ",0" + std::to_string(centimos) + "€";
    }
    return std::to_string(euros) + "," + std::to_string(centimos) + "€";
  }
  return std::to_string(moneda) + "¢";
}

/**
 * @brief Muestra las monedas seleccionadas y su cantidad total, permitiendo agrupar las monedas del mismo valor.
 * @param solucion Lista de grupos de monedas seleccionados.
 * @param agrupar Indica si las monedas se muestran agrupadas.
 */
void CambioMonedas::MostrarSolucion(const std::list<GrupoMonedas>& solucion, bool agrupar) const {
  long total_monedas = 0;
  bool primera_moneda = true;
  std::cout << "Solución: ";
  for (const GrupoMonedas& grupo : solucion) {
    long repeticiones = grupo.cantidad;
    if (agrupar) {
      repeticiones = 1;
    }
    for (long i = 0; i < repeticiones; ++i) {
      if (!primera_moneda) {
        std::cout << ", ";
      }
      if (agrupar && grupo.cantidad > 1) {
        std::cout << grupo.cantidad << "x";
      }
      std::cout << FormatearMoneda(grupo.valor);
      primera_moneda = false;
    }
    total_monedas += grupo.cantidad;
  }
  std::cout << '\n';
  if (incluir_billetes_) {
    std::cout << "Total billetes o monedas: ";
  } else {
    std::cout << "Total monedas: ";
  }
  std::cout << total_monedas << '\n';
}