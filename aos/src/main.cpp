/*
PROGRAMA PRINCIPAL USANDO AOS (ARRAY OF STRUCTURES)
*/

#include "tracer_ray.hpp"
#include <cmath>
#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <print>
#include <span>
#include <string>
#include <vector>

#include "aos.hpp"
#include "setup.hpp"

// programa AOS. Tomamos inicialmente los argumentos adecuadamente en C++
int main(int argc, char * argv[]) {
  std::span<char *> const args_span(argv, static_cast<std::size_t>(argc));
  // comprobar que recibe 3 args: config, escena y out
  if (argc != 4) {
    std::cerr << "Error: Invalid number of arguments: " << argc - 1 << ".\n";
    return 1;
  }
  std::string const config_file_path = args_span[1];
  std::string const scene_file_path  = args_span[2];
  std::string const output_file_path = args_span[3];

  try {
    // cargar configuracion, escena e inicializar tracer
    auto [config, tracer]     = render::Setup::setup_renderer(config_file_path, scene_file_path);
    std::ofstream output_file = render::Setup::initialize_output_file(output_file_path, config);
    std::cerr << "Renderizando imagen: " << config.image_width << "x" << config.image_height()
              << " (Muestras: " << config.samples_per_pixel << ")...\n";
    // tomamos las dimensiones de la imagen desde config
    std::size_t const image_size = static_cast<std::size_t>(config.image_height()) *
                                   static_cast<std::size_t>(config.image_width);
    // ARRAY GLOBAL DE LA IMAGEN
    // (std::vector porque en tiempo de compilacion no se conoce el tamanyo del array)
    std::vector<render::Pixel> pixels(image_size);
    std::println("Starting AOS rendering");
    render::Aos::render_image(pixels, config, tracer);  // render_image de aos.cpp

    // escribir en el fichero de salida dada implementacion AOS
    for (size_t i = 0; i < image_size; ++i) {
      output_file << pixels[i].r << ' ' << pixels[i].g << ' ' << pixels[i].b << '\n';
    }

    std::cerr << "\nRenderizado completado. Imagen guardada en: " << output_file_path << "\n";
    output_file.close();

    // por si hay errores inesperados en la ejecucion
  } catch (std::exception const & e) {
    std::cerr << "\nError en tiempo de ejecución: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
