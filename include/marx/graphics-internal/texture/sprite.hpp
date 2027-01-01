#pragma once

#include "../color.hpp"
#include "../vector.hpp"
#include "texture.hpp"

namespace marx::graphics
{
class sprite
{
  public:

    void load(const texture &Texture);

    void           set_size(marx::fVector2 NewSize);
    marx::fVector2 get_size() const;

    void           set_position(marx::fVector2 NewPosition);
    marx::fVector2 get_position() const;

    void  set_tint(color NewTint);
    color get_tint() const;

    void  set_rotation(float NewRotation);
    float get_rotation() const;

    void set_hflip(bool hFlip);
    bool get_hflip() const;

    void set_vflip(bool vFlip);
    bool get_vflip() const;

    unsigned int get_id() const;

    sprite(const texture &Texture, marx::fVector2 Position = { 0.f, 0.f },
           marx::fVector2 Size = { 100.f, 100.f },
           color Tint = { 255, 255, 255, 255 }, float Rotation = 0.f,
           bool HorizzontalFlip = false, bool VerticalFlip = false);

  private:

    unsigned int TextureID;

    marx::fVector2 Position;
    marx::fVector2 Size;
    color          Tint;
    float          Rotation;

    bool hFlip;
    bool vFlip;
};
} // namespace marx::graphics