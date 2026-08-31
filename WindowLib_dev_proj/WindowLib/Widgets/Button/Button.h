#ifndef WINDOWLIB_BUTTON_H_
#define WINDOWLIB_BUTTON_H_

#include <variant>

#include "../Widget.h"

struct ButtonBase : Widget
{
private:
    struct DescriptionResolver;

protected:
    struct ClassicButtonDescription
    {
        const char *text = nullptr;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 50, 50 };
    };
    struct CheckBoxDescription
    {
        const char *text = nullptr;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 50, 50 };
        bool set_checked = false;
    };
    struct RadioButtonDescription
    {
        bool new_group = false;
        const char *text = nullptr;
        std::pair<int, int> pos = { 0, 0 };
        std::pair<int, int> size = { 50, 50 };
    };

    ButtonBase(
        Window &window,
        const std::variant<ClassicButtonDescription, CheckBoxDescription, RadioButtonDescription> &button_description);
};

struct Button : ButtonBase
{
    using Description = ClassicButtonDescription;

    explicit Button(Window &window, const Description &description)
        : ButtonBase(window, description) {}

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
};

struct CheckedButton : ButtonBase
{
    bool IsChecked() const;
    void SetChecked(bool flag);

protected:
    CheckedButton(
        Window &window,
        const std::variant<ClassicButtonDescription, CheckBoxDescription, RadioButtonDescription> &button_description)
        : ButtonBase(window, button_description) {}
};

struct CheckBox : CheckedButton
{
    using Description = CheckBoxDescription;

    explicit CheckBox(Window &window, const Description &description)
        : CheckedButton(window, description)
    {
        SetChecked(description.set_checked);
    }
};

struct RadioButton : CheckedButton
{
    using Description = RadioButtonDescription;

    /* For every 1-st radio button in group: set new_group = true */
    explicit RadioButton(Window &window, const Description &description)
        : CheckedButton(window, description)
    {
        /* If 1-st radio button in group */
        SetChecked(description.new_group);
    }
};

#endif /* WINDOWLIB_BUTTON_H_ */
