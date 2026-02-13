/*
CLASE PARA TOMAR Y CALCULAR LOS PARAMETROS DE LA VISTA

no contiene funciones (por lo que no hay un .cpp), sino que define e inicializa todos los datos en
el constructor

*/

#ifndef VIEW_HPP
#define VIEW_HPP

#include "config.hpp"
#include "vector.hpp"
#include <cmath>

namespace render {

  class view {
  public:
    // CONSTRUCTOR
    // Inicializa toda la geometria de la camara (posicion, base ortonormal,
    // y ventana de proyeccion) a partir de la configuracion proporcionada
    view(Config cfg)
        : origin_{0, 0, 0}, image_width_(cfg.image_width), image_height_(cfg.image_height()),
          aspect_ratio_(static_cast<double>(cfg.aspect_ratio[0]) / cfg.aspect_ratio[1]) {
      // GEOM: posicion, destino, norte, campo (recogidos de config)
      position_ = {cfg.camera_position[0], cfg.camera_position[1], cfg.camera_position[2]};
      target_   = {cfg.camera_target[0], cfg.camera_target[1], cfg.camera_target[2]};
      north_    = {cfg.camera_north[0], cfg.camera_north[1], cfg.camera_north[2]};

      // VENTANA DE PROYECCION
      // vector focal (w): desde el destino de la vision hasta la posicion del punto de vista
      focal_vector_     = position_ - target_;
      auto focal_length = focal_vector_.magnitude();

      // campo de vision en radianes
      auto alpha = cfg.field_of_view * M_PI / 180;

      // altura y anchura de ventana de proyeccion
      auto height_p = 2 * std::tan(alpha / 2) * focal_length;
      auto width_p  = height_p * image_width_ / image_height_;

      // vectores directores de ventana de proyeccion
      focal_vector_normalized_ = normalize(focal_vector_);
      u_                       = normalize(cross_product(north_, focal_vector_normalized_));
      v_                       = cross_product(focal_vector_normalized_, u_);

      // vectores horizontal y vertical
      p_horizontal_ = width_p * u_;
      p_vertical_   = height_p * (-v_);

      // ORIGEN
      x_displacement_ = p_horizontal_ / image_width_;
      y_displacement_ = p_vertical_ / image_height_;
      origin_         = position_ -
                focal_vector_ -
                (p_horizontal_ + p_vertical_) / 2 +
                (x_displacement_ + y_displacement_) / 2;
    }

    // GETTERS
    [[nodiscard]] int width() const { return image_width_; }

    [[nodiscard]] int height() const { return image_height_; }

    [[nodiscard]] vector position() const { return position_; }

    [[nodiscard]] vector target() const { return target_; }

    [[nodiscard]] vector north() const { return north_; }

    [[nodiscard]] vector p_horizontal() const { return p_horizontal_; }

    [[nodiscard]] vector p_vertical() const { return p_vertical_; }

    [[nodiscard]] vector u() const { return u_; }

    [[nodiscard]] vector v() const { return v_; }

    [[nodiscard]] vector focal_vector() const { return focal_vector_; }

    [[nodiscard]] vector focal_vector_normalized() const { return focal_vector_normalized_; }

    [[nodiscard]] vector origin() const { return origin_; }

  private:
    // GEOM
    vector origin_;

    // TAMANYO
    int image_width_;
    int image_height_;
    double aspect_ratio_;

    vector position_{0.0, 0.0, -10.0};
    vector target_{0.0, 0.0, 0.0};
    vector north_{0.0, 1.0, 0.0};

    // VENTANA DE PROYECCION
    vector p_horizontal_{0, 0, 0};  // vector anchura
    vector p_vertical_{0, 0, 0};    // vector altura

    // Vectores directores (base ortonormal de la camara)
    vector u_{0, 0, 0};
    vector v_{0, 0, 0};

    vector focal_vector_{0, 0, 0};             // vector focal
    vector focal_vector_normalized_{0, 0, 0};  // vector focal normalizado

    // para origen
    vector x_displacement_{0, 0, 0};
    vector y_displacement_{0, 0, 0};
  };

}  // namespace render

#endif
