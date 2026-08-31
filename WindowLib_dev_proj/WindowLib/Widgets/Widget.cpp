#include "Widget.h"

#include <windows.h>

#include "../Utils/TextUtils/TextUtils.h"

#include "../Logger/Logger.h"

#include "../Window/Window.h"

#include "../StandardFont/StandardFont.h"

#include "../DPIAwareness/DPIAwareness.h"

#include "../ThisComponent/ThisComponent.h"

void Widget::Destroy() noexcept
{
    if (window_ptr_) {
        /* Modify this */
        if (!DestroyWindow(handle_)) {
            Logger::log_error_with_code("Couldn't destroy widget!");
        }
        handle_ = Handle();

        /* Modify that */
        window_ptr_->Storage<Widget>::Remove(this);
        window_ptr_ = nullptr;
    }
}

std::pair<int, int> Widget::GetPos() const
{
    RECT rect{};
    if (!GetWindowRect(handle_, &rect)) {
        Logger::log_error_with_code("Couldn't get global window position!");
    }

    POINT pos = { rect.left, rect.top };
    if (!ScreenToClient(window_ptr_->GetHandle(), &pos)) {
        Logger::log_error_with_code("Couldn't transform to local window position!");
    }

    return DPIAwareness::Downscale({ pos.x, pos.y });
}

void Widget::SetPos(std::pair<int, int> pos)
{
    pos = DPIAwareness::Upscale(pos);

    if (!SetWindowPos(handle_, nullptr, pos.first, pos.second, 0, 0, (WndBase::IsVisible() ? SWP_SHOWWINDOW : 0) | SWP_NOSIZE | SWP_NOZORDER | SWP_NOCOPYBITS)) {
        Logger::log_error_with_code("Couldn't set window position!");
    }
}

bool Widget::InitWidget(const wchar_t *widget_class, const char *text, std::uint32_t style, std::pair<int, int> pos, std::pair<int, int> size, Window &window)
{
    /* Assert */
    if (!widget_class) {
        return false;
    }

    /* DPI upscale */
    auto sc_pos = DPIAwareness::Upscale(pos);
    auto sc_size = DPIAwareness::Upscale(size);

    /* Create widget */
    handle_ = Handle(CreateWindowExW(
        0L, widget_class, (text ? utf8_to_utf16(text).get() : nullptr), style,
        sc_pos.first, sc_pos.second,
        sc_size.first, sc_size.second,
        window.GetHandle(), nullptr, ThisComponent::GetInstance(), nullptr));
    if (!handle_) {
        return false;
    }
    
    /* Set standard font */
    SendMsg(WM_SETFONT, StandardFont::Get(), TRUE);

    /* Attach to parent */
    window.Storage<Widget>::Append(this);
    window_ptr_ = &window;

    return true;
}

std::pair<int, int> ForeignWidget::GetGlobalPos() const
{
    RECT rect{};
    if (!GetWindowRect(handle_, &rect)) {
        Logger::log_error_with_code("Couldn't get global window position!");
    }

    return { rect.left, rect.top };
}

std::pair<int, int> ForeignWidget::GetPos(ForeignWindow &foreign_window) const
{
    auto [x, y] = GetGlobalPos();
    POINT pos = { x, y };
    if (!ScreenToClient(foreign_window.GetHandle(), &pos)) {
        Logger::log_error_with_code("Couldn't transform to local window position!");
    }

    return DPIAwareness::Downscale({ pos.x, pos.y });
}

void ForeignWidget::SetPos(std::pair<int, int> pos)
{
    pos = DPIAwareness::Upscale(pos);

    if (!SetWindowPos(handle_, nullptr, pos.first, pos.second, 0, 0, (WndBase::IsVisible() ? SWP_SHOWWINDOW : 0) | SWP_NOSIZE | SWP_NOZORDER | SWP_NOCOPYBITS)) {
        Logger::log_error_with_code("Couldn't set window position!");
    }
}
