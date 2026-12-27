#pragma once

#include <optional>
#include <string>

#include "logsentinel/core/raw_line.hpp"

namespace logsentinel::input {

// Interfaz no copiable y movible; quien crea la instancia es dueño de su vida útil.
class LineSource {
public:
    virtual ~LineSource() = default;

    LineSource(const LineSource&) = delete;
    LineSource& operator=(const LineSource&) = delete;

    // Avanza una línea y devuelve std::nullopt al llegar al EOF (y en llamadas posteriores).
    // No incluye el salto de línea final ni '\r' si el lector lo elimina.
    // line_number inicia en 1 e incrementa de 1 en 1, incluyendo líneas vacías.
    // Ante un fallo de lectura, lanza una excepción en lugar de devolver std::nullopt.
    [[nodiscard]] virtual std::optional<core::RawLine> next_line() = 0;

    // Nombre legible y estable de la fuente; la referencia es válida mientras exista el objeto.
    [[nodiscard]] virtual const std::string& source_name() const = 0;

protected:
    LineSource() = default;
    LineSource(LineSource&&) = default;
    LineSource& operator=(LineSource&&) = default;
};

} // namespace logsentinel::input
