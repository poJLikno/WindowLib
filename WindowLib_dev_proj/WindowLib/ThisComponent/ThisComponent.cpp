#include "ThisComponent.h"

#include <windows.h>
extern "C" IMAGE_DOS_HEADER __ImageBase;

ThisComponent::Instance ThisComponent::GetInstance()
{
    return Instance(&__ImageBase);
}
