#ifndef WINDOWLIB_WIDGET_H_
#define WINDOWLIB_WIDGET_H_

#include "../Basics/Basics.h"

class Window;
struct Widget : WndBase, EventHandlerManager
{
    ~Widget() noexcept { Destroy(); }

    void Destroy() noexcept;

    std::pair<int, int> GetPos() const;
    void SetPos(std::pair<int, int> pos);

protected:
    Window *window_ptr_ = nullptr;

    Widget() = default;

    struct WidgetDescription
    {
        const wchar_t *widget_class = nullptr;
        const char *text = nullptr;
        std::uint32_t style = 0;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 20, 20 };
        Window *window_ptr = nullptr;
    };

    bool InitWidget(
        const wchar_t *widget_class,
        const char *text,
        std::uint32_t style,
        std::pair<int, int> pos,
        std::pair<int, int> size,
        Window &window);
};

struct ForeignWindow;
struct ForeignWidget : WndBase
{
    explicit ForeignWidget(Handle handle) { handle_ = std::move(handle); }

    /* Allow copy */
    ForeignWidget(const ForeignWidget &obj) {
        *this = obj;
    }
    ForeignWidget &operator=(const ForeignWidget &obj) &{
        if (this != &obj) handle_ = obj.handle_;
        return *this;
    }

    /* Pos */
    std::pair<int, int> GetGlobalPos() const;
    std::pair<int, int> GetPos(ForeignWindow &foreign_window) const;
    void SetPos(std::pair<int, int> pos);
};

#endif /* WINDOWLIB_WIDGET_H_ */
