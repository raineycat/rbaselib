#pragma once

#include "api.hpp"

#include <source_location>
#include <string_view>

namespace libbase {
    _LIBBASE_EXPORT void ITFAssert(
        bool cond,
        std::string_view msg = "N/A",
        std::source_location loc = std::source_location::current());
}
