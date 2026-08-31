#include "MsgBox.h"

#include <windows.h>

#include "../Utils/TextUtils/TextUtils.h"
#include "../Logger/Logger.h"
#include "../Basics/Basics.h"

int MsgBox::Show(const MsgBox::Description &description)
{
    /* Not an error! */
    Logger::log_error(std::string("MessageBox -> ") + (description.wnd_text ? description.wnd_text : "Header: Error") + " -- " + description.message + "\n");

    auto result = MessageBoxW((description.parent_wnd ? description.parent_wnd->GetHandle() : static_cast<HWND>(nullptr)), utf8_to_utf16(description.message).get(), utf8_to_utf16(description.wnd_text).get(), description.format);
    if (!result) {
        Logger::log_error_with_code("Couldn't show message box!");
    }

    return result;
}
