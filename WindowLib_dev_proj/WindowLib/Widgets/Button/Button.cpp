#include "Button.h"

#include <windows.h>

#include "../../Logger/Logger.h"

struct ButtonBase::DescriptionResolver
{
    const char *text = nullptr;
    std::pair<int, int> pos = { 0, 0 };
    std::pair<int, int> size = { 20, 20 };

    std::uint32_t style = WS_VISIBLE | WS_CHILD;

    void set_desc(const auto &button_description) {
        text = button_description.text;
        pos = button_description.pos;
        size = button_description.size;
    }

    void operator()(const ClassicButtonDescription &button_description) {
        style |= WS_TABSTOP;
        set_desc(button_description);
    }
    void operator()(const CheckBoxDescription &button_description) {
        style |= BS_CHECKBOX | WS_TABSTOP;
        set_desc(button_description);
    }
    void operator()(const RadioButtonDescription &button_description) {
        style |= BS_AUTORADIOBUTTON | (button_description.new_group ? WS_GROUP | WS_TABSTOP : 0);
        set_desc(button_description);
    }
};

ButtonBase::ButtonBase(
    Window &window,
    const std::variant<ClassicButtonDescription, CheckBoxDescription, RadioButtonDescription> &button_description)
{
    DescriptionResolver description_resolver;
    std::visit(description_resolver, button_description);

    /* Init widget */
    if (!InitWidget(L"button", description_resolver.text, description_resolver.style, description_resolver.pos, description_resolver.size, window)) {
        Logger::log_error_with_code("Couldn't create button!");
    }
}

/* Event handlers */
bool Button::OnClick::Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam)
{
    if (handle == lparam && message == WM_COMMAND && HIWORD(wparam) == BN_CLICKED) {
        return true;
    }

    return false;
}

bool CheckedButton::IsChecked() const
{
    return BST_CHECKED == WndBase::SendMsg(BM_GETCHECK, 0, 0);
}

void CheckedButton::SetChecked(bool flag)
{
    WndBase::SendMsg(BM_SETCHECK, (flag ? BST_CHECKED : BST_UNCHECKED), 0);
}
