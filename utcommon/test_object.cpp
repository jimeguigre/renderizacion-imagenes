#include "object.hpp"
#include "ray.hpp"
#include "scene.hpp"
#include "vector.hpp"
#include <cmath>
#include <gtest/gtest.h>

using namespace render;

// TESTS DE LA ESFERA
namespace {

  // Función auxiliar para crear una esfera
  Esfera make_esfera(double cx, double cy, double cz, double r) {
    Esfera e;
    e.centro = {cx, cy, cz};
    e.radio  = r;
    return e;
  }

}  // namespace

// Intersección válida
// Objetivo: Comprobar que un rayo que apunta directamente a la esfera encuentra la intersección más
// cercana (t > 0).
TEST(SphereTest, IntersectsWithRay) {
  Ray const ray(vector(0.0, 0.0, 0.0), vector(0.0, 0.0, -1.0));
  Esfera const esfera = make_esfera(0.0, 0.0, -5.0, 1.0);
  double t            = -1.0;

  EXPECT_TRUE(intersect_sphere(ray, esfera, t));
  EXPECT_GT(t, 0.0);
}

// Sin intersección (rayo paralelo)
// Objetivo: Comprobar que un rayo que pasa paralelo a la esfera y fuera de su radio no encuentra
// ninguna intersección.
TEST(SphereTest, NoIntersectionWithRay) {
  Ray const ray(vector(0.0, 0.0, 0.0), vector(0.0, 1.0, 0.0));  // paralelo al eje Y
  Esfera const esfera = make_esfera(0.0, 0.0, -5.0, 1.0);
  double t            = -1.0;

  EXPECT_FALSE(intersect_sphere(ray, esfera, t));
}

// Intersección desde dentro
// Objetivo: Comprobar que un rayo que se origina dentro de la esfera encuentra la intersección de
// salida.
TEST(SphereTest, IntersectsFromInside) {
  Ray const ray(vector(0.0, 0.0, -5.0), vector(0.0, 0.0, -1.0));
  Esfera const esfera = make_esfera(0.0, 0.0, -5.0, 1.0);
  double t            = -1.0;

  EXPECT_TRUE(intersect_sphere(ray, esfera, t));
  EXPECT_GT(t, 0.0);
}

// Intersección tangente
// Objetivo: Comprobar que un rayo que se origina en el borde y es tangente a la esfera encuentra la
// intersección en t = 0 o t > epsilon.
TEST(SphereTest, TangentIntersection) {
  Ray const ray(vector(1.0, 0.0, 0.0), vector(0.0, 0.0, -1.0));
  Esfera const esfera = make_esfera(0.0, 0.0, -5.0, 1.0);
  double t            = -1.0;

  EXPECT_TRUE(intersect_sphere(ray, esfera, t));
  EXPECT_GT(t, 0.0);
}

// Intersección demasiado cercana
// Objetivo: Comprobar que las intersecciones que ocurren demasiado cerca del origen del rayo (t <
// epsilon) son ignoradas correctamente (evitando la auto-intersección).
TEST(SphereTest, TooCloseIntersectionIgnored) {
  Ray const ray(vector(0.0, 0.0, 0.0), vector(0.0, 0.0, 1.0));
  Esfera const esfera = make_esfera(0.0, 0.0, 0.00015, 0.00005);
  double t            = -1.0;

  EXPECT_FALSE(intersect_sphere(ray, esfera, t));
}

// TESTS DEL CILINDRO

// Intersección válida
// Objetivo: Comprobar que un rayo perpendicular al eje del cilindro encuentra la intersección de
// entrada (superficie lateral).
TEST(CylinderTest, IntersectsWithRay) {
  render::Cilindro cil;
  cil.centro = {0.0, 0.0, 0.0};
  cil.eje    = {0.0, 1.0, 0.0};
  cil.radio  = 1.0;

  render::Ray const ray(render::vector(2.0, 0.0, 0.0), render::vector(-1.0, 0.0, 0.0));
  double t = -1.0;

  EXPECT_TRUE(render::intersect_cylinder(ray, cil, t));
  EXPECT_GT(t, 0.0);
}

// Sin intersección (rayo paralelo)
// Objetivo: Comprobar que un rayo que es paralelo al eje del cilindro y está fuera de su radio no
// encuentra ninguna intersección.
TEST(CylinderTest, NoIntersectionWithRay) {
  Cilindro cil;
  cil.centro = {0.0, 0.0, 0.0};
  cil.eje    = {0.0, 1.0, 0.0};  // eje vertical
  cil.radio  = 1.0;

  Ray const ray(vector(5.0, 0.0, 0.0), vector(0.0, 1.0, 0.0));  // paralelo al eje
  double t = -1.0;

  EXPECT_FALSE(intersect_cylinder(ray, cil, t));
}

// Intersección desde el centro del cilindro
// Objetivo: Comprobar que un rayo que se origina en el centro del cilindro y sale radialmente
// encuentra la intersección de salida.
TEST(CylinderTest, IntersectsFromInside) {
  Cilindro cil;
  cil.centro = {0.0, 0.0, 0.0};
  cil.eje    = {0.0, 1.0, 0.0};
  cil.radio  = 1.0;

  Ray const ray(vector(0.0, 0.0, 0.0), vector(1.0, 0.0, 0.0));  // desde dentro hacia fuera
  double t = -1.0;

  EXPECT_TRUE(intersect_cylinder(ray, cil, t));
  EXPECT_GT(t, 0.0);
}

// Intersección tangente
// Objetivo: Comprobar que un rayo que pasa cerca del borde y es tangente encuentra la intersección
// más cercana.
TEST(CylinderTest, TangentIntersection) {
  Cilindro cil;
  cil.centro = {0.0, 0.0, 0.0};
  cil.eje    = {0.0, 1.0, 0.0};
  cil.radio  = 1.0;

  Ray const ray(vector(1.1, 0.0, 0.0), vector(-1.0, 0.0, 0.0));  // tangente al cilindro
  double t = -1.0;

  EXPECT_TRUE(intersect_cylinder(ray, cil, t));
  EXPECT_NEAR(t, 0.1, 1e-9);
}

// Distancia de intersección en caso tangente
// Objetivo: Comprobar que el cálculo de la distancia (t) para una intersección tangente a distancia
// es preciso (confirmando la fórmula cuadrática).
TEST(CylinderTest, TangentDistanceCheck) {
  Cilindro cil;
  cil.centro = {0.0, 0.0, 0.0};
  cil.eje    = {0.0, 1.0, 0.0};
  cil.radio  = 1.0;

  // Rayo comienza en (6.0, 0.0, 0.0) y apunta hacia el centro.
  // Intersección más cercana (tangente) debe ser en t = 5.0
  Ray const ray(vector(6.0, 0.0, 0.0), vector(-1.0, 0.0, 0.0));
  double t = -1.0;

  EXPECT_TRUE(intersect_cylinder(ray, cil, t));
  // Espera t = (6.0 - 1.0) / 1.0 = 5.0
  EXPECT_DOUBLE_EQ(t, 5.0);
}
