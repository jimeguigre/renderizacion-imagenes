/*
CLASE PARA EL TRAZADO DE RAYOS
*/

#include "tracer_ray.hpp"
#include "object.hpp"
#include "ray.hpp"
#include "scene.hpp"
#include "vector.hpp"
#include "view.hpp"

#include <algorithm>
#include <cmath>
#include <config.hpp>
#include <cstdlib>
#include <limits>
#include <memory>
#include <random>
#include <utility>

namespace render {

  // constructor: recibe componentes de configuracion, escena y vista
  TracerRay::TracerRay(std::shared_ptr<Escena const> escena, view const & vista,
                       Config const & config)
      : escena(std::move(escena)), vista_(vista), config_(config),
        ray_rng(static_cast<unsigned int>(config_.ray_rng_seed)),
        material_rng(static_cast<unsigned int>(config_.material_rng_seed)), ray_dist(-0.5, 0.5) { }

  // genera un rayo para el pixel (f,c) con muestreo aleatorio subpixel, de acuerdo con las formulas
  Ray TracerRay::generate_ray(int f, int c) const {
    double const dx = ray_dist(ray_rng);
    double const dy = ray_dist(ray_rng);

    vector const delta_x = vista_.p_horizontal() / vista_.width();
    vector const delta_y = vista_.p_vertical() / vista_.height();

    vector const Q         = vista_.origin() + delta_x * (c + dx) + delta_y * (f + dy);
    vector const direction = Q - vista_.position();
    return {vista_.position(), direction};  // (un rayo es un punto y una direccion)
  }

  // busca la esfera mas cercana
  bool TracerRay::closest_sphere(Ray const & ray, double & t_min,
                                 Esfera const *& esfera_hit) const {
    // variable que indica si ha habido colision
    bool hit_anything = false;

    // recorre todas las esferas de la escena
    for (auto const & esf : escena->esferas) {
      double t = -1.0;
      if (intersect_sphere(ray, esf, t)) {
        // si intersecta con una esfera y es mas cercana
        if (t < t_min) {
          t_min        = t;
          esfera_hit   = &esf;
          hit_anything = true;
        }
      }
    }
    return hit_anything;  // ha colisionado o no con una esfera
  }

  bool TracerRay::closest_cylinder(Ray const & ray, double & t_min,
                                   Cilindro const *& cilindro_hit) const {
    bool hit_anything = false;
    double t_temp     = 0.0;
    // Recorre todos los cilindros de la escena
    for (auto const & cil : escena->cilindros) {
      // GRAN OPTIMIZACION: esfera virtual de contorno
      // Calcula una esfera que engloba al cilindro completo, para ver si se puede descartar el
      // cilindro a priori, evitando las operaciones particulares del cilindro, mucho mas costosas
      // que las de la esfera
      double const h_half  = cil.h / 2.0;
      double const r_cil   = cil.radio;
      double const r_bound = std::sqrt(r_cil * r_cil + h_half * h_half);
      // Centro de la esfera: coincide con el centro del cilindro (ya es simetrico)
      Esfera bounding_sphere;
      bounding_sphere.centro[0] = cil.centro[0];
      bounding_sphere.centro[1] = cil.centro[1];
      bounding_sphere.centro[2] = cil.centro[2];
      bounding_sphere.radio     = r_bound;
      bounding_sphere.material  = nullptr;  // No tiene material real

      // si el rayo no toca la esfera, no toca el cilindro, descartar sin evaluar como cilindro
      double t_sphere = 0.0;
      if (!intersect_sphere(ray, bounding_sphere, t_sphere)) {
        continue;
      }
      // Si la esfera esta mas lejos que otro impacto previo, lo descartamos tambien
      if (t_sphere >= t_min) {
        continue;
      }
      // solo si intersecta la esfera virtual se hacen los calculos costosos para cilindros
      if (intersect_cylinder(ray, cil, t_temp)) {
        // si intersecta el cilindro y es mas cercano
        if (t_temp < t_min) {
          t_min        = t_temp;
          cilindro_hit = &cil;
          hit_anything = true;
        }
      }
    }
    return hit_anything;
  }

  // funcion que encuentra el objeto mas cercano
  bool TracerRay::closest_object(Ray const & ray, double & t_min, Esfera const *& esfera_hit,
                                 Cilindro const *& cilindro_hit) const {
    double t_esf         = std::numeric_limits<double>::max();
    double t_cilin       = std::numeric_limits<double>::max();
    bool const hit_esf   = closest_sphere(ray, t_esf, esfera_hit);
    bool const hit_cilin = closest_cylinder(ray, t_cilin, cilindro_hit);
    bool hit_anything    = false;

    // si el rayo intersecta esfera y cilindro, buscamos cual es mas cercano
    if (hit_esf and hit_cilin) {
      if (t_esf < t_cilin) {
        t_min        = t_esf;
        cilindro_hit = nullptr;
      } else {
        t_min      = t_cilin;
        esfera_hit = nullptr;
      }
      hit_anything = true;
      // si solo intersecta esfera, la esfera es el objeto mas ceracano
    } else if (hit_esf) {
      t_min        = t_esf;
      cilindro_hit = nullptr;
      hit_anything = true;
      // si solo intersecta cilindro, el cilindro es el cercano
    } else if (hit_cilin) {
      t_min        = t_cilin;
      esfera_hit   = nullptr;
      hit_anything = true;
    }
    // devuelve si hay colision o no, y se han modificado los punteros acorde con ello
    return hit_anything;
  }

  // funcion para calcular los efectos de materiales matte en el rayo
  vector TracerRay::ray_matte(HitInfo & info, vector const & dir_origen, int depth) const {
    std::uniform_real_distribution<double> dist(-1.0, 1.0);

    // de acuerdo con las formulas
    vector normal                   = info.normal;
    vector const punto_interseccion = info.point;
    // el material tiene sus particularidades siendo matte
    auto const * material = info.material;

    // Corregir la cara de la normal
    if (dot_product(dir_origen, normal) > 0) {
      normal = -normal;
    }
    // componente aleatoria de reflexion
    vector const vector_random = {
      dist(material_rng),
      dist(material_rng),
      dist(material_rng),
    };
    // direccion resultante con el factor aleatorio
    vector scatter_direction = normal + vector_random;

    // Comprobar ANTES de normalizar
    if (std::abs(scatter_direction.x()) < 1e-8 and
        std::abs(scatter_direction.y()) < 1e-8 and
        std::abs(scatter_direction.z()) < 1e-8)
    {
      scatter_direction = normal;  // Usar la normal si el vector es nulo
    }

    vector const dir_reflexion = normalize(scatter_direction);

    // el rayo de rebote se calcula usando la reflectancia, la direccion de reflexion calculada, y
    // restando 1 a la profundidad (para que se agote)
    Ray const rayo_rebote(punto_interseccion, dir_reflexion);
    vector const color_rebote = ray_color(rayo_rebote, depth - 1);
    return {material->reflectancia[0] * color_rebote.x(),
            material->reflectancia[1] * color_rebote.y(),
            material->reflectancia[2] * color_rebote.z()};
  }

  // funcion para calcular los efectos del material metalico en el rayo
  vector TracerRay::ray_metal(HitInfo & info, vector const & dir_origen, int depth) const {
    // para los calculos
    vector normal                   = info.normal;
    vector const punto_interseccion = info.point;
    // el material tiene sus particularidades siendo metal
    auto const * material = info.material;

    // Corregir la cara de la normal
    if (dot_product(dir_origen, normal) > 0) {
      normal = -normal;
    }

    // siguiendo la formula del 3.5.2 del enunciado
    vector const dir_reflexion_inicial = dir_origen - 2 * dot_product(dir_origen, normal) * normal;
    // vector aleatorio fi (o phi)
    std::uniform_real_distribution<double> dist_fi(-material->difusion, material->difusion);
    // siguiente formula del 3.5.2
    vector const dir_reflexion =
        normalize(normalize(dir_reflexion_inicial) +
                  vector{dist_fi(material_rng), dist_fi(material_rng), dist_fi(material_rng)});

    // calcula el rayo rebote con el punto de interseccion y la direccion calculada
    // usando la reflectancia del material y restando 1 a la profundidad para la siguiente llamada
    // recursiva
    Ray const rayo_rebote(punto_interseccion, dir_reflexion);
    vector const color_rebote = ray_color(rayo_rebote, depth - 1);
    return {material->reflectancia[0] * color_rebote.x(),
            material->reflectancia[1] * color_rebote.y(),
            material->reflectancia[2] * color_rebote.z()};
  }

  // funcion para calcular los efectos del material refractivo en el rayo
  vector TracerRay::ray_refractive(HitInfo & info, vector const & dir_origen, int depth) const {
    // para los calculos
    vector normal                   = info.normal;
    vector const punto_interseccion = info.point;
    // el material tiene sus particularidades siendo refratcivo
    auto const * material = info.material;
    auto dir_origen_norm  = normalize(dir_origen);  // para los calculos

    // vemos si ro' es ro (hacia fuera) o 1/ro (hacia dentro)
    double indice_ref_corregido = 0.0;
    if (dot_product(dir_origen_norm, normal) > 0) {
      // Rayo hacia adentro
      indice_ref_corregido = material->indice_refraccion;
      normal               = -normal;
    } else {
      // Rayo hacia afuera
      indice_ref_corregido = 1.0 / material->indice_refraccion;
    }

    // coseno y seno para los calculos
    double const cos = std::min(dot_product(-dir_origen_norm, normal), 1.0);
    double const sin = std::sqrt(1.0 - cos * cos);
    vector dir_reflexion{0, 0, 0};
    // segun los casos descritos en el 3.5.3 del enunciado
    if (indice_ref_corregido * sin > 1.0) {
      // reflexion total
      dir_reflexion = dir_origen_norm - 2 * dot_product(dir_origen_norm, normal) * normal;
    } else {
      // ro' * sen menor o igual que 1, aplica formula del enunciado
      vector const u         = indice_ref_corregido * (dir_origen_norm + cos * normal);
      double const radicando = 1.0 - u.magnitude_squared();
      vector const v         = -std::sqrt(radicando) * normal;  // Evita sqrt(negativo)
      dir_reflexion          = u + v;
    }

    // rayo rebote con pto interseccion y direccion calculada con las formulas
    Ray const rayo_rebote(punto_interseccion, dir_reflexion);
    vector color_rebote = ray_color(rayo_rebote, depth - 1);
    // reflectancia es siempre (1,1,1), por lo que en refractivos no tenemos que multicar
    return color_rebote;
  }

  /*
  FUNCIONES AUXILIARES PARA REDUCIR EL TAMANYO DE RAY_COLOR:
  background_color, get_surface_details
  */

  vector TracerRay::background_color(Ray const & ray, Config const & config) {
    vector const dir = normalize(ray.direction());  // Normalizamos por seguridad

    // el color de fondo se calcula con las formulas del 3.6 del enunciado
    double const m = 0.5 * (dot_product(dir, vector(0, 1, 0)) + 1.0);
    return {(1.0 - m) * config.background_light_color[0] + m * config.background_dark_color[0],
            (1.0 - m) * config.background_light_color[1] + m * config.background_dark_color[1],
            (1.0 - m) * config.background_light_color[2] + m * config.background_dark_color[2]};
  }

  // calcula la normal y el material de la superficie golpeada, devueltos en HitInfo, que se pasa
  // por referencia
  void TracerRay::get_surface_details(/* in, out */ HitInfo & info,
                                      /* in */ Esfera const * esfera,
                                      /* in */ Cilindro const * cilindro) {
    // Las variables locales se inicializan desde info
    vector normal                   = info.normal;
    vector const punto_interseccion = info.point;

    // si recibe de entrada una esfera
    if (esfera != nullptr) {
      // 'info.point' se usa como entrada
      normal =
          normalize(info.point - vector(esfera->centro[0], esfera->centro[1], esfera->centro[2]));

      // material de estructura de info (como salida) de la colision es el del cilindro que recibe
      info.material = esfera->material.get();

      // si recibe de entrada un cilindro
    } else if (cilindro != nullptr) {
      // la normal para el cilindro
      vector const C       = {cilindro->centro[0], cilindro->centro[1], cilindro->centro[2]};
      vector V             = {cilindro->eje[0], cilindro->eje[1], cilindro->eje[2]};
      double const h       = V.magnitude();
      V                    = normalize(V);  // Eje normalizado
      vector const CP      = punto_interseccion - C;
      double const proj    = dot_product(CP, V);  // Proyeccion de CP sobre el eje
      double const epsilon = 1e-4;

      if (std::abs(proj) < (h / 2.0) - epsilon) {
        // AQUI SE HA QUITADO LA NORMALIZACION QUE CAUSABA LOS ARTEFACTOS NEGROS EN LA IMAGEN 4
        // siguiendo la indicacion compartida por un companyero en el foro
        normal = CP - proj * V;  // Superficie lateral
      } else {
        normal = (proj > 0) ? V : -V;  // Tapa
      }

      // el material de la estructura de info de la colision es el del cilindro que recibe
      info.material = cilindro->material.get();
    }

    info.normal = normal;
  }

  // calcula el color final basado en el material
  vector TracerRay::shade(Ray const & ray, ShadeInfo shade_info, Esfera const * esfera,
                          Cilindro const * cilindro) const {
    int const depth    = shade_info.depth;
    double const t_min = shade_info.t_min;

    vector const punto_interseccion = ray.at(t_min);
    vector const normal{0.0, 0.0, 0.0};
    // inicializamos a nullptr y luego asignamos cuando sepamos
    Material const * material = nullptr;

    // Llama a get_surface_details para obtener normal y material
    // HitInfo sirve para pasar los argumentos y recibir la salida de get_surface_details
    HitInfo info{punto_interseccion, normal, material};
    get_surface_details(info, esfera, cilindro);

    // si no encuentra material pintamos magenta para verlo bien
    if (info.material == nullptr) {
      return {1, 0, 1};  // Error (Magenta)
    }

    vector result{0.0, 0.0, 0.0};

    // calculamos las propiedades en funcion del material
    if (info.material->tipo == TipoMaterial::matte) {
      result = ray_matte(info, ray.direction(), depth);  // Reducimos la profundidad
    } else if (info.material->tipo == TipoMaterial::metal) {
      result = ray_metal(info, ray.direction(),
                         depth);  // Reducimos la profundidad
    } else if (info.material->tipo == TipoMaterial::refractive) {
      result = ray_refractive(info, ray.direction(),
                              depth);  // Reducimos la profundidad
    }

    return result;
  }

  // funcion recursiva que calcula el color del rayo
  vector TracerRay::ray_color(Ray const & ray, int depth) const {
    // condicion base de la recursion. Si profundidad es cero -> negro
    if (depth <= 0) {
      return {0, 0, 0};
    }

    double t                  = -1.0;
    Esfera const * esfera     = nullptr;
    Cilindro const * cilindro = nullptr;
    vector const normal{0, 0, 0};

    // Si el rayo intersecta con algun objeto de la escena
    if (closest_object(ray, t, esfera, cilindro)) {
      ShadeInfo const shade_info{depth, t};
      // Si hay intersección, delegar a shade()
      return shade(ray, shade_info, esfera, cilindro);
    }

    // si no hay interseccion, delegar a background_color()
    return background_color(ray, config_);
  }

  // funcion que calcula el color de un pixel y devuelve a traves de una estructura pixel
  Pixel TracerRay::pixel_color(int f, int c, double gamma) const {
    vector color_accum{0, 0, 0};

    // generamos y calculamos tantos rayos como muestras por pixel se indiquen en el fichero config
    for (int i = 0; i < config_.samples_per_pixel; ++i) {
      Ray const rayo             = generate_ray(f, c);
      vector const color_muestra = ray_color(rayo, config_.max_depth);
      color_accum                = color_accum + color_muestra;
    }

    if (config_.samples_per_pixel <= 0) {
      color_accum[0] = 1.0;
      color_accum[1] = 0.0;
      color_accum[2] = 1.0;  // Pinta Magenta Fuerte si es NaN para ver contraste
    } else {
      // Promediar el color acumulado
      color_accum = color_accum / static_cast<double>(config_.samples_per_pixel);
    }

    color_accum[0] = std::max(0.0, color_accum[0]);
    color_accum[1] = std::max(0.0, color_accum[1]);
    color_accum[2] = std::max(0.0, color_accum[2]);

    // Aplicar correccion gamma (elevar a 1.0/gamma)
    color_accum[0] = std::pow(color_accum[0], 1.0 / gamma);
    color_accum[1] = std::pow(color_accum[1], 1.0 / gamma);
    color_accum[2] = std::pow(color_accum[2], 1.0 / gamma);

    // valores [0-255] escalados y acotados, para expresar en RGB
    int const r_scaled{static_cast<int>(256 * std::clamp(color_accum[0], 0.0, 0.999))};
    int const g_scaled{static_cast<int>(256 * std::clamp(color_accum[1], 0.0, 0.999))};
    int const b_scaled{static_cast<int>(256 * std::clamp(color_accum[2], 0.0, 0.999))};

    // devolvemos el pixel
    return {r_scaled, g_scaled, b_scaled};
  }

}  // namespace render
