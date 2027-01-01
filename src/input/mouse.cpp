#include "marx/graphics-internal/input/mouse.hpp"

#include <X11/X.h>
#include <X11/Xlib.h>
#include <algorithm>
#include <cmath>

#include "marx/graphics-internal/window.hpp"

namespace marx::graphics
{
bool mouse::button_down(mouse::buttons Button)
{
    Display *Display = get_display();

    if (!Display)
        return false;

    Window       Root, Child;
    int          RootX, RootY, WindowX, WindowY;
    unsigned int Mask;

    XQueryPointer(Display, DefaultRootWindow(Display), &Root, &Child, &RootX,
                  &RootY, &WindowX, &WindowY, &Mask);

    switch (Button)
    {
        case mouse::buttons::Left:
            return (Mask & Button1Mask) != 0;
        case mouse::buttons::Middle:
            return (Mask & Button2Mask) != 0;
        case mouse::buttons::Right:
            return (Mask & Button3Mask) != 0;
        default:
            return false;
    }
}

fVector2 mouse::get_relative_position(const window &Window)
{
    iVector2 WindowPosition = Window.get_position();
    iVector2 WindowSize     = Window.get_size();
    fVector2 MousePosition  = get_position();

    MousePosition.x =
        std::clamp(MousePosition.x - static_cast<float>(WindowPosition.x), 0.f,
                   static_cast<float>(WindowSize.x));
    MousePosition.y =
        std::clamp(MousePosition.y - static_cast<float>(WindowPosition.y), 0.f,
                   static_cast<float>(WindowSize.y));

    return MousePosition;
}

fVector2 mouse::get_position()
{
    Display *Display = get_display();

    if (!Display)
        return { 0.f, 0.f };

    Window Root, Child;
    int    RootX, RootY;
    int    WindowX, WindowY;
    uint   Mask;

    if (!XQueryPointer(Display, DefaultRootWindow(Display), &Root, &Child,
                       &RootX, &RootY, &WindowX, &WindowY, &Mask))
        return { 0.f, 0.f };

    return { static_cast<float>(RootX), static_cast<float>(RootY) };
}
} // namespace marx::graphics
