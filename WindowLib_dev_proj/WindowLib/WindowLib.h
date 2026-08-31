#ifndef WINDOWLIB_H_
#define WINDOWLIB_H_

#define WINDOWLIB_VERSION 2.0

#ifdef WINDOWLIB_APPLY_SETTINGS

#ifndef WINDOWLIB_USE_CUSTOM_ENTRY_POINT
#pragma comment(linker, "/entry:mainCRTStartup")
#endif

#ifdef WINDOWLIB_HIDE_CONSOLE
#pragma comment(linker, "/subsystem:WINDOWS")
#endif

#ifdef WINDOWLIB_USE_MANIFEST
#pragma comment(linker,"\"/manifestdependency:type='win32' \
name='Microsoft.Windows.Common-Controls' version='6.0.0.0' \
processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")
#endif

#endif /* WINDOWLIB_APPLY_SETTINGS */

#include "Utils/TextUtils/TextUtils.h"
#include "Application/Application.h"
#include "MsgBox/MsgBox.h"
#include "Window/Window.h"
#include "Widgets/Label/Label.h"
#include "Widgets/Button/Button.h"
#include "Widgets/LineEdit/LineEdit.h"
#include "Widgets/ComboBox/ComboBox.h"
#include "Widgets/ImageBox/ImageBox.h"
#include "DPIAwareness/DPIAwareness.h"
#include "Logger/Logger.h"

#endif /* WINDOWLIB_H_ */
