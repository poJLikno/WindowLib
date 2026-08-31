#ifndef WINDOWLIB_MENU_H_
#define WINDOWLIB_MENU_H_

#include "../Basics/Basics.h"

class Window;

struct MenuPoint : HandleOwner, EventHandlerManager
{
    enum class Type : unsigned char { Enabled = 0x00, Checked = 0x08 };

    explicit MenuPoint(MenuBaseCore<MenuPoint> &menu, const char *text, Type type = Type::Enabled);
    ~MenuPoint() noexcept { Destroy(); }

    void Destroy() noexcept;

    bool GetState() const;
    void SetState(bool flag);

    /* Event handlers */
    struct OnClick : EventHandler
    {
        template <class T>
        OnClick(T &&action) : action_(std::forward<T>(action)) {}

        bool Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam) override;
        void Action() override { action_(); }
        constexpr std::optional<std::int64_t> ReturnValue() override { return 0; }

    private:
        std::function<void()> action_;
    };

protected:
    Type type_ = Type::Enabled;
    MenuBaseCore<MenuPoint> *menu_ptr_ = nullptr;
};

struct SubMenu : MenuBase<MenuPoint, SubMenu>
{
    explicit SubMenu(MenuBase<MenuPoint, SubMenu> &menu, const char *text);
    ~SubMenu() noexcept { Destroy(); }

    void Destroy() noexcept;

    void AddSeparator();

private:
    MenuBase<MenuPoint, SubMenu> *menu_ptr_ = nullptr;
};

struct MenuBar : MenuBase<MenuPoint, SubMenu>
{
    explicit MenuBar(Window &window);
    ~MenuBar() noexcept { Destroy(); }

    void Destroy() noexcept;

    /* Invoke after any menu change & after first children init! */
    void Update();

private:
    Window *window_ptr_ = nullptr;
};

template <>
class Storage<MenuBar>
{
private:
    MenuBar *storage_ = nullptr;

protected:
    Storage() = default;

public:
    ~Storage() noexcept {
        Unlink();
    }

    auto Get() {
        return storage_;
    }

    void Set(MenuBar *menu_bar_ptr) {
        storage_ = menu_bar_ptr;
    }

    void Unlink() noexcept {
        if (storage_) {
            storage_->Destroy();
        }
    }
};

using Menu = MenuBase<MenuPoint, SubMenu>;

#endif /* WINDOWLIB_MENU_H_ */
