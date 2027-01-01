#include "f4_common.h"


// @f4 0x142468820
// Scaleform::Render::Font::calcTopBound   render_font.cpp:28
namespace f4m_142468830 {
// Scaleform::Render::Font::calcTopBound: the height of a glyph above the baseline (the negated top of its bounds),
// 0 for a character the font does not have.
// src: symbol map (?calcTopBound@Font@Render@Scaleform@@IEAAGG@Z)

namespace Scaleform
{
namespace Render
{
    // A glyph's bounds (left, top, right, bottom), kept as one aligned array.
    class __declspec(align(16)) GlyphBounds142468830
    {
    public:
        GlyphBounds142468830() { v[0] = 0; v[1] = 0; v[2] = 0; v[3] = 0; }

        float v[4];
    };


    class Font
    {
    public:
        virtual void v00();
        virtual void v08();
        virtual int GetGlyphIndex(unsigned short code);
        virtual void v18();
        virtual void v20();
        virtual void v28();
        virtual void v30();
        virtual GlyphBounds142468830& GetGlyphBounds(unsigned glyphIndex, GlyphBounds142468830* prect);

    protected:
        unsigned short calcTopBound(unsigned short code);
    };

    unsigned short Font::calcTopBound(unsigned short code)
    {
        GlyphBounds142468830 bounds;
        int glyphIndex = GetGlyphIndex(code);
        if (glyphIndex != -1)
        {
            GetGlyphBounds(glyphIndex, &bounds);
            return (unsigned short)(unsigned)(-bounds.v[1]);
        }
        return 0;
    }
}
}
}   // namespace f4m_142468830
