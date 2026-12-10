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

#include <iostream>
#include <list>
#include <string>

#include "cambio_monedas.h"

/**
 * @brief Funcion principal del programa de cambio de monedas.
 * @param argc Numero de argumentos de la linea de comandos.
 * @param argv Argumentos de la linea de comandos.
 * @return 0 si la ejecucion es correcta o 1 si ocurre un error.
 */
int main(int argc, char* argv[]) {
  bool agrupar = false;
  bool incluir_billetes = false;
  bool optimizado = false;
  bool cantidad_recibida = false;
  std::string cantidad;
  for (int i = 1; i < argc; ++i) {
    std::string argumento = argv[i];
    if (argumento == "-e") {
      agrupar = true;
    } else if (argumento == "-b") {
      incluir_billetes = true;
    } else if (argumento == "-o") {
      optimizado = true;
    } else if (!cantidad_recibida) {
      cantidad = argumento;
      cantidad_recibida = true;
    } else {
      std::cerr << "Error: argumento no válido.\n";
      return 1;
    }
  }
  if (!cantidad_recibida) {
    std::cerr << "Uso: ./monedas [-e] [-b] [-o] <cantidad>\n";
    return 1;
  }
  CambioMonedas cambio(incluir_billetes);
  long centimos = cambio.ConvertirCentimos(cantidad);
  if (centimos == -1) {
    std::cerr << "Error: cantidad no válida.\n";
    return 1;
  }
  std::list<GrupoMonedas> solucion;
  if (optimizado) {
    solucion = cambio.CalcularCambioOptimizado(centimos);
  } else {
    solucion = cambio.CalcularCambio(centimos);
  }
  cambio.MostrarSolucion(solucion, agrupar);
  return 0;
}