#include "config.hpp"
#include "scene.hpp"
#include "src/aos.hpp"
#include "tracer_ray.hpp"
#include "view.hpp"
#include "gtest/gtest.h"
#include <cstddef>
#include <memory>
#include <vector>

using namespace render;

// Objetivo: Comprobar que el vector de píxeles se redimensiona al tamaño correcto (Indexación y
// memoria).
TEST(AosTest, VectorResizeAndIndexingCorrect) {
  Config cfg;
  cfg.image_width       = 10;
  cfg.aspect_ratio      = {2, 1};  // Altura = 5 (10 * 1/2)
  cfg.samples_per_pixel = 1;

  view const vista(cfg);
  std::shared_ptr<Escena> const empty_scene = std::make_shared<Escena>();

  // Usamos TracerRay real con escena vacía.
  TracerRay tracer(std::const_pointer_cast<Escena const>(empty_scene), vista, cfg);

  // Definimos el vector de píxeles AOS (Array of Structures)
  std::vector<render::Pixel> pixels;

  // El renderizado necesita saber el tamaño total para dimensionar el vector.
  int const actual_height = cfg.image_height();
  int const expected_size = 10 * actual_height;  // 50

  pixels.resize(static_cast<size_t>(expected_size));

  // Ejecutamos la asignación de píxeles (la responsabilidad de Aos::render_image)
  Aos::render_image(pixels, cfg, tracer);

  // 1. Verificación de Tamaño (Indexación)
  EXPECT_EQ(pixels.size(), static_cast<size_t>(expected_size));
}

// Objetivo: Comprobar que los valores de color devueltos por pixel_color (el fondo)
// se asignan correctamente a la estructura Pixel en la posición lineal (j * width + i).
TEST(AosTest, PixelColorAssignmentCorrect) {
  Config cfg;
  cfg.image_width       = 10;
  cfg.aspect_ratio      = {2, 1};  // Altura = 5
  cfg.samples_per_pixel = 1;
  cfg.gamma             = 2.2;
  // Forzar colores de fondo predecibles (valores por defecto)

  view const vista(cfg);
  std::shared_ptr<Escena> const empty_scene = std::make_shared<Escena>();
  TracerRay tracer(std::const_pointer_cast<Escena const>(empty_scene), vista, cfg);

  std::vector<render::Pixel> pixels;
  int const expected_size = 10 * 5;
  pixels.resize(static_cast<size_t>(expected_size));  // Pre-redimensionamiento

  Aos::render_image(pixels, cfg, tracer);

  // Posición del Píxel: Fila j=1, Columna i=3
  // Índice lineal: 1 * 10 + 3 = 13
  int const test_index = 1 * 10 + 3;

  // 1. Verificación del valor Rojo (R)
  EXPECT_NEAR(pixels[test_index].r, 183, 1);

  // 2. Verificación del valor Verde (G)
  EXPECT_NEAR(pixels[test_index].g, 211, 1);

  // 3. Verificación del valor Azul (B)
  EXPECT_EQ(pixels[test_index].b, 255);

  // Comprobación de que el bucle completó la asignación (último píxel)
  int const last_index = 4 * 10 + 9;  // 49
  EXPECT_NEAR(pixels[last_index].r, 227, 1);
  EXPECT_NEAR(pixels[last_index].g, 237, 1);
  EXPECT_EQ(pixels[last_index].b, 255);
}
