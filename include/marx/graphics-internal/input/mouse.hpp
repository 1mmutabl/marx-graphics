#pragma once

#include "../vector.hpp"

namespace marx::graphics
{
class window;
}

namespace marx::graphics::mouse
{
enum class buttons
{
    Left,
    Middle,
    Right,

    Null
};

bool button_down(buttons Button);

fVector2 get_relative_position(const window &Window);
fVector2 get_position();

} // namespace marx::graphics::mouse
