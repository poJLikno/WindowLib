#include "Handle.h"

#include <windows.h>

std::int64_t Handle::LoadUserData() const
{
    return GetWindowLongPtrW(*this, GWLP_USERDATA);
}

bool Handle::StoreUserData(std::int64_t data)
{
    SetLastError(0);
    SetWindowLongPtrW(*this, GWLP_USERDATA, data);
    if (!GetLastError()) return true;

    return false;
}
