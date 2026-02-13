#include "config.hpp"
#include <cstdlib>
#include <fstream>
#include <gtest/gtest.h>
#include <string>

using namespace render;

// Funcion auxiliar para generar distintos archivos de configuracion.
namespace {

  void crear_archivo(std::string const & nombre, std::string const & contenido) {
    // Se crea un flujo de salida para escribir en el archivo
    std::ofstream f(nombre);
    // Verifica que el archivo se ha abierto correctamente
    ASSERT_TRUE(f.is_open()) << "No se pudo crear el archivo temporal de prueba.";
    // Escribe el contenido proporcionado en el archivo
    f << contenido;
    // Cierra el archivo
    f.close();
  }

}  // namespace

// Prueba unitaria normal
// Caso: archivo valido
// Objetivo: comprobar que la lectura de parametros correctos funciona sin errores.
TEST(ConfigTest, ArchivoValido) {
  crear_archivo("ok.txt", "image_width: 1200\n"
                          "camera_position: 13 2 3\n"
                          "camera_target: 0 0 0\n"
                          "camera_north: 0 1 0\n"
                          "field_of_view: 20\n"
                          "samples_per_pixel: 10\n"
                          "max_depth: 5\n"
                          "material_rng_seed: 45\n"
                          "ray_rng_seed: 133\n"
                          "background_dark_color: .25 .5 1\n"
                          "background_light_color: 1 1 1\n");

  Config const cfg = lectura_conf_archivo("ok.txt");

  EXPECT_EQ(cfg.image_width, 1'200);
  EXPECT_DOUBLE_EQ(cfg.gamma, 2.2);
  EXPECT_EQ(cfg.samples_per_pixel, 10);
  EXPECT_DOUBLE_EQ(cfg.field_of_view, 20.0);
}

// Prueba unitaria normal
// Caso: lineas vacias
// Objetivo: comprobar que se ignoran correctamente las lineas en blanco o con espacios.
TEST(ConfigTest, LineasVacias) {
  crear_archivo("linea_v.txt", "\n  \t  \n gamma: 2.2\n\n");
  Config const cfg = lectura_conf_archivo("linea_v.txt");
  EXPECT_DOUBLE_EQ(cfg.gamma, 2.2);
}

// Prueba unitaria normal
// Caso: parametros repetidos
// Objetivo: comprobar que prevalece la ultima aparicion de un parametro repetido.
TEST(ConfigTest, ParametroRepetido) {
  crear_archivo("repetido.txt", "gamma: 1.8\n"
                                "gamma: 2.5\n");
  Config const cfg = lectura_conf_archivo("repetido.txt");
  EXPECT_DOUBLE_EQ(cfg.gamma, 2.5);
}

// Death test (prueba unitaria con error)
// Caso: archivo inexistente
// Objetivo: comprobar que se detecta correctamente un archivo no existente.
TEST(ConfigTest, ArchivoInexistente) {
  EXPECT_EXIT(lectura_conf_archivo("no_existe.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Could not open configuration file");
}

// Death test
// Caso: etiqueta desconocida
// Objetivo: comprobar deteccion de etiquetas no reconocidas.
TEST(ConfigTest, EtiquetaDesconocida) {
  crear_archivo("desconoc.txt", "image_xwidth: 1920\n");
  EXPECT_EXIT(lectura_conf_archivo("desconoc.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Unknown configuration key");
}

// Death test
// Caso: falta el caracter ':' en la etiqueta
// Objetivo: comprobar error de formato en la clave.
TEST(ConfigTest, FaltaDosPuntos) {
  crear_archivo("falta_dospuntos.txt", "gamma 2.2\n");
  EXPECT_EXIT(lectura_conf_archivo("falta_dospuntos.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Unknown configuration key");
}

// Death test
// Caso: valor fuera de rango (field_of_view >= 180)
TEST(ConfigTest, ValorFueraDeRango) {
  crear_archivo("fov_invalido.txt", "field_of_view: 200\n");
  EXPECT_EXIT(lectura_conf_archivo("fov_invalido.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid value for key");
}

// Death test
// Caso: valor negativo en campo que debe ser positivo (image_width)
TEST(ConfigTest, ValorNegativo) {
  crear_archivo("negativo.txt", "image_width: -100\n");
  EXPECT_EXIT(lectura_conf_archivo("negativo.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid value for key");
}

// Death test
// Caso: vector 2D invalido (aspect_ratio con valor <= 0)
TEST(ConfigTest, AspectRatioInvalido) {
  crear_archivo("aspect_invalido.txt", "aspect_ratio: 0 9\n");
  EXPECT_EXIT(lectura_conf_archivo("aspect_invalido.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid value for key");
}

// Death test
// Caso: vector 3D incompleto (falta un valor)
TEST(ConfigTest, Vector3Incompleto) {
  crear_archivo("incompleto.txt", "camera_position: 0 1\n");
  EXPECT_EXIT(lectura_conf_archivo("incompleto.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid value for key");
}

// Death test
// Caso: color fuera de rango [0, 1]
TEST(ConfigTest, ColorFueraDeRango) {
  crear_archivo("rango_color.txt", "background_dark_color: 1.5 0.5 0.5\n");
  EXPECT_EXIT(lectura_conf_archivo("rango_color.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid value for key");
}

// Death test
// Caso: datos extra despues de un valor
TEST(ConfigTest, DatosExtra) {
  crear_archivo("extra.txt", "gamma: 2.2 99\n");
  EXPECT_EXIT(lectura_conf_archivo("extra.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Extra data after configuration value");
}

// Death test
// Caso: color con menos valores de los requeridos
TEST(ConfigTest, ColorIncompleto) {
  crear_archivo("badcolor2.txt", "background_light_color: 0.5 1.0\n");
  EXPECT_EXIT(lectura_conf_archivo("badcolor2.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid value for key");
}

// Death test
// Caso: clave valida pero sin valor asociado
TEST(ConfigTest, ClaveSinValor) {
  crear_archivo("valor_vacio.txt", "gamma:\n");
  EXPECT_EXIT(lectura_conf_archivo("valor_vacio.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid value for key");
}

// Death test
// Caso: color con texto adicional tras los valores numericos
TEST(ConfigTest, ColorConTextoExtra) {
  crear_archivo("color_extra.txt", "background_dark_color: 0.1 0.1 0.1 azul\n");
  EXPECT_EXIT(lectura_conf_archivo("color_extra.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Extra data after configuration value");
}
