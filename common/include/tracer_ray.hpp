/*
CLASE PARA EL TRAZADO DE RAYOS
*/

#ifndef RENDER_TRACER_RAY_HPP
#define RENDER_TRACER_RAY_HPP

// incluye las cabeceras necesarias
#include "config.hpp"
#include "ray.hpp"
#include "scene.hpp"
#include "view.hpp"

#include <memory>
#include <random>

namespace render {

  // ESTRUCTURA pixel usada en main
  struct Pixel {
    int r;
    int g;
    int b;
  };

  // informacion de colision
  // esta estructura existe para poder pasar todos los argumentos necesarios a las funciones sin
  // pasar el limite de 4 argumentos
  struct HitInfo {
    vector point;               // Punto de interseccion
    vector normal;              // Normal en ese punto
    Material const * material;  // Puntero al material del objeto
  };

  // informacion de shade
  // esta estructura existe para poder pasar todos los argumentos necesarios a las funciones sin
  // pasar el limite de 4 argumentos
  struct ShadeInfo {
    int depth;
    double t_min;
  };

  // clase principal del trazador de rayos
  class TracerRay {
    std::shared_ptr<Escena const> escena;  // puntero constante a la escenayy
    view vista_;                           // vista (camara)
    Config config_;                        // configuracion

  public:
    // constructor
    TracerRay(std::shared_ptr<Escena const> escena, view const & vista, Config const & config);

    // generadores aleatorios (marcados como mutable para permitir su uso en metodos const)
    mutable std::mt19937_64 ray_rng;
    mutable std::mt19937_64 material_rng;
    mutable std::uniform_real_distribution<double> ray_dist;

    // genera un rayo que pasa por el pixel (f,c)
    [[nodiscard]] Ray generate_ray(int f, int c) const;

    // devuelve true si el rayo intersecta con algun objeto de la escena
    // t_min se actualiza con la distancia a la interseccion mas cercana (ver object.cpp)
    // esfera_hit apunta a la esfera intersectada (nullptr si no hay interseccion)

    // calcula la esfera mas cercana
    [[nodiscard]] bool closest_sphere(Ray const & ray, double & t_min,
                                      Esfera const *& esfera_hit) const;

    // calcula el cilindro mas cercano
    [[nodiscard]] bool closest_cylinder(Ray const & ray, double & t_min,
                                        Cilindro const *& cilindro_hit) const;

    // calcula el objeto mas cercano, sea esfera o cilindro
    [[nodiscard]] bool closest_object(Ray const & ray, double & t_min, Esfera const *& esfera_hit,
                                      Cilindro const *& cilindro_hit) const;

    // calcula el color difuso (matte)
    vector ray_matte(HitInfo & info, vector const & dir_origen, int depth) const;

    // calcula el color metalico (metal)
    vector ray_metal(HitInfo & info, vector const & dir_origen, int depth) const;

    // calcula el color refractivo (refractive)
    vector ray_refractive(HitInfo & info, vector const & dir_origen, int depth) const;

    // calcula la normal y el material de la superficie golpeada
    static void get_surface_details(/* in, out */ HitInfo & info,
                                    /* in */ Esfera const * esfera,
                                    /* in */ Cilindro const * cilindro);

    // calcula el color final basado en el material
    vector shade(Ray const & ray, ShadeInfo shade_info, Esfera const * esfera,
                 Cilindro const * cilindro) const;

    // calcula el color de fondo
    [[nodiscard]] static vector background_color(Ray const & ray, Config const & config);

    // calcula el color de un rayo (trazado recursivo)
    vector ray_color(Ray const & ray, int depth) const;

    // calcula el color final de un píxel (media de muestras y corrección gamma)
    [[maybe_unused]] Pixel pixel_color(int f, int c, double gamma) const;

    [[nodiscard]] int get_image_width() const { return config_.image_width; }
  };

}  // namespace render

#endif  // RENDER_TRACER_RAY_HPP
