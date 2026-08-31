#include "Logger.h"

#include <iostream>
#include <windows.h>

void Logger::log_error(std::string_view error_text) noexcept
{
    if (GetLoggingFlagRef()) std::cerr << error_text << "\n";
}

void Logger::log_error_with_code(std::string_view error_text) noexcept
{
    if (GetLoggingFlagRef()) std::cerr << error_text << " -> Error code: " << GetLastError() << "\n";
}
