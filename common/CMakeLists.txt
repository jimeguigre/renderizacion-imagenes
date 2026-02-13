add_library(common STATIC)

target_sources(common 
    PRIVATE 
        src/vector.cpp
        src/config.cpp
        src/scene.cpp
        src/object.cpp
        src/ray.cpp
        src/tracer_ray.cpp
        src/setup.cpp
)

target_include_directories(common PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(common PUBLIC Microsoft.GSL::GSL)