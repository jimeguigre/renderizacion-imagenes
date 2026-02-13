#include "scene.hpp"
#include <cstdlib>
#include <fstream>
#include <gtest/gtest.h>
#include <string>

using namespace render;

// Funcion auxiliar para generar distintos archivos de escena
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
// Objetivo: comprobar que se leen correctamente los materiales y objetos
TEST(SceneTest, ArchivoValido) {
  crear_archivo("escena_ok.txt", "matte: mat1 0 0.8 0.8\n"
                                 "metal: mat2 0.9 0 0 2.0\n"  // Color 0.9 0 0
                                 "refractive: mat3 1.3\n"
                                 "sphere: 0 0 0 0.65 mat1\n"
                                 "cylinder: 0 0 0 0.5 20 10 -5 mat2\n");

  Escena const escena = lectura_escena_archivo("escena_ok.txt");

  // Aserciones sobre el tamaño de las colecciones
  EXPECT_EQ(escena.materiales.size(), 3);
  EXPECT_EQ(escena.esferas.size(), 1);
  EXPECT_EQ(escena.cilindros.size(), 1);

  // ACCESO A MATERIALES (usando -> para acceder al objeto Material)
  EXPECT_EQ(escena.materiales[0]->nombre, "mat1");
  EXPECT_EQ(escena.materiales[1]->tipo, TipoMaterial::metal);
  EXPECT_DOUBLE_EQ(escena.materiales[2]->indice_refraccion, 1.3);

  // ACCESO A OBJETOS (usando el puntero material y luego ->nombre)
  // Verificamos que se asignó el material correcto:
  EXPECT_EQ(escena.esferas[0].material->nombre, "mat1");
  EXPECT_EQ(escena.cilindros[0].material->nombre, "mat2");

  // Verificación de datos específicos
  EXPECT_DOUBLE_EQ(escena.esferas[0].radio, 0.65);
  EXPECT_NEAR(escena.cilindros[0].eje[0], 20.0, 1e-9);  // Usar NEAR para flotantes
}

// Death test
// Caso: archivo inexistente
// Objetivo: comprobar que se detecta correctamente un archivo no existente
TEST(SceneTest, ArchivoInexistente) {
  EXPECT_EXIT(lectura_escena_archivo("no_existe.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Could not open scene file");
}

// Death test
// Caso: etiqueta desconocida
// Objetivo: comprobar deteccion de entidades no reconocidas
TEST(SceneTest, EtiquetaDesconocida) {
  crear_archivo("etiqueta_mal.txt", "triangle: 0 0 0 1 mat1\n");
  EXPECT_EXIT(lectura_escena_archivo("etiqueta_mal.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Unknown scene entity");
}

// Death test
// Caso: material duplicado
// Objetivo: comprobar deteccion de nombres repetidos en materiales
TEST(SceneTest, MaterialDuplicado) {
  crear_archivo("mat_duplicado.txt", "matte: mat1 0 0.8 0.8\n"
                                     "matte: mat1 0 0.6 0.6\n");
  EXPECT_EXIT(lectura_escena_archivo("mat_duplicado.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Material with name \\[mat1\\] already exists");
}

// Death test
// Caso: material no definido
// Objetivo: comprobar deteccion de referencias a materiales inexistentes
TEST(SceneTest, MaterialNoDefinido) {
  crear_archivo("no_definido.txt", "sphere: 0 0 0 0.65 matX\n");
  EXPECT_EXIT(lectura_escena_archivo("no_definido.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Material not found: \\[matX\\]");
}

// Death test
// Caso: parametros invalidos en material matte
// Objetivo: comprobar deteccion de valores incompletos o incorrectos
TEST(SceneTest, MatteParametrosInvalidos) {
  crear_archivo("matte_invalido.txt", "matte: mat1 0 0.8\n");
  EXPECT_EXIT(lectura_escena_archivo("matte_invalido.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid matte material parameters");
}

// Death test
// Caso: parametros invalidos en material metal
// Objetivo: comprobar falta de difusion o valores fuera de rango
TEST(SceneTest, MetalParametrosInvalidos) {
  crear_archivo("metal_invalido.txt",
                "metal: mat1 0 0.8 0.5\n");  // falta difusion
  EXPECT_EXIT(lectura_escena_archivo("metal_invalido.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid metal material parameters");
}

// Death test
// Caso: difusion negativa en material metal
TEST(SceneTest, MetalDifusionNegativa) {
  crear_archivo("metal_diff_neg.txt", "metal: mat1 0 0.8 0 -1\n");
  EXPECT_EXIT(lectura_escena_archivo("metal_diff_neg.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid metal material parameters");
}

// Death test
// Caso: indice de refraccion no positivo
TEST(SceneTest, RefractiveIndiceInvalido) {
  crear_archivo("refract_invalido.txt", "refractive: mat1 -1.3\n");
  EXPECT_EXIT(lectura_escena_archivo("refract_invalido.txt"),
              ::testing::ExitedWithCode(EXIT_FAILURE), "Invalid refractive material parameters");
}

// Death test
// Caso: color fuera del rango [0,1] en material matte
TEST(SceneTest, ColorFueraRangoMatte) {
  crear_archivo("color_matte.txt", "matte: mat1 2.0 0.5 0.5\n");
  EXPECT_EXIT(lectura_escena_archivo("color_matte.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid matte material parameters");
}

// Death test
// Caso: color fuera del rango [0,1] en material metal
TEST(SceneTest, ColorFueraRangoMetal) {
  crear_archivo("color_metal.txt", "metal: mat1 0.5 0.5 2.0 1.0\n");
  EXPECT_EXIT(lectura_escena_archivo("color_metal.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid metal material parameters");
}

// Death test
// Caso: datos extra tras una esfera
TEST(SceneTest, DatosExtraEsfera) {
  crear_archivo("extra_esfera.txt", "matte: mat1 0 0.8 0.8\n"
                                    "sphere: 0 0 0 0.5 mat1 extra\n");
  EXPECT_EXIT(lectura_escena_archivo("extra_esfera.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Extra data after configuration value for key: \\[sphere:\\]");
}

// Death test
// Caso: datos extra tras un cilindro
TEST(SceneTest, DatosExtraCilindro) {
  crear_archivo("extra_cilindro.txt", "matte: mat1 0 0.8 0.8\n"
                                      "cylinder: 0 0 0 0.5 20 10 -5 mat1 basura\n");
  EXPECT_EXIT(lectura_escena_archivo("extra_cilindro.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Extra data after configuration value for key: \\[cylinder:\\]");
}

// Death test
// Caso: radio no positivo en esfera
TEST(SceneTest, EsferaRadioInvalido) {
  crear_archivo("radio_esfera.txt", "matte: mat1 0 0.8 0.8\n"
                                    "sphere: 0 0 0 -1 mat1\n");
  EXPECT_EXIT(lectura_escena_archivo("radio_esfera.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid sphere parameters");
}

// Death test
// Caso: radio no positivo en cilindro
TEST(SceneTest, CilindroRadioInvalido) {
  crear_archivo("radio_cil.txt", "matte: mat1 0 0.8 0.8\n"
                                 "cylinder: 0 0 0 0 1 0 0 mat1\n");
  EXPECT_EXIT(lectura_escena_archivo("radio_cil.txt"), ::testing::ExitedWithCode(EXIT_FAILURE),
              "Invalid cylinder parameters");
}

// Death test
// Caso: linea vacia
// Objetivo: comprobar que se ignoran correctamente
TEST(SceneTest, LineaVacia) {
  crear_archivo("linea_vacia.txt", "\nmatte: mat1 0 0.8 0.8\n");
  Escena const escena = lectura_escena_archivo("linea_vacia.txt");
  EXPECT_EQ(escena.materiales.size(), 1);
}

// Death test
// Caso: estructura de linea incorrecta (falta ':')
// Objetivo: comprobar que se detecta el error de formato
TEST(SceneTest, FaltaDosPuntos) {
  crear_archivo("falta_dospuntos.txt", "sphere 0 0 0 1 mat1\n");
  EXPECT_EXIT(lectura_escena_archivo("falta_dospuntos.txt"),
              ::testing::ExitedWithCode(EXIT_FAILURE), "Unknown scene entity");
}
