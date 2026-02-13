/*
TIPO DE DATO RAYO
CONTIENE DOS VECTORES DEL TIPO CREADO EN LA CLASE VECTOR PARA DEFINIR:
- PUNTO DE ORIGEN (tridimendional)
- DIRECCION
*/

#ifndef RENDER_RAY_HPP
#define RENDER_RAY_HPP

#include "vector.hpp"

// clase que representa un rayo en 3D

namespace render {

  // clase rayo en render
  class Ray {
    vector origin_;     // origen del rayo
    vector direction_;  // direccion del rayo
  public:
    // el rayo es un vector definido por un origen y una direccion
    Ray(vector const & origin, vector const & direction);

    [[nodiscard]] vector const & origin() const;  // devuelve el origen del rayo

    [[nodiscard]] vector const & direction() const;  // devuelve la dirección del rayo

    // Devuelve el punto a lo largo del rayo para un parametro t (punto = origen + t * dirección)
    // para saber donde está el rayo en un instante t
    [[nodiscard]] vector at(double t) const;
  };

}  // namespace render

#endif
