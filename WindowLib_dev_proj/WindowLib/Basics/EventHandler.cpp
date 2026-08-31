#include "EventHandler.h"

#include <windows.h>

bool GenericEvent::OnParentResize::Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam)
{
    if (message == WM_SIZE) {
        return true;
    }

    return false;
}
