#include "StandardFont.h"

#include <windows.h>

#include "../Logger/Logger.h"

StandardFont::StandardFont() {
    /* Initialize NONCLIENTMETRICS structure */
    NONCLIENTMETRICSW non_client_metrics{};
    non_client_metrics.cbSize = sizeof(non_client_metrics);

    /* Obtain non-client metrics */
    if (!SystemParametersInfoW(SPI_GETNONCLIENTMETRICS, sizeof(NONCLIENTMETRICSW), &non_client_metrics, 0)) {
        Logger::log_error_with_code("Couldn't get non-client metrics for standard font!");
        return;
    }
    
    /* Create the new font */
    handle_ = Handle(CreateFontIndirectW(&non_client_metrics.lfMessageFont));
    if (!handle_) {
        Logger::log_error("Couldn't create standard font!");
    }
}

StandardFont::~StandardFont() noexcept
{
    if (handle_) DeleteObject(handle_);
}
