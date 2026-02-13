/*
CONTIENE LA FUNCION EXTRA PARTICULAR DE AOS QUE SEPARAMOS DEL MAIN
*/

#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

#include "aos.hpp"
#include "config.hpp"
#include "tracer_ray.hpp"

namespace render {

  // funcion de renderizado de imagen particular para AOS
  void Aos::render_image(std::vector<render::Pixel> & pixels, render::Config const & config,
                         render::TracerRay & tracer) {
    // BUCLE DE RENDERIZADO
    for (int j = 0; j < config.image_height(); ++j) {
      // print para saber por donde vamos en la ejecucion
      std::cerr << "\rScanlines restantes: " << config.image_height() - j << ' ' << std::flush;
      for (int i = 0; i < config.image_width; ++i) {
        // invocamos la funcion de renderizado para un pixel de TracerRay
        // el resultado es la ESTRUCTURA, el tipo pixel (definido en tracer_ray.hpp)
        render::Pixel const pixel_color = tracer.pixel_color(j, i, config.gamma);

        // calculamos el indice del array/vector (recibido como argumento) donde guardar el pixel
        auto index = j * config.image_width + i;

        // asigna el pixel (su color) a la posicion correspondiente del vector general
        pixels[static_cast<size_t>(index)] = pixel_color;
      }
    }
  }

}  // namespace render
