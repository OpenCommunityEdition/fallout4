#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_image.h"
#include "scaleform/render/render_matrix2x4.h"
#include "scaleform/render/text/text_fontmanager.h"

namespace Scaleform { class MemoryHeap; class String; template <class T, class U> class HashsetCachedEntry; }
namespace Scaleform { namespace Render { class Color; class Image; }}
namespace Scaleform { namespace Render { namespace Text { class Allocator; class FontHandle; class Paragraph; class ParagraphFormat; class TextFormat; struct HTMLImageTagDesc; struct ImageDesc; }}}

namespace Scaleform {

namespace Render {

namespace Text {

// Text is measured in twips, 1/20 of a pixel.
template <class T>
T FixpToPixels(T v) { return v / 20; }
template <class T>
T PixelsToFixp(T v) { return v * 20; }

template <>
inline float FixpToPixels<float>(float v) { return v * 0.05f; }
template <>
inline float PixelsToFixp<float>(float v) { return v * 20.0f; }

struct ImageDesc : public Scaleform::RefCountBaseNTS<Scaleform::Render::Text::ImageDesc, 74> {
    typedef Scaleform::Render::Matrix2x4<float> MatrixType;
    ImageDesc() : BaseLineX(0), BaseLineY(0), ScreenWidth(0), ScreenHeight(0) { }
    float GetScreenWidth() const { return ScreenWidth; }
    float GetScreenHeight() const { return ScreenHeight; }
    float GetBaseLineX() const { return BaseLineX; }
    float GetBaseLineY() const { return BaseLineY; }
    float GetXScale() const { return Matrix.GetXScale(); }
    float GetYScale() const { return Matrix.GetYScale(); }
    Scaleform::Ptr<Scaleform::Render::Image> pImage;  // 0x10
    float BaseLineX;  // 0x18
    float BaseLineY;  // 0x1c
    float ScreenWidth;  // 0x20
    float ScreenHeight;  // 0x24
    Scaleform::Render::Matrix2x4<float> Matrix;  // 0x30
};

struct HTMLImageTagDesc : public Scaleform::Render::Text::ImageDesc {
    enum {
        Align_BaseLine,
        Align_Right,
        Align_Left,
    };

    HTMLImageTagDesc() : VSpace(0), HSpace(0), ParaId(~0u), Alignment(Align_BaseLine) { }
    unsigned __int64 GetHash() const;
    bool operator==(const Scaleform::Render::Text::HTMLImageTagDesc &) const;
    Scaleform::StringLH Url;  // 0x50
    Scaleform::StringLH Id;  // 0x58
    int VSpace;  // 0x60
    int HSpace;  // 0x64
    unsigned int ParaId;  // 0x68
    unsigned char Alignment;  // 0x6c
};

class TextFormat : public Scaleform::NewOverrideBase<74> {
public:
    struct HashFunctor {
        static unsigned __int64 CalcHash(const Scaleform::Render::Text::TextFormat &);
        unsigned __int64 operator()(const TextFormat *data) const { return CalcHash(*data); }
        unsigned __int64 operator()(const TextFormat &data) const { return CalcHash(data); }
    };
    TextFormat(const Scaleform::Render::Text::TextFormat &, Scaleform::Render::Text::Allocator *);
    TextFormat(Scaleform::Render::Text::Allocator *);
    TextFormat(Scaleform::MemoryHeap *);
    ~TextFormat();
    void AddRef() const { ++RefCount; }
    void Release() const {
        if (--RefCount == 0)
            delete this;
    }
    unsigned GetRefCount() const { return RefCount; }
    MemoryHeap *GetHeap() const { return FontList.GetHeap(); }
    Allocator *GetAllocator() const { return pAllocator; }
    void SetBold(bool bold = true) {
        if (bold)
            FormatFlags |= Format_Bold;
        else
            FormatFlags &= ~Format_Bold;
        PresentMask |= PresentMask_Bold;
    }
    void ClearBold() {
        FormatFlags &= ~Format_Bold;
        PresentMask &= ~PresentMask_Bold;
    }
    bool IsBold() const { return (FormatFlags & Format_Bold) != 0; }
    void SetItalic(bool italic = true) {
        if (italic)
            FormatFlags |= Format_Italic;
        else
            FormatFlags &= ~Format_Italic;
        PresentMask |= PresentMask_Italic;
    }
    void ClearItalic() {
        FormatFlags &= ~Format_Italic;
        PresentMask &= ~PresentMask_Italic;
    }
    bool IsItalic() const { return (FormatFlags & Format_Italic) != 0; }
    void SetUnderline(bool underline = true) {
        if (underline)
            FormatFlags |= Format_Underline;
        else
            FormatFlags &= ~Format_Underline;
        PresentMask |= PresentMask_Underline;
    }
    void ClearUnderline() {
        FormatFlags &= ~Format_Underline;
        PresentMask &= ~PresentMask_Underline;
    }
    bool IsUnderline() const { return (FormatFlags & Format_Underline) != 0; }
    void SetKerning(bool kerning = true) {
        if (kerning)
            FormatFlags |= Format_Kerning;
        else
            FormatFlags &= ~Format_Kerning;
        PresentMask |= PresentMask_Kerning;
    }
    void ClearKerning() {
        FormatFlags &= ~Format_Kerning;
        PresentMask &= ~PresentMask_Kerning;
    }
    bool IsKerning() const { return (FormatFlags & Format_Kerning) != 0; }
    void SetColor(const Color &color) {
        ColorV = color.Raw;
        PresentMask |= PresentMask_Color;
    }
    Color GetColor() const { return Color(ColorV); }
    void SetColor32(unsigned long color) {
        ColorV &= 0xFF000000;
        ColorV |= color & 0xFFFFFF;
        PresentMask |= PresentMask_Color;
    }
    unsigned long GetColor32() const { return ColorV; }
    void ClearColor() {
        ColorV = 0xFF000000;
        PresentMask &= ~PresentMask_Color;
    }
    void SetAlpha(UByte alpha) {
        ColorV = (ColorV & 0xFFFFFF) | ((unsigned long)alpha << 24);
        PresentMask |= PresentMask_Alpha;
    }
    UByte GetAlpha() const { return (UByte)(ColorV >> 24); }
    void ClearAlpha() {
        ColorV |= 0xFF000000;
        PresentMask &= ~PresentMask_Alpha;
    }
    void SetLetterSpacing(float spacing) {
        LetterSpacing = (SInt16)PixelsToFixp(spacing);
        PresentMask |= PresentMask_LetterSpacing;
    }
    float GetLetterSpacing() const { return FixpToPixels(LetterSpacing); }
    void SetLetterSpacingInFixp(int spacing) {
        LetterSpacing = (SInt16)spacing;
        PresentMask |= PresentMask_LetterSpacing;
    }
    SInt16 GetLetterSpacingInFixp() const { return LetterSpacing; }
    void ClearLetterSpacing() {
        LetterSpacing = 0;
        PresentMask &= ~PresentMask_LetterSpacing;
    }
    void SetFontSizeInFixp(unsigned fontSize) {
        FontSize = (UInt16)(fontSize <= 65536 ? fontSize : 65535);
        PresentMask |= PresentMask_FontSize;
    }
    unsigned GetFontSizeInFixp() const { return FontSize; }
    void SetFontSize(float fontSize) {
        if (fontSize < 65536.0f / 20) {
            FontSize = (UInt16)(unsigned)PixelsToFixp(fontSize);
            PresentMask |= PresentMask_FontSize;
        } else {
            FontSize = 65535;
            PresentMask |= PresentMask_FontSize;
        }
    }
    float GetFontSize() const { return FixpToPixels((float)FontSize); }
    float GetFontSize(float) const;
    void ClearFontSize() {
        FontSize = 0;
        PresentMask &= ~PresentMask_FontSize;
    }
    void SetFontName(const wchar_t *, unsigned __int64);
    void SetFontName(const char *, unsigned __int64);
    void SetFontName(const Scaleform::String &);
    void SetFontList(const wchar_t *, unsigned __int64);
    void SetFontList(const char *, unsigned __int64);
    void SetFontList(const Scaleform::String &);
    const String &GetFontList() const { return FontList; }
    void ClearFontList() { PresentMask &= ~(PresentMask_FontList | PresentMask_SingleFontName); }
    void SetFontHandle(FontHandle *phandle) {
        pFontHandle = phandle;
        PresentMask |= PresentMask_FontHandle;
    }
    FontHandle *GetFontHandle() const { return IsFontHandleSet() ? pFontHandle : 0; }
    void ClearFontHandle() {
        pFontHandle = 0;
        PresentMask &= ~PresentMask_FontHandle;
    }
    void SetImageDesc(HTMLImageTagDesc *pimage) {
        pImageDesc = pimage;
        PresentMask |= PresentMask_ImageDesc;
    }
    HTMLImageTagDesc *GetImageDesc() const { return IsImageDescSet() ? pImageDesc : 0; }
    void ClearImageDesc() {
        pImageDesc = 0;
        PresentMask &= ~PresentMask_ImageDesc;
    }
    void SetUrl(const Scaleform::String &);
    void SetUrl(const wchar_t *, unsigned __int64);
    void SetUrl(const char *, unsigned __int64);
    const String &GetUrl() const { return Url; }
    const char *GetUrlCStr() const { return Url.ToCStr(); }
    void ClearUrl() {
        Url.Clear();
        PresentMask &= ~PresentMask_Url;
    }
    bool IsBoldSet() const { return (PresentMask & PresentMask_Bold) != 0; }
    bool IsItalicSet() const { return (PresentMask & PresentMask_Italic) != 0; }
    bool IsUnderlineSet() const { return (PresentMask & PresentMask_Underline) != 0; }
    bool IsKerningSet() const { return (PresentMask & PresentMask_Kerning) != 0; }
    bool IsFontSizeSet() const { return (PresentMask & PresentMask_FontSize) != 0; }
    bool IsFontListSet() const { return (PresentMask & PresentMask_FontList) != 0; }
    bool IsSingleFontNameSet() const { return (PresentMask & PresentMask_SingleFontName) != 0; }
    bool IsFontHandleSet() const { return (PresentMask & PresentMask_FontHandle) != 0; }
    bool IsImageDescSet() const { return (PresentMask & PresentMask_ImageDesc) != 0; }
    bool IsColorSet() const { return (PresentMask & PresentMask_Color) != 0; }
    bool IsAlphaSet() const { return (PresentMask & PresentMask_Alpha) != 0; }
    bool IsLetterSpacingSet() const { return (PresentMask & PresentMask_LetterSpacing) != 0; }
    bool IsUrlSet() const { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() > 0; }
    bool IsUrlCleared() const { return (PresentMask & PresentMask_Url) != 0 && Url.GetLength() == 0; }
    Scaleform::Render::Text::TextFormat Merge(const Scaleform::Render::Text::TextFormat &) const;
    Scaleform::Render::Text::TextFormat Intersection(const Scaleform::Render::Text::TextFormat &) const;
    bool operator==(const Scaleform::Render::Text::TextFormat &) const;
    bool IsFontSame(const Scaleform::Render::Text::TextFormat &) const;
    bool IsHTMLFontTagSame(const Scaleform::Render::Text::TextFormat &) const;
    void InitByDefaultValues();
private:
enum {
    Format_Bold = 1,
    Format_Italic = 2,
    Format_Underline = 4,
    Format_Kerning = 8,
};
enum {
    PresentMask_Color = 1,
    PresentMask_LetterSpacing = 2,
    PresentMask_FontList = 4,
    PresentMask_FontSize = 8,
    PresentMask_Bold = 0x10,
    PresentMask_Italic = 0x20,
    PresentMask_Underline = 0x40,
    PresentMask_Kerning = 0x80,
    PresentMask_Url = 0x100,
    PresentMask_ImageDesc = 0x200,
    PresentMask_Alpha = 0x400,
    PresentMask_FontHandle = 0x800,
    PresentMask_SingleFontName = 0x1000,
};

    Scaleform::Render::Text::Allocator * pAllocator;  // 0x0
    mutable unsigned int RefCount;
protected:
    Scaleform::StringDH FontList;  // 0x10
    Scaleform::StringDH Url;  // 0x20
    Scaleform::Ptr<Scaleform::Render::Text::HTMLImageTagDesc> pImageDesc;  // 0x30
    Scaleform::Ptr<Scaleform::Render::Text::FontHandle> pFontHandle;  // 0x38
    unsigned long ColorV;  // 0x40
    short LetterSpacing;  // 0x44
    unsigned short FontSize;  // 0x46
    unsigned char FormatFlags;  // 0x48
    unsigned short PresentMask;  // 0x4a
};

class ParagraphFormat : public Scaleform::NewOverrideBase<74> {
public:
    enum DisplayType {
        Display_Inline,
        Display_Block,
        Display_None,
    };
    struct HashFunctor {
        static unsigned __int64 CalcHash(const Scaleform::Render::Text::ParagraphFormat &);
        unsigned __int64 operator()(const ParagraphFormat *data) const { return CalcHash(*data); }
        unsigned __int64 operator()(const ParagraphFormat &data) const { return CalcHash(data); }
    };
    enum AlignType {
        Align_Left,
        Align_Right,
        Align_Justify,
        Align_Center,
    };
    ParagraphFormat(const ParagraphFormat &src, Allocator *pallocator = 0) :
        pAllocator(pallocator),
        RefCount(1),
        pTabStops(0),
        BlockIndent(src.BlockIndent),
        Indent(src.Indent),
        Leading(src.Leading),
        LeftMargin(src.LeftMargin),
        RightMargin(src.RightMargin),
        PresentMask(src.PresentMask) {
        CopyTabStops(src.pTabStops);
    }
    ParagraphFormat() :
        pAllocator(0),
        RefCount(1),
        pTabStops(0),
        BlockIndent(0),
        Indent(0),
        Leading(0),
        LeftMargin(0),
        RightMargin(0),
        PresentMask(0) {
    }
    ~ParagraphFormat();
    void AddRef() const { ++RefCount; }
    void Release() const {
        if (--RefCount == 0)
            delete this;
    }
    unsigned GetRefCount() const { return RefCount; }
    Allocator *GetAllocator() const { return pAllocator; }
    void SetAlignment(Scaleform::Render::Text::ParagraphFormat::AlignType aeAlignType) {
        PresentMask &= ~Mask_Align;
        PresentMask |= ((aeAlignType & 3) << Shift_Align) | PresentMask_Alignment;
    }
    void ClearAlignment() { PresentMask &= ~(Mask_Align | PresentMask_Alignment); }
    bool IsAlignmentSet() const { return (PresentMask & PresentMask_Alignment) != 0; }
    bool IsLeftAlignment() const { return IsAlignmentSet() && (PresentMask & Mask_Align) == (Align_Left << Shift_Align); }
    bool IsRightAlignment() const { return IsAlignmentSet() && (PresentMask & Mask_Align) == (Align_Right << Shift_Align); }
    bool IsCenterAlignment() const { return IsAlignmentSet() && (PresentMask & Mask_Align) == (Align_Center << Shift_Align); }
    bool IsJustifyAlignment() const { return IsAlignmentSet() && (PresentMask & Mask_Align) == (Align_Justify << Shift_Align); }
    AlignType GetAlignment() const { return (AlignType)((PresentMask & Mask_Align) >> Shift_Align); }
    void SetBullet(bool bullet = true) {
        if (bullet)
            PresentMask |= Mask_Bullet;
        else
            PresentMask &= ~Mask_Bullet;
        PresentMask |= PresentMask_Bullet;
    }
    void ClearBullet() { PresentMask &= ~(Mask_Bullet | PresentMask_Bullet); }
    bool IsBulletSet() const { return (PresentMask & PresentMask_Bullet) != 0; }
    bool IsBullet() const { return IsBulletSet() && (PresentMask & Mask_Bullet) != 0; }
    void SetBlockIndent(unsigned indent) {
        BlockIndent = (UInt16)indent;
        PresentMask |= PresentMask_BlockIndent;
    }
    unsigned GetBlockIndent() const { return BlockIndent; }
    void ClearBlockIndent() {
        BlockIndent = 0;
        PresentMask &= ~PresentMask_BlockIndent;
    }
    bool IsBlockIndentSet() const { return (PresentMask & PresentMask_BlockIndent) != 0; }
    void SetIndent(int indent) {
        Indent = (SInt16)indent;
        PresentMask |= PresentMask_Indent;
    }
    int GetIndent() const { return Indent; }
    void ClearIndent() {
        Indent = 0;
        PresentMask &= ~PresentMask_Indent;
    }
    bool IsIndentSet() const { return (PresentMask & PresentMask_Indent) != 0; }
    void SetLeading(int leading) {
        Leading = (SInt16)leading;
        PresentMask |= PresentMask_Leading;
    }
    int GetLeading() const { return Leading; }
    void ClearLeading() {
        Leading = 0;
        PresentMask &= ~PresentMask_Leading;
    }
    bool IsLeadingSet() const { return (PresentMask & PresentMask_Leading) != 0; }
    void SetLeftMargin(unsigned margin) {
        LeftMargin = (UInt16)margin;
        PresentMask |= PresentMask_LeftMargin;
    }
    unsigned GetLeftMargin() const { return LeftMargin; }
    void ClearLeftMargin() {
        LeftMargin = 0;
        PresentMask &= ~PresentMask_LeftMargin;
    }
    bool IsLeftMarginSet() const { return (PresentMask & PresentMask_LeftMargin) != 0; }
    void SetRightMargin(unsigned margin) {
        RightMargin = (UInt16)margin;
        PresentMask |= PresentMask_RightMargin;
    }
    unsigned GetRightMargin() const { return RightMargin; }
    void ClearRightMargin() {
        RightMargin = 0;
        PresentMask &= ~PresentMask_RightMargin;
    }
    bool IsRightMarginSet() const { return (PresentMask & PresentMask_RightMargin) != 0; }
    void SetTabStops(const unsigned int *);
    void SetTabStops(unsigned int, ...);
    const unsigned *GetTabStops() const { return pTabStops; }
    const unsigned int * GetTabStops(unsigned int *) const;
    void SetTabStopsNum(unsigned num) {
        AllocTabStops(num);
        PresentMask |= PresentMask_TabStops;
    }
    void SetTabStopsElement(unsigned int, unsigned int);
    void ClearTabStops() {
        FreeTabStops();
        PresentMask &= ~PresentMask_TabStops;
    }
    bool IsTabStopsSet() const { return (PresentMask & PresentMask_TabStops) != 0; }
    void SetDisplay(DisplayType display) {
        PresentMask &= ~Mask_Display;
        PresentMask |= ((display & 3) << Shift_Display) | PresentMask_Display;
    }
    void ClearDisplay() { PresentMask &= ~(Mask_Display | PresentMask_Display); }
    bool IsDisplaySet() const { return (PresentMask & PresentMask_Display) != 0; }
    DisplayType GetDisplay() const { return (DisplayType)((PresentMask & Mask_Display) >> Shift_Display); }
    Scaleform::Render::Text::ParagraphFormat Merge(const Scaleform::Render::Text::ParagraphFormat &) const;
    Scaleform::Render::Text::ParagraphFormat Intersection(const Scaleform::Render::Text::ParagraphFormat &) const;
    Scaleform::Render::Text::ParagraphFormat & operator=(const Scaleform::Render::Text::ParagraphFormat &);
    bool operator==(const Scaleform::Render::Text::ParagraphFormat &) const;
    void InitByDefaultValues();
protected:
    void AllocTabStops(unsigned int);
    void FreeTabStops() {
        Memory::Free(pTabStops);
        pTabStops = 0;
    }
    bool TabStopsEqual(const unsigned int *) const;
    void CopyTabStops(const unsigned int *);
private:
enum {
    PresentMask_Alignment = 1,
    PresentMask_BlockIndent = 2,
    PresentMask_Indent = 4,
    PresentMask_Leading = 8,
    PresentMask_LeftMargin = 0x10,
    PresentMask_RightMargin = 0x20,
    PresentMask_TabStops = 0x40,
    PresentMask_Bullet = 0x80,
    PresentMask_Display = 0x100,
    Mask_Align = 0x600,
    Shift_Align = 9,
    Mask_Display = 0x1800,
    Shift_Display = 11,
    Mask_Bullet = 0x8000,
};

    Scaleform::Render::Text::Allocator * pAllocator;  // 0x0
    mutable unsigned int RefCount;
protected:
    unsigned int * pTabStops;  // 0x10
    unsigned short BlockIndent;  // 0x18
    short Indent;  // 0x1a
    short Leading;  // 0x1c
    unsigned short LeftMargin;  // 0x1e
    unsigned short RightMargin;  // 0x20
    unsigned short PresentMask;  // 0x22
};

class Allocator : public Scaleform::RefCountBaseNTS<Scaleform::Render::Text::Allocator, 74> {
public:
    enum FlagsEnum {
        Flags_Global = 1,
    };
    struct TextFormatVisitor {
        virtual ~TextFormatVisitor() { }
        virtual bool Visit(const Scaleform::Render::Text::TextFormat &) = 0;
    };
    typedef Scaleform::HashSetLH<Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::TextFormat::HashFunctor, Scaleform::Render::Text::TextFormat::HashFunctor, 74, Scaleform::HashsetCachedEntry<Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::TextFormat::HashFunctor> > TextFormatStorageType;
    typedef Scaleform::HashSetLH<Scaleform::Render::Text::ParagraphFormat *, Scaleform::Render::Text::ParagraphFormat::HashFunctor, Scaleform::Render::Text::ParagraphFormat::HashFunctor, 74, Scaleform::HashsetCachedEntry<Scaleform::Render::Text::ParagraphFormat *, Scaleform::Render::Text::ParagraphFormat::HashFunctor> > ParagraphFormatStorageType;
enum {
    InitialFormatCacheCap = 100,
    FormatCacheCapacityDelta = 10,
};

    void Remove(Scaleform::Render::Text::ParagraphFormat *);
    void Remove(Scaleform::Render::Text::TextFormat *);
    Allocator *_GetThis() { return this; }
public:
    Allocator(MemoryHeap *pheap, UByte flags = 0) :
        TextFormatStorageCap(InitialFormatCacheCap),
        ParagraphFormatStorageCap(InitialFormatCacheCap),
        NewParagraphId(1),
        pHeap(pheap),
        EntryTextFormat(pheap),
        Flags(flags) {
    }
    virtual ~Allocator() { }
    MemoryHeap *GetHeap() const { return pHeap; }
    wchar_t *AllocText(UPInt length) { return (wchar_t *)pHeap->Alloc(length * sizeof(wchar_t)); }
    wchar_t *ReallocText(wchar_t *ptext, UPInt, UPInt newLength) {
        if (!ptext)
            return AllocText(newLength);
        return (wchar_t *)Memory::Realloc(ptext, newLength * sizeof(wchar_t));
    }
    void FreeText(wchar_t *ptext) { Memory::Free(ptext); }
    void *AllocRaw(UPInt size) { return pHeap->Alloc(size); }
    void FreeRaw(void *p) { Memory::Free(p); }
    Scaleform::Render::Text::TextFormat * AllocateTextFormat(const Scaleform::Render::Text::TextFormat &);
    TextFormat *AllocateDefaultTextFormat() { return AllocateTextFormat(EntryTextFormat); }
    Scaleform::Render::Text::ParagraphFormat * AllocateParagraphFormat(const Scaleform::Render::Text::ParagraphFormat &);
    bool FlushTextFormatCache(bool);
    bool FlushParagraphFormatCache(bool);
    void VisitTextFormatCache(Scaleform::Render::Text::Allocator::TextFormatVisitor &);
    Scaleform::Render::Text::Paragraph * AllocateParagraph(const Scaleform::Render::Text::Paragraph &);
    Scaleform::Render::Text::Paragraph * AllocateParagraph();
    unsigned long AllocateParagraphId() { return NewParagraphId++; }
    unsigned long GetNextParagraphId() { return NewParagraphId; }
protected:
    Scaleform::HashSetLH<Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::TextFormat::HashFunctor, Scaleform::Render::Text::TextFormat::HashFunctor, 74, Scaleform::HashsetCachedEntry<Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::TextFormat::HashFunctor> > TextFormatStorage;  // 0x10
    Scaleform::HashSetLH<Scaleform::Render::Text::ParagraphFormat *, Scaleform::Render::Text::ParagraphFormat::HashFunctor, Scaleform::Render::Text::ParagraphFormat::HashFunctor, 74, Scaleform::HashsetCachedEntry<Scaleform::Render::Text::ParagraphFormat *, Scaleform::Render::Text::ParagraphFormat::HashFunctor> > ParagraphFormatStorage;  // 0x18
    unsigned int TextFormatStorageCap;  // 0x20
    unsigned int ParagraphFormatStorageCap;  // 0x24
    unsigned long NewParagraphId;  // 0x28
    Scaleform::MemoryHeap * pHeap;  // 0x30
    Scaleform::Render::Text::TextFormat EntryTextFormat;  // 0x38
    unsigned char Flags;  // 0x88
};

// A value that is valid as long as the format counter of the document is the same.
template <class T>
struct CachedPrimValue {
    CachedPrimValue() : FormatCounter(0) { }
    CachedPrimValue(T v) : Value(v), FormatCounter(0) { }
    CachedPrimValue(T v, UInt16 formatCounter) : Value(v), FormatCounter(formatCounter) { }

    void SetValue(T v, UInt16 formatCounter) {
        Value = v;
        FormatCounter = formatCounter;
    }
    operator T() const { return Value; }
    bool IsValid(UInt16 formatCounter) { return FormatCounter == formatCounter; }

    T Value;
    UInt16 FormatCounter;
};

template <class T>
struct CachedValue {
    CachedValue() : FormatCounter(0) { }
    CachedValue(const T &v) : Value(v), FormatCounter(0) { }
    CachedValue(const T &v, UInt16 formatCounter) : Value(v), FormatCounter(formatCounter) { }

    void SetValue(const T &v, UInt16 formatCounter) {
        Value = v;
        FormatCounter = formatCounter;
    }
    T &GetValue() const { return Value; }
    T &operator*() const { return Value; }
    T *operator->() const { return &Value; }
    bool IsValid(UInt16 formatCounter) { return FormatCounter == formatCounter; }
    void Invalidate() { FormatCounter--; }

    mutable T Value;
    UInt16 FormatCounter;
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
