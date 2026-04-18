#include "logger.hpp"

#include <utility>
#include <iostream>

template <>
struct std::formatter<libbase::LogLevel> : std::formatter<std::string> {
    constexpr auto format(const libbase::LogLevel& lvl, auto& ctx) const {
        using Base = std::formatter<std::string>;
        switch(lvl) {
            case libbase::LogLevel::TRACE:
                return Base::format("TRACE", ctx);
            case libbase::LogLevel::DEBUG:
                return Base::format("DEBUG", ctx);
            case libbase::LogLevel::INFO:
                return Base::format("INFO", ctx);
            case libbase::LogLevel::WARN:
                return Base::format("WARN", ctx);
            case libbase::LogLevel::ERROR:
                return Base::format("ERROR", ctx);
            default:
                return Base::format("???", ctx);
        }
    }
};

namespace libbase {
    Logger::Logger(std::string name) : m_name(std::move(name)), m_minLevel(LogLevel::INFO) {

    }

    void Logger::name(std::string str) {
        m_name = std::move(str);
    }

    void Logger::output(std::shared_ptr<LogOutput> ptr) {
        m_outputs.push_back(ptr);
    }

    void Logger::level(LogLevel minLevel) {
        m_minLevel = minLevel;
    }

    void Logger::write(LogLevel level, const std::string &message) const {
        if (level < m_minLevel) {
            return;
        }

        std::string formattedMessage = std::format("[{}{:>8}] {}", m_name, level, message);
        for (const auto& output : m_outputs) {
            output->write(level, formattedMessage);
        }
    }

    Logger gLog("global");

    void StdLogOutput::write(LogLevel level, const std::string& message) {
        std::cout << message << std::endl;
    }

    FileLogOutput::FileLogOutput(const std::string &path)
        : m_ofs(path) {

    }

    void FileLogOutput::write(LogLevel level, const std::string &message) {
        m_ofs << message << std::endl;
    }
}
