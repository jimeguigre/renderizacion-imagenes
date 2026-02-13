/*
RECOGE TODOS LOS DATOS DEL FICHERO DE ESCENA
*/

// Incluye la cabecera "scene.hpp" con la definicion de la struct Escena
#include "scene.hpp"
#include "vector.hpp"

// Librerias necesarias
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

// Definicion del namespace render
namespace render {

  // Namespace anonimo para funciones internas
  namespace {

    // Funcion que muestra mensaje de error
    void error_escena(std::string const & mensaje, std::string const & linea) {
      // Mensaje de error
      std::cerr << "Error: " << mensaje << "\n";

      // Si la linea no esta vacia imprime la linea
      if (!linea.empty()) {
        std::cerr << "Line: \"" << linea << "\"\n";
      }
      std::exit(EXIT_FAILURE);
    }

    // Funcion que comprueba si quedan datos extra en la linea
    void comprobar_datos_extra(std::istringstream & flujo_texto, std::string const & etiqueta,
                               std::string const & linea) {
      // Ignora espacios al final
      flujo_texto >> std::ws;

      // Si el siguiente caracter del flujo no es eof(end of file), hay datos extra
      if (flujo_texto.peek() != std::char_traits<char>::eof()) {
        // Lee el resto de la linea y muestra el mensaje de error
        std::string extra;
        std::getline(flujo_texto, extra);
        std::cerr << "Error: Extra data after configuration value for key: [" << etiqueta << ":]\n";
        std::cerr << "Extra: \"" << extra << "\"\n";
        std::cerr << "Line: \"" << linea << "\"\n";
        std::exit(EXIT_FAILURE);
      }
    }

    // Funcion para abrir el archivo de escena
    std::ifstream abrir_archivo(std::string const & nombre_archivo) {
      // Flujo de entrada para leer el archivo
      std::ifstream archivo(nombre_archivo);

      // Si no se pudo abrir el archivo, termina el programa
      if (!archivo.is_open()) {
        std::cerr << "Error: Could not open scene file: " << nombre_archivo << "\n";
        std::exit(EXIT_FAILURE);
      }
      // Devuelve el flujo abierto
      return archivo;
    }

    // Funcion para leer un vector de tres valores double
    void leer_vector3(std::istringstream & flujo_texto, std::array<double, 3> & destino,
                      std::string const & mensaje_error, std::string const & linea) {
      // Si no puede leer los tres valores lanza error
      if (!(flujo_texto >> destino[0] >> destino[1] >> destino[2])) {
        error_escena(mensaje_error, linea);
      }
    }

    // Funcion que busca un material por nombre
    std::shared_ptr<Material const> buscar_material(Escena const & escena,
                                                    std::string const & nombre) {
      // Recorre todos los materiales de la escena
      for (auto const & mat_ptr : escena.materiales) {
        // Si encuentra el material con ese nombre, devuelve puntero al material
        if (mat_ptr->nombre == nombre) {
          return mat_ptr;
        }
      }
      // Si no lo encuentra devuelve nullptr
      return nullptr;
    }

    // Funcion que lee los datos de los materiales
    void leer_datos_material(std::istringstream & flujo_texto, Material & mat,
                             std::string const & etiqueta, std::string const & linea) {
      // Si la etiqueta es matte
      if (etiqueta == "matte") {
        mat.tipo = TipoMaterial::matte;
        leer_vector3(flujo_texto, mat.reflectancia, "Invalid matte material parameters", linea);
        comprobar_datos_extra(flujo_texto, etiqueta, linea);

        // Si la etiqueta es metal
      } else if (etiqueta == "metal") {
        mat.tipo = TipoMaterial::metal;
        leer_vector3(flujo_texto, mat.reflectancia, "Invalid metal material parameters", linea);
        if (!(flujo_texto >> mat.difusion)) {
          error_escena("Invalid metal material parameters", linea);
        }
        // Valida que la difusion sea no negativa
        if (mat.difusion < 0.0) {
          error_escena("Invalid metal material parameters", linea);
        }
        comprobar_datos_extra(flujo_texto, etiqueta, linea);

        // Si la etiqueta es refractive
      } else if (etiqueta == "refractive") {
        mat.tipo = TipoMaterial::refractive;
        if (!(flujo_texto >> mat.indice_refraccion)) {
          error_escena("Invalid refractive material parameters", linea);
        }
        // Valida que el indice de refraccion sea positivo
        if (mat.indice_refraccion <= 0.0) {
          error_escena("Invalid refractive material parameters", linea);
        }
        comprobar_datos_extra(flujo_texto, etiqueta, linea);

      } else {
        error_escena("Unknown material type: " + etiqueta, linea);
      }
    }

    // Funcion que procesa una linea con definicion de material
    void procesar_material(std::istringstream & flujo_texto, Escena & escena,
                           std::string const & etiqueta, std::string const & linea) {
      // Crea un objeto Material usando shared_ptr
      auto mat = std::make_shared<Material>();
      flujo_texto >> mat->nombre;

      // Valida que el nombre no este vacio
      if (mat->nombre.empty()) {
        error_escena("Missing material name", linea);
      }
      // Comprobar que el nombre no este repetido
      if (buscar_material(escena, mat->nombre) != nullptr) {
        error_escena("Material with name [" + mat->nombre + "] already exists", linea);
      }

      // Lee los datos del material
      leer_datos_material(flujo_texto, *mat, etiqueta, linea);

      // Valida que los valores de reflectancia esten entre 0.0 y 1.0
      for (double const c : mat->reflectancia) {
        if (c < 0.0 or c > 1.0) {
          if (mat->tipo == TipoMaterial::matte) {
            error_escena("Invalid matte material parameters", linea);
          } else {
            error_escena("Invalid metal material parameters", linea);
          }
        }
      }

      escena.materiales.push_back(mat);
      escena.mapa_materiales[mat->nombre] = mat;  // <-- Correcto: Añadir al mapa
    }

    // Funcion que procesa una esfera
    void procesar_esfera(std::istringstream & flujo_texto, Escena & escena,
                         std::string const & linea) {
      // Crea un objeto Esfera
      Esfera esf;

      // Lee las coordenadas del centro de la esfera
      leer_vector3(flujo_texto, esf.centro, "Invalid sphere parameters", linea);

      // Lee el radio y valida que sea positivo
      if (!(flujo_texto >> esf.radio) or esf.radio <= 0.0) {
        error_escena("Invalid sphere parameters", linea);
      }

      // Lee el nombre del material (variable local)
      std::string nombre_material;
      flujo_texto >> nombre_material;
      if (nombre_material.empty()) {
        error_escena("Invalid sphere parameters", linea);
      }

      // Comprobar que el material existe usando el mapa (más rápido)
      if (escena.mapa_materiales.contains(nombre_material)) {
        esf.material = escena.mapa_materiales.at(nombre_material);  // <-- Asigna el shared_ptr
      } else {
        // El material no se encontró
        error_escena("Material not found: [" + nombre_material + "]", linea);
      }

      // Comprueba que no haya datos extra
      comprobar_datos_extra(flujo_texto, "sphere", linea);

      // Lo añade a la lista de esferas
      escena.esferas.push_back(esf);
    }

    // Funcion que procesa un cilindro
    void procesar_cilindro(std::istringstream & flujo_texto, Escena & escena,
                           std::string const & linea) {
      // Crea un objeto Cilindro
      Cilindro cil;

      // Lee las coordenadas del centro del cilindro
      leer_vector3(flujo_texto, cil.centro, "Invalid cylinder parameters", linea);

      // Lee el radio y valida que sea positivo
      if (!(flujo_texto >> cil.radio) or cil.radio <= 0.0) {
        error_escena("Invalid cylinder parameters", linea);
      }

      // Lee el eje del cilindro
      leer_vector3(flujo_texto, cil.eje, "Invalid cylinder parameters", linea);

      // Lee el nombre del material (variable local)
      std::string nombre_material;
      flujo_texto >> nombre_material;
      if (nombre_material.empty()) {
        error_escena("Invalid cylinder parameters", linea);
      }

      // Comprobar que el material existe usando el mapa (más rápido)
      if (escena.mapa_materiales.contains(nombre_material)) {
        cil.material = escena.mapa_materiales.at(nombre_material);  // <-- Asigna el shared_ptr
      } else {
        // El material no se encontró
        error_escena("Material not found: [" + nombre_material + "]", linea);
      }

      // OPTIMIZACION: Precalcula el vector normalizado del eje y la altura
      vector const eje_vec(cil.eje[0], cil.eje[1], cil.eje[2]);
      cil.h      = eje_vec.magnitude();
      cil.V_norm = normalize(eje_vec);

      // Comprueba que no haya datos extra
      comprobar_datos_extra(flujo_texto, "cylinder", linea);

      // Lo añade a la lista de cilindros
      escena.cilindros.push_back(cil);
    }

    // Funcion que procesa cada linea
    void procesar_linea(std::string const & linea, Escena & escena) {
      // Crea flujo de texto para la linea
      std::istringstream flujo_texto(linea);

      // Variable para la etiqueta
      std::string etiqueta;

      // Lee la primera palabra que es la etiqueta
      flujo_texto >> etiqueta;

      // Comprueba que termina con dos puntos
      if (etiqueta.back() != ':') {
        error_escena("Unknown scene entity: " + etiqueta, "");
      }

      // Eliminar los dos puntos
      etiqueta.pop_back();

      // Si es un material, procesa el material
      if (etiqueta == "matte" or etiqueta == "metal" or etiqueta == "refractive") {
        procesar_material(flujo_texto, escena, etiqueta, linea);
        // Si es una esfera, procesa la esfera
      } else if (etiqueta == "sphere") {
        procesar_esfera(flujo_texto, escena, linea);
        // Si es un cilindro, procesa el cilindro
      } else if (etiqueta == "cylinder") {
        procesar_cilindro(flujo_texto, escena, linea);
        // Si no coincide con ninguna, lanza error
      } else {
        error_escena("Unknown scene entity: " + etiqueta, "");
      }
    }

  }  // namespace

  /// Funcion principal para la lectura del archivo de escena
  Escena lectura_escena_archivo(std::string const & nombre_archivo) {
    // Crea un objeto Escena
    Escena escena;

    // Llamada que abre el archivo de escena
    std::ifstream archivo = abrir_archivo(nombre_archivo);

    // Variable para leer cada linea del archivo
    std::string linea;

    // Bucle linea a linea
    while (std::getline(archivo, linea)) {
      // La linea se ignora si esta vacia
      // Busca el primer caracter que no sea espacio, tabulacion, retorno o salto de linea
      if (linea.find_first_not_of(" \t\r\n") == std::string::npos) {
        continue;
      }

      // Procesacion de la linea leida
      procesar_linea(linea, escena);
    }

    // Se devuelve el objeto Escena con los datos leidos
    return escena;
  }

}  // namespace render
