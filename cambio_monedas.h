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

#ifndef CAMBIO_MONEDAS_H_
#define CAMBIO_MONEDAS_H_

#include <list>
#include <string>
#include <vector>

/**
 * @brief Representa un grupo de monedas del mismo valor.
 */
struct GrupoMonedas {
  int valor;
  long cantidad;
};

/**
 * @brief Clase que resuelve el problema del cambio de monedas
 * mediante algoritmos voraces.
 */
class CambioMonedas {
 public:
  /**
   * @brief Constructor de la clase CambioMonedas.
   */
  CambioMonedas(bool incluir_billetes);

  /**
   * @brief Calcula el cambio mediante el algoritmo voraz basico.
   */
  std::list<GrupoMonedas> CalcularCambio(long restante) const;

  /**
   * @brief Calcula el cambio mediante el algoritmo voraz optimizado.
   */
  std::list<GrupoMonedas> CalcularCambioOptimizado(long restante) const;

  /**
   * @brief Convierte una cantidad de euros a centimos.
   */
  long ConvertirCentimos(std::string cantidad) const;

  /**
   * @brief Muestra la solucion y el numero total de monedas.
   */
  void MostrarSolucion(const std::list<GrupoMonedas>& solucion, bool agrupar) const;

 private:
  /**
   * @brief Formatea el valor de una moneda en euros o centimos.
   */
  std::string FormatearMoneda(int moneda) const;

  bool incluir_billetes_;
  std::vector<int> monedas_;
};

#endif