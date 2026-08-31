#include "ComboBox.h"

#include <exception>
#include <windows.h>

#include "../../Utils/TextUtils/TextUtils.h"

#include "../../Logger/Logger.h"

ComboBox::ComboBox(Window &window, const Description &description)
{
    /* Init widget */
    if (!InitWidget(L"combobox", nullptr, (description.allow_custom_text ? CBS_DROPDOWN : CBS_DROPDOWNLIST) | WS_TABSTOP | WS_VISIBLE | WS_CHILD, description.pos, description.size, window)) {
        Logger::log_error_with_code("Couldn't create combo box!");
        return;
    }

    /* Append items */
    for (auto item_text : description.items) {
        AppendItem(item_text);
    }

    select_default_ = !description.allow_custom_text;
    /* Select default */
    if (select_default_ && items_count_) SelectItem(0);
}

void ComboBox::AppendItem(const char *text)
{
    SendMsg(CB_ADDSTRING, 0, reinterpret_cast<std::int64_t>(utf8_to_utf16(text).get()));
    ++items_count_;
}

void ComboBox::RemoveItem(int id)
{
    /* Check range */
    if (id < 0 || id >= items_count_) {
        Logger::log_error("Couldn't remove item from combo box: id out of range!");
        std::terminate();
    }

    SendMsg(CB_DELETESTRING, id, 0);
    --items_count_;

    /* Select default */
    if (select_default_ && items_count_) SelectItem(0);
}

void ComboBox::RemoveAllItems()
{
    for (; items_count_; --items_count_) SendMsg(CB_DELETESTRING, 0, 0);
}

ComboBox::Item ComboBox::GetItem(int id) const
{
    /* Check range */
    if (id < 0 || id >= items_count_) {
        Logger::log_error("Couldn't get item from combo box: id out of range!");
        std::terminate();
    }

    auto w_buffer_len = SendMsg(CB_GETLBTEXTLEN, id, 0);
    auto w_buffer = std::make_unique<wchar_t[]>(w_buffer_len + 1/* null-symbol included */);
    SendMsg(CB_GETLBTEXT, id, reinterpret_cast<std::int64_t>(w_buffer.get()));

    return { id, std::string(utf16_to_utf8(w_buffer.get()).get()) };
}

ComboBox::Item ComboBox::GetCurrentItem() const
{
    if (auto currtent_item_id = static_cast<int>(SendMsg(CB_GETCURSEL, 0, 0)); currtent_item_id >= 0) {
        auto w_buffer_len = SendMsg(CB_GETLBTEXTLEN, currtent_item_id, 0);
        auto w_buffer = std::make_unique<wchar_t[]>(w_buffer_len + 1/* null-symbol included */);
        SendMsg(CB_GETLBTEXT, currtent_item_id, reinterpret_cast<std::int64_t>(w_buffer.get()));
        
        return { currtent_item_id, std::string(utf16_to_utf8(w_buffer.get()).get()) };
    }

    /* Overwise return current custom text */
    /* Attention: 1-st OnTextEdit event doesn't return this line. Use GetText() */
    return { -1, WndBase::GetText() };
}

void ComboBox::SelectItem(int id) const
{
    /* Check range */
    if (id < 0 || id >= items_count_) {
        Logger::log_error("Couldn't select item from combo box: id out of range!");
        std::terminate();
    }

    SendMsg(CB_SETCURSEL, id, 0);
}

void ComboBox::ClearSelection() const
{
    SendMsg(CB_SETCURSEL, -1, 0);
}

bool ComboBox::OnChangeItem::Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam)
{
    if (handle == lparam && message == WM_COMMAND && HIWORD(wparam) == CBN_SELCHANGE) {
        return true;
    }

    return false;
}

bool ComboBox::OnTextEdit::Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam)
{
    if (handle == lparam && message == WM_COMMAND && HIWORD(wparam) == CBN_EDITCHANGE) {
        return true;
    }

    return false;
}
