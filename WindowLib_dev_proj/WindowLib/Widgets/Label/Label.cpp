#include "Label.h"

#include <windows.h>

#include "../../Logger/Logger.h"

Label::Label(Window &window, Description description)
{
    struct StyleResolver
    {
        std::uint32_t style = SS_NOPREFIX | WS_VISIBLE | WS_CHILD;

        void operator()(const AlignLeft &align) {
            switch (align.text_truncate)
            {
                case TextTruncate::Carry: style |= SS_LEFT; break;
                case TextTruncate::SingleLine: style |= SS_SIMPLE; break;
                case TextTruncate::SingleLineDotsInEnd: style |= SS_ENDELLIPSIS | SS_LEFTNOWORDWRAP; break;
                case TextTruncate::SingleLineDotsInPath: style |= SS_PATHELLIPSIS | SS_LEFTNOWORDWRAP; break;
                default:
            }
        }
        void operator()(const AlignCenter &align) {
            style |= SS_CENTER;
        }
        void operator()(const AlignRight &align) {
            style |= SS_RIGHT;
        }
    };

    StyleResolver style_resolver;
    std::visit(style_resolver, description.align);

    /* Init widget */
    if (!InitWidget(L"static", description.text, style_resolver.style, description.pos, description.size, window)) {
        Logger::log_error_with_code("Couldn't create label!");
    }
}
