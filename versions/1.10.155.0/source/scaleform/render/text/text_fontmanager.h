#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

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
    FontHandle(const Scaleform::Render::Text::FontHandle &);
    FontHandle(Scaleform::Render::Text::FontManagerBase *, Scaleform::Render::Font *, const char *, unsigned int);
    virtual ~FontHandle();
    Scaleform::Render::Font * GetFont() const;
    const char * GetFontName() const;
    unsigned int GetFontFlags() const;
    bool IsFauxBold() const;
    bool IsFauxItalic() const;
    bool IsFauxBoldItalic() const;
    unsigned int GetFauxFontStyle() const;
    unsigned int GetFontStyle() const;
    bool IsAutoFitDisabled() const;
    float GetFontScaleFactor() const;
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
        FontSearchPathInfo(int);
        int Indent;  // 0x0
        Scaleform::StringBuffer Info;  // 0x8
    };
    virtual Scaleform::Render::Text::FontHandle * CreateFontHandle(const char *, unsigned int, bool, Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo *) = 0;
    virtual Scaleform::Render::Text::FontHandle * GetEmptyFont() = 0;
    virtual void CleanCache() = 0;
    virtual ~FontManagerBase() {}
    Scaleform::Render::Text::FontHandle * CreateFontHandle(const char *, bool, bool, bool, bool, Scaleform::Render::Text::FontManagerBase::FontSearchPathInfo *);
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
