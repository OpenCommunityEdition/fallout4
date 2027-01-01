#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_resourcehandle.h"
#include "scaleform/gfx/gfx_tags.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class DisplayObjectBase; class FontResource; class LoadProcess; class StaticTextRecord; class Stream; }}
namespace Scaleform { namespace Render { template <class T> class Point; }}

namespace Scaleform {

namespace GFx {

struct TextFieldDef : public Scaleform::GFx::CharacterDef {
    enum alignment {
        ALIGN_LEFT,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        ALIGN_JUSTIFY,
    };
    TextFieldDef();
    virtual ~TextFieldDef();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::TextField; }
    void SetWordWrap(bool abValue) {
        if (abValue)
            Flags |= Use_Bitmap;
        else
            Flags &= ~Use_Bitmap;
    }
    void ClearWordWrap();
    bool IsWordWrap() const { return Flags & 1; }
    void SetMultiline(bool abValue) {
        if (abValue)
            Flags |= Use_Gradient;
        else
            Flags &= ~Use_Gradient;
    }
    void ClearMultiline();
    bool IsMultiline() const { return (Flags >> 1) & 1; }
    void SetPassword(bool abValue) {
        if (abValue)
            Flags |= Use_SoundSample;
        else
            Flags &= ~Use_SoundSample;
    }
    void ClearPassword();
    bool IsPassword() const { return (Flags >> 2) & 1; }
    void SetReadOnly(bool abValue) {
        if (abValue)
            Flags |= 8;
        else
            Flags &= ~0x8;
    }
    void ClearReadOnly();
    bool IsReadOnly() const { return (Flags >> 3) & 1; }
    void SetAutoSize(bool abValue) {
        if (abValue)
            Flags |= 0x10;
        else
            Flags &= ~0x10;
    }
    void ClearAutoSize();
    bool IsAutoSize() const { return (Flags >> 4) & 1; }
    void SetSelectable(bool abValue) {
        if (abValue)
            Flags |= 0x20;
        else
            Flags &= ~0x20;
    }
    void ClearSelectable();
    bool IsSelectable() const { return (Flags >> 5) & 1; }
    void SetBorder(bool abValue) {
        if (abValue)
            Flags |= 0x40;
        else
            Flags &= ~0x40;
    }
    void ClearBorder();
    bool IsBorder() const { return (Flags >> 6) & 1; }
    void SetHtml(bool abValue) {
        if (abValue)
            Flags |= 0x80;
        else
            Flags &= ~0x80;
    }
    void ClearHtml();
    bool IsHtml() const { return (Flags >> 7) & 1; }
    void SetUseDeviceFont(bool abValue) {
        if (abValue)
            Flags |= 0x100;
        else
            Flags &= ~0x100;
    }
    void ClearUseDeviceFont();
    bool DoesUseDeviceFont() const { return (Flags >> 8) & 1; }
    void SetHasLayout(bool abValue) {
        if (abValue)
            Flags |= 0x200;
        else
            Flags &= ~0x200;
    }
    void ClearHasLayout();
    bool HasLayout() const { return (Flags >> 9) & 1; }
    void SetAAForReadability(bool abValue) {
        if (abValue)
            Flags |= 0x400;
        else
            Flags &= ~0x400;
    }
    void ClearAAForReadability();
    bool IsAAForReadability() const { return (Flags >> 10) & 1; }
    void SetEmptyTextDef(bool abValue) {
        if (abValue)
            Flags |= 0x800;
        else
            Flags &= ~0x800;
    }
    void ClearEmptyTextDef();
    bool IsEmptyTextDef() const { return (Flags >> 11) & 1; }
    void SetWasStatic(bool abValue) {
        if (abValue)
            Flags |= 0x1000;
        else
            Flags &= ~0x1000;
    }
    void ClearWasStatic();
    bool WasStatic() const { return (Flags >> 12) & 1; }
    void InitEmptyTextDef();
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
    virtual unsigned int GetResourceTypeCode() const { return 0x8300; }
    Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource> pFont;  // 0x20
    Scaleform::GFx::ResourceId FontId;  // 0x30
    Scaleform::StringLH FontClass;  // 0x38
    Scaleform::Render::Rect<float> TextRect;  // 0x40
    float TextHeight;  // 0x50
    Scaleform::Render::Color ColorV;  // 0x54
    int MaxLength;  // 0x58
    float LeftMargin;  // 0x5c
    float RightMargin;  // 0x60
    float Indent;  // 0x64
    float Leading;  // 0x68
    Scaleform::StringLH DefaultText;  // 0x70
    Scaleform::StringLH VariableName;  // 0x78
    unsigned short Flags;  // 0x80
    Scaleform::GFx::TextFieldDef::alignment Alignment;  // 0x84
};

class StaticTextRecord : public Scaleform::NewOverrideBase<258> {
public:
    class GlyphEntry {
    public:
        GlyphEntry(unsigned int gi = ~0u, float ga = 0) : GlyphIndex(gi), GlyphAdvance(ga) { }
        unsigned int GlyphIndex;  // 0x0
        float GlyphAdvance;  // 0x4
    };
    StaticTextRecord();
    void Read(Scaleform::GFx::Stream *, int, int, int);
    float GetCumulativeAdvance() const;
    Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord::GlyphEntry, 258, Scaleform::ArrayDefaultPolicy> Glyphs;  // 0x0
    Scaleform::GFx::ResourcePtr<Scaleform::GFx::FontResource> pFont;  // 0x18
    Scaleform::Render::Color ColorV;  // 0x28
    Scaleform::Render::Point<float> Offset;  // 0x2c
    float TextHeight;  // 0x34
    unsigned short FontId;  // 0x38
};

class StaticTextRecordList {
public:
    StaticTextRecordList() {}
    ~StaticTextRecordList() { Clear(); }
    void Clear();
    unsigned int GetSize() const { return static_cast<unsigned>(Records.GetSize()); }
    Scaleform::GFx::StaticTextRecord * AddRecord();
    Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord *, 258, Scaleform::ArrayDefaultPolicy> Records;  // 0x0
};

class StaticTextDef : public Scaleform::GFx::CharacterDef {
public:
    StaticTextDef();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const { return Scaleform::GFx::CharacterDef::StaticText; }
    void SetAAForReadability(bool abValue) {
        if (abValue)
            Flags |= Use_Bitmap;
        else
            Flags &= ~Use_Bitmap;
    }
    void ClearAAForReadability();
    bool IsAAForReadability() const { return Flags & 1; }
    void SetHasInstances(bool abValue) {
        if (abValue)
            Flags |= Use_Gradient;
        else
            Flags &= ~Use_Gradient;
    }
    void ClearHasInstances();
    bool HasInstances() const { return (Flags >> 1) & 1; }
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
    virtual Scaleform::Render::Rect<float> GetBoundsLocal(float) const { return TextRect; }
    virtual bool DefPointTestLocal(const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const;
    virtual unsigned int GetResourceTypeCode() const { return 0x8200; }
    Scaleform::Render::Rect<float> TextRect;  // 0x20
    Scaleform::Render::Matrix2x4<float> MatrixPriv;  // 0x30
    Scaleform::GFx::StaticTextRecordList TextRecords;  // 0x50
    unsigned char Flags;  // 0x68
};

}  // namespace GFx

}  // namespace Scaleform
