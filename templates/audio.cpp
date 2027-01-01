/*
 * Template 13 — Audio
 *
 * File:        config.cpp
 * Author:      1mmutabl
 * Created:     2026-12-19
 * Updated:     2026-12-19
 *
 * Description:
 *   Shows how to play sounds in a window
 */

#include "marx/graphics.hpp"

namespace graphics = marx::graphics;
namespace events   = graphics::events;
namespace kb       = graphics::keyboard;

int main()
{
    graphics::window Window(marx::iVector2(800, 600), "marx graphics");

    graphics::audio Music("resources/sounds/music.mp3");
    graphics::audio Whoosh("resources/sounds/whoosh.mp3");

    graphics::font Font("resources/Roboto.ttf");

    graphics::text MusicLabel(Font);
    MusicLabel.set_string("Press M to toggle the music");
    MusicLabel.set_position({ 10.f, 10.f });

    graphics::text WhooshLabel(Font);
    WhooshLabel.set_string("Press 1 to start the whoosh");
    WhooshLabel.set_position({ 10.f, 40.f });

    while (Window.is_open())
    {
        while (auto Event = Window.poll())
        {
            if (Event->is<events::Close>())
                Window.close();

            else if (Event->is<events::Focused>())
            {
                Music.set_volume(1.f);
                Whoosh.set_volume(1.f);
            }
            else if (Event->is<events::Unfocused>())
            {
                Music.set_volume(0.f);
                Whoosh.set_volume(0.f);
            }

            else if (auto Key = Event->get_if<events::KeyUp>())
            {
                if (Key->Key == kb::keys::M)
                {
                    if (Music.is_playing())
                        Music.stop();
                    else
                        Music.play();
                }
                else if (Key->Key == kb::keys::One)
                {
                    if (Whoosh.is_playing())
                        Whoosh.stop();

                    Whoosh.play();
                }
            }
        }

        Window.clear();

        Window.draw(MusicLabel);
        Window.draw(WhooshLabel);

        Window.swap();
    }

    return 0;
}
