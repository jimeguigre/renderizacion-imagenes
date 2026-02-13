/*
RECOGE TODOS LOS DATOS DEL FICHERO DE ESCENA
*/

// Uso de guardas de inclusion para evitar inclusiones multiples
#ifndef RENDER_SCENE_HPP
#define RENDER_SCENE_HPP

// Inclusion de las librerias necesarias
#include <array>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "vector.hpp"

namespace render {

  // Tipo de material (tres opciones guardadas en un tipo enumerado)
  enum class TipoMaterial { matte, metal, refractive };

  // Estructura que representa un material de la escena (con valores por defecto dados en el
  // enunciado)
  struct Material {
    // Nombre del material
    std::string nombre = "nombre";

    // Tipo de material (por defecto mate)
    TipoMaterial tipo = TipoMaterial::matte;

    // Parametros adicionales del material
    // Reflectancia del material, para matte y metal
    std::array<double, 3> reflectancia{0.0, 0.0, 0.0};
    // Difusion para metal
    double difusion{0.0};
    // Indice de refraccion para refractive
    double indice_refraccion{1.0};
  };

  // Estructura que representa una esfera
  struct Esfera {
    // Coordenadas del centro de la esfera
    std::array<double, 3> centro{0.0, 0.0, 0.0};

    // Radio de la esfera
    double radio{1.0};

    // Nombre del material asociado a la esfera
    std::shared_ptr<Material const> material = nullptr;
  };

  // Estructura que representa un cilindro
  struct Cilindro {
    // Coordenadas del centro del cilindro
    std::array<double, 3> centro{0.0, 0.0, 0.0};

    // Radio del cilindro
    double radio{1.0};

    // Eje del cilindro
    std::array<double, 3> eje{0.0, 1.0, 0.0};

    // Nombre del material del cilindro
    std::shared_ptr<Material const> material = nullptr;

    // OPTIMIZACION: Vector normalizado del eje del cilindro y altura
    // esto evita la necesidad de repetir este calculo cada vez que se estudie una misma figura
    vector V_norm{0.0, 0.0, 0.0};
    double h = 0.0;
  };

  // Estructura de una escena
  struct Escena {
    // Lista de materiales
    // USAR UN VECTOR DE PUNTEROS COMPARTIDOS
    std::vector<std::shared_ptr<Material>> materiales;
    std::vector<Esfera> esferas;
    std::vector<Cilindro> cilindros;

    // no es necesario, pero mapear los materiales puede mejorar el rendimiento
    std::map<std::string, std::shared_ptr<Material>> mapa_materiales;
  };

  // Funcion que scene.txt y devuelve objeto Escena
  // args. & paso por referencia para evitar copia innecesaria y const para evitar modificaciones
  Escena lectura_escena_archivo(std::string const & nombre_archivo);

}  // namespace render

// Fin de las guardas de inclusion
#endif
