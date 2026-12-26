#pragma once

#include <cstddef>
#include <string>

namespace logsentinel::core {

    struct Rawline{
        std::size_t line_number{0};
        std::string line{};
    };
} // namespace logsentinel::core
