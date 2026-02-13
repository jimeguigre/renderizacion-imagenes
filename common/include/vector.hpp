/*
TIPO DE DATO VECTOR DE 3 DIMENSIONES CREADO ESPECIALMENTE PARA EL DESARROLLO DE ESTE PROGRAMA DE
RENDERIZADO DE IMAGENES 3D
INCLUYE LA DECLARACION DE FUNCIONES Y DEFINICION DE LAS FUNCIONES INLINE
*/

#ifndef RENDER_VECTOR_HPP
#define RENDER_VECTOR_HPP

#include <cmath>
#include <stdexcept>

namespace render {

  class vector {
  public:
    vector(double cx, double cy, double cz) : x_{cx}, y_{cy}, z_{cz} { }

    // Getters para las coordenadas del vector (no estrictamente necesaios, pero son una alternativa
    // al uso de [])
    [[nodiscard]] double x() const { return x_; }

    [[nodiscard]] double y() const { return y_; }

    [[nodiscard]] double z() const { return z_; }

    // declaracion de modulo (magnitud)
    [[nodiscard]] double magnitude() const;

    // magnitud al cuadrado permite evitar el calculo de la raiz cuadrada (costoso) si se va a
    // elevar al cuadrado la magnitud
    [[nodiscard]] double magnitude_squared() const;

    // sobrecargar de operador [] para poder acceder y modificar el vector tambien con []
    double & operator[](std::size_t i) {
      switch (i) {
        case 0:  return x_;
        case 1:  return y_;
        case 2:  return z_;
        default: throw std::out_of_range("vector index");
      }
    }

    double operator[](std::size_t i) const {
      switch (i) {
        case 0:  return x_;
        case 1:  return y_;
        case 2:  return z_;
        default: throw std::out_of_range("vector index");
      }
    }

    // Sobrecarga de operadores
    [[nodiscard]] vector operator-() const;
    vector & operator+=(vector const & v);
    vector & operator*=(double n);
    vector & operator/=(double n);

  private:
    // se ha anyadido un guion al final de los nombres de las variables para que los getters puedan
    // llamarse x,y,z (con la barra baja son las variables directamente, privadas)
    double x_, y_, z_;
  };

  // Se escriben aqui las definiciones para que las funciones puedan ser inline
  // Sobrecarga de operadores para operaciones entre vector y escalar
  [[nodiscard]] inline vector operator*(double n, vector const & v) {
    return {v.x() * n, v.y() * n, v.z() * n};
  }

  [[nodiscard]] inline vector operator*(vector const & v, double n) {
    return {v.x() * n, v.y() * n, v.z() * n};
  }

  [[nodiscard]] inline vector operator/(vector const & v, double n) {
    return {v.x() / n, v.y() / n, v.z() / n};
  }

  // Sobrecarga de operadores para operaciones basicas entre vectores
  [[nodiscard]] inline vector operator+(vector const & u, vector const & v) {
    return {u.x() + v.x(), u.y() + v.y(), u.z() + v.z()};
  }

  [[nodiscard]] inline vector operator-(vector const & u, vector const & v) {
    return {u.x() - v.x(), u.y() - v.y(), u.z() - v.z()};
  }

  // Declaracion de productos entre vectores: producto escalar y vectorial
  [[nodiscard]] inline double dot_product(vector const & u, vector const & v) {
    return u.x() * v.x() + u.y() * v.y() + u.z() * v.z();
  }

  [[nodiscard]] inline vector cross_product(vector const & u, vector const & v) {
    return {u.y() * v.z() - u.z() * v.y(), u.z() * v.x() - u.x() * v.z(),
            u.x() * v.y() - u.y() * v.x()};
  }

  // Normalizacion de vector
  [[nodiscard]] inline vector normalize(vector const & v) {
    return v / v.magnitude();
  }

  [[nodiscard]] inline bool operator==(vector const & a, vector const & b) {
    return a.x() == b.x() and a.y() == b.y() and a.z() == b.z();
  }

}  // namespace render

#endif
