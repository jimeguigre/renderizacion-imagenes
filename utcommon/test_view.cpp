#include "config.hpp"
#include "vector.hpp"
#include "view.hpp"
#include <gtest/gtest.h>

// Prueba unitaria normal de construcción de la cámara
// Objetivo: Comprobar que los parámetros básicos de configuración (ancho, alto, posición, destino,
// norte) se cargan y calculan correctamente.
TEST(ViewTest, ConstructsWithValidConfig) {
  render::Config cfg;
  cfg.image_width     = 1'200;
  cfg.aspect_ratio    = {16, 9};
  cfg.camera_position = {0, 0, -10};
  cfg.camera_target   = {0, 0, 0};
  cfg.camera_north    = {0, 1, 0};
  cfg.field_of_view   = 90;

  render::view const cam(cfg);

  EXPECT_EQ(cam.width(), 1'200);
  EXPECT_EQ(cam.height(), 675);  // 1200 / (16/9)
  EXPECT_EQ(cam.position(), render::vector(0, 0, -10));
  EXPECT_EQ(cam.target(), render::vector(0, 0, 0));
  EXPECT_EQ(cam.north(), render::vector(0, 1, 0));
}

// Prueba unitaria normal de construcción de la base ortonormal
// Objetivo: Comprobar que la cámara calcula correctamente la base ortonormal (vectores u y v) y el
// vector focal normalizado (w), verificando que son unitarios y ortogonales entre sí.
TEST(ViewTest, BuildsOrthonormalBasis) {
  render::Config cfg;
  cfg.image_width     = 800;
  cfg.aspect_ratio    = {4, 3};
  cfg.camera_position = {0, 0, -10};
  cfg.camera_target   = {0, 0, 0};
  cfg.camera_north    = {0, 1, 0};
  cfg.field_of_view   = 60;

  render::view const cam(cfg);

  // Comprobación de que son unitarios
  EXPECT_NEAR(cam.u().magnitude(), 1.0, 1e-6);
  EXPECT_NEAR(cam.v().magnitude(), 1.0, 1e-6);
  EXPECT_NEAR(cam.focal_vector_normalized().magnitude(), 1.0, 1e-6);

  // Comprobación de la ortogonalidad
  EXPECT_NEAR(dot_product(cam.u(), cam.v()), 0.0, 1e-6);
  EXPECT_NEAR(dot_product(cam.u(), cam.focal_vector_normalized()), 0.0, 1e-6);
  EXPECT_NEAR(dot_product(cam.v(), cam.focal_vector_normalized()), 0.0, 1e-6);

  // Comprobación de que el tercer vector es unitario y rtogonal a u y v.
  auto expected_w = cross_product(cam.u(), cam.v());
  EXPECT_NEAR((expected_w - cam.focal_vector_normalized()).magnitude(), 0.0, 1e-6);
}

// Prueba de desplazamientos por píxel
// Objetivo: Comprobar que los vectores de desplazamiento por píxel (dx y dy) son consistentes con
// el tamaño de la imagen y los vectores directores de la ventana (p_horizontal y p_vertical).
TEST(ViewTest, PixelDisplacementIsConsistent) {
  render::Config cfg;
  cfg.image_width     = 800;
  cfg.aspect_ratio    = {4, 3};
  cfg.camera_position = {0, 0, -10};
  cfg.camera_target   = {0, 0, 0};
  cfg.camera_north    = {0, 1, 0};
  cfg.field_of_view   = 60;

  render::view const cam(cfg);

  auto dx = cam.p_horizontal() / cam.width();
  auto dy = cam.p_vertical() / cam.height();

  EXPECT_EQ(dx, cam.u() * (cam.p_horizontal().magnitude() / cam.width()));
  EXPECT_EQ(dy, -cam.v() * (cam.p_vertical().magnitude() / cam.height()));
}

// Prueba  de cálculo del origen de la proyección
// Objetivo: Comprobar que el origen de la ventana de proyección (origin), que define la esquina
// superior izquierda del viewport, se calcula correctamente siguiendo la fórmula vectorial
// completa.
TEST(ViewTest, ProjectionOriginIsCorrectlyComputed) {
  render::Config cfg;
  cfg.image_width     = 800;
  cfg.aspect_ratio    = {4, 3};
  cfg.camera_position = {0, 0, -10};
  cfg.camera_target   = {0, 0, 0};
  cfg.camera_north    = {0, 1, 0};
  cfg.field_of_view   = 60;
  render::view const cam(cfg);

  auto expected_origin = cam.position() -
                         cam.focal_vector() -
                         (cam.p_horizontal() + cam.p_vertical()) / 2 +
                         (cam.p_horizontal() / cam.width() + cam.p_vertical() / cam.height()) / 2;

  EXPECT_EQ(cam.origin(), expected_origin);
}
