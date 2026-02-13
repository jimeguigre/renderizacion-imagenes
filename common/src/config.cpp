/*
RECOGE TODOS LOS DATOS DEL FICHERO DE CONFIGURACION
*/

// Incluye la cabecera "config.hpp" con la definicion de la struct Config
#include "config.hpp"

// Inclusion de las librerias necesarias
#include <array>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

// Definicion del namespace render
namespace render {

  // constructor inicializa por defecto con los valores dados en el enunciado
  Config::Config()
      : aspect_ratio{16, 9}, image_width(1'920), gamma(2.2), camera_position{0.0, 0.0, -10.0},
        camera_target{0.0, 0.0, 0.0}, camera_north{0.0, 1.0, 0.0}, field_of_view(90.0),
        samples_per_pixel(20), max_depth(5), material_rng_seed(13), ray_rng_seed(19),
        background_dark_color{0.25, 0.5, 1.0}, background_light_color{1.0, 1.0, 1.0} { }

  // Funcion que calcula la altura de la imagen a partir de la relacion de aspecto
  int Config::image_height() const {
    // Si la relacion de aspecto no es valida devuelve 0
    if (aspect_ratio[0] <= 0 or aspect_ratio[1] <= 0) {
      return 0;
    }
    // Calcula height = width * (y/x)
    return static_cast<int>(image_width * (static_cast<double>(aspect_ratio[1]) /
                                           static_cast<double>(aspect_ratio[0])));
  }

  // Definicion del namespace anonimo para funciones internas
  namespace {

    // Funcion que muestra un mensaje de error y termina el programa
    void error_config(std::string const & mensaje, std::string const & etiqueta,
                      std::string const & linea) {
      // Muestra el mensaje de error con la etiqueta del fallo
      std::cerr << "Error: " << mensaje << ": [" << etiqueta << ":]\n";

      // Si la linea no esta vacia, imprime tambien el contenido de la linea
      if (!linea.empty()) {
        std::cerr << "Line: \"" << linea << "\"\n";
      }
      // Termina el programa
      std::exit(EXIT_FAILURE);
    }

    // Funcion que comprueba si quedan datos extra en la linea
    void comprobar_datos_extra(std::istringstream & flujo_texto, std::string const & etiqueta) {
      // Ignora espacios al final
      flujo_texto >> std::ws;

      // Si el siguiente caracter del flujo no es eof(end of file), hay datos extra
      if (flujo_texto.peek() != std::char_traits<char>::eof()) {
        // Lee el resto de la linea y muestra el mensaje de error
        std::string extra;
        std::getline(flujo_texto, extra);
        std::cerr << "Error: Extra data after configuration value for key: [" << etiqueta << ":]\n";
        std::cerr << "Extra: \"" << extra << "\"\n";
        std::exit(EXIT_FAILURE);
      }
    }

    // Funcion que lee un valor entero positivo
    void leer_entero_positivo(std::istringstream & flujo_texto, int & destino,
                              std::string const & etiqueta, std::string const & linea) {
      // Extrae el valor entero del flujo de texto y lo almacena en destino
      if (!(flujo_texto >> destino) or destino <= 0) {
        // Si la lectura falla o es menor o igual que cero lanza error
        error_config("Invalid value for key", etiqueta, linea);
      }
    }

    // Funcion que lee un valor double
    void leer_double(std::istringstream & flujo_texto, double & destino,
                     std::string const & etiqueta, std::string const & linea) {
      // Intenta leer el valor desde el flujo
      if (!(flujo_texto >> destino)) {
        // Si la lectura falla lanza error
        error_config("Invalid value for key", etiqueta, linea);
      }
    }

    // Funcion que lee un vector de dos valores enteros
    void leer_vector2(std::istringstream & flujo_texto, std::array<int, 2> & destino,
                      std::string const & etiqueta, std::string const & linea) {
      // Intenta leer dos enteros del flujo y los guarda en destino[0] y destino[1]
      if (!(flujo_texto >> destino[0] >> destino[1]) or destino[0] <= 0 or destino[1] <= 0) {
        // Si la lectura falla o alguno de los valores no es positivo lanza error
        error_config("Invalid value for key", etiqueta, linea);
      }
    }

    // Funcion que lee un vector de tres valores reales
    void leer_vector3(std::istringstream & flujo_texto, std::array<double, 3> & destino,
                      std::string const & etiqueta, std::string const & linea) {
      // Extrae tres numeros reales del flujo de texto
      if (!(flujo_texto >> destino[0] >> destino[1] >> destino[2])) {
        // Si no puede leer los tres lanza error.
        error_config("Invalid value for key", etiqueta, linea);
      }
    }

    // Funcion que valida el color
    void validar_color(std::array<double, 3> const & color, std::string const & etiqueta,
                       std::string const & linea) {
      // Recorre cada componente del vector r,g y b
      for (double const c : color) {
        // Si esta fuera del rango da error
        if (c < 0.0 or c > 1.0) {
          error_config("Invalid value for key", etiqueta, linea);
        }
      }
    }

    // Funcion para abrir el archivo de configuracion
    std::ifstream abrir_archivo(std::string const & nombre_archivo) {
      // Crea un flujo de entrada para leer el archivo
      std::ifstream archivo(nombre_archivo);

      // Si no se pudo abrir el archivo, termina el programa
      if (!archivo.is_open()) {
        std::cerr << "Error: Could not open configuration file: " << nombre_archivo << "\n";
        std::exit(EXIT_FAILURE);
      }
      // Devuelve el flujo
      return archivo;
    }

    // Funcion que procesa los demas parametros
    // Mira la etiqueta, lee el valor y y comprueba que no haya datos extra
    void procesar_parametro_general(std::string const & etiqueta, std::istringstream & flujo_texto,
                                    Config & cfg, std::string const & linea) {
      if (etiqueta == "aspect_ratio") {
        leer_vector2(flujo_texto, cfg.aspect_ratio, etiqueta, linea);
        comprobar_datos_extra(flujo_texto, etiqueta);
      } else if (etiqueta == "image_width") {
        leer_entero_positivo(flujo_texto, cfg.image_width, etiqueta, linea);
        comprobar_datos_extra(flujo_texto, etiqueta);
      } else if (etiqueta == "gamma") {
        leer_double(flujo_texto, cfg.gamma, etiqueta, linea);
        comprobar_datos_extra(flujo_texto, etiqueta);
      } else if (etiqueta == "samples_per_pixel") {
        leer_entero_positivo(flujo_texto, cfg.samples_per_pixel, etiqueta, linea);
        comprobar_datos_extra(flujo_texto, etiqueta);
      } else if (etiqueta == "max_depth") {
        leer_entero_positivo(flujo_texto, cfg.max_depth, etiqueta, linea);
        comprobar_datos_extra(flujo_texto, etiqueta);
      } else if (etiqueta == "material_rng_seed") {
        leer_entero_positivo(flujo_texto, cfg.material_rng_seed, etiqueta, linea);
        comprobar_datos_extra(flujo_texto, etiqueta);
      } else if (etiqueta == "ray_rng_seed") {
        leer_entero_positivo(flujo_texto, cfg.ray_rng_seed, etiqueta, linea);
        comprobar_datos_extra(flujo_texto, etiqueta);
      } else if (etiqueta == "field_of_view") {
        leer_double(flujo_texto, cfg.field_of_view, etiqueta, linea);
        // Comprueba que el valor esta dentro del rango permitido, si no lanza error
        if (cfg.field_of_view <= 0.0 or cfg.field_of_view >= 180.0) {
          error_config("Invalid value for key", etiqueta, linea);
        }
        comprobar_datos_extra(flujo_texto, etiqueta);
        // Si la clave no coincide con ninguna de las anteriores
      } else {
        // Se lanza error indicando que la etiqueta no es conocida.
        error_config("Unknown configuration key", etiqueta, "");
      }
    }

    // Funcion que procesa los parametros de la camara
    void procesar_camara(std::string const & etiqueta, std::istringstream & flujo_texto,
                         Config & cfg, std::string const & linea) {
      // Si la clave es camera_position
      if (etiqueta == "camera_position") {
        // Lee un vector de tres valores reales
        leer_vector3(flujo_texto, cfg.camera_position, etiqueta, linea);
        // Comprueba que no haya datos extra
        comprobar_datos_extra(flujo_texto, etiqueta);

        // Si la clave es camera_target
      } else if (etiqueta == "camera_target") {
        // Lee un vector de tres valores reales
        leer_vector3(flujo_texto, cfg.camera_target, etiqueta, linea);
        // Comprueba que no haya datos extra
        comprobar_datos_extra(flujo_texto, etiqueta);

        // Si la clave es camera_north
      } else if (etiqueta == "camera_north") {
        // Lee un vector de tres valores reales
        leer_vector3(flujo_texto, cfg.camera_north, etiqueta, linea);
        // Comprueba que no haya datos extra
        comprobar_datos_extra(flujo_texto, etiqueta);

        // Si no coincide con ninguna
      } else {
        // Se lanza error
        error_config("Unknown configuration key", etiqueta, "");
      }
    }

    // Funcion que procesa los colores de fondo
    void procesar_color(std::string const & etiqueta, std::istringstream & flujo_texto,
                        Config & cfg, std::string const & linea) {
      // Si la clave es background_dark_color
      if (etiqueta == "background_dark_color") {
        // Lee un vector de tres valores reales
        leer_vector3(flujo_texto, cfg.background_dark_color, etiqueta, linea);
        // Valida que cada componente este entre 0.0 y 1.0
        validar_color(cfg.background_dark_color, etiqueta, linea);
        // Comprueba que no haya datos extra
        comprobar_datos_extra(flujo_texto, etiqueta);

        // Si la clave es background_light_color
      } else if (etiqueta == "background_light_color") {
        // Lee un vector de tres valores reales
        leer_vector3(flujo_texto, cfg.background_light_color, etiqueta, linea);
        // Valida que cada componente este entre 0.0 y 1.0
        validar_color(cfg.background_light_color, etiqueta, linea);
        // Comprueba que no haya datos extra
        comprobar_datos_extra(flujo_texto, etiqueta);

        // Si no coincide con ninguna
      } else {
        // Lanza error
        error_config("Unknown configuration key", etiqueta, "");
      }
    }

    // Funcion para procesar cada linea
    void procesar_linea(std::string const & linea, Config & cfg) {
      // Crea un flujo de texto de la linea
      std::istringstream flujo_texto(linea);

      // Variable de la etiqueta
      std::string etiqueta;

      // Extrae la etiqueta del flujo de texto
      flujo_texto >> etiqueta;

      // Comprueba que termina con dos puntos
      if (etiqueta.back() != ':') {
        // Si no termina en dos puntos se considera etiqueta invalida
        error_config("Unknown configuration key", etiqueta, "");
      }

      // Elimina los dos puntos del final de la clave
      etiqueta.pop_back();

      // Si la clave empieza por "camera_", se procesa como parametro de camara.
      if (etiqueta.starts_with("camera_")) {
        procesar_camara(etiqueta, flujo_texto, cfg, linea);
        // Si la clave empieza por "background_", se procesa como parametro de color.
      } else if (etiqueta.starts_with("background_")) {
        procesar_color(etiqueta, flujo_texto, cfg, linea);
        // En otro caso, se procesa como parametro general.
      } else {
        procesar_parametro_general(etiqueta, flujo_texto, cfg, linea);
      }
    }

  }  // namespace

  // Funcion principal para la lectura del archivo de configuracion
  Config lectura_conf_archivo(std::string const & nombre_archivo) {
    // Crea un objeto Config
    Config cfg;

    // Llamada para abrir el archivo de configuracion
    std::ifstream archivo = abrir_archivo(nombre_archivo);

    // Variable  para cada linea del archivo
    std::string linea;

    // Bucle para recorrer linea a linea
    while (std::getline(archivo, linea)) {
      // La linea se ignora si esta vacia
      // Busca el primer caracter que no sea espacio, tabulacion, retorno o salto de linea.
      if (linea.find_first_not_of(" \t\r\n") == std::string::npos) {
        continue;
      }
      // Se procesa la linea leida
      procesar_linea(linea, cfg);
    }
    // Se devuelve el objeto Config con los parametros leidos
    return cfg;
  }

}  // namespace render
