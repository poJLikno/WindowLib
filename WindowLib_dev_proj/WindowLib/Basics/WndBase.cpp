#include "Basics.h"

#include <windows.h>

#include "../Utils/TextUtils/TextUtils.h"
#include "../Logger/Logger.h"

#include "../DPIAwareness/DPIAwareness.h"

/* WndBase */
std::int64_t WndBase::SendMsg(std::uint32_t message, std::uint64_t wparam, std::int64_t lparam) const
{
    return SendMessageW(handle_, message, wparam, lparam);
}

void WndBase::Update()
{
    if (!UpdateWindow(handle_)) {
        Logger::log_error_with_code("Couldn't update window!");
    }
}

bool WndBase::IsVisible() const
{
    return IsWindowVisible(handle_);
}

void WndBase::Show(bool flag)
{
    ShowWindow(handle_, (flag ? SW_RESTORE : SW_HIDE));
}

bool WndBase::GetInputState() const
{
    return IsWindowEnabled(handle_);
}

void WndBase::SetInputState(bool flag)
{
    EnableWindow(handle_, flag);
}

int WndBase::GetUtf16TextLength() const
{
    int symbols_count = GetWindowTextLengthW(handle_);
    if (!symbols_count) {
        if (GetLastError()) {
            Logger::log_error_with_code("Couldn't get window text length!");
        }
        return -1;
    }

    return symbols_count;
}

std::string WndBase::GetText() const
{
    int symbols_count = WndBase::GetUtf16TextLength();
    if (symbols_count < 0) {
        return {};
    }

    std::unique_ptr<wchar_t[]> w_text(new wchar_t[symbols_count + 1] {});
    if (!GetWindowTextW(handle_, w_text.get(), symbols_count + 1/*null-symbol included*/) && GetLastError()) {
        Logger::log_error_with_code("Couldn't get window text!");
    }

    return utf16_to_utf8(w_text.get()).get();
}

void WndBase::SetText(std::string_view text)
{
    if (!SetWindowTextW(handle_, utf8_to_utf16(text.data()).get())) {
        Logger::log_error_with_code("Couldn't set window text!");
    }
}

std::int64_t WndBase::GetStyle() const
{
    return GetWindowLongPtrW(handle_, GWL_STYLE);
}

void WndBase::SetStyle(std::int64_t style)
{
    if (!SetWindowLongPtrW(handle_, GWL_STYLE, style)) {
        Logger::log_error_with_code("Couldn't set window style!");
    }

    if (!SetWindowPos(handle_, nullptr, 0, 0, 0, 0, (WndBase::IsVisible() ? SWP_SHOWWINDOW : 0) | SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED | SWP_NOCOPYBITS)) {
        Logger::log_error_with_code("Couldn't update ~the~ window after setting ~the~ style!");
    }
}

std::pair<int, int> WndBase::GetSize() const
{
    RECT rect{};
    if (!GetWindowRect(handle_, &rect)) {
        Logger::log_error_with_code("Couldn't get window size!");
    }

    return DPIAwareness::Downscale({ rect.right - rect.left, rect.bottom - rect.top });
}

void WndBase::SetSize(std::pair<int, int> size)
{
    size = DPIAwareness::Upscale(size);

    if (!SetWindowPos(handle_, nullptr, 0, 0, size.first, size.second, (WndBase::IsVisible() ? SWP_SHOWWINDOW : 0) | SWP_NOMOVE | SWP_NOZORDER | SWP_NOCOPYBITS)) {
        Logger::log_error_with_code("Couldn't set window size!");
    }
}
