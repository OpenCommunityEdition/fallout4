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
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const;
    void SetWordWrap(bool);
    void ClearWordWrap();
    bool IsWordWrap() const;
    void SetMultiline(bool);
    void ClearMultiline();
    bool IsMultiline() const;
    void SetPassword(bool);
    void ClearPassword();
    bool IsPassword() const;
    void SetReadOnly(bool);
    void ClearReadOnly();
    bool IsReadOnly() const;
    void SetAutoSize(bool);
    void ClearAutoSize();
    bool IsAutoSize() const;
    void SetSelectable(bool);
    void ClearSelectable();
    bool IsSelectable() const;
    void SetBorder(bool);
    void ClearBorder();
    bool IsBorder() const;
    void SetHtml(bool);
    void ClearHtml();
    bool IsHtml() const;
    void SetUseDeviceFont(bool);
    void ClearUseDeviceFont();
    bool DoesUseDeviceFont() const;
    void SetHasLayout(bool);
    void ClearHasLayout();
    bool HasLayout() const;
    void SetAAForReadability(bool);
    void ClearAAForReadability();
    bool IsAAForReadability() const;
    void SetEmptyTextDef(bool);
    void ClearEmptyTextDef();
    bool IsEmptyTextDef() const;
    void SetWasStatic(bool);
    void ClearWasStatic();
    bool WasStatic() const;
    void InitEmptyTextDef();
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
    virtual unsigned int GetResourceTypeCode() const;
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
        GlyphEntry(unsigned int, float);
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
    StaticTextRecordList();
    ~StaticTextRecordList();
    void Clear();
    unsigned int GetSize() const;
    Scaleform::GFx::StaticTextRecord * AddRecord();
    Scaleform::ArrayLH<Scaleform::GFx::StaticTextRecord *, 258, Scaleform::ArrayDefaultPolicy> Records;  // 0x0
};

class StaticTextDef : public Scaleform::GFx::CharacterDef {
public:
    StaticTextDef();
    virtual Scaleform::GFx::CharacterDef::CharacterDefType GetType() const;
    void SetAAForReadability(bool);
    void ClearAAForReadability();
    bool IsAAForReadability() const;
    void SetHasInstances(bool);
    void ClearHasInstances();
    bool HasInstances() const;
    void Read(Scaleform::GFx::LoadProcess *, Scaleform::GFx::TagType);
    virtual Scaleform::Render::Rect<float> GetBoundsLocal(float) const;
    virtual bool DefPointTestLocal(const Scaleform::Render::Point<float> &, bool, const Scaleform::GFx::DisplayObjectBase *) const;
    virtual unsigned int GetResourceTypeCode() const;
    Scaleform::Render::Rect<float> TextRect;  // 0x20
    Scaleform::Render::Matrix2x4<float> MatrixPriv;  // 0x30
    Scaleform::GFx::StaticTextRecordList TextRecords;  // 0x50
    unsigned char Flags;  // 0x68
};

}  // namespace GFx

}  // namespace Scaleform
