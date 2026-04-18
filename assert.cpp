#include "assert.hpp"

#include <format>
#include <iostream>
#include <fstream>

namespace libbase {
    void ITFAssert(bool cond, std::string_view msg, std::source_location loc) {
        if (cond)
            return;

        const auto text = std::format("=== ASSERT FAILED ===\n{}:{}\n@ {}\n\n{}",
            loc.file_name(), loc.line(),
            loc.function_name(),
            msg);

        {
            std::ofstream ofs("afail.txt");
            ofs << text << std::endl;
        }

        std::cerr << text << std::endl;
        std::terminate();
    }
}
