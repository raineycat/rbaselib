
#include "machine_utils.hpp"

#include "file.hpp"

#ifdef _WIN32
#include <Windows.h>
#endif

namespace libbase {
    std::string MachineUtils::getMachineIdent() {
#ifdef __linux__
        if (File::exists("/etc/machine-id")) {
            auto id= File::readAllText("/etc/machine-id");
            const auto newline = id.rfind('\n');
            if (newline != std::string::npos) {
                id = id.substr(0, newline);
            }
            return id;
        }
        return "???";
#elif defined(_WIN32)
        return "awa";
#endif
    }
}
