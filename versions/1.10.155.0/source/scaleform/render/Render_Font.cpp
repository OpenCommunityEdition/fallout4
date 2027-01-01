#include "f4_common.h"


// @f4 0x142468690
// Scaleform::Render::Font::calcLowerUpperTop   render_font.cpp:44
namespace f4m_1424686a0 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Font.cpp, Font::calcLowerUpperTop
// src: PC_PDB_2019 0x1424686a0

extern const unsigned char DAT_142eea0d8[10];
extern const unsigned char DAT_142eea0e4[6];
extern const char DAT_142c4bb83[];
extern const char DAT_142eea0f0[];
extern const char DAT_142eea0f8[];
extern const char DAT_14302b3a0[];

namespace Scaleform {

typedef unsigned char UByte;
typedef unsigned short UInt16;
typedef short SInt16;

namespace Render {

template<class T>
struct RectData
{
    T x1, y1, x2, y2;
};

template<>
struct __declspec(align(16)) RectData<float>
{
    float x1, y1, x2, y2;
};

template<class T>
class Rect : public RectData<T>
{
public:
    Rect() { this->x1 = 0; this->y1 = 0; this->x2 = 0; this->y2 = 0; }
};
typedef Rect<float> RectF;

class GlyphCache;
}}
extern "C" void Render_GlyphCache_LogWarning(Scaleform::Render::GlyphCache* self, const char* fmt, ...);
namespace Scaleform { namespace Render {


class Font
{
public:
    enum FontFlags
    {
        FF_Italic = 0x0001,
        FF_Bold   = 0x0002
    };

    virtual ~Font();
    virtual const char* GetName() const = 0;
    virtual int GetGlyphIndex(UInt16 code) = 0;
    virtual float v03();
    virtual float v04();
    virtual float v05();
    virtual float v06();
    virtual RectF& GetGlyphBounds(unsigned glyphIndex, RectF* prect) const = 0;

    bool IsItalic() const { return (Flags & FF_Italic) != 0; }
    bool IsBold() const   { return (Flags & FF_Bold) != 0; }

    void calcLowerUpperTop(GlyphCache* log);

protected:
    UInt16 calcTopBound(UInt16 code);

    unsigned RefCount;
    unsigned pad0;
    float Ascent;
    float Descent;
    float Leading;
    unsigned Flags;
    SInt16 LowerCaseTop;
    SInt16 UpperCaseTop;
};

void Font::calcLowerUpperTop(GlyphCache* log)
{
    SInt16 lowerCaseTop = 0;
    SInt16 upperCaseTop = 0;
    if (LowerCaseTop == 0 && UpperCaseTop == 0)
    {
        UByte upperCaseCandidates[10];
        UByte lowerCaseCandidates[6];
        memcpy(upperCaseCandidates, DAT_142eea0d8, sizeof(upperCaseCandidates));
        memcpy(lowerCaseCandidates, DAT_142eea0e4, sizeof(lowerCaseCandidates));

        const UByte* p;
        for (p = upperCaseCandidates; *p; ++p)
        {
            upperCaseTop = calcTopBound(*p);
            if (upperCaseTop)
                break;
        }

        if (upperCaseTop)
        {
            for (p = lowerCaseCandidates; *p; ++p)
            {
                RectF bounds;
                int idx = GetGlyphIndex(*p);
                if (idx != -1)
                {
                    GetGlyphBounds(idx, &bounds);
                    lowerCaseTop = UInt16(-bounds.y1);
                }
                else
                    lowerCaseTop = 0;
                if (lowerCaseTop)
                    break;
            }
        }
    }
    if (lowerCaseTop && upperCaseTop)
    {
        LowerCaseTop = lowerCaseTop;
        UpperCaseTop = upperCaseTop;
    }
    else
    {
        if (log)
            Render_GlyphCache_LogWarning(log, DAT_14302b3a0,
                            GetName(),
                            IsBold() ? DAT_142eea0f8 : DAT_142c4bb83,
                            IsItalic() ? DAT_142eea0f0 : DAT_142c4bb83);
        LowerCaseTop = -1;
        UpperCaseTop = -1;
    }
}

}}
}   // namespace f4m_1424686a0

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
