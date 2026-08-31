#include "Menu.h"

#include <windows.h>

#include "../Utils/TextUtils/TextUtils.h"
#include "../Utils/ScopeGuard.h"

#include "../Logger/Logger.h"

#include "../Window/Window.h"

static int global_menu_point_id = WM_USER + 2;/* DM_GETDEFID[WM_USER], DM_SETDEFID[WM_USER + 1] */

MenuPoint::MenuPoint(MenuBaseCore<MenuPoint> &menu, const char *text, Type type)
    : type_(type)
{
    /* Create menu point */
    handle_ = Handle(global_menu_point_id++);
    ScopeGuard id_guard([this]() { handle_ = Handle(); --global_menu_point_id; });

    if (!AppendMenuW(menu.GetHandle(), static_cast<UINT>(type_), handle_, utf8_to_utf16(text).get())) {
        Logger::log_error_with_code("Couldn't set menu point!");
        return;
    }

    /* Attach to parent */
    menu.Storage<MenuPoint>::Append(this);
    menu_ptr_ = &menu;

    /* Release guards */
    id_guard.release_guard();
}

void MenuPoint::Destroy() noexcept
{
    if (menu_ptr_) {
        /* Modify this */
        if (!DeleteMenu(menu_ptr_->GetHandle(), handle_, MF_BYCOMMAND)) {
            Logger::log_error_with_code("Couldn't delete menu point!");
        }
        handle_ = Handle();

        /* Modify that */
        menu_ptr_->Storage<MenuPoint>::Remove(this);
        menu_ptr_ = nullptr;
    }
}

bool MenuPoint::GetState() const
{
    auto flag = GetMenuState(menu_ptr_->GetHandle(), handle_, MF_BYCOMMAND);
    if (flag == -1) {
        Logger::log_error_with_code("Couldn't get menu point state!");
        return false;
    }

    switch (type_)
    {
    case Type::Enabled: return ~(flag & (MF_DISABLED | MF_GRAYED));/* Is enabled */
        break;
    case Type::Checked: return flag & MF_CHECKED;/* Is checked */
        break;
    default:
        Logger::log_error_with_code("Couldn't validate menu point type!");
        break;
    }

    return false;
}

void MenuPoint::SetState(bool flag)
{
    switch (type_)
    {
    case Type::Enabled:
        if (EnableMenuItem(menu_ptr_->GetHandle(), handle_, (flag ? MF_ENABLED : MF_DISABLED)) == -1) {
            Logger::log_error_with_code("Couldn't set menu point state!");
        }
        break;
    case Type::Checked:
        if (CheckMenuItem(menu_ptr_->GetHandle(), handle_, (flag ? MF_CHECKED : MF_UNCHECKED)) == UINT_MAX) {
            Logger::log_error_with_code("Couldn't set menu point state!");
        }
        break;
    default:
        Logger::log_error_with_code("Couldn't validate menu point type!");
        break;
    }
}

/* Event handlers */
bool MenuPoint::OnClick::Check(Handle handle, std::uint32_t message, std::uint64_t wparam, std::int64_t lparam)
{
    if (handle == LOWORD(wparam) && message == WM_COMMAND)
    {
        return true;
    }

    return false;
}


/**/
SubMenu::SubMenu(MenuBase<MenuPoint, SubMenu> &menu, const char *text)
{
    /* Create & set menu */
    handle_ = Handle(CreatePopupMenu());
    if (!handle_) {
        Logger::log_error_with_code("Couldn't create popup menu!");
        return;
    }
    ScopeGuard handle_guard([this]() { handle_ = Handle(); });

    if (!AppendMenuW(menu.GetHandle(), MF_POPUP, handle_, utf8_to_utf16(text).get())) {
        Logger::log_error_with_code("Couldn't set popup menu!");
        return;
    }

    /* Attach to parent */
    menu.Storage<SubMenu>::Append(this);
    menu_ptr_ = &menu;
    
    /* Release guards */
    handle_guard.release_guard();
}

void SubMenu::Destroy() noexcept
{
    if (menu_ptr_) {
        /* Modify this */
        Storage<MenuPoint>::Unlink();
        Storage<SubMenu>::Unlink();

        if (!DeleteMenu(menu_ptr_->GetHandle(), handle_, MF_BYCOMMAND)) {
            Logger::log_error_with_code("Couldn't delete sub menu!");
        }
        handle_ = Handle();

        /* Modify that */
        menu_ptr_->Storage<SubMenu>::Remove(this);
        menu_ptr_ = nullptr;
    }
}

void SubMenu::AddSeparator()
{
    if (!AppendMenuW(handle_, MF_SEPARATOR, 0, nullptr)) {
        Logger::log_error_with_code("Couldn't add separator to sub menu!");
    }
}

/**/
MenuBar::MenuBar(Window &window)
{
    /* Create & set menu */
    handle_ = Handle(CreateMenu());
    if (!handle_) {
        Logger::log_error_with_code("Couldn't create menu bar!");
        return;
    }
    ScopeGuard handle_guard([this]() { handle_ = Handle(); });

    if (!SetMenu(window.GetHandle(), handle_)) {
        Logger::log_error_with_code("Couldn't attach menu bar!");
        return;
    }

    /* Attach to parent */
    window.Storage<MenuBar>::Unlink();/* unlink previous menu */
    window.Storage<MenuBar>::Set(this);
    window_ptr_ = &window;

    /* Release guards */
    handle_guard.release_guard();
}

void MenuBar::Destroy() noexcept
{
    if (window_ptr_) {
        /* Modify that */
        if (!SetMenu(window_ptr_->GetHandle(), nullptr)) {
            Logger::log_error_with_code("Couldn't unlink window menu!");
            /* No return */
        }
        window_ptr_->Storage<MenuBar>::Set(this);
        window_ptr_ = nullptr;

        /* Modify that */
        Storage<MenuPoint>::Unlink();
        Storage<SubMenu>::Unlink();

        if (!DestroyMenu(handle_)) {
            Logger::log_error_with_code("Couldn't destroy window menu!");
        }
        handle_ = Handle();
    }
}

void MenuBar::Update()
{
    if (!window_ptr_) {
        Logger::log_error_with_code("Couldn't update menu bar! It doesn't attached!");
        return;
    }

    if (!DrawMenuBar(window_ptr_->GetHandle())) {
        Logger::log_error_with_code("Couldn't update menu bar! Failed on redrawing!");
    }
}
