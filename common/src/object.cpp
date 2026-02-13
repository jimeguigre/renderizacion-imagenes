/*
OPERACIONES DE CALCULO DE INTERSECCION CON ESFERAS Y CILINDROS

las formulas estan explicadas en mas detalle en el enunciado

en todas las funciones t se pasa por referencia, de modo que, aunque las funciones devuelven un
booleano (si intersecta o no), a traves de la modificacion de t devuelven mas info
*/

#include "object.hpp"
#include "ray.hpp"
#include "scene.hpp"
#include "vector.hpp"

#include <cmath>
#include <limits>

namespace render {

  // calcula la interseccion entre un rayo y una ESFERA usando la formula cuadratica estandar
  bool intersect_sphere(Ray const & ray, Esfera const & esfera, double & t) {
    // Vector desde el centro de la esfera hasta el origen del rayo
    vector const oc = ray.origin() - vector(esfera.centro[0], esfera.centro[1], esfera.centro[2]);

    // Coeficientes de la ecuacion cuadratica a*t^2 + b*t + c = 0
    double const a = dot_product(ray.direction(), ray.direction());
    double const b = 2.0 * dot_product(oc, ray.direction());
    double const c = dot_product(oc, oc) - esfera.radio * esfera.radio;

    // Discriminante
    double const discriminant = b * b - 4.0 * a * c;

    // Si el discriminante es negativo no hay intersección
    if (discriminant < 0.0) {
      return false;
    }

    double const sqrtD = std::sqrt(discriminant);
    double const inv2a = 1.0 / (2.0 * a);
    double const t1    = (-b - sqrtD) * inv2a;
    double const t2    = (-b + sqrtD) * inv2a;

    // Se descartan intersecciones mas cercanas que 10^-3 (epsilon)
    double const eps = 1e-3;

    // Elige la raiz valida más cercana positiva
    if (t1 >= eps) {
      // t1 es la más cercana y es valida
      t = t1;
      return true;
    }
    if (t2 >= eps) {
      // t1 no era valida (p.ej. negativa), pero t2 si lo es
      t = t2;
      return true;
    }

    return false;
  }

  // la interseccion con el CILINDRO es mas complicada, por lo que se precisa de varias funciones
  // para los calculos especificos de cada parte

  // interseccion de disco, bases y lateral en namespace anonimon porque solo las usa
  // intersect_cylinder, al que si se accede desde fuera
  namespace {

    // interseccion entre rayo y la base del cilindro (disco)
    bool intersect_disk(Ray const & ray, Disk const & disk, double & t_disk) {
      double const denom = dot_product(ray.direction(), disk.normal);

      // Si el rayo es casi paralelo al plano, no hay interseccion (|denom| < 10^-8)
      if (std::abs(denom) < 1e-8) {
        return false;
      }

      // Calcula el valor de t
      double const t = dot_product(disk.center - ray.origin(), disk.normal) / denom;

      // Se descartan intersecciones más cercanas que 10^-3 (epsilon)
      if (t < 1e-3) {
        return false;
      }

      // Punto de interseccion
      vector const hit = ray.at(t);

      // Comprueba si el punto esta dentro del radio del disco
      if ((hit - disk.center).magnitude() <= disk.radius) {
        t_disk = t;
        // intersecta con el disco
        return true;
      }
      // no intersecta disco
      return false;
    }

    // intercseccion con las bases del cilindro (modeladas como los discos de la función anterior)
    bool intersect_cylinder_bases(Ray const & ray, CylinderBases const & cyl, double & t_base) {
      vector const base1 = cyl.center - 0.5 * cyl.height * cyl.axis;
      vector const base2 = cyl.center + 0.5 * cyl.height * cyl.axis;

      double t_disk = 0.0;
      bool hit_base = false;

      // con la base 1
      if (intersect_disk(ray, Disk{base1, cyl.axis, cyl.radius}, t_disk)) {
        t_base   = t_disk;
        hit_base = true;
      }
      // con la base 2
      if (intersect_disk(ray, Disk{base2, cyl.axis, cyl.radius}, t_disk)) {
        if (!hit_base or t_disk < t_base) {
          t_base   = t_disk;
          hit_base = true;
        }
      }

      return hit_base;
    }

    // interseccion con superficie lateral del cilindro
    // proyecta el rayo en el plano perpendicular al eje del cilindro
    bool intersect_cylinder_lateral(Ray const & ray, CylinderLateral const & cyl, double & t_side) {
      vector const O   = ray.origin();
      vector const D   = ray.direction();
      vector const CO  = O - cyl.center;
      vector const Dp  = D - dot_product(D, cyl.axis) * cyl.axis;
      vector const COp = CO - dot_product(CO, cyl.axis) * cyl.axis;
      double const a   = dot_product(Dp, Dp);
      if (a < 1e-8) {
        return false;  // Rayo casi paralelo al eje
      }
      // partes de la ecuacion de segundo grado
      double const b            = 2.0 * dot_product(Dp, COp);
      double const c            = dot_product(COp, COp) - cyl.radius * cyl.radius;
      double const discriminant = b * b - 4.0 * a * c;
      // si el discrimintante es negativo no hay solucion real (por tanto, no hay interseccion)
      if (discriminant < 0.0) {
        return false;
      }
      double const sqrt_disc = std::sqrt(discriminant);  // raiz cuadrada
      double const t1        = (-b - sqrt_disc) / (2.0 * a);
      double const t2        = (-b + sqrt_disc) / (2.0 * a);
      double const eps       = 1e-3;
      double t_candidate     = std::numeric_limits<double>::max();  // t inicialmente infinito
      if (t1 >= eps) {
        t_candidate = t1;  // si t1 es mejor
      }
      if (t2 >= eps and t2 < t_candidate) {
        t_candidate = t2;  // si t2 es mejor
      }
      if (t_candidate == std::numeric_limits<double>::max()) {
        return false;  // no hay interseccion
      }
      // Punto de interseccion y comprobacion de altura
      vector const hit  = ray.at(t_candidate);
      double const proj = dot_product(hit - cyl.center, cyl.axis);
      if (std::abs(proj) <= cyl.height / 2.0) {
        t_side = t_candidate;
        return true;
      }
      return false;
    }

  }  // namespace

  // interseccion con el cilindro completo
  // t se pasa por referencia, y por tanto el valor asginado dentro de la funcion es accesible
  // despues desde fuera
  bool intersect_cylinder(Ray const & ray, Cilindro const & cilindro, double & t) {
    // Extrae datos del cilindro
    vector const C(cilindro.centro[0], cilindro.centro[1], cilindro.centro[2]);
    // tomamos V y h precalculados para optimizar (evitar operaciones repetidas)
    vector const & V = cilindro.V_norm;
    double const h   = cilindro.h;
    // inicialmente inifinito
    double t_side = std::numeric_limits<double>::max();
    double t_base = std::numeric_limits<double>::max();

    // Interseccion con la superficie lateral
    CylinderLateral const lateral = {C, V, h, cilindro.radio};
    bool const hit_side           = intersect_cylinder_lateral(ray, lateral, t_side);

    // Interseccion con las bases
    CylinderBases const bases = {C, V, h, cilindro.radio};
    bool const hit_base       = intersect_cylinder_bases(ray, bases, t_base);

    // si solo intersecta con el lateral o t es menor para el lateral que la base
    if (hit_side and (!hit_base or t_side < t_base)) {
      t = t_side;
      return true;
    }
    // si solo intersecciona con la base
    if (hit_base) {
      t = t_base;
      return true;
    }

    // no intersecciona con el cilindro
    return false;
  }

}  // namespace render
