#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_atomic.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_shapedatapacked.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class String; struct ArrayDefaultPolicy; template <class T, class U> class StringHash; template <class T, int U> struct AllocatorGH; }
namespace Scaleform { namespace Render { class Font; class FontCacheHandle; class FontCacheHandleManager; class FontProvider; class GlyphCache; class GlyphRaster; class GlyphShape; class ShapeDataInterface; struct TextureGlyph; template <class T> class Rect; }}

namespace Scaleform {

namespace Render {

class GlyphRaster : public Scaleform::RefCountBaseNTS<Scaleform::Render::GlyphRaster, 75> {
public:
    GlyphRaster() : Width(0), Height(0), OriginX(0), OriginY(0), HintedSize(0) {}
    Scaleform::ArrayLH_POD<unsigned char, 75, Scaleform::ArrayDefaultPolicy> Raster;  // 0x10
    unsigned int Width;  // 0x28
    unsigned int Height;  // 0x2c
    int OriginX;  // 0x30
    int OriginY;  // 0x34
    unsigned int HintedSize;  // 0x38
};

class GlyphShape : public Scaleform::Render::ShapeDataPacked<Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> > {
public:
    typedef Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> ContainerType;
    GlyphShape() : ShapeDataPacked<ContainerType>(&Data, 0, 1.0f), HintedSize(0) { }
    void Clear() { Data.Clear(); }
    virtual bool IsEmpty() const { return Data.GetSize() == 0; }
    void SetHintedSize(unsigned size) { HintedSize = size; }
    unsigned int GetHintedSize() const { return HintedSize; }
private:
    Scaleform::ArrayLH_POD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> Data;  // 0x60
    unsigned int HintedSize;  // 0x78
    Scaleform::Render::Rect<float> Bounds;  // 0x80
};

class FontCacheHandleRef {
    void releaseFont();
    void releaseFont_NoNotify();
public:
    FontCacheHandleRef() : pFontHandle(0) { }
    ~FontCacheHandleRef() { releaseFont(); }
private:
    Scaleform::AtomicPtr<Scaleform::Render::FontCacheHandleManager> pManager;  // 0x0
    Scaleform::Render::FontCacheHandle * volatile pFontHandle;  // 0x8
};

class Font : public Scaleform::RefCountBase<Scaleform::Render::Font, 75> {
public:
    enum NativeHintingRange {
        DontHint,
        HintCJK,
        HintAll,
    };
    enum FontFlags {
        FF_Italic = 1,
        FF_Bold,
        FF_BoldItalic,
        FF_Style_Mask = 3,
        FF_DeviceFont = 16,
        FF_NativeHinting = 32,
        FF_NotResolved = 64,
        FF_RasterOnly = 128,
        FF_CodePage_Mask = 768,
        FF_CodePage_Unicode = 0,
        FF_CodePage_Ansi = 256,
        FF_CodePage_ShiftJis = 512,
        FF_CreateFont_Mask = 771,
        FF_GlyphShapesStripped = 0x1000,
        FF_HasLayout = 0x2000,
        FF_WideCodes = 0x4000,
        FF_PixelAligned = 0x8000,
        FF_DistanceFieldAlpha = 0x10000,
    };
    struct NativeHintingType {
        Scaleform::String Typeface;  // 0x0
        Scaleform::Render::Font::NativeHintingRange RasterRange;  // 0x8
        Scaleform::Render::Font::NativeHintingRange VectorRange;  // 0xc
        unsigned int MaxRasterHintedSize;  // 0x10
        unsigned int MaxVectorHintedSize;  // 0x14
    };
    virtual const char * GetName() const = 0;
    virtual int GetGlyphIndex(unsigned short) = 0;
    virtual float GetAdvance(unsigned int) const = 0;
    virtual float GetKerningAdjustment(unsigned int, unsigned int) const = 0;
    virtual float GetGlyphWidth(unsigned int) const = 0;
    virtual float GetGlyphHeight(unsigned int) const = 0;
    virtual Scaleform::Render::Rect<float> & GetGlyphBounds(unsigned int, Scaleform::Render::Rect<float> *) const = 0;
    virtual bool IsHintedVectorGlyph(unsigned int, unsigned int) const { return false; }
    virtual bool IsHintedRasterGlyph(unsigned int, unsigned int) const { return false; }
    virtual const Scaleform::Render::TextureGlyph * GetTextureGlyph(unsigned int) const { return 0; }
    virtual void * GetTextureGlyphData() const { return 0; }
    virtual void SetTextureGlyphData(void *) {}
    virtual float GetTextureGlyphHeight() const { return 0.0f; }
    virtual const Scaleform::Render::ShapeDataInterface * GetPermanentGlyphShape(unsigned int) const = 0;
    virtual bool GetTemporaryGlyphShape(unsigned int, unsigned int, Scaleform::Render::GlyphShape *) { return false; }
    virtual bool GetGlyphRaster(unsigned int, unsigned int, Scaleform::Render::GlyphRaster *) { return false; }
    virtual int GetCharValue(unsigned int) const { return -1; }
    virtual unsigned int GetGlyphShapeCount() const { return 0; }
    virtual bool HasVectorOrRasterGlyphs() const { return true; }
    virtual Scaleform::String GetCharRanges() const { return Scaleform::String(""); }
    virtual float GetNominalGlyphWidth() const { return 512.0f; }
    virtual float GetNominalGlyphHeight() const { return 1024.0f; }
    Font(const Font &src) :
        Ascent(src.Ascent),
        Descent(src.Descent),
        Leading(src.Leading),
        Flags(src.Flags),
        LowerCaseTop(src.LowerCaseTop),
        UpperCaseTop(src.UpperCaseTop) {
    }
    Font(unsigned flags) : Ascent(0), Descent(0), Leading(0), Flags(flags), LowerCaseTop(0), UpperCaseTop(0) { }
    virtual ~Font() {}
    static bool IsMissingGlyph(unsigned glyphIndex) { return (UInt16)glyphIndex == 0xFFFF; }
    bool MatchSubstituteFont(Font *pfont) const { return MatchFont(pfont->GetName(), pfont->GetCreateFontFlags()); }
    bool HasTextureGlyphs() const { return GetTextureGlyphData() != 0; }
    float GetLeading() const { return Leading; }
    float GetDescent() const { return Descent; }
    float GetAscent() const { return Ascent; }
    unsigned int GetFontFlags() const { return Flags; }
    unsigned int GetFontStyleFlags() const { return Flags & 3; }
    unsigned int GetCreateFontFlags() const { return Flags & 0x303; }
    bool IsItalic() const { return Flags & 1; }
    bool IsBold() const { return ((Flags >> 1) & 1) != 0; }
    bool IsDeviceFont() const { return ((Flags >> 4) & 1) != 0; }
    bool HasNativeHinting() const { return ((Flags >> 5) & 1) != 0; }
    bool IsRasterOnly() const { return ((Flags >> 7) & 1) != 0; }
    Scaleform::Render::Font::FontFlags GetCodePage() const {
        return static_cast<Scaleform::Render::Font::FontFlags>(Flags & FF_CodePage_Mask);
    }
    bool AreUnicodeChars() const;
    bool GlyphShapesStripped() const { return (Flags >> 12) & 1; }
    bool HasLayout() const { return (Flags >> 13) & 1; }
    bool AreWideCodes() const { return (Flags >> 14) & 1; }
    bool IsPixelAligned() const { return (Flags >> 15) & 1; }
    bool IsResolved() const { return (~(Flags >> 6) & 1) != 0; }
    void SetNotResolvedFlag() { Flags |= 0x40; }
    static bool MatchFontFlags_Static(unsigned int auiValue, unsigned int auiValue2) {
        return ((((auiValue2 & 0x300) != 0 ? 768 : 0) | (auiValue2 & 0x10) | 3) & auiValue) == (auiValue2 & 0x313);
    }
    bool IsCJK(unsigned short) const;
    bool MatchFontFlags(unsigned int auiValue) const {
        return ((((auiValue & 0x300) != 0 ? 768 : 0) | (auiValue & 0x10) | 3) & Flags) == (auiValue & 0x313);
    }
    bool MatchFont(const char *apString, unsigned int auiValue) const {
        return ((((auiValue & 0x300) != 0 ? 768 : 0) | (auiValue & 0x10) | 3) & Flags) == (auiValue & 0x313) &&
            Scaleform::String::CompareNoCase(GetName(), apString) == 0;
    }
    UInt16 GetLowerCaseTop(GlyphCache *pcache) {
        if (!LowerCaseTop)
            calcLowerUpperTop(pcache);
        return LowerCaseTop > 0 ? LowerCaseTop : 0;
    }
    UInt16 GetUpperCaseTop(GlyphCache *pcache) {
        if (!UpperCaseTop)
            calcLowerUpperTop(pcache);
        return UpperCaseTop > 0 ? UpperCaseTop : 0;
    }
protected:
    unsigned short calcTopBound(unsigned short);
    void calcLowerUpperTop(Scaleform::Render::GlyphCache *);
    void SetFontMetrics(float afValue, float afValue2, float afValue3) {
        Leading = afValue;
        Ascent = afValue2;
        Descent = afValue3;
    }
    void SetItalic(bool abValue) {
        if (abValue)
            Flags |= FF_Italic;
        else
            Flags &= ~FF_Italic;
    }
    void SetBold(bool abValue) {
        if (abValue)
            Flags |= FF_Bold;
        else
            Flags &= ~FF_Bold;
    }
    void SetCodePage(Scaleform::Render::Font::FontFlags aeFontFlags) {
        Flags &= ~FF_CodePage_Mask;
        Flags |= aeFontFlags & 0x300;
    }
    void SetGlyphShapesStripped() { Flags |= 0x1000; }
    void SetHasLayout(bool abValue) {
        if (abValue)
            Flags |= FF_HasLayout;
        else
            Flags &= ~FF_HasLayout;
    }
    void SetWideCodes(bool abValue) {
        if (abValue)
            Flags |= FF_WideCodes;
        else
            Flags &= ~FF_WideCodes;
    }
    void SetPixelAligned(bool abValue) {
        if (abValue)
            Flags |= FF_PixelAligned;
        else
            Flags &= ~FF_PixelAligned;
    }
    float Ascent;  // 0x10
    float Descent;  // 0x14
    float Leading;  // 0x18
    unsigned int Flags;  // 0x1c
    short LowerCaseTop;  // 0x20
    short UpperCaseTop;  // 0x22
    Scaleform::Render::FontCacheHandleRef hRef;  // 0x28
};

class FontProvider : public Scaleform::RefCountBase<Scaleform::Render::FontProvider, 75> {
public:
    virtual Scaleform::Render::Font * CreateFontA(const char *, unsigned int) = 0;
    virtual void LoadFontNames(Scaleform::StringHash<Scaleform::String, Scaleform::AllocatorGH<Scaleform::String, 2> > &) = 0;
    virtual ~FontProvider();
};

}  // namespace Render

}  // namespace Scaleform
