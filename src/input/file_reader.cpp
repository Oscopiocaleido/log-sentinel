#include "logsentinel/input/file_reader.hpp"

#include <cerrno>
#include <cstddef>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <system_error>

namespace fs = std::filesystem;

bool log_reader(const std::string& file_path){
    std::error_code ec;

    const bool exists = fs::exists(file_path, ec);
    if(ec){
        std::cerr << "Error: no se pudo comprobar la ruta '" << file_path << "': " << ec.message() << '\n';
        return false;
    }
    if(!exists){
        std::cerr << "Error: la ruta '" << file_path << "' no existe.\n";
        return false;
    }

    const bool is_dir = fs::is_directory(file_path, ec);
    if(ec){
        std::cerr << "Error: no se pudo comprobar el tipo de '" << file_path << "': " << ec.message() << '\n';
        return false;
    }
    if(is_dir){
        std::cerr << "Error: '" << file_path << "' es un directorio, se esperaba un archivo.\n";
        return false;
    }

    std::ifstream log_file(file_path);
    if(!log_file.is_open()){
        std::cerr << "Error al abrir '" << file_path << "': " << std::strerror(errno) << '\n';
        return false;
    }

    std::string raw_line;
    std::size_t line_number = 0;

    while(std::getline(log_file, raw_line)){
        ++line_number;
        std::cout << line_number << " | " << raw_line << '\n';
    }

    if(log_file.bad()){
        std::cerr << "Error crítico de lectura en '" << file_path << "' (línea " << line_number + 1 << ").\n";
        return false;
    }

    return true;
}
