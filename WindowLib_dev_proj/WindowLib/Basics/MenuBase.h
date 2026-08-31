#ifndef WINDOWLIB_MENU_BASE_H_
#define WINDOWLIB_MENU_BASE_H_

#include "Handle.h"
#include "StorageTrait.h"

template <class T>
struct MenuBaseCore : HandleOwner, Storage<T>/*MenuPoint*/
{
protected:
    MenuBaseCore() = default;
};

template <class T, class U>
struct MenuBase : MenuBaseCore<T>, Storage<U>/*SubMenu*/
{
protected:
    MenuBase() = default;
};

#endif /* WINDOWLIB_MENU_BASE_H_ */
