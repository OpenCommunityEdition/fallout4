#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_font.h"

namespace Scaleform { namespace Render { class Font; }}
namespace Scaleform { namespace Render { namespace Text { class FontHandle; class FontManagerBase; }}}

namespace Scaleform {

namespace Render {

namespace Text {

class FontHandle : public Scaleform::RefCountBase<Scaleform::Render::Text::FontHandle, 74> {
public:
    enum FontFlags {
        FF_Italic = 1,
        FF_Bold,
        FF_BoldItalic,
        FF_Style_Mask = 3,
        FF_NoAutoFit = 32,
    };
    FontHandle(const FontHandle &other) :
        pFontManager(other.pFontManager),
        OverridenFontFlags(other.OverridenFontFlags),
        FontName(other.FontName),
        FontScaleFactor(other.FontScaleFactor),
        pFont(other.pFont) {
    }
    FontHandle(Scaleform::Render::Text::FontManagerBase *, Scaleform::Render::Font *, const char *, unsigned int);
    virtual ~FontHandle() {}
    Font *GetFont() const { return pFont; }
    const char *GetFontName() const { return FontName.IsEmpty() ? pFont->GetName() : FontName.ToCStr(); }
    unsigned GetFontFlags() const { return pFont->GetFontFlags() | OverridenFontFlags; }
    bool IsFauxBold() const { return (OverridenFontFlags & FF_Bold) != 0; }
    bool IsFauxItalic() const { return (OverridenFontFlags & FF_Italic) != 0; }
    bool IsFauxBoldItalic() const { return (OverridenFontFlags & FF_BoldItalic) == FF_BoldItalic; }
    unsigned GetFauxFontStyle() const { return OverridenFontFlags & FF_Style_Mask; }
    unsigned GetFontStyle() const { return GetFontFlags() & FF_Style_Mask; }
    bool IsAutoFitDisabled() const { return (OverridenFontFlags & FF_NoAutoFit) != 0; }
    float GetFontScaleFactor() const { return FontScaleFactor; }
    bool operator==(const Scaleform::Render::Text::FontHandle &) const;
protected:
    Scaleform::Render::Text::FontManagerBase * pFontManager;  // 0x10
    unsigned int OverridenFontFlags;  // 0x18
    Scaleform::StringLH FontName;  // 0x20
    float FontScaleFactor;  // 0x28
    Scaleform::Ptr<Scaleform::Render::Font> pFont;  // 0x30
};

class FontManagerBase : public Scaleform::RefCountBase<Scaleform::Render::Text::FontManagerBase, 74> {
public:
    struct FontSearchPathInfo {
        FontSearchPathInfo(int indent = 0) : Indent(indent), Info(Memory::GetGlobalHeap()) { }
        int Indent;  // 0x0
        Scaleform::StringBuffer Info;  // 0x8
    };
    virtual Scaleform::Render::Text::FontHandle * CreateFontHandle(const char *, unsigned int, bool, Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo *) = 0;
    virtual Scaleform::Render::Text::FontHandle * GetEmptyFont() = 0;
    virtual void CleanCache() = 0;
    virtual ~FontManagerBase() {}
    FontHandle *CreateFontHandle(const char *pfontName, bool bold, bool italic, bool device, bool allowListOnly, FontSearchPathInfo *psearchInfo = 0) {
        return CreateFontHandle(pfontName, (bold ? Font::FF_Bold : 0) | (italic ? Font::FF_Italic : 0) | (device ? Font::FF_DeviceFont : 0),
                                allowListOnly, psearchInfo);
    }
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
