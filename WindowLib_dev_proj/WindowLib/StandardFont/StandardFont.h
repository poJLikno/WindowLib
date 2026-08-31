#ifndef WINDOWLIB_Standard_FONT_H_
#define WINDOWLIB_Standard_FONT_H_

#include "../Basics/Handle.h"

struct StandardFont : HandleOwner
{
    ~StandardFont() noexcept;

    static Handle Get() {
        static StandardFont standard_font;
        return standard_font.GetHandle();
    }

private:
    explicit StandardFont();
};

#endif /* WINDOWLIB_Standard_FONT_H_ */
