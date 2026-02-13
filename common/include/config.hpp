/*
RECOGE TODOS LOS DATOS DEL FICHERO DE CONFIGURACION
*/

// Uso de guardas de inclusion para evitar inclusiones multiples
#ifndef RENDER_CONFIG_HPP
#define RENDER_CONFIG_HPP

// Inclusion de las librerias necesarias

#include <array>
#include <string>

// Definicion del namespace render
namespace render {

  // struct Config que contiene los parametros de configuracion (con valores por defecto del
  // enunciado)
  struct Config {
    // Constructor por defecto que inicializa los valores segun el enunciado
    Config();

    // Relacion de aspecto
    std::array<int, 2> aspect_ratio;

    // Anchura de la imagen
    int image_width = 0;

    // Parametro gamma
    double gamma = 0.0;

    // Parametros del punto de vista
    // Posicion del punto de vista
    std::array<double, 3> camera_position = {0.0, 0.0, 0.0};
    // Destino de la vision
    std::array<double, 3> camera_target = {0.0, 0.0, 0.0};
    // Direccion norte del punto de vista
    std::array<double, 3> camera_north = {0.0, 0.0, 0.0};
    // Campo de vision
    double field_of_view = 0.0;

    // Muestra por pixel
    int samples_per_pixel = 0;

    // Profundidad maxima
    int max_depth = 0;

    // Semilla para materiales
    int material_rng_seed = 0;

    // Semilla para rayos
    int ray_rng_seed = 0;

    // Color de fondo oscuro
    std::array<double, 3> background_dark_color;

    // Color de fondo claro
    std::array<double, 3> background_light_color;

    // Calcula la altura de la imagen a partir del aspect ratio
    [[nodiscard]] int image_height() const;
  };

  // Funcion que valida config.txt y devuelve objeto Config
  // args. & paso por referencia para evitar copia innecesaria y const para evitar modificaciones
  Config lectura_conf_archivo(std::string const & nombre_archivo);

}  // namespace render

// Fin de las guardas de inclusion
#endif
