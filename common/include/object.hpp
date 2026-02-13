/*
OPERACIONES DE CALCULO DE INTERSECCION CON ESFERAS Y CILINDROS
*/

#ifndef RENDER_OBJECT_HPP
#define RENDER_OBJECT_HPP

// Incluye las cabeceras necesarias
#include "ray.hpp"
#include "scene.hpp"
#include "vector.hpp"

namespace render {

  // estructura para la base del cilindro (disco)
  struct Disk {
    vector center;  // centro del disco
    vector normal;  // normal unitaria al plano
    double radius;  // radio del disco
  };

  // estructura para la superficie lateral del cilindro
  struct CylinderLateral {
    vector center;  // centro del cilindro
    vector axis;    // eje normalizado
    double height;  // altura del cilindro
    double radius;  // radio del cilindro
  };

  // estructura para las dos bases del cilindro
  struct CylinderBases {
    vector center;  // centro del cilindro
    vector axis;    // eje normalizado
    double height;  // altura total
    double radius;  // radio
  };

  // funciones de interseccion. Devuelven bool pero tambien "devuelven" a traves de la modificacion
  // de t, pasado por referencia

  // Interseccion entre rayo y esfera
  [[nodiscard]] bool intersect_sphere(Ray const & ray, Esfera const & esfera, double & t);

  // Interseccion entre rayo y cilindro completo (superficie + bases)
  [[nodiscard]] bool intersect_cylinder(Ray const & ray, Cilindro const & cilindro, double & t);

}  // namespace render

#endif  // RENDER_OBJECT_HPP
