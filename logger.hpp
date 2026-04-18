#pragma once

#include "api.hpp"

#include <format>
#include <memory>
#include <string>
#include <vector>
#include <fstream>

namespace libbase {
    enum class LogLevel {
        TRACE,
        DEBUG,
        INFO,
        WARN,
        ERROR
    };

    class _LIBBASE_EXPORT LogOutput {
    public:
        virtual ~LogOutput() = default;
        virtual void write(LogLevel level, const std::string& message) = 0;
    };

    class _LIBBASE_EXPORT Logger {
        std::string m_name;
        std::vector<std::shared_ptr<LogOutput>> m_outputs;
        LogLevel m_minLevel;

    public:
        explicit Logger(std::string name);
        void name(std::string str);
        void output(std::shared_ptr<LogOutput> ptr);
        void level(LogLevel minLevel);

        template<typename TOutput, typename ...Args>
        void output(Args&&... args) {
            output(std::make_shared<TOutput>(std::forward<Args>(args)...));
        }

        void write(LogLevel level, const std::string& message) const;

        template <typename ...Args>
        void trace(std::format_string<Args...> fmt, Args&&... args) const {
            write(LogLevel::TRACE, std::format(fmt, std::forward<Args>(args)...));
        }

        template <typename ...Args>
        void debug(std::format_string<Args...> fmt, Args&&... args) const {
            write(LogLevel::DEBUG, std::format(fmt, std::forward<Args>(args)...));
        }

        template <typename ...Args>
        void info(std::format_string<Args...> fmt, Args&&... args) const {
            write(LogLevel::INFO, std::format(fmt, std::forward<Args>(args)...));
        }

        template <typename ...Args>
        void warn(std::format_string<Args...> fmt, Args&&... args) const {
            write(LogLevel::WARN, std::format(fmt, std::forward<Args>(args)...));
        }

        template <typename ...Args>
        void error(std::format_string<Args...> fmt, Args&&... args) const {
            write(LogLevel::ERROR, std::format(fmt, std::forward<Args>(args)...));
        }
    };

    extern Logger gLog;

    class _LIBBASE_EXPORT StdLogOutput : public LogOutput {
    public:
        void write(LogLevel level, const std::string &message) override;
    };

    class _LIBBASE_EXPORT FileLogOutput : public LogOutput {
    public:
        FileLogOutput(const std::string& path);
        void write(LogLevel level, const std::string &message) override;

    private:
        std::ofstream m_ofs;
    };
}
