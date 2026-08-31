#ifndef TEXT_UTILS_H_
#define TEXT_UTILS_H_

#include <memory>
#include <vector>
#include <string>

void console_utf8_setup() noexcept;

std::unique_ptr<char[]> utf16_to_utf8(const wchar_t *w_str, int *bytes_were_written = nullptr) noexcept;
std::unique_ptr<wchar_t[]> utf8_to_utf16(const char *str, int *symbols_were_written = nullptr) noexcept;

std::unique_ptr<char[]> utf16_to_ansi(const wchar_t *w_str, int *bytes_were_written = nullptr) noexcept;
std::unique_ptr<wchar_t[]> ansi_to_utf16(const char *ansi_str, int *symbols_were_written = nullptr) noexcept;

std::unique_ptr<char[]> ansi_to_utf8(const char *ansi_str, int *bytes_were_written = nullptr) noexcept;
std::unique_ptr<char[]> utf8_to_ansi(const char *str, int *bytes_were_written = nullptr) noexcept;

namespace text_utils_dispatch
{
    int strspn(const char *str, const char *delim) noexcept;
    int strcspn(const char *str, const char *delim) noexcept;
    char *strtok(char *str, const char *delim, char **context) noexcept;
}

std::vector<std::string> split_string(std::string str, std::string_view delim) noexcept;

#endif /* TEXT_UTILS_H_ */
