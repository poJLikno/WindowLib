#include "Window.h"

#include <optional>

#include <windows.h>

#include "../Utils/ScopeGuard.h"
#include "../Utils/TextUtils/TextUtils.h"

#include "../Logger/Logger.h"

#include "../DPIAwareness/DPIAwareness.h"

#include "../ThisComponent/ThisComponent.h"

static int global_window_class_index = 0;
static int global_window_counter = 0;

struct Window::Impl
{
    static LRESULT __stdcall DefaultWndProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam);

    class WindowClassRegistrar
    {
    private:
        std::unique_ptr<wchar_t[]> w_class_name_;
        Cursor cursor_ = Cursor::Load(Image::FromGlobalResource{ IDC_ARROW });
        Icon icon_;

    public:
        const wchar_t *ClassName() const {
            return (w_class_name_ ? w_class_name_.get() : nullptr);
        }

        void Register(const char *window_name, const Icon *icon_ptr) {
            /* Create name */
            auto class_name = std::string("WindowLib_");
            auto name_word_list = split_string((window_name ? window_name : ""), " ");
            for (const auto &word : name_word_list) {
                class_name += word + std::string("_");
            }
            class_name += std::string("Class_") + std::to_string(global_window_class_index++);

            w_class_name_ = utf8_to_utf16(class_name.c_str());

            /* Set class properties */
            WNDCLASSW wc{};
            {
                wc.style = CS_HREDRAW | CS_VREDRAW | CS_OWNDC /*|  CS_PARENTDC (or this or OWNDC or CLASSDC or none) */;
                wc.lpfnWndProc = DefaultWndProc;//(wnd_proc ? wnd_proc : Window::_DefWndProc);
                wc.cbClsExtra = 0;// 1 - Reserve for ability change WndProc
                wc.cbWndExtra = sizeof(LONG_PTR);
                wc.hInstance = ThisComponent::GetInstance();
                /* Icon */
                if (icon_ptr && *icon_ptr) {
                    wc.hIcon = icon_ptr->GetHandle();
                }
                else {
                    if (icon_ptr) Logger::log_error_with_code("Couldn't set window icon: is invalid!");

                    icon_ = Icon::Load(Image::FromGlobalResource{ IDI_APPLICATION });
                    wc.hIcon = icon_.GetHandle();
                }
                wc.hCursor = cursor_.GetHandle();
                wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_WINDOW + 1);//nullptr
                wc.lpszMenuName = nullptr;
                wc.lpszClassName = w_class_name_.get();
            }

            /* Register class */
            if (!RegisterClassW(&wc)) {
                w_class_name_.reset();
            }
        }

        void Unregister() noexcept {
            if (w_class_name_.get() && UnregisterClassW(w_class_name_.get(), ThisComponent::GetInstance())) w_class_name_.reset();
        }
    };

    WindowClassRegistrar window_class_registrar_;
    MessageDispatcher custom_message_dispatcher_;
    int widget_background_color_ = WHITE_BRUSH;
};

Window::Window(const Window::Description &description)
{
    /* FastPIMPL Init */
    impl_.create();

    /* Store widget background color */
    impl_->widget_background_color_ = description.widget_background_color;

    /* Setup message dispatcher */
    impl_->custom_message_dispatcher_ = description.custom_message_dispatcher;

    /* Register window class */
    impl_->window_class_registrar_.Register(description.text, description.icon_ptr);
    if (!impl_->window_class_registrar_.ClassName()) {
        Logger::log_error_with_code("Couldn't register window class!");
        return;
    }
    ScopeGuard window_init_guard([this]() { Destroy(); });

    /* DPI upscale */
    auto return_if_default = [](int val)->int { return val == CW_USEDEFAULT ? val : DPIAwareness::Upscale(val); };

    std::pair<int, int> pos = { return_if_default(description.pos.first), return_if_default(description.pos.second) };
    std::pair<int, int> size = { return_if_default(description.size.first), return_if_default(description.size.second) };

    /* Create window */
    handle_ = Handle(CreateWindowExW(
        0, impl_->window_class_registrar_.ClassName(), utf8_to_utf16(description.text).get(), WS_OVERLAPPEDWINDOW,
        pos.first, pos.second, size.first, size.second,
        nullptr, nullptr, ThisComponent::GetInstance(), nullptr));
    if (!handle_) {
        Logger::log_error_with_code("Couldn't register window class!");
        return;
    }

    /* Store Window pointer */
    if (!handle_.StoreUserData(reinterpret_cast<std::int64_t>(this))) {
        Logger::log_error_with_code("Couldn't store window pointer!");
        return;
    }

    /* Make visible */
    if (description.is_visible) Show(true);

    /* Release guard */
    window_init_guard.release_guard();
}

Window::~Window() noexcept
{
    Destroy();
}

void Window::Destroy() noexcept
{
    /* Unlink children */
    Storage<Widget>::Unlink();
    Storage<MenuBar>::Unlink();
    Storage<Window>::Unlink();

    /* Modify that */
    if (parent_window_ptr_) {
        parent_window_ptr_->Storage<Window>::Remove(this);
        parent_window_ptr_ = nullptr;
    }

    /* Destroy window */
    if (handle_ && !DestroyWindow(handle_)) {
        Logger::log_error_with_code("Couldn't destroy window!");
    }
    handle_ = Handle();

    /* Unregister window class */
    impl_->window_class_registrar_.Unregister();
    if (impl_->window_class_registrar_.ClassName()) {
        Logger::log_error_with_code("Couldn't unregister window class!");
    }
}

LRESULT __stdcall Window::Impl::DefaultWndProc(HWND hwnd, UINT message, WPARAM wparam, LPARAM lparam)
{
    if (message == WM_CREATE)
    {
        ++global_window_counter;

        return 0;
    }
    else if (auto window_ptr = reinterpret_cast<Window *>(Handle(hwnd).LoadUserData()))
    {
        /* Check widgets' events lambda */
        auto check_widget_events = [message, wparam, lparam](auto &widget_list)->std::optional<long long> {
            for (auto widget_ptr : widget_list) {
                for (auto &event_handler : widget_ptr->GetEventHandlers()) {
                    if (event_handler->Check(widget_ptr->GetHandle(), message, wparam, lparam)) {
                        event_handler->Action();
                        if (auto opt_result = event_handler->ReturnValue()) return *opt_result;
                        else break;
                    }
                }
            }

            return std::nullopt;
            };

        /* Check menu's events lambda */
        std::function<std::optional<long long>(Menu *)> check_menu_events = [&check_menu_events, message, wparam, lparam](Menu *menu_ptr)->std::optional<long long> {
            if (!menu_ptr) return std::nullopt;

            for (auto menu_point_ptr : menu_ptr->Storage<MenuPoint>::GetStorage()) {
                for (auto &event_handler : menu_point_ptr->GetEventHandlers()) {
                    if (event_handler->Check(menu_point_ptr->GetHandle(), message, wparam, lparam)) {
                        event_handler->Action();
                        if (auto opt_result = event_handler->ReturnValue()) return *opt_result;
                        else break;
                    }
                }
            }

            for (auto sub_menu_ptr : menu_ptr->Storage<SubMenu>::GetStorage()) {
                if (auto opt_result = check_menu_events(sub_menu_ptr)) {
                    return opt_result;
                }
            }

            return std::nullopt;
            };

        /* Start message check */
        if (message == WM_CLOSE)
        {
            window_ptr->Destroy();
            return 0;
        }
        if (message == WM_DESTROY)
        {
            if (--global_window_counter == 0) PostQuitMessage(0);

            return 0;
        }
        if (message == WM_CTLCOLORSTATIC)/* For Label, CheckBox & RadioButton background */
        {
            SetBkMode(reinterpret_cast<HDC>(wparam), TRANSPARENT);

            return reinterpret_cast<LRESULT>(GetStockObject(window_ptr->impl_->widget_background_color_));
        }
        /* Run children' lambda */
        if (auto opt_result = check_widget_events(window_ptr->Storage<Widget>::GetStorage()))
        {
            return *opt_result;
        }
        if (auto opt_result = check_menu_events(window_ptr->Storage<MenuBar>::Get()))
        {
            return *opt_result;
        }
        /* Focus control */
        if (message == WM_LBUTTONDOWN || message == WM_RBUTTONDOWN || message == WM_MBUTTONDOWN)
        {
            SetFocus(window_ptr->GetHandle());

            /* Special no return */
            /* return 0; */
        }
        /* Custom messages */
        if (auto opt_result = window_ptr->impl_->custom_message_dispatcher_(*window_ptr, message, wparam, lparam))
        {
            return *opt_result;
        }        
    }

    return DefWindowProcW(hwnd, message, wparam, lparam);
}

/* WindowBase */
std::pair<int, int> WindowBase::GetPos() const
{
    RECT rect{};
    if (!GetWindowRect(handle_, &rect)) {
        Logger::log_error_with_code("Couldn't get global window position!");
    }

    return DPIAwareness::Downscale({ rect.left, rect.top });
}

void WindowBase::SetPos(std::pair<int, int> pos)
{
    pos = DPIAwareness::Upscale(pos);

    if (!SetWindowPos(handle_, nullptr, pos.first, pos.second, 0, 0, (WndBase::IsVisible() ? SWP_SHOWWINDOW : 0) | SWP_NOSIZE | SWP_NOZORDER | SWP_NOCOPYBITS)) {
        Logger::log_error_with_code("Couldn't set window position!");
    }
}

std::pair<int, int> WindowBase::GetClientAreaPos() const
{
    POINT client_point{ 0, 0 };
    if (!ClientToScreen(handle_, &client_point)) {
        Logger::log_error_with_code("Couldn't get client area position!");
    }

    return DPIAwareness::Downscale({ client_point.x, client_point.y });
}

void WindowBase::SetClientAreaPos(std::pair<int, int> pos)
{
    SetPos({ pos.first - GetTwoSideBorderSize() / 2, pos.second - GetHeaderSize() });
}

std::pair<int, int> WindowBase::GetClientAreaSize() const
{
    RECT client_rect{};
    if (!GetClientRect(handle_, &client_rect)) {
        Logger::log_error_with_code("Couldn't get client area size!");
    }

    return DPIAwareness::Downscale({ client_rect.right, client_rect.bottom });
}

void WindowBase::SetClientAreaSize(std::pair<int, int> size)
{
    SetSize({
        size.first + GetTwoSideBorderSize(),
        size.second + GetHeaderSize() + GetBottomBorderSize()
        });
}

int WindowBase::GetHeaderSize() const
{
    return GetClientAreaPos().second - GetPos().second;
}

int WindowBase::GetTwoSideBorderSize() const
{
    return GetSize().first - GetClientAreaSize().first;
}

int WindowBase::GetBottomBorderSize() const
{
    return GetSize().second - GetHeaderSize() - GetClientAreaSize().second;
}

bool WindowBase::IsTopMostZ() const
{
    return GetWindowLongPtrW(handle_, GWL_EXSTYLE) & WS_EX_TOPMOST;
}

void WindowBase::SetOrderZ(OrderZ z_order)
{
    if (!SetWindowPos(handle_, reinterpret_cast<HWND>(z_order), 0, 0, 0, 0, (IsVisible() ? SWP_SHOWWINDOW : 0) | SWP_NOMOVE | SWP_NOSIZE | SWP_NOCOPYBITS)) {
        Logger::log_error_with_code("Couldn't set window Z-order!");
    }
}
