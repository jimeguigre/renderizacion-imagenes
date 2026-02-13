#include <cmath>
#include <gtest/gtest.h>
#include <stdexcept>

#include "vector.hpp"

// Objetivo: Comprobar que la magnitud de un vector nulo es cero.
TEST(test_vector, magnitude_zero) {
  render::vector const vec{0.0, 0.0, 0.0};
  EXPECT_DOUBLE_EQ(vec.magnitude(), 0.0);
}

// Objetivo: Comprobar la magnitud para coordenadas positivas.
TEST(test_vector, magnitude_positive) {
  render::vector const vec{3.0, 4.0, 0.0};
  EXPECT_DOUBLE_EQ(vec.magnitude(), 5.0);
}

// Objetivo: Comprobar que la magnitud es positiva aunque las coordenadas sean negativas.
TEST(test_vector, magnitude_negative) {
  render::vector const vec{-3.0, -4.0, 0.0};
  EXPECT_DOUBLE_EQ(vec.magnitude(), 5.0);
}

// Objetivo: Comprobar el cálculo del módulo al cuadrado.
TEST(test_vector, magnitude_squared) {
  render::vector const v{3.0, 4.0, 0.0};
  EXPECT_DOUBLE_EQ(v.magnitude_squared(), 25.0);
}

// Objetivo: Comprobar el acceso de lectura a las componentes del vector usando el operador [].
TEST(test_vector, acceso_por_indice) {
  render::vector const v{1.0, -2.0, 3.0};
  EXPECT_DOUBLE_EQ(v[0], 1.0);
  EXPECT_DOUBLE_EQ(v[1], -2.0);
  EXPECT_DOUBLE_EQ(v[2], 3.0);
}

// Objetivo: Comprobar la modificación de las componentes del vector usando el operador [].
TEST(test_vector, modificacion_por_indice) {
  render::vector v{1.0, 2.0, 3.0};
  v[0] = 10.0;
  v[1] = 20.0;
  v[2] = 30.0;
  EXPECT_DOUBLE_EQ(v.x(), 10.0);
  EXPECT_DOUBLE_EQ(v.y(), 20.0);
  EXPECT_DOUBLE_EQ(v.z(), 30.0);
}

// Objetivo: Comprobar que el acceso fuera del rango [0, 2] lanza la excepción std::out_of_range.
TEST(test_vector, acceso_fuera_de_rango) {
  render::vector v{1.0, 2.0, 3.0};
  EXPECT_THROW(v[3], std::out_of_range);
}

// Objetivo: Comprobar que el operador unitario de negación invierte correctamente los signos de
// todas las componentes.
TEST(test_vector, negativo) {
  render::vector const vec{1.0, -2.0, 3.0};
  render::vector const result = -vec;
  EXPECT_DOUBLE_EQ(result.x(), -1.0);
  EXPECT_DOUBLE_EQ(result.y(), 2.0);
  EXPECT_DOUBLE_EQ(result.z(), -3.0);
}

// Objetivo: Comprobar la multiplicación de un vector por un escalar (vector * escalar).
TEST(test_vector, producto) {
  render::vector const vec{1.0, -2.0, 3.0};
  double const n              = 2.0;
  render::vector const result = vec * n;
  EXPECT_DOUBLE_EQ(result.x(), 2.0);
  EXPECT_DOUBLE_EQ(result.y(), -4.0);
  EXPECT_DOUBLE_EQ(result.z(), 6.0);
}

// Objetivo: Comprobar la multiplicación de un escalar por un vector (escalar * vector).
TEST(test_vector, producto2) {
  render::vector const vec{1.0, -2.0, 3.0};
  double const n              = 2.0;
  render::vector const result = n * vec;
  EXPECT_DOUBLE_EQ(result.x(), 2.0);
  EXPECT_DOUBLE_EQ(result.y(), -4.0);
  EXPECT_DOUBLE_EQ(result.z(), 6.0);
}

// Objetivo: Comprobar la división de un vector por un escalar.
TEST(test_vector, division) {
  render::vector const vec{1.0, -2.0, 3.0};
  double const n              = 2.0;
  render::vector const result = vec / n;
  EXPECT_DOUBLE_EQ(result.x(), 0.5);
  EXPECT_DOUBLE_EQ(result.y(), -1.0);
  EXPECT_DOUBLE_EQ(result.z(), 1.5);
}

// Objetivo: Comprobar que la división por cero resulta en valores infinitos (std::isinf).
TEST(test_vector, division_zero) {
  render::vector const vec{1.0, 2.0, 3.0};
  double const n              = 0.0;
  render::vector const result = vec / n;
  EXPECT_TRUE(std::isinf(result.x()));
  EXPECT_TRUE(std::isinf(result.y()));
  EXPECT_TRUE(std::isinf(result.z()));
}

// Objetivo: Comprobar la suma de dos vectores.
TEST(test_vector, suma) {
  render::vector const a{3.0, 4.0, 0.0};
  render::vector const b{-1.0, 2.0, 3.0};
  render::vector const result = a + b;
  EXPECT_DOUBLE_EQ(result.x(), 2.0);
  EXPECT_DOUBLE_EQ(result.y(), 6.0);
  EXPECT_DOUBLE_EQ(result.z(), 3.0);
}

// Objetivo: Comprobar la resta de dos vectores.
TEST(test_vector, resta) {
  render::vector const a{3.0, 4.0, -1.0};
  render::vector const b{-1.0, 2.0, 3.0};
  render::vector const result = a - b;
  EXPECT_DOUBLE_EQ(result.x(), 4.0);
  EXPECT_DOUBLE_EQ(result.y(), 2.0);
  EXPECT_DOUBLE_EQ(result.z(), -4.0);
}

// Objetivo: Comprobar la sobrecarga del operador de asignación += para la suma de vectores.
TEST(test_vector, sobrecarga_suma) {
  render::vector a{3.0, 4.0, 0.0};
  render::vector const b{-1.0, 2.0, 3.0};
  a += b;
  EXPECT_DOUBLE_EQ(a.x(), 2.0);
  EXPECT_DOUBLE_EQ(a.y(), 6.0);
  EXPECT_DOUBLE_EQ(a.z(), 3.0);
}

// Objetivo: Comprobar la sobrecarga del operador de asignación *= para la multiplicación por
// escalar.
TEST(test_vector, sobrecarga_producto) {
  render::vector a{3.0, 4.0, -1.0};
  double const n = 1.5;
  a *= n;
  EXPECT_DOUBLE_EQ(a.x(), 4.5);
  EXPECT_DOUBLE_EQ(a.y(), 6.0);
  EXPECT_DOUBLE_EQ(a.z(), -1.5);
}

// Objetivo: Comprobar la sobrecarga del operador de asignación /= para la división por escalar.
TEST(test_vector, sobrecarga_division) {
  render::vector a{3.0, 4.0, -1.0};
  double const n = 1.0;
  a /= n;
  EXPECT_DOUBLE_EQ(a.x(), 3.0);
  EXPECT_DOUBLE_EQ(a.y(), 4.0);
  EXPECT_DOUBLE_EQ(a.z(), -1.0);
}

// Objetivo: Comprobar el cálculo del producto escalar (producto punto) entre dos vectores.
TEST(test_vector, dot_product) {
  render::vector const a{2.0, -3.0, 4.0};
  render::vector const b{-1.0, -2.0, 3.0};
  EXPECT_DOUBLE_EQ(render::dot_product(a, b), 16.0);
}

// Objetivo: Comprobar el cálculo del producto vectorial (producto cruz) entre dos vectores.
TEST(test_vector, cross_product) {
  render::vector const a{1.0, 0.0, 0.0};
  render::vector const b{0.0, -10.0, -5.0};
  render::vector const result = render::cross_product(a, b);
  EXPECT_DOUBLE_EQ(result.x(), 0.0);
  EXPECT_DOUBLE_EQ(result.y(), 5.0);
  EXPECT_DOUBLE_EQ(result.z(), -10.0);
}

// Objetivo: Comprobar que la función normaliza un vector a magnitud 1.0.
TEST(test_vector, normalize) {
  render::vector const vec{3.0, 4.0, 0.0};
  render::vector const result = render::normalize(vec);
  EXPECT_DOUBLE_EQ(result.x(), 0.6);
  EXPECT_DOUBLE_EQ(result.y(), 0.8);
  EXPECT_DOUBLE_EQ(result.z(), 0.0);
}

// Objetivo: Comprobar que la normalización de un vector nulo produce valores NaN (isnan).
TEST(test_vector, normalize_zero) {
  render::vector const vec{0.0, 0.0, 0.0};
  render::vector const result = render::normalize(vec);
  EXPECT_TRUE(std::isnan(result.x()));
  EXPECT_TRUE(std::isnan(result.y()));
  EXPECT_TRUE(std::isnan(result.z()));
}

// Objetivo: Comprobar que el operador de igualdad (==) funciona correctamente para vectores
// idénticos y diferentes.
TEST(test_vector, comparacion) {
  render::vector const a{1.0, 2.0, 3.0};
  render::vector const b{1.0, 2.0, 3.0};
  render::vector const c{1.0, 2.0, 0.0};
  EXPECT_TRUE(a == b);
  EXPECT_FALSE(a == c);
}
