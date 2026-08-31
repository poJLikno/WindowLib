#include "LineEdit.h"

#include <exception>
#include <windows.h>

#include "../../Logger/Logger.h"

struct Edit::DescriptionResolver
{
    /* Basic */
    const char *text = nullptr;
    std::pair<int, int> pos = { 0, 0 };
    std::pair<int, int> size = { 20, 20 };

    std::uint32_t style = WS_BORDER | WS_VISIBLE | WS_CHILD;

    /* Basics */
    void set_desc(const auto &edit_description) {
        text = edit_description.text;
        pos = edit_description.pos;
        size = edit_description.size;
    }

    /* Align visited */
    void operator()(const AlignLeft &align) {
        style |= ES_LEFT | (align.auto_h_scroll ? ES_AUTOHSCROLL : 0);
    }
    void operator()(const AlignCenter &align) {
        style |= ES_CENTER;
    }
    void operator()(const AlignRight &align) {
        style |= ES_RIGHT;
    }

    /* EditType */
    void operator()(const LineEditDescription &edit_description) {
        /* Align */
        std::visit(*this, edit_description.align);
        /* Text case */
        switch (edit_description.text_case) {
            case TextCase::Upper: style |= ES_UPPERCASE; break;
            case TextCase::Lower: style |= ES_LOWERCASE; break;
            default:
        }
        /* Other */
        style |= WS_TABSTOP
               | (edit_description.read_only ? ES_READONLY : 0)
               | (edit_description.numbers_only ? ES_NUMBER : 0)
               | (edit_description.password_protection ? ES_PASSWORD : 0);
        /* Basics */
        set_desc(edit_description);
    }
    void operator()(const TextEditDescription &edit_description) {
        /* Align */
        std::visit(*this, edit_description.align);
        /* Text case */
        switch (edit_description.text_case) {
        case TextCase::Upper: style |= ES_UPPERCASE; break;
        case TextCase::Lower: style |= ES_LOWERCASE; break;
        default:
        }
        /* Other */
        style |= ES_MULTILINE
               | (edit_description.auto_v_scroll ? ES_AUTOVSCROLL : 0)
               | (edit_description.h_scroll ? WS_HSCROLL : 0)
               | (edit_description.v_scroll ? WS_VSCROLL : 0)
               | (edit_description.read_only ? ES_READONLY : 0)
               | (edit_description.numbers_only ? ES_NUMBER : 0)
               | (edit_description.password_protection ? ES_PASSWORD : 0)
               | (edit_description.enter_key_for_carrying ? ES_WANTRETURN : 0);
        /* Basics */
        set_desc(edit_description);
    }
};

void Edit::SelectText(int beg, int end) const
{
    if (auto text_len = GetUtf16TextLength(); /*#1*/(beg < 0 || beg >= text_len) || /*#2*/(end < 1 || end > text_len) || /*#3*/beg >= end) {
        Logger::log_error("Couldn't select text from edit: iterators out of range!");
        std::terminate();
    }

    SetFocus(handle_);
    WndBase::SendMsg(EM_SETSEL, beg, end);
}

void Edit::SelectAllText() const
{
    SetFocus(handle_);
    WndBase::SendMsg(EM_SETSEL, 0, -1);
}

Edit::Edit(Window &window, const std::variant<LineEditDescription, TextEditDescription> &edit_description)
{
    DescriptionResolver description_resolver;
    std::visit(description_resolver, edit_description);

    /* Init widget */
    if (!InitWidget(L"edit", description_resolver.text, description_resolver.style, description_resolver.pos, description_resolver.size, window)) {
        Logger::log_error_with_code("Couldn't create edit!");
    }
}

bool Edit::OnChange::Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam)
{
    if (handle == lparam && message == WM_COMMAND && HIWORD(wparam) == EN_CHANGE) {
        return true;
    }

    return false;
}
