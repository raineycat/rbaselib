
#include "machine_utils.hpp"

#include "file.hpp"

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
#else
#error libbase::MachineUtils::getMachineIdent not implemented!
#endif
    }
}
