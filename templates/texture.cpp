/*
 * Template 11 — Textures
 *
 * File:        config.cpp
 * Author:      1mmutabl
 * Created:     2026-12-20
 * Updated:     2026-12-20
 *
 * Description:
 *   Shows how to render textures
 */

#include "marx/graphics.hpp"

namespace graphics = marx::graphics;
namespace events   = graphics::events;

int main()
{
    graphics::window Window(marx::iVector2(800, 600), "marx graphics");

    marx::iVector2 WindowSize = Window.get_size();

    graphics::texture Texture("resources/hill.jpg");
    graphics::sprite  Sprite(Texture);

    Sprite.set_size({ static_cast<float>(WindowSize.x) / 1.2f,
                      static_cast<float>(WindowSize.y) / 1.2f });
    Sprite.set_position(
        { static_cast<float>(WindowSize.x) / 2.f - Sprite.get_size().x / 2.f,
          static_cast<float>(WindowSize.y) / 2.f - Sprite.get_size().y / 2.f });

    int PreviousTime = -1;

    graphics::clock Clock;
    while (Window.is_open())
    {
        Clock.update();
        float DeltaTime  = Clock.get_delta_time();
        int   TimePassed = Clock.get_time_passed();

        while (auto Event = Window.poll())
        {
            if (Event->is<events::Close>())
                Window.close();

            else if (const auto Resize = Event->get_if<events::Resized>())
            {
                WindowSize.x = Resize->x;
                WindowSize.y = Resize->y;

                Sprite.set_size({ static_cast<float>(WindowSize.x) / 1.2f,
                                  static_cast<float>(WindowSize.y) / 1.2f });
                Sprite.set_position({ static_cast<float>(WindowSize.x) / 2.f -
                                          Sprite.get_size().x / 2.f,
                                      static_cast<float>(WindowSize.y) / 2.f -
                                          Sprite.get_size().y / 2.f });
            }
        }

        Sprite.set_rotation(Sprite.get_rotation() + (50.f * DeltaTime));

        if (TimePassed != PreviousTime)
        {
            if (TimePassed % 5 == 0)
                Sprite.set_hflip(!Sprite.get_hflip());
            if (TimePassed % 7 == 0)
                Sprite.set_vflip(!Sprite.get_vflip());

            PreviousTime = TimePassed;
        }

        Window.clear();
        Window.draw(Sprite);
        Window.swap();
    }

    return 0;
}
