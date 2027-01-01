/*
 * Template 06 — Points
 *
 * File:        rectangle.cpp
 * Next:        circle.cpp
 * Author:      1mmutabl
 * Created:     2026-11-14
 * Updated:     2026-12-19
 *
 * Description:
 *   Shows how to draw other shapes with points.
 */

#include <vector>

#include "marx/graphics.hpp"

#define W_WIDTH 800
#define W_HEIGHT 600

namespace graphics = marx::graphics;
namespace events   = graphics::events;

int main()
{
    graphics::window Window({ W_WIDTH, W_HEIGHT });
    Window.enable_vsync(true);

    std::vector<graphics::point> Points = {
        { { 0, W_HEIGHT }, { 0, 255, 0, 255 } },
        { { W_WIDTH / 2.f, 0 }, { 255, 0, 0, 255 } },
        { { W_WIDTH, W_HEIGHT }, { 0, 0, 255, 255 } }
    };

    while (Window.is_open())
    {
        while (auto Event = Window.poll())
        {
            if (Event->is<events::Close>())
                Window.close();
        }

        Window.clear();
        Window.draw(Points);
        Window.swap();
    }

    return 0;
}
