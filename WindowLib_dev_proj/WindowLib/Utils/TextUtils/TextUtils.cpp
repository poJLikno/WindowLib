#include <string.h>
#include <memory>
#include <vector>
#include <string>
#include <windows.h>

void console_utf8_setup() noexcept
{
    SetConsoleCP(CP_UTF8/*65001*/);
    SetConsoleOutputCP(CP_UTF8);
}

std::unique_ptr<char[]> utf16_to_utf8(const wchar_t *w_str, int *bytes_were_written = nullptr) noexcept
{
    std::unique_ptr<char[]> str;

    if (w_str)
    {
        int symbols_count = (int)wcslen(w_str) + 1;/* + null-symbol */
        int need_bytes_count = WideCharToMultiByte(CP_UTF8, 0, w_str, symbols_count, nullptr, 0, nullptr, nullptr);/* Include null-symbol */

        str = std::unique_ptr<char[]>(new char[need_bytes_count] {});
        if (str)
        {
            int tmp = WideCharToMultiByte(CP_UTF8, 0, w_str, symbols_count, str.get(), need_bytes_count, nullptr, nullptr);
            if (bytes_were_written)
            {
                *bytes_were_written = tmp;
            }
        }
    }

    return str;
}

std::unique_ptr<wchar_t[]> utf8_to_utf16(const char *str, int *symbols_were_written = nullptr) noexcept
{
    std::unique_ptr<wchar_t[]> w_str;

    if (str)
    {
        int bytes_count = (int)strlen(str) + 1;/* + null-symbol */
        int w_need_symbols_count = MultiByteToWideChar(CP_UTF8, 0, str, bytes_count, nullptr, 0);/* Include null-symbol */

        w_str = std::unique_ptr<wchar_t[]>(new wchar_t[w_need_symbols_count] {});
        if (w_str)
        {
            int tmp = MultiByteToWideChar(CP_UTF8, 0, str, bytes_count, w_str.get(), w_need_symbols_count);
            if (symbols_were_written)
            {
                *symbols_were_written = tmp;
            }
        }
    }

    return w_str;
}

std::unique_ptr<wchar_t[]> ansi_to_utf16(const char *ansi_str, int *symbols_were_written = nullptr) noexcept
{
    std::unique_ptr<wchar_t[]> w_str;

    if (ansi_str)
    {
        int ansi_bytes_count = (int)strlen(ansi_str) + 1;/* + null-symbol */
        int w_need_symbols_count = MultiByteToWideChar(CP_ACP, 0, ansi_str, ansi_bytes_count, nullptr, 0);/* Include null-symbol */

        w_str = std::unique_ptr<wchar_t[]>(new wchar_t[w_need_symbols_count] {});
        if (w_str)
        {
            int tmp = MultiByteToWideChar(CP_ACP, 0, ansi_str, ansi_bytes_count, w_str.get(), w_need_symbols_count);
            if (symbols_were_written)
            {
                *symbols_were_written = tmp;
            }
        }
    }

    return w_str;
}

std::unique_ptr<char[]> utf16_to_ansi(const wchar_t *w_str, int *bytes_were_written = nullptr) noexcept
{
    std::unique_ptr<char[]> ansi_str;

    if (w_str)
    {
        int symbols_count = (int)wcslen(w_str) + 1;/* + null-symbol */
        int need_bytes_count = WideCharToMultiByte(CP_ACP, 0, w_str, symbols_count, nullptr, 0, nullptr, nullptr);/* Include null-symbol */

        ansi_str = std::unique_ptr<char[]>(new char[need_bytes_count] {});
        if (ansi_str)
        {
            int tmp = WideCharToMultiByte(CP_ACP, 0, w_str, symbols_count, ansi_str.get(), need_bytes_count, nullptr, nullptr);
            if (bytes_were_written)
            {
                *bytes_were_written = tmp;
            }
        }
    }

    return ansi_str;
}

std::unique_ptr<char[]> ansi_to_utf8(const char *ansi_str, int *bytes_were_written = nullptr) noexcept
{
    return utf16_to_utf8(ansi_to_utf16(ansi_str).get(), bytes_were_written);;
}

std::unique_ptr<char[]> utf8_to_ansi(const char *str, int *bytes_were_written = nullptr) noexcept
{
    return utf16_to_ansi(utf8_to_utf16(str).get(), bytes_were_written);
}

namespace text_utils_dispatch
{
    int strspn(const char *str, const char *delim) noexcept
    {
        int i = 0;

        if (str && *str != '\0' && delim)
        {
            for (int j = 0; delim[j] != '\0'; ++j)
            {
                if (str[i] == delim[j])
                {
                    ++i;
                    if (str[i] == 0) break;

                    j = -1;
                }
            }
        }

        return i;
    }

    int strcspn(const char *str, const char *delim) noexcept
    {
        int i = 0;

        if (str && *str != '\0' && delim)
        {
            for (; str[i] != '\0'; ++i)
            {
                for (int j = 0; delim[j] != 0; ++j)
                {
                    if (str[i] == delim[j])
                    {
                        return i;
                    }
                }
            }
        }

        return i;
    }

    char *strtok(char *str, const char *delim, char **context) noexcept
    {
        char *ptr = 0;

        if (delim == 0)
        {
            return 0;
        }
        else if (str)
        {
            ptr = str;
        }
        else if (context && *context)
        {
            ptr = *context;
        }
        else
        {
            return 0;
        }

        ptr += strspn(ptr, delim);
        if (*ptr == '\0')
        {
            return 0;
        }

        char *token_ptr = ptr;

        ptr += strcspn(ptr, delim);
        if (*ptr != '\0')
        {
            *ptr = '\0';
            ++ptr;
        }

        if (context)
        {
            *context = ptr;
        }

        return token_ptr;
    }
}

std::vector<std::string> split_string(std::string str, std::string_view delim) noexcept
{
    std::vector<std::string> list;

    char *context = 0;
    char *token = text_utils_dispatch::strtok(str.data(), delim.data(), &context);
    while (token)
    {
        list.emplace_back(token);
        token = text_utils_dispatch::strtok(0, delim.data(), &context);
    }

    return list;
}
