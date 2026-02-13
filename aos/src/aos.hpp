/*
CONTIENE LA DECLARACION FUNCION EXTRA PARTICULAR DE AOS QUE SEPARAMOS DEL MAIN
*/

#include <cmath>

#include "config.hpp"
#include "tracer_ray.hpp"

namespace render {

  class Aos {
  public:
    // renderiza la imagen pixel a pixel con AOS
    static void render_image(std::vector<render::Pixel> & pixels, render::Config const & config,
                             render::TracerRay & tracer);
  };

}  // namespace render
