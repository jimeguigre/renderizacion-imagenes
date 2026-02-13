/*
PROGRAMA PRINCIPAL USANDO SOA (STRUCTURE OF ARRAYS)
*/

#include <cmath>
#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <print>
#include <span>
#include <string>
#include <vector>

#include "setup.hpp"
#include "soa.hpp"

// programa SOA. Tomamos inicialmente los argumentos adecuadamente en C++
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
    std::size_t const total_size = static_cast<std::size_t>(config.image_height()) *
                                   static_cast<std::size_t>(config.image_width);
    int const image_size = static_cast<int>(total_size);

    // ESTRUCTURA GLOBAL DE LA IMAGEN (definida en soa.hpp)
    render::Pixels_struct pixels;
    std::println("Starting SOA rendering");
    render::Soa::render_image(pixels, config, tracer, image_size);
    // escribir en el fichero de salida dada implementacion SOA
    for (size_t i = 0; i < total_size; ++i) {
      output_file << pixels.r_pixels[i] << ' ' << pixels.g_pixels[i] << ' ' << pixels.b_pixels[i]
                  << '\n';
    }
    std::cerr << "\nRenderizado completado. Imagen guardada en: " << output_file_path << "\n";
    output_file.close();

    // por si hay algun problema inesperado en la ejecucion
  } catch (std::exception const & e) {
    std::cerr << "\nError en tiempo de ejecución: " << e.what() << '\n';
    return 1;
  }
  return 0;
}
