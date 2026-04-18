#pragma once

#include "api.hpp"

#include <string>

namespace libbase {
class _LIBBASE_EXPORT MachineUtils {
public:
    static std::string getMachineIdent();
};
}
