#include "DesignObjects.hpp"

// All three native design vtables share the same color forwarders. Each
// member begins at +0x18 and dispatches through its own IColor subobject.
void CDesignSprite::set_color(unsigned color)
{
    static_cast<IColor *>(&sprite_18)->set_color(color);
}

void CDesignSprite::set_vertex_colors(const unsigned *colors)
{
    static_cast<IColor *>(&sprite_18)->set_vertex_colors(colors);
}

void CDesignSprite::multiply_color(unsigned color)
{
    static_cast<IColor *>(&sprite_18)->multiply_color(color);
}

void CDesignGage::set_color(unsigned color)
{
    static_cast<IColor *>(&gage_18)->set_color(color);
}

void CDesignGage::set_vertex_colors(const unsigned *colors)
{
    static_cast<IColor *>(&gage_18)->set_vertex_colors(colors);
}

void CDesignGage::multiply_color(unsigned color)
{
    static_cast<IColor *>(&gage_18)->multiply_color(color);
}

void CDesignNumber::set_color(unsigned color)
{
    static_cast<IColor *>(&number_18)->set_color(color);
}

void CDesignNumber::set_vertex_colors(const unsigned *colors)
{
    static_cast<IColor *>(&number_18)->set_vertex_colors(colors);
}

void CDesignNumber::multiply_color(unsigned color)
{
    static_cast<IColor *>(&number_18)->multiply_color(color);
}
