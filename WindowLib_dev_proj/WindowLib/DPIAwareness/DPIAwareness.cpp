#include "DPIAwareness.h"

#include "../Logger/Logger.h"

#include <windows.h>

DPIAwareness::DPIAwareness()
{
    /* Warning: Min version - Windows 10 (v1703) */
    if (!SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2)) {
        Logger::log_error_with_code("Couldn't aware process about DPI!");
        return;
    }

    /* Warning: Min version - Windows 10 (v1803) */
    if (auto tmp_dpi = static_cast<int>(GetSystemDpiForProcess(GetCurrentProcess())); tmp_dpi <= 0) {
        Logger::log_error_with_code("Couldn't Get DPI!");
    }
    else DPIAwareness::GetDPIRef() = tmp_dpi;
}

void DPIAwareness::AwareProcess()
{
    static DPIAwareness dpi_awareness;
}
