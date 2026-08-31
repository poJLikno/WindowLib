#ifndef WINDOWLIB_LABEL_H_
#define WINDOWLIB_LABEL_H_

#include <variant>

#include "../Widget.h"

struct Label : Widget
{
    enum class TextTruncate : std::uint8_t { Carry, SingleLine, SingleLineDotsInEnd, SingleLineDotsInPath };

    struct AlignLeft { TextTruncate text_truncate = TextTruncate::Carry; };
    struct AlignCenter {};
    struct AlignRight {};

    struct Description
    {
        const char *text = nullptr;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 100, 17 };
        std::variant<AlignLeft, AlignCenter, AlignRight> align = AlignLeft{};
    };

    explicit Label(Window &window, Description description);
};

#endif /* WINDOWLIB_LABEL_H_ */
