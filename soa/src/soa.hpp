/*
CONTIENE LA DECLARACION FUNCION EXTRA PARTICULAR DE SOA QUE SEPARAMOS DEL MAIN
*/

#include "config.hpp"
#include "tracer_ray.hpp"
#include <cmath>
#include <string>
#include <vector>

namespace render {

  // la ESTRUCTURA en Structure of Arrays
  struct Pixels_struct {
    // los ARRAYS en Structre of arrays
    // tienen implementacion de std::vector porque no conocemos su tamanyo en tiempo de compilacion
    // y vamos a usar resize despues cuando sepamos el tamanyo de la imagen
    std::vector<int> r_pixels;
    std::vector<int> g_pixels;
    std::vector<int> b_pixels;
  };

  class Soa {
  public:
    static void render_image(Pixels_struct & pixels, render::Config const & config,
                             render::TracerRay & tracer, int image_size);
  };

}  // namespace render
