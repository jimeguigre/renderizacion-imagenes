/*
CONTIENE LA FUNCION EXTRA PARTICULAR DE SOA QUE SEPARAMOS DEL MAIN
*/

#include "config.hpp"
#include "tracer_ray.hpp"
#include <cmath>
#include <cstddef>
#include <iostream>
#include <vector>

#include "soa.hpp"

namespace render {

  // funcion de renderizado de imagen particular para SOA
  void Soa::render_image(Pixels_struct & pixels, render::Config const & config,
                         render::TracerRay & tracer, int image_size) {
    // establecer el tamanyo de los vectores de la estructura al tamanyo de la imagen
    pixels.r_pixels.resize(static_cast<size_t>(image_size));
    pixels.g_pixels.resize(static_cast<size_t>(image_size));
    pixels.b_pixels.resize(static_cast<size_t>(image_size));

    // BUCLE DE RENDERIZADO
    for (int j = 0; j < config.image_height(); ++j) {
      // imprimimos apra saber cuanto falta
      std::cerr << "\rScanlines restantes: " << config.image_height() - j << ' ' << std::flush;
      for (int i = 0; i < config.image_width; ++i) {
        // llamamos a pixel_color de TracerRay
        render::Pixel const pixel_color = tracer.pixel_color(j, i, config.gamma);
        // calculamos la posicion de cada color del pixel en su respectivo array/vector
        auto index = j * config.image_width + i;

        // asigna el color a la posicion correspondiente de los vectores
        pixels.r_pixels[static_cast<size_t>(index)] = pixel_color.r;
        pixels.g_pixels[static_cast<size_t>(index)] = pixel_color.g;
        pixels.b_pixels[static_cast<size_t>(index)] = pixel_color.b;
      }
    }
  }

}  // namespace render
