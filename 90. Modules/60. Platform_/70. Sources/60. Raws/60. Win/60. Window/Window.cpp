#ifdef VERITAS_WIN
/* INCLUDES */
/* Basic */
#include "Window.h"
#include <windows.h>

/* Foundation */
#include <90. Modules/90. Foundation_/70. Sources/80. Assertion/_.h>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>

/* Platform */
#include <90. Environment/_.h>


PLATFORM_BEGIN
/* CYCLES */
Window::Window(const WindowDesc& w)
{
    auto hInstance = w._HInstance;
    auto classNameAddress = w._ClassName.GetView().data();

    WNDCLASS class_{};
    class_.style = CS_HREDRAW | CS_VREDRAW;
    class_.lpfnWndProc = w._Proc;
    class_.hInstance = hInstance;
    class_.hIcon = w._HIcon;
    class_.lpszClassName = classNameAddress;
    RegisterClass(&class_);

    RECT rect = { 0, 0, w._Width, w._Height };
    auto nameAddress = w._Name.GetView().data();
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, false);
    ASSERT(_raw = CreateWindow(
        classNameAddress,
        nameAddress,
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        w._X,
        w._Y,
        rect.right - rect.left,
        rect.bottom - rect.top,
        nullptr,
        nullptr,
        hInstance,
        nullptr));
}


/* UTILITIES */
uint32 Window::GetHeight() const
{
    RECT rect{};
    GetWindowRect(_raw, &rect);
    return static_cast<uint32>(rect.bottom - rect.top);
}
uint32 Window::GetWidth() const
{
    RECT rect{};
    GetWindowRect(_raw, &rect);
    return static_cast<uint32>(rect.right - rect.left);
}
PLATFORM_END
#endif