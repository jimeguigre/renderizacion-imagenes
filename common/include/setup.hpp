/*
CLASE SETUP PARA EJECUTAR LAS LECTURAS E INICIALIZACIONES DE LOS FICHEROS DESDE EL MAIN
ESTRECHAMENTE RELACIONADA CON EL MAIN, PERO ES COMUN PARA AOS Y SOA
*/

#include "config.hpp"
#include "tracer_ray.hpp"
#include <utility>

namespace render {

  class Setup {
  public:
    static std::pair<render::Config, render::TracerRay> setup_renderer(
        std::string const & config_path, std::string const & scene_path);

    static std::ofstream initialize_output_file(std::string const & output_path,
                                                render::Config const & config);
  };

}  // namespace render
