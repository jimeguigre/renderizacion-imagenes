#include "config.hpp"
#include "scene.hpp"
#include "src/soa.hpp"
#include "tracer_ray.hpp"
#include "view.hpp"
#include "gtest/gtest.h"
#include <memory>

using namespace render;

// Objetivo: Comprobar que los tres vectores de color (R, G, B) se inicializan al tamaño correcto
// antes de comenzar el renderizado.
TEST(SoaTest, VectorResizeCorrectly) {
  Config cfg;
  cfg.image_width  = 100;
  cfg.aspect_ratio = {2, 1};  // Altura calculada: 50 (100 * 1/2)

  // La altura se obtiene con el getter:
  int const actual_height = cfg.image_height();
  int const expected_size = 100 * actual_height;  // 5000

  // usando la clase TracerRay
  view const vista(cfg);
  std::shared_ptr<Escena> const empty_scene = std::make_shared<Escena>();

  // Inicializar TracerRay con la escena vacía
  TracerRay tracer(std::const_pointer_cast<Escena const>(empty_scene), vista, cfg);

  Pixels_struct pixels;

  // El renderizado solo ejecuta .resize() al inicio de la función
  Soa::render_image(pixels, cfg, tracer, expected_size);

  // Comprobaciones de que el resizing se hizo correctamente
  EXPECT_EQ(pixels.r_pixels.size(), expected_size);
  EXPECT_EQ(pixels.g_pixels.size(), expected_size);
  EXPECT_EQ(pixels.b_pixels.size(), expected_size);
}

// Objetivo: Comprobar que los valores de color devueltos por pixel_color se asignan correctamente
// a las posiciones indexadas de los arrays R, G y B (j * width + i).
TEST(SoaTest, PixelColorAssignmentCorrect) {
  Config cfg;
  cfg.image_width       = 10;
  cfg.aspect_ratio      = {2, 1};  // Altura = 5
  cfg.samples_per_pixel = 1;       // Desactivar el muestreo aleatorio para resultados exactos
  cfg.gamma             = 2.2;     // Usar gamma por defecto

  // Forzar colores de fondo predecibles (valores por defecto)
  cfg.background_dark_color  = {0.25, 0.5, 1.0};
  cfg.background_light_color = {1.0, 1.0, 1.0};

  int const size = 10 * 5;  // El tamaño es 50

  // USAR CLASE REAL TracerRay
  view const vista(cfg);
  std::shared_ptr<Escena> const empty_scene = std::make_shared<Escena>();
  TracerRay tracer(std::const_pointer_cast<Escena const>(empty_scene), vista, cfg);

  Pixels_struct pixels;

  Soa::render_image(pixels, cfg, tracer, size);

  // El rayo para cualquier píxel de este test golpea un fondo uniforme.

  // Posición del Píxel: Fila j=1, Columna i=3
  int const test_index = 1 * 10 + 3;

  // Comprobamos si el píxel de fondo indexado es el esperado.
  // Usamos EXPECT_NEAR porque los cálculos de pow() y float son imprecisos.
  EXPECT_NEAR(pixels.r_pixels[test_index], 183, 1);
  EXPECT_NEAR(pixels.g_pixels[test_index], 211, 1);
  EXPECT_NEAR(pixels.b_pixels[test_index], 255, 1);

  // Posición del Píxel: Fila j=4, Columna i=9
  int const last_index = 4 * 10 + 9;

  EXPECT_NEAR(pixels.r_pixels[last_index], 227, 1);
  EXPECT_NEAR(pixels.g_pixels[last_index], 237, 1);
  EXPECT_NEAR(pixels.b_pixels[last_index], 255, 1);
}
