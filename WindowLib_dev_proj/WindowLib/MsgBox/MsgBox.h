#ifndef WINDOWLIB_MSG_BOX_H_
#define WINDOWLIB_MSG_BOX_H_

#include <cstdint>

struct WndBase;

/* Doesn't work if WM_QUIT message isn't processed */
struct MsgBox
{
    MsgBox() = delete;/* C++20, block MsgBox a = {}; operation. */

    struct Description
    {
        const char *message = "None";
        const char *wnd_text = nullptr;
        std::uint32_t format = 0x00;/*MB_OK*/
        WndBase *parent_wnd = nullptr;
    };

    static int Show(const MsgBox::Description &description);
};

#endif /* WINDOWLIB_MSG_BOX_H_ */
