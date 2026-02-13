/*
TIPO DE DATO RAYO
CONTIENE DOS VECTORES DEL TIPO CREADO EN LA CLASE VECTOR PARA DEFINIR:
- PUNTO DE ORIGEN (tridimendional)
- DIRECCION
*/

#include "ray.hpp"
#include "vector.hpp"

namespace render {

  // constructor con origen y direccion del rayo
  Ray::Ray(vector const & origin, vector const & direction)
      : origin_(origin), direction_(direction) { }

  vector const & Ray::origin() const {
    return origin_;  // devuelve el origen del rayo
  }

  vector const & Ray::direction() const {
    return direction_;  // devuelve la direccion del rayo
  }

  vector Ray::at(double t) const {
    return origin_ + t * direction_;  // para saber donde esta el rayo en un instante t
  }

}  // namespace render
