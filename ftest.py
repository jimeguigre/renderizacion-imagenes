#!/usr/bin/env python3
import subprocess
import os
import textwrap
import tempfile


BASE = os.path.dirname(os.path.abspath(__file__))

BINARIES = {
    "soa-release": os.path.join(BASE, "out/build/default/soa/Release/render-soa"),
    "soa-debug":   os.path.join(BASE, "out/build/default/soa/Debug/render-soa"),
    "aos-release": os.path.join(BASE, "out/build/default/aos/Release/render-aos"),
    "aos-debug":   os.path.join(BASE, "out/build/default/aos/Debug/render-aos"),
}

# Ejecuta un comando externo y devuelve si terminó correctamente junto con su salida
def run(cmd, expected_code=0):
    result = subprocess.run(cmd, capture_output=True, text=True)
    out, err = result.stdout.strip(), result.stderr.strip()
    ok = (result.returncode == expected_code)
    return ok, out, err

# Muestra el resultado de una prueba por consola
def show_result(name, ok, out, err):
    mark = "OK" if ok else "FAIL"
    print(f"\n{name}: {mark}")
    if out:
        print("stdout:", textwrap.shorten(out, width=100))
    if err:
        print("stderr:", textwrap.shorten(err, width=100))

# Comprueba si un archivo existe y tiene contenido
def exists(path):
    return os.path.exists(path) and os.path.getsize(path) > 0

# Crea un archivo temporal con el contenido indicado y devuelve su ruta
def make_tempfile(content, suffix=".txt"):
    fd, path = tempfile.mkstemp(suffix=suffix)
    with os.fdopen(fd, "w") as f:
        f.write(content)
    return path

# Elimina un archivo si existe
def remove(path):
    try:
        os.remove(path)
    except FileNotFoundError:
        pass

# Contenido mínimo válido para los archivos de configuración y escena
CONFIG_BASE = """\
image_width: 200
gamma: 2.2
camera_position: 13 2 3
camera_target: 0 0 0
camera_north: 0 1 0
field_of_view: 20
samples_per_pixel: 2
max_depth: 1
material_rng_seed: 1
ray_rng_seed: 2
background_dark_color: .25 .5 1
background_light_color: 1 1 1
"""

SCENE_BASE = """\
matte: mat1 0 0.8 0.8
metal: metal1 0 0.8 0 2.0
sphere: 0 0 0 0.5 mat1
"""

# Comprueba el manejo del número de argumentos de línea de comandos
def test_arguments(bin_path):
    print(f"\n[ARGUMENTOS] {bin_path}")
    tests = [
        ("0 args", []),
        ("1 arg", ["conf"]),
        ("2 args", ["conf", "scene"]),
        ("4 args", ["conf", "scene", "out.ppm", "extra"]),
    ]
    for name, args in tests:
        ok, out, err = run([bin_path, *args])
        show_result(name, "Invalid number of arguments" in err, out, err)

# Comprueba que se detectan errores en archivos de configuración mal formados
def test_config_errors(bin_path, scene_ok):
    print(f"\n[CONFIGURACIÓN] {bin_path}")
    configs = {
        "Etiqueta desconocida": "image_xwidth: 900",
        "Etiqueta sin dos puntos": "width 1920",
        "Valor inválido": "aspect_ratio: nulo",
        "Datos extra": "gamma: 2.1 2.2 99",
        "Valor insuficiente": "camera_position: 500 500",
    }
    for name, line in configs.items():
        tmp_cfg = make_tempfile(line)
        ok, out, err = run([bin_path, tmp_cfg, scene_ok, "tmp.ppm"])
        show_result(name, "Error:" in err, out, err)
        remove(tmp_cfg)

# Comprueba la detección de errores en distintas escenas incorrectas
def test_scene_errors(bin_path, cfg_ok):
    print(f"\n[ESCENA] {bin_path}")
    scenes = {
        "Etiqueta desconocida": "triangle: 0 0 0 1 mat1",
        "Material inválido": "matte: mat1 0 0.8",
        "Datos extra": "sphere: 0 0 0 0.65 mat1 3",
        "Valor no numérico": "sphere: 0 0 0 a mat1",
        "Material duplicado": "matte: mat1 0 0.8 0.8\nmatte: mat1 0 0.8 0.8",
        "Material no definido": "sphere: 0 0 0 0.5 matX",
        "Radio <= 0": "sphere: 0 0 0 -1 mat1",
    }
    for name, line in scenes.items():
        tmp_scene = make_tempfile("matte: mat1 0 0.8 0.8\n" + line)
        ok, out, err = run([bin_path, cfg_ok, tmp_scene, "tmp.ppm"])
        show_result(name, "Error:" in err, out, err)
        remove(tmp_scene)


# Ejecuta un renderizado básico y comprueba que se genera un archivo PPM válido
def test_render(bin_path, cfg_ok, scene_ok):
    print(f"\n[RENDERIZADO] {bin_path}")
    out_file = "output_test.ppm"
    remove(out_file)

    # Ejecutar el programa
    ok, out, err = run([bin_path, cfg_ok, scene_ok, out_file])
    success = exists(out_file)

    # Mostrar resultado básico
    show_result("Render básico", success and ("Renderizado completado" in out or "Renderizado completado" in err), out, err)

    # Si el archivo existe, comprobar que tiene cabecera válida
    if success:
        with open(out_file) as f:
            header = [next(f).strip() for _ in range(3)]
        valid_ppm = header[0] == "P3" and " " in header[1] and header[2] == "255"
        print("Cabecera PPM válida" if valid_ppm else "Cabecera incorrecta")

    remove(out_file)


# Crea los archivos temporales base, ejecuta todas las pruebas y limpia al final
def main():
    print("PRUEBAS FUNCIONALES COMPLETAS")

    cfg_ok = make_tempfile(CONFIG_BASE)
    scene_ok = make_tempfile(SCENE_BASE)

    for name, path in BINARIES.items():
        if not os.path.exists(path):
            print(f"\nBinario no encontrado: {path}")
            continue
        print(f"\n========== {name.upper()} ==========")
        test_arguments(path)
        test_config_errors(path, scene_ok)
        test_scene_errors(path, cfg_ok)
        test_render(path, cfg_ok, scene_ok)

    remove(cfg_ok)
    remove(scene_ok)
    print("\nFIN DE PRUEBAS")

if __name__ == "__main__":
    main()
