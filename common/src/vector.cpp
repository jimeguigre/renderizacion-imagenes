/*
TIPO DE DATO VECTOR DE 3 DIMENSIONES CREADO ESPECIALMENTE PARA EL DESARROLLO DE ESTE PROGRAMA DE
RENDERIZADO DE IMAGENES 3D

INCLUYE LA DEFINICION DE FUNCIONES NO INLINE
*/

#include "vector.hpp"

#include <cmath>

namespace render {

  // calculo del modulo o magnitud
  double vector::magnitude() const {
    return std::sqrt(x_ * x_ + y_ * y_ + z_ * z_);
  }

  // magnitud al cuadrado permite evitar el calculo de la raiz cuadrada (costoso) si se va a
  // elevar al cuadrado la magnitud
  double vector::magnitude_squared() const {
    return x_ * x_ + y_ * y_ + z_ * z_;
  }

  // operador para invertir el signo del vector (no inline)
  vector vector::operator-() const {
    return {-x_, -y_, -z_};
  }

  // otras sobrecargas de operadores no inline
  vector & vector::operator+=(vector const & v) {
    x_ += v.x();
    y_ += v.y();
    z_ += v.z();
    return *this;
  }

  vector & vector::operator*=(double n) {
    x_ *= n;
    y_ *= n;
    z_ *= n;
    return *this;
  }

  vector & vector::operator/=(double n) {
    return *this *= 1 / n;
  }

}  // namespace render
