#include "Application.h"

#include <windows.h>

int Application::Run()
{
    MSG message{};

    while (GetMessageW(&message, nullptr, 0, 0))
    {
        if (handle_dlg_msg && IsDialogMessageW(GetActiveWindow(), &message)) {
            continue;
        }

        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return static_cast<int>(message.wParam);/* Should be 0 */
}

int Application::HandleSingleMessage()
{
    MSG message{};

    if (PeekMessageW(&message, nullptr, 0, 0, PM_REMOVE))
    {
        if (message.message == WM_QUIT) {
            return 0;
        }

        if (handle_dlg_msg && IsDialogMessageW(GetActiveWindow(), &message)) {
            return 2;
        }

        TranslateMessage(&message);
        DispatchMessageW(&message);

        return 1;
    }

    return -1;
}
