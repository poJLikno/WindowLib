#ifndef WINDOWLIB_WINDOW_H_
#define WINDOWLIB_WINDOW_H_

#include <utility>
#include <functional>

#include "../Utils/FastPIMPL.h"

#include "../Widgets/Widget.h"
#include "../Menu/Menu.h"

#include "../Graphics/Image/Image.h"

struct WindowBase : WndBase
{
    std::pair<int, int> GetPos() const;
    void SetPos(std::pair<int, int> pos);

    std::pair<int, int> GetClientAreaPos() const;
    void SetClientAreaPos(std::pair<int, int> pos);

    std::pair<int, int> GetClientAreaSize() const;
    void SetClientAreaSize(std::pair<int, int> size);

    int GetHeaderSize() const;
    int GetTwoSideBorderSize() const;
    int GetBottomBorderSize() const;

    enum class OrderZ : char { NoTopMost = -2, TopMost = -1, Top = 0, Bottom = 1 };

    bool IsTopMostZ() const;
    void SetOrderZ(OrderZ z_order);

protected:
    WindowBase() = default;
};

struct ForeignWindow : WindowBase
{
    explicit ForeignWindow(Handle handle) { handle_ = std::move(handle); }

    /* Allow copy */
    ForeignWindow(const ForeignWindow &obj) {
        *this = obj;
    }
    ForeignWindow &operator=(const ForeignWindow &obj) & {
        if (this != &obj) handle_ = obj.handle_;
        return *this;
    }
};

class Window : public WindowBase, public Storage<Widget>, public Storage<MenuBar>, public Storage<Window>
{
protected:
    struct Impl;
    FastPIMPL<Impl, 8, 128> impl_;

    Window *parent_window_ptr_ = nullptr;

public:
    using MessageDispatcher = std::function<std::optional<std::int64_t>(Window &, std::uint32_t, std::uint64_t, std::int64_t)>;

    struct Description
    {
        const char *text = nullptr;
        std::pair<int, int> pos{ 0x80000000, 0x80000000 };/* CW_USEDEFAULT */
        std::pair<int, int> size{ 0x80000000, 0x80000000 };
        const Icon *icon_ptr;
        bool is_visible = true;
        int widget_background_color = 5;/* 0 = WHITE_BRUSH, 1 = LTGRAY_BRUSH, 5 = HOLLOW_BRUSH */
        std::uint32_t style = 0x00CF0000;/* WS_OVERLAPPEDWINDOW */
        MessageDispatcher custom_message_dispatcher = [](auto&, auto, auto, auto)->std::optional<std::int64_t> { return std::nullopt; };
    };

    explicit Window(const Window::Description &description);
    ~Window() noexcept;

    void Destroy() noexcept;

    Window *GetParentWindowPtr() const { return parent_window_ptr_; }
    void SetParentWindowPtr(Window *ptr) { parent_window_ptr_ = ptr; }
};

#endif /* WINDOWLIB_WINDOW_H_ */
