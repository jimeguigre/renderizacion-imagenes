/*
CLASE SETUP PARA EJECUTAR LAS LECTURAS E INICIALIZACIONES DE LOS FICHEROS DESDE EL MAIN
ESTRECHAMENTE RELACIONADA CON EL MAIN, PERO ES COMUN PARA AOS Y SOA
*/

#include "config.hpp"
#include "scene.hpp"
#include "tracer_ray.hpp"
#include "view.hpp"
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

#include "setup.hpp"

namespace render {

  std::pair<render::Config, render::TracerRay> Setup::setup_renderer(
      std::string const & config_path, std::string const & scene_path) {
    // cargar la configuracion
    render::Config const config = render::lectura_conf_archivo(config_path);

    // cargar la escena leyendola del fichero en un shared_pointer
    auto escena_ptr = std::make_shared<render::Escena>(render::lectura_escena_archivo(scene_path));

    // crear la vista
    render::view const vista(config);

    // crear el tracer_ray
    // devolver la configuracion y el tracer_ray
    return {config, render::TracerRay(escena_ptr, vista, config)};
  }

  std::ofstream Setup::initialize_output_file(std::string const & output_path,
                                              render::Config const & config) {
    // comprueba que se puede abrir el fichero de salida
    std::ofstream output_file(output_path);
    if (!output_file) {
      throw std::runtime_error("No se pudo abrir el archivo de salida: " + output_path);
    }

    // escribir cabecera del fichero PPM
    output_file << "P3\n";
    output_file << config.image_width << ' ' << config.image_height() << "\n";
    output_file << "255\n";

    // devuelve el fichero de salida inicializado para que lo pueda usar directamente el main y
    // escribir ya sobre el
    return output_file;
  }

}  // namespace render
