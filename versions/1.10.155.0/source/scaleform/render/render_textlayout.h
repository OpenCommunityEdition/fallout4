#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_arraystaticbuff.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_glyphparam.h"
#include "scaleform/render/render_types2d.h"

namespace Scaleform { class MemoryHeap; class RefCountImpl; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class Font; class Image; class TextLayout; }}

namespace Scaleform {

namespace Render {

class TextLayout : public Scaleform::RefCountBase<Scaleform::Render::TextLayout, 74> {
public:
    enum RecordType {
        Record_Char,
        Record_Color,
        Record_Background,
        Record_NewLine,
        Record_Font,
        Record_Selection,
        Record_Underline,
        Record_Cursor,
        Record_Image,
        Record_RefCntData,
    };
    enum CharFlags {
        Flag_Invisible = 1,
        Flag_FauxBold,
        Flag_FauxItalic = 4,
    };
    enum RecordSizes {
        Size_Char = 8,
        Size_Color = 8,
        Size_Background = 12,
        Size_Font = 16,
        Size_Line = 12,
        Size_Selection = 24,
        Size_Underline = 20,
        Size_Cursor = 24,
        Size_Image = 32,
        Size_RefCntData = 16,
    };
    struct CharRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short GlyphIndex;  // 0x2
        float Advance;  // 0x4
    };
    struct ColorRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short Filler;  // 0x2
        unsigned long mColor;  // 0x4
    };
    struct BackgroundRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short Filler;  // 0x2
        unsigned long BackgroundColor;  // 0x4
        unsigned long BorderColor;  // 0x8
    };
    struct FontRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short Filler;  // 0x2
        float mSize;  // 0x4
        Scaleform::Render::Font * pFont;  // 0x8
    };
    struct LineRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short Filler;  // 0x2
        float x;  // 0x4
        float y;  // 0x8
    };
    struct SelectionRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short Filler;  // 0x2
        unsigned long mColor;  // 0x4
        float x1;  // 0x8
        float y1;  // 0xc
        float x2;  // 0x10
        float y2;  // 0x14
    };
    struct UnderlineRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short Style;  // 0x2
        float x;  // 0x4
        float y;  // 0x8
        float Len;  // 0xc
        unsigned long mColor;  // 0x10
    };
    struct CursorRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short Filler;  // 0x2
        unsigned long mColor;  // 0x4
        float x1;  // 0x8
        float y1;  // 0xc
        float x2;  // 0x10
        float y2;  // 0x14
    };
    struct ImageRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        unsigned short Filler;  // 0x2
        Scaleform::Render::Image * pImage;  // 0x8
        float ScaleX;  // 0x10
        float ScaleY;  // 0x14
        float BaseLine;  // 0x18
        float Advance;  // 0x1c
    };
    struct RefCntDataRecord {
        unsigned char Tag;  // 0x0
        unsigned char Flags;  // 0x1
        Scaleform::RefCountImpl * pData;  // 0x8
    };
    union Record {
        union {
            Scaleform::Render::TextLayout::CharRecord mChar;  // 0x0
            Scaleform::Render::TextLayout::BackgroundRecord mBackground;  // 0x0
            Scaleform::Render::TextLayout::FontRecord mFont;  // 0x0
            Scaleform::Render::TextLayout::ColorRecord mColor;  // 0x0
            Scaleform::Render::TextLayout::LineRecord mLine;  // 0x0
            Scaleform::Render::TextLayout::SelectionRecord mSelection;  // 0x0
            Scaleform::Render::TextLayout::UnderlineRecord mUnderline;  // 0x0
            Scaleform::Render::TextLayout::CursorRecord mCursor;  // 0x0
            Scaleform::Render::TextLayout::ImageRecord mImage;  // 0x0
            Scaleform::Render::TextLayout::RefCntDataRecord mRefCntData;  // 0x0
        };
    };
    class Builder {
        Builder(const Scaleform::Render::TextLayout::Builder &);
    public:
        Builder(Scaleform::MemoryHeap *);
        void SetBounds(const Scaleform::Render::Rect<float> &);
        void SetClipBox(const Scaleform::Render::Rect<float> &);
        void SetParam(const Scaleform::Render::TextFieldParam &);
        void AddChar(unsigned int, float, bool, bool, bool);
        void AddText(const char *);
        void AddImage(Scaleform::Render::Image *, float, float, float, float);
        void AddSelection(const Scaleform::Render::Rect<float> &, unsigned long);
        void AddUnderline(float, float, float, Scaleform::Render::TextUnderlineStyle, unsigned long);
        void AddCursor(const Scaleform::Render::Rect<float> &, unsigned long);
        void AddRefCntData(Scaleform::RefCountImpl *);
        void ChangeColor(unsigned long);
        void SetBackground(unsigned long, unsigned long);
        void ChangeFont(Scaleform::Render::Font *, float);
        void SetNewLine(float, float);
    private:
        void operator=(const Scaleform::Render::TextLayout::Builder &);
        void recordData(const unsigned char *);
        Scaleform::Render::TextFieldParam Param;  // 0x0
        Scaleform::Render::Rect<float> Bounds;  // 0x40
        Scaleform::Render::Rect<float> ClipBox;  // 0x50
        Scaleform::ArrayStaticBuffPOD<unsigned char, 1024, 2> Data;  // 0x60
        Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Font *, 32, 2> Fonts;  // 0x480
        Scaleform::ArrayStaticBuffPOD<Scaleform::Render::Image *, 32, 2> Images;  // 0x5a0
        Scaleform::ArrayStaticBuffPOD<Scaleform::RefCountImpl *, 32, 2> RefCntData;  // 0x6c0
        Scaleform::Render::Font * LastFont;  // 0x7e0
        float LastScale;  // 0x7e8
    };
private:
    TextLayout(const Scaleform::Render::TextLayout &);
public:
    TextLayout(const Scaleform::Render::TextLayout::Builder &);
    TextLayout();
    virtual ~TextLayout();
    void Clear();
    void Create(const Scaleform::Render::TextLayout::Builder &);
    void SetBounds(const Scaleform::Render::Rect<float> &);
    void SetParam(const Scaleform::Render::TextFieldParam &);
    const Scaleform::Render::Rect<float> & GetBounds() const { return Bounds; }
    const Scaleform::Render::Rect<float> & GetClipBox() const { return ClipBox; }
    const Scaleform::Render::TextFieldParam & GetParam() const { return Param; }
    Scaleform::Render::TextLayout::RecordType GetRecordType(const Scaleform::Render::TextLayout::Record &arRecord) const {
        return static_cast<Scaleform::Render::TextLayout::RecordType>(arRecord.mChar.Tag);
    }
    unsigned __int64 ReadNext(unsigned __int64, Scaleform::Render::TextLayout::Record *) const;
private:
    void operator=(const Scaleform::Render::TextLayout &);
    Scaleform::Render::TextFieldParam Param;  // 0x10
    Scaleform::Render::Rect<float> Bounds;  // 0x50
    Scaleform::Render::Rect<float> ClipBox;  // 0x60
    Scaleform::ArrayLH_POD<unsigned char, 74, Scaleform::ArrayDefaultPolicy> Data;  // 0x70
    unsigned __int64 DataSize;  // 0x88
    Scaleform::Render::Font ** pFonts;  // 0x90
    unsigned __int64 FontCount;  // 0x98
    Scaleform::Render::Image ** pImages;  // 0xa0
    unsigned __int64 ImageCount;  // 0xa8
    Scaleform::RefCountImpl ** pRefCntData;  // 0xb0
    unsigned __int64 RefCntCount;  // 0xb8
};

}  // namespace Render

}  // namespace Scaleform
