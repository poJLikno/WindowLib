#ifndef WINDOWLIB_LOGGER_H_
#define WINDOWLIB_LOGGER_H_

#include <string>

class Logger
{
private:
    static bool &GetLoggingFlagRef() {
        static bool logging_flag = false;
        return logging_flag;
    }

public:
    Logger() = delete;

    static void EnableConsoleLog() {
        GetLoggingFlagRef() = true;
    }

    static void log_error(std::string_view error_text) noexcept;
    static void log_error_with_code(std::string_view error_text) noexcept;
};

#endif /* WINDOWLIB_LOGGER_H_ */
