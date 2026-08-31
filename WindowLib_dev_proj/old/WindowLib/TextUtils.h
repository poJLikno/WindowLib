#ifndef TEXT_UTILS_H_
#define TEXT_UTILS_H_

#include <string.h>
#include <memory>
#include <windows.h>

inline std::unique_ptr<char[]> utf16_to_utf8(const wchar_t *w_str, int *bytes_were_written = nullptr)
{
    int symbols_count = (int)wcslen(w_str) + 1;/* + null-symbol */
    int need_bytes_count = WideCharToMultiByte(CP_UTF8, 0, w_str, symbols_count, nullptr, 0, nullptr, nullptr);/* Include null-symbol */

    std::unique_ptr<char[]> str(new char[need_bytes_count] { 0 });
    if (str.get())
    {
        int tmp = WideCharToMultiByte(CP_UTF8, 0, w_str, symbols_count, str.get(), need_bytes_count, nullptr, nullptr);
        if (bytes_were_written)
        {
            *bytes_were_written = tmp;
        }
    }

    return str;
}

inline std::unique_ptr<wchar_t[]> utf8_to_utf16(const char *str, int *symbols_were_written = nullptr)
{
    int bytes_count = (int)strlen(str) + 1;/* + null-symbol */
    int w_need_symbols_count = MultiByteToWideChar(CP_UTF8, 0, str, bytes_count, nullptr, 0);/* Include null-symbol */

    std::unique_ptr<wchar_t[]> w_str(new wchar_t[w_need_symbols_count] { 0 });
    if (w_str.get())
    {
        int tmp = MultiByteToWideChar(CP_UTF8, 0, str, bytes_count, w_str.get(), w_need_symbols_count);
        if (symbols_were_written)
        {
            *symbols_were_written = tmp;
        }
    }

    return w_str;
}

inline std::unique_ptr<wchar_t[]> ansi_to_utf16(const char *ansi_str, int *symbols_were_written = nullptr)
{
    int ansi_bytes_count = (int)strlen(ansi_str) + 1;/* + null-symbol */
    int w_need_symbols_count = MultiByteToWideChar(CP_ACP, 0, ansi_str, ansi_bytes_count, nullptr, 0);/* Include null-symbol */

    std::unique_ptr<wchar_t[]> w_str(new wchar_t[w_need_symbols_count] { 0 });
    if (w_str.get())
    {
        int tmp = MultiByteToWideChar(CP_ACP, 0, ansi_str, ansi_bytes_count, w_str.get(), w_need_symbols_count);
        if (symbols_were_written)
        {
            *symbols_were_written = tmp;
        }
    }

    return w_str;
}

inline std::unique_ptr<char[]> ansi_to_utf8(const char *ansi_str, int *bytes_were_written = nullptr)
{
    return utf16_to_utf8(ansi_to_utf16(ansi_str).get(), bytes_were_written);;
}

inline std::unique_ptr<char[]> utf16_to_ansi(const wchar_t *w_str, int *bytes_were_written = nullptr)
{
    int symbols_count = (int)wcslen(w_str) + 1;/* + null-symbol */
    int need_bytes_count = WideCharToMultiByte(CP_ACP, 0, w_str, symbols_count, nullptr, 0, nullptr, nullptr);/* Include null-symbol */

    std::unique_ptr<char[]> ansi_str(new char[need_bytes_count] { 0 });
    if (ansi_str.get())
    {
        int tmp = WideCharToMultiByte(CP_ACP, 0, w_str, symbols_count, ansi_str.get(), need_bytes_count, nullptr, nullptr);
        if (bytes_were_written)
        {
            *bytes_were_written = tmp;
        }
    }

    return ansi_str;
}

inline std::unique_ptr<char[]> utf8_to_ansi(const char *str, int *bytes_were_written = nullptr)
{
    return utf16_to_ansi(utf8_to_utf16(str).get(), bytes_were_written);
}

#endif /* TEXT_UTILS_H_ */
