# 1. Versión
cmake_minimum_required(VERSION 3.16)

# 2. Nombre del proyecto y lenguaje
project(log_sentinel VERSION 0.0.1 LANGUAGES CXX)

# 3. Estandar de C++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# 4. Desactivar extensiones del compilador
set(CMAKE_CXX_EXTENSIONS OFF)

# 5. Ejecutable y cabeceras
add_executable(logsent src/main.cpp)
target_include_directories(logsent PRIVATE include/)

# 6. Advertencias del compilador
if(MSVC)
    target_compile_options(logsent PRIVATE /W4)
else()
    target_compile_options(logsent PRIVATE -Wall -Wextra -Wpedantic)
endif()

# 7. Entorno de pruebas
enable_testing()
# add_subdirectory(tests)
