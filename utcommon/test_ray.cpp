#include "ray.hpp"
#include "vector.hpp"
#include <gtest/gtest.h>

TEST(RayTest, StoresOriginAndDirection) {  // comprueba que el rayo almacena correctamente el origen
                                           // y la dirección
  render::vector const origin(1.0, 2.0, 3.0);
  render::vector const direction(0.0, 1.0, 0.0);
  render::Ray const ray(origin, direction);

  EXPECT_EQ(ray.origin(), origin);
  EXPECT_EQ(ray.direction(), direction);
}

TEST(RayTest, ComputesPointAlongRay) {  // comprueba que el rayo calcula correctamente un punto a lo
                                        // largo de su dirección en función del parámetro t
  render::vector const origin(0.0, 0.0, 0.0);
  render::vector const direction(1.0, 0.0, 0.0);
  render::Ray const ray(origin, direction);

  render::vector const point = ray.at(5.0);  // debería ser (5.0, 0.0, 0.0)
  EXPECT_EQ(point, render::vector(5.0, 0.0, 0.0));
}

TEST(RayTest, HandlesNonUnitDirection) {  // comprueba que el rayo maneja correctamente direcciones
                                          // no unitarias
  render::vector const origin(0.0, 0.0, 0.0);
  render::vector const direction(2.0, 0.0, 0.0);
  render::Ray const ray(origin, direction);

  render::vector const point = ray.at(3.0);  // debería ser (6.0, 0.0, 0.0)
  EXPECT_EQ(point, render::vector(6.0, 0.0, 0.0));
}
