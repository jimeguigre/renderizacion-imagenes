#include "scene.hpp"
#include "tracer_ray.hpp"
#include <limits>
#include <memory>

#include "config.hpp"
#include "ray.hpp"
#include "vector.hpp"
#include "view.hpp"

#include <gtest/gtest.h>

using namespace render;

// Funciones auxiliares para crear distintas escenas
namespace {

  // Funcion que crea una esfera con dos esferas (mate y refractivo) y un cilindro (metal)
  std::shared_ptr<Escena> escena_completa() {
    std::shared_ptr<Escena> escena = std::make_shared<Escena>();

    // Materiales
    auto matte = std::make_shared<Material>(Material{
      "matte", TipoMaterial::matte, {0.75, 0.25, 0.0}
    });
    auto metal = std::make_shared<Material>(Material{
      "metal", TipoMaterial::metal, {0.0, 0.8, 0.8},
        0.1
    });
    auto refractive =
        std::make_shared<Material>(Material{"refrac", TipoMaterial::refractive, {}, 0.0, 1.3});

    // Anyadimos los materiales a la escena
    escena->materiales = {matte, metal, refractive};

    // Anyadimos los objetos a la escena
    escena->esferas.push_back(Esfera{
      {2.0, 0.0, -5.0},
      1.0, matte
    });
    escena->esferas.push_back(Esfera{
      {0.0, -100.5, -3.0},
      100.0, refractive
    });

    Cilindro c;
    c.centro   = {-3.0, 0.0, -8.0};
    c.radio    = 0.5;
    c.eje      = {0, 1, 0};
    c.material = metal;
    vector const eje_vec(c.eje[0], c.eje[1], c.eje[2]);
    c.h      = eje_vec.magnitude();
    c.V_norm = normalize(eje_vec);
    escena->cilindros.push_back(c);

    return escena;
  }

  // Funcion que crea una esfera con una esfera (mate)
  std::shared_ptr<Escena> escena_matte() {
    std::shared_ptr<Escena> escena = std::make_shared<Escena>();

    auto matte = std::make_shared<Material>(Material{
      "matte", TipoMaterial::matte, {0.75, 0.25, 0.0}
    });

    escena->materiales = {matte};

    escena->esferas.push_back(Esfera{
      {2.0, 0.0, -5.0},
      1.0, matte
    });

    return escena;
  }

  // Funcion que crea una esfera con un cilindro (metal)
  std::shared_ptr<Escena> escena_metal() {
    std::shared_ptr<Escena> escena = std::make_shared<Escena>();

    auto metal = std::make_shared<Material>(Material{
      "metal", TipoMaterial::metal, {0.0, 0.8, 0.8},
        0.1
    });

    escena->materiales = {metal};

    Cilindro c;
    c.centro   = {-3.0, 0.0, -8.0};
    c.radio    = 0.5;
    c.eje      = {0, 1, 0};
    c.material = metal;
    vector const eje_vec(c.eje[0], c.eje[1], c.eje[2]);
    c.h      = eje_vec.magnitude();
    c.V_norm = normalize(eje_vec);
    escena->cilindros.push_back(c);

    return escena;
  }

  // Funcion que crea una esfera con una esfera (refractivo)
  std::shared_ptr<Escena> escena_refractive() {
    std::shared_ptr<Escena> escena = std::make_shared<Escena>();

    auto refractive =
        std::make_shared<Material>(Material{"refrac", TipoMaterial::refractive, {}, 0.0, 1.3});

    escena->materiales = {refractive};

    escena->esferas.push_back(Esfera{
      {0.0, -100.5, -3.0},
      100.0, refractive
    });

    return escena;
  }

}  // namespace

// Prueba unitaria normal
// Objetivo: comprobar que se calcula correctamente la direccion y el origen del rayo
TEST(tracer_ray_test, generate_ray) {
  Config cfg;
  cfg.camera_position = {0.0, 0.0, 0.0};
  cfg.camera_target   = {0.0, 0.0, -1.0};
  cfg.aspect_ratio    = {1, 1};  // Imagen 100x100
  view const vista(cfg);
  auto escena_vacia = std::make_shared<Escena>();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena_vacia), vista, cfg);
  Ray const ray = tracer.generate_ray(0, 0);
  // El origen
  EXPECT_DOUBLE_EQ(ray.origin().x(), 0.0);
  EXPECT_DOUBLE_EQ(ray.origin().y(), 0.0);
  EXPECT_DOUBLE_EQ(ray.origin().z(), 0.0);
  // La direccion
  EXPECT_NEAR(ray.direction().x(), -1.00, 0.02);
  EXPECT_NEAR(ray.direction().y(), 1.00, 0.02);
  EXPECT_NEAR(ray.direction().z(), -1.00, 0.02);
}

// Prueba unitaria normal
// Objetivo: comprobar que el calculo del color de fondo es correcto
TEST(tracer_ray_test, background_color) {
  Config const cfg;
  // Rayo hacia ARRIBA (Y=1)
  // m = 0.5 * (dot_product({0,1,0}, {0,1,0}) + 1.0) = 0.5 * (1+1) = 1.0
  // Color = (0.0 * background_light_color) + (1.0 * background_dark_color) = background_dark_color
  Ray const ray_arriba(vector{0, 0, 0}, vector{0, 1, 0});
  vector const color_arriba = TracerRay::background_color(ray_arriba, cfg);
  EXPECT_DOUBLE_EQ(color_arriba.x(), 0.25);  // Color background_dark_color
  EXPECT_DOUBLE_EQ(color_arriba.y(), 0.5);
  EXPECT_DOUBLE_EQ(color_arriba.z(), 1.0);
  // Rayo hacia ABAJO (Y=-1)
  // m = 0.5 * (dot_product({0,-1,0}, {0,1,0}) + 1.0) = 0.5 * (-1+1) = 0.0
  // Color = (1.0 * background_light_color) + (0.0 * background_dark_color) = background_light_color
  Ray const ray_abajo(vector{0, 0, 0}, vector{0, -1, 0});
  vector const color_abajo = TracerRay::background_color(ray_abajo, cfg);
  EXPECT_DOUBLE_EQ(color_abajo.x(), 1.0);  // Color background_light_color
  EXPECT_DOUBLE_EQ(color_abajo.y(), 1.0);
  EXPECT_DOUBLE_EQ(color_abajo.z(), 1.0);
  // Rayo al HORIZONTE (Y=0)
  // m = 0.5 * (dot_product({1,0,0}, {0,1,0}) + 1.0) = 0.5 * (0+1) = 0.5
  // Color = (0.5 * background_light_color) + (0.5 * background_dark_color)
  Ray const ray_horizonte(vector{0, 0, 0}, vector{1, 0, 0});
  vector const color_horizonte = TracerRay::background_color(ray_horizonte, cfg);
  // x =  (0.5 * 1.0) + (0.5 * 0.25) = 0.625
  // y =  (0.5 * 1.0) + (0.5 * 0.5)  = 0.75
  // z =  (0.5 * 1.0) + (0.5 * 1.0)  = 1.0
  EXPECT_DOUBLE_EQ(color_horizonte.x(), 0.625);
  EXPECT_DOUBLE_EQ(color_horizonte.y(), 0.75);
  EXPECT_DOUBLE_EQ(color_horizonte.z(), 1.0);
}

// Prueba unitaria normal
// Objetivo: comprobar que el rayo devuelve el color de fondo cuando la escena esta vacia
TEST(tracer_ray_test, ray_color_escena_vacia) {
  Config const cfg;
  view const vista                           = view(cfg);
  std::shared_ptr<Escena> const escena_vacia = std::make_shared<Escena>();
  // Lo mismo que background_color
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena_vacia), vista, cfg);
  Ray const ray_arriba(vector{0, 0, 0}, vector{0, 1, 0});
  vector const color_arriba = tracer.ray_color(ray_arriba, cfg.max_depth);
  EXPECT_DOUBLE_EQ(color_arriba.x(), 0.25);
  EXPECT_DOUBLE_EQ(color_arriba.y(), 0.5);
  EXPECT_DOUBLE_EQ(color_arriba.z(), 1.0);
  Ray const ray_abajo(vector{0, 0, 0}, vector{0, -1, 0});
  vector const color_abajo = tracer.ray_color(ray_abajo, cfg.max_depth);
  EXPECT_DOUBLE_EQ(color_abajo.x(), 1.0);
  EXPECT_DOUBLE_EQ(color_abajo.y(), 1.0);
  EXPECT_DOUBLE_EQ(color_abajo.z(), 1.0);
  Ray const ray_horizonte(vector{0, 0, 0}, vector{1, 0, 0});  // (1,0,0) tiene Y=0
  vector const color_horizonte = tracer.ray_color(ray_horizonte, cfg.max_depth);
  EXPECT_DOUBLE_EQ(color_horizonte.x(), 0.625);
  EXPECT_DOUBLE_EQ(color_horizonte.y(), 0.75);
  EXPECT_DOUBLE_EQ(color_horizonte.z(), 1.0);
}

// Prueba unitaria
// Objetivo: comprobar el comportamiento de closest_object cuando la escena esta vacia
TEST(tracer_ray_test, closest_object_escena_vacia) {
  Config const cfg;
  view const vista                           = view(cfg);
  std::shared_ptr<Escena> const escena_vacia = std::make_shared<Escena>();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena_vacia), vista, cfg);
  Ray const ray_horizonte(vector{0, 0, 0}, vector{1, 0, 0});  // Y=0
  double const t_min_in         = -1;
  double t_min_out              = t_min_in;
  Esfera const * hit_sphere     = nullptr;
  Cilindro const * hit_cylinder = nullptr;
  bool const hit = tracer.closest_object(ray_horizonte, t_min_out, hit_sphere, hit_cylinder);
  EXPECT_FALSE(hit);
  EXPECT_EQ(hit_sphere, nullptr);
  EXPECT_EQ(hit_cylinder, nullptr);
  EXPECT_EQ(t_min_out, t_min_in);
}

// Prueba unitaria normal
// Objetivo: comprobar el color devuelto por pixel_color en una escena vacia
TEST(tracer_ray_test, pixel_color_escena_vacia) {
  Config cfg;
  cfg.image_width                            = 100;
  cfg.aspect_ratio                           = {1, 1};  // 100x100
  cfg.camera_position                        = {0.0, 0.0, 0.0};
  cfg.camera_target                          = {0.0, 0.0, -1.0};
  cfg.samples_per_pixel                      = 1;
  view const vista                           = view(cfg);
  std::shared_ptr<Escena> const escena_vacia = std::make_shared<Escena>();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena_vacia), vista, cfg);
  // Calculamos el pixel central
  Pixel const p = tracer.pixel_color(49, 49, cfg.gamma);
  // Y = 0, entonces obtenemos de ray_color = {0.625, 0.75, 1.0}
  // Aplicamos correccion gamma
  // x = pow(0.625, 1.0 / 2.2) ≈ 0.808
  // y = pow(0.75,  1.0 / 2.2) ≈ 0.877
  // z = pow(1.0,   1.0 / 2.2) =  1.0
  // p.r = 0.808 * 256 ≈ 207
  // p.g = 0.877 * 256 ≈ 225
  // p.b = 1.0   * 256 = 256
  EXPECT_NEAR(p.r, 207, 1);
  EXPECT_NEAR(p.g, 225, 1);
  EXPECT_NEAR(p.b, 256, 1);
}

// Prueba unitaria normal
// Objetivo: comprobar que con profundidad = 1, no hay contribucion de color
TEST(tracer_ray_test, depth_uno) {
  Config cfg;
  cfg.max_depth                        = 1;
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_completa();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{2, 0, 0}, vector{0, 0, -1});
  vector const color = tracer.ray_color(ray, cfg.max_depth);
  EXPECT_DOUBLE_EQ(color.x(), 0.0);
  EXPECT_DOUBLE_EQ(color.y(), 0.0);
  EXPECT_DOUBLE_EQ(color.z(), 0.0);
}

// Prueba unitaria normal
// Objetivo: comprobar encuentra correctamente la esfera
TEST(tracer_ray_test, encuentra_esfera) {
  Config const cfg;
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_completa();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{2, 0, 0}, vector{0, 0, -1});
  double t                  = std::numeric_limits<double>::max();
  Esfera const * hit_sphere = nullptr;
  bool const hit            = tracer.closest_sphere(ray, t, hit_sphere);
  EXPECT_TRUE(hit);
  EXPECT_NE(hit_sphere, nullptr);
}

// Prueba unitaria normal
// Objetivo: comprobar que identifica correctamente el material mate
TEST(tracer_ray_test, matte) {
  Config const cfg;
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_completa();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{2, 0, 0}, vector{0, 0, -1});
  double t                  = std::numeric_limits<double>::max();
  Esfera const * hit_sphere = nullptr;
  bool const hit            = tracer.closest_sphere(ray, t, hit_sphere);
  EXPECT_TRUE(hit);
  ASSERT_NE(hit_sphere->material, nullptr);
  EXPECT_EQ(hit_sphere->material->nombre, "matte");
}

// Prueba unitaria normal
// Objetivo: comprobar encuentra correctamente el cilindro
TEST(tracer_ray_test, encuentra_cilindro) {
  Config const cfg;
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_completa();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{-3, 0, 0}, vector{0, 0, -1});
  double t                      = std::numeric_limits<double>::max();
  Cilindro const * hit_cylinder = nullptr;
  bool const hit                = tracer.closest_cylinder(ray, t, hit_cylinder);
  EXPECT_TRUE(hit);
  EXPECT_NE(hit_cylinder, nullptr);
}

// Prueba unitaria normal
// Objetivo: comprobar que identifica correctamente el matrial metal
TEST(tracer_ray_test, metal) {
  Config const cfg;
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_completa();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{-3, 0, 0}, vector{0, 0, -1});
  double t                      = std::numeric_limits<double>::max();
  Cilindro const * hit_cylinder = nullptr;
  bool const hit                = tracer.closest_cylinder(ray, t, hit_cylinder);
  EXPECT_TRUE(hit);
  ASSERT_NE(hit_cylinder->material, nullptr);
  EXPECT_EQ(hit_cylinder->material->nombre, "metal");
}

// Prueba unitaria normal
// Objetivo: comprobar que encuentra correctamente el objeto mas cercano
TEST(tracer_ray_test, encuentra_objeto) {
  Config const cfg;
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_completa();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{0, 0, 0}, normalize(vector{0, -0.5, -3}));
  double t                      = -1;
  Esfera const * hit_sphere     = nullptr;
  Cilindro const * hit_cylinder = nullptr;
  bool const hit                = tracer.closest_object(ray, t, hit_sphere, hit_cylinder);
  EXPECT_TRUE(hit);
  EXPECT_NE(hit_sphere, nullptr);
  EXPECT_EQ(hit_cylinder, nullptr);
}

// Prueba unitaria normal
// Objetivo: comprobar que identifica correctamente el material refractivo
TEST(tracer_ray_test, refractive) {
  Config const cfg;
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_completa();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{0, 0, 0}, normalize(vector{0, -0.5, -3}));
  double t                      = -1;
  Esfera const * hit_sphere     = nullptr;
  Cilindro const * hit_cylinder = nullptr;
  bool const hit                = tracer.closest_object(ray, t, hit_sphere, hit_cylinder);
  EXPECT_TRUE(hit);
  ASSERT_NE(hit_sphere->material, nullptr);
  EXPECT_EQ(hit_sphere->material->nombre, "refrac");
}

// Prueba unitaria normal
// Caso: solo hay un objeto matte
// Objetivo: comprobar que devuelve correctamente el color despues de rebote con mate
TEST(tracer_ray_test, ray_matte) {
  Config cfg;
  // Para que sea mas facil, no habra degradado de color
  cfg.background_light_color           = {0.5, 0.5, 0.5};
  cfg.background_dark_color            = {0.5, 0.5, 0.5};
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_matte();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Material const mat_prueba{
    "matte", TipoMaterial::matte, {0.75, 0.25, 0.0}
  };
  HitInfo info{
    vector{2.0, 0.0, -4.0},
    vector{0.0, 0.0,  1.0},
    &mat_prueba
  };
  vector const dir_origen  = vector{0.0, 0.0, -1.0};
  vector const color_matte = tracer.ray_matte(info, dir_origen, cfg.max_depth);
  // Como solo hay un objeto, el color de rebote sera el color de fondo
  // x =  0.75 * 0.5 = 0.375
  // y =  0.25 * 0.5 = 0.125
  // z =  0.0  * 0.5 = 0.0
  EXPECT_DOUBLE_EQ(color_matte.x(), 0.375);
  EXPECT_DOUBLE_EQ(color_matte.y(), 0.125);
  EXPECT_DOUBLE_EQ(color_matte.z(), 0.0);
}

// Prueba unitaria normal
// Caso: solo hay un objeto metal
// Objetivo: comprobar que devuelve correctamente el color despues de rebote con metal
TEST(tracer_ray_test, ray_metal) {
  Config cfg;
  // Para que sea mas facil, no habra degradado de color
  cfg.background_light_color           = {0.5, 0.5, 0.5};
  cfg.background_dark_color            = {0.5, 0.5, 0.5};
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_metal();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Material const mat_prueba{
    "metal", TipoMaterial::metal, {0.0, 0.8, 0.8},
      0.1
  };
  HitInfo info{
    vector{-3.0, 0.0, -7.5},
    vector{ 0.0, 0.0,  1.0},
    &mat_prueba
  };
  vector const dir_origen  = vector{0.0, 0.0, -1.0};
  vector const color_metal = tracer.ray_metal(info, dir_origen, cfg.max_depth);
  // Como solo hay un objeto, el color de rebote sera el color de fondo
  // x =  0.0 * 0.5 = 0.0
  // y =  0.8 * 0.5 = 0.4
  // z =  0.8 * 0.5 = 0.4
  EXPECT_DOUBLE_EQ(color_metal.x(), 0.0);
  EXPECT_DOUBLE_EQ(color_metal.y(), 0.4);
  EXPECT_DOUBLE_EQ(color_metal.z(), 0.4);
}

// Prueba unitaria normal
// Caso: solo hay un objeto refractivo
// Objetivo: comprobar que devuelve correctamente el color despues de rebote con refractivo
TEST(tracer_ray_test, ray_refractive) {
  Config cfg;
  // Para que sea mas facil, no habra degradado de color
  cfg.background_light_color           = {0.5, 0.5, 0.5};
  cfg.background_dark_color            = {0.5, 0.5, 0.5};
  view const vista                     = view(cfg);
  std::shared_ptr<Escena> const escena = escena_refractive();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Material const mat_prueba{"refrac", TipoMaterial::refractive, {}, 0.0, 1.3};
  HitInfo info{
    vector{0.0, -0.5, -3.0},
    vector{0.0,  1.0,  0.0},
    &mat_prueba
  };
  vector const dir_origen   = normalize(vector{0.0, -0.5, -3.0});
  vector const color_refrac = tracer.ray_refractive(info, dir_origen, cfg.max_depth);
  // Como solo hay un objeto, el color de rebote sera el color de fondo
  EXPECT_DOUBLE_EQ(color_refrac.x(), 0.5);
  EXPECT_DOUBLE_EQ(color_refrac.y(), 0.5);
  EXPECT_DOUBLE_EQ(color_refrac.z(), 0.5);
}

// Prueba unitaria normal
// Objetivo: comprobar que obtiene correctamente la informacion de la esfera
TEST(tracer_ray_test, get_surface_details_esfera) {
  std::shared_ptr<Escena> const escena = escena_matte();
  ASSERT_FALSE(escena->esferas.empty());  // Asegurarse de que existe
  Esfera const * esfera = escena->esferas.data();
  // El centro de la esfera es {2, 0, -5}, radio 1
  // Vamos a probar el "polo norte" de la esfera
  HitInfo info{
    vector{2.0, 1.0, -5.0},
    vector{  0,   0,    0},
    nullptr
  };
  TracerRay::get_surface_details(info, esfera, nullptr);
  // Comprobar que el material se ha rellenado
  ASSERT_NE(info.material, nullptr);
  EXPECT_EQ(info.material->nombre, "matte");
  // Comprobar que la normal es correcta
  // normal = normalize({2,1,-5} - {2,0,-5}) = normalize({0,1,0}) = {0,1,0}
  EXPECT_DOUBLE_EQ(info.normal.x(), 0.0);
  EXPECT_DOUBLE_EQ(info.normal.y(), 1.0);
  EXPECT_DOUBLE_EQ(info.normal.z(), 0.0);
}

// Prueba unitaria normal
// Caso: rayo intersecciona con lado
// Objetivo: comprobar que obtiene correctamente la informacion del cilidro
TEST(tracer_ray_test, get_surface_details_cilindro_lado) {
  std::shared_ptr<Escena> const escena = escena_metal();
  ASSERT_FALSE(escena->cilindros.empty());
  Cilindro const * cilindro = escena->cilindros.data();
  // Centro {-3, 0, -8}, Radio 0.5, Eje {0,1,0}, h = 1.0
  HitInfo info{
    vector{-3.0, 0.0, -7.5},
    vector{   0,   0,    0},
    nullptr
  };
  TracerRay::get_surface_details(info, nullptr, cilindro);
  // Comprobar que el material se ha rellenado
  ASSERT_NE(info.material, nullptr);
  EXPECT_EQ(info.material->nombre, "metal");
  // Comprobar que la normal es correcta
  // CP = {-3,0,-7.5} - {-3,0,-8} = {0,0,0.5}
  // V = {0,1,0}
  // proj = dot_product(CP, V) = 0
  // if (abs(proj) < (h/2) - epsilon) es verdad, entonces
  // normal = CP - proj * V = {0,0,0.5} - 0 = {0,0,0.5}
  EXPECT_DOUBLE_EQ(info.normal.x(), 0.0);
  EXPECT_DOUBLE_EQ(info.normal.y(), 0.0);
  EXPECT_DOUBLE_EQ(info.normal.z(), 0.5);  // ¡Correcto! Es el radio
}

// Prueba unitaria normal
// Caso: rayo intersecciona con tapa
// Objetivo: comprobar que obtiene correctamente la informacion del cilidro
TEST(tracer_ray_test, get_surface_details_cilindro_tapa) {
  std::shared_ptr<Escena> const escena = escena_metal();
  ASSERT_FALSE(escena->cilindros.empty());
  Cilindro const * cilindro = escena->cilindros.data();
  // Centro {-3, 0, -8}, Radio 0.5, Eje {0,1,0}, h=1.0
  HitInfo info{
    vector{-3.0, 0.5, -8.0},
    vector{   0,   0,    0},
    nullptr
  };
  TracerRay::get_surface_details(info, nullptr, cilindro);
  // Comprobar que el material se ha rellenado
  ASSERT_NE(info.material, nullptr);
  EXPECT_EQ(info.material->nombre, "metal");
  // Comprobar que la normal es correcta
  // CP = {-3,0.5,-8} - {-3,0,-8} = {0,0.5,0}
  // V = {0,1,0}
  // proj = dot_product(CP, V) = 0.5
  // (0.5 < 0.5 - eps) es FALSA, entonces como proj > 0, la normal es V
  // normal = V = {0,1,0}
  EXPECT_DOUBLE_EQ(info.normal.x(), 0.0);
  EXPECT_DOUBLE_EQ(info.normal.y(), 1.0);
  EXPECT_DOUBLE_EQ(info.normal.z(), 0.0);
}

// Prueba unitaria normal
// Caso: material matte
// Objetivo: comprobar que devuelve correctamente el color del material
TEST(tracer_ray_test, shade_matte) {
  Config cfg;
  cfg.background_light_color = {0.5, 0.5, 0.5};
  cfg.background_dark_color  = {0.5, 0.5, 0.5};
  view const vista(cfg);
  std::shared_ptr<Escena> const escena = escena_matte();
  Esfera const * esfera_matte          = escena->esferas.data();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{0.0, 0.0, -1.0}, vector{0.0, 0.0, -1.0});
  ShadeInfo const shade_info{cfg.max_depth, 4.0};  // t de la colisión
  vector const color = tracer.shade(ray, shade_info, esfera_matte, nullptr);
  // Lo mismo que ray_matte
  EXPECT_DOUBLE_EQ(color.x(), 0.375);
  EXPECT_DOUBLE_EQ(color.y(), 0.125);
  EXPECT_DOUBLE_EQ(color.z(), 0.0);
}

// Prueba unitaria normal
// Caso: material metal
// Objetivo: comprobar que devuelve correctamente el color del material
TEST(tracer_ray_test, shade_metal) {
  Config cfg;
  cfg.background_light_color = {0.5, 0.5, 0.5};
  cfg.background_dark_color  = {0.5, 0.5, 0.5};
  view const vista(cfg);
  std::shared_ptr<Escena> const escena = escena_metal();
  Cilindro const * cilindro_metal      = escena->cilindros.data();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{0.0, 0.0, -1.0}, vector{0.0, 0.0, -1.0});  // Dir_origen
  ShadeInfo const shade_info{cfg.max_depth, 7.5};                 // 't' de la colisión
  vector const color = tracer.shade(ray, shade_info, nullptr, cilindro_metal);
  // Lo mismo que ray_metal
  EXPECT_DOUBLE_EQ(color.x(), 0.0);
  EXPECT_DOUBLE_EQ(color.y(), 0.4);
  EXPECT_DOUBLE_EQ(color.z(), 0.4);
}

// Prueba unitaria normal
// Caso: material refractivo
// Objetivo: comprobar que devuelve correctamente el color del material
TEST(tracer_ray_test, shade_refractive) {
  Config cfg;
  cfg.background_light_color = {0.5, 0.5, 0.5};
  cfg.background_dark_color  = {0.5, 0.5, 0.5};
  view const vista(cfg);
  std::shared_ptr<Escena> const escena = escena_refractive();
  Esfera const * esfera_refrac         = escena->esferas.data();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  vector const dir_origen = normalize(vector{0.0, -0.5, -3.0});
  Ray const ray(vector{0, 0, 0}, dir_origen);
  ShadeInfo const shade_info{cfg.max_depth, 3.04138};  // t*t = 9.25
  vector const color = tracer.shade(ray, shade_info, esfera_refrac, nullptr);
  // Lo mismo que ray_refractive
  EXPECT_DOUBLE_EQ(color.x(), 0.5);
  EXPECT_DOUBLE_EQ(color.y(), 0.5);
  EXPECT_DOUBLE_EQ(color.z(), 0.5);
}

// Death test
// Caso: no puede acceder al material de los objetos
// Objetivo: comprobar que devuelve magenta
TEST(tracer_ray_test, shade_material_nullptr) {
  Config const cfg;
  view const vista(cfg);
  std::shared_ptr<Escena> const escena = escena_completa();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray(vector{0, 0, 0}, vector{0, 0, -1});
  ShadeInfo const shade_info{cfg.max_depth, 1.0};
  vector const color_error = tracer.shade(ray, shade_info, nullptr, nullptr);
  EXPECT_DOUBLE_EQ(color_error.x(), 1.0);
  EXPECT_DOUBLE_EQ(color_error.y(), 0.0);
  EXPECT_DOUBLE_EQ(color_error.z(), 1.0);
}

// Prueba unitaria normal
// Objetivo: comprobar que el rayo devuelve el color correcto cuando intersecta con mate
TEST(tracer_ray_test, ray_color_choque_matte) {
  Config cfg;
  cfg.background_light_color = {0.5, 0.5, 0.5};
  cfg.background_dark_color  = {0.5, 0.5, 0.5};
  view const vista(cfg);
  std::shared_ptr<Escena> const escena = escena_matte();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Ray const ray_to_matte(vector{2.0, 0.0, 0.0}, vector{0.0, 0.0, -1.0});
  vector const color = tracer.ray_color(ray_to_matte, cfg.max_depth);
  // Lo mismo que shade_matte
  EXPECT_DOUBLE_EQ(color.x(), 0.375);
  EXPECT_DOUBLE_EQ(color.y(), 0.125);
  EXPECT_DOUBLE_EQ(color.z(), 0.0);
}

// Prueba unitaria normal
// Objetivo: comprobar que el color devuelto por pixel_color es correcto
TEST(tracer_ray_test, pixel_color_matte) {
  Config cfg;
  cfg.image_width            = 100;
  cfg.aspect_ratio           = {1, 1};
  cfg.camera_position        = {2.0, 0.0, 0.0};
  cfg.camera_target          = {2.0, 0.0, -1.0};
  cfg.background_light_color = {0.5, 0.5, 0.5};
  cfg.background_dark_color  = {0.5, 0.5, 0.5};
  view const vista(cfg);
  std::shared_ptr<Escena> const escena = escena_matte();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena), vista, cfg);
  Pixel const p = tracer.pixel_color(49, 49, cfg.gamma);
  // Como no hay degradado ni otros objetos
  // el promedio de color sera = {0.375, 0.125, 0.0}
  // Correccion gamma
  // x = pow(0.375, 1/2.2) = 0.640
  // y = pow(0.125, 1/2.2) = 0.389
  // z = pow(0.0,   1/2.2) = 0.0
  // p.r = 0.640 * 256 = 164
  // p.g = 0.389 * 256 = 99
  // p.b = 0
  EXPECT_NEAR(p.r, 164, 1);
  EXPECT_NEAR(p.g, 99, 1);
  EXPECT_NEAR(p.b, 0, 1);
}

// Death test
// Objetivo: comprobar que pixel_color devuelve magenta si division entre 0
TEST(tracer_ray_test, pixel_color_error) {
  Config cfg;
  cfg.samples_per_pixel = 0;
  view const vista(cfg);
  auto escena_vacia = std::make_shared<Escena>();
  TracerRay const tracer(std::const_pointer_cast<Escena const>(escena_vacia), vista, cfg);
  Pixel const p = tracer.pixel_color(0, 0, cfg.gamma);
  // if (samples <= 0) es VERDAD, entonces color_accum = {1.0, 0.0, 1.0}
  EXPECT_EQ(p.r, 255);
  EXPECT_EQ(p.g, 0);
  EXPECT_EQ(p.b, 255);
}
