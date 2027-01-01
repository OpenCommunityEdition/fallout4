#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_matrix2x4.h"

namespace Scaleform { class MemoryHeap; class String; template <class T, class U> class HashsetCachedEntry; }
namespace Scaleform { namespace Render { class Color; class Image; }}
namespace Scaleform { namespace Render { namespace Text { class Allocator; class FontHandle; class Paragraph; class ParagraphFormat; class TextFormat; struct HTMLImageTagDesc; struct ImageDesc; }}}

namespace Scaleform {

namespace Render {

namespace Text {

struct ImageDesc : public Scaleform::RefCountBaseNTS<Scaleform::Render::Text::ImageDesc, 74> {
    typedef Scaleform::Render::Matrix2x4<float> MatrixType;
    ImageDesc();
    float GetScreenWidth() const;
    float GetScreenHeight() const;
    float GetBaseLineX() const;
    float GetBaseLineY() const;
    float GetXScale() const;
    float GetYScale() const;
    Scaleform::Ptr<Scaleform::Render::Image> pImage;  // 0x10
    float BaseLineX;  // 0x18
    float BaseLineY;  // 0x1c
    float ScreenWidth;  // 0x20
    float ScreenHeight;  // 0x24
    Scaleform::Render::Matrix2x4<float> Matrix;  // 0x30
};

struct HTMLImageTagDesc : public Scaleform::Render::Text::ImageDesc {
    HTMLImageTagDesc();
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
    unsigned int GetRefCount() const;
    Scaleform::MemoryHeap * GetHeap() const;
    Scaleform::Render::Text::Allocator * GetAllocator() const;
    void SetBold(bool);
    void ClearBold();
    bool IsBold() const;
    void SetItalic(bool);
    void ClearItalic();
    bool IsItalic() const;
    void SetUnderline(bool);
    void ClearUnderline();
    bool IsUnderline() const;
    void SetKerning(bool);
    void ClearKerning();
    bool IsKerning() const;
    void SetColor(const Scaleform::Render::Color &);
    Scaleform::Render::Color GetColor() const;
    void SetColor32(unsigned long);
    unsigned long GetColor32() const;
    void ClearColor();
    void SetAlpha(unsigned char);
    unsigned char GetAlpha() const;
    void ClearAlpha();
    void SetLetterSpacing(float);
    float GetLetterSpacing() const;
    void SetLetterSpacingInFixp(int);
    short GetLetterSpacingInFixp() const;
    void ClearLetterSpacing();
    void SetFontSizeInFixp(unsigned int);
    unsigned int GetFontSizeInFixp() const;
    void SetFontSize(float);
    float GetFontSize() const;
    float GetFontSize(float) const;
    void ClearFontSize();
    void SetFontName(const wchar_t *, unsigned __int64);
    void SetFontName(const char *, unsigned __int64);
    void SetFontName(const Scaleform::String &);
    void SetFontList(const wchar_t *, unsigned __int64);
    void SetFontList(const char *, unsigned __int64);
    void SetFontList(const Scaleform::String &);
    const Scaleform::String & GetFontList() const;
    void ClearFontList();
    void SetFontHandle(Scaleform::Render::Text::FontHandle *);
    Scaleform::Render::Text::FontHandle * GetFontHandle() const;
    void ClearFontHandle();
    void SetImageDesc(Scaleform::Render::Text::HTMLImageTagDesc *);
    Scaleform::Render::Text::HTMLImageTagDesc * GetImageDesc() const;
    void ClearImageDesc();
    void SetUrl(const Scaleform::String &);
    void SetUrl(const wchar_t *, unsigned __int64);
    void SetUrl(const char *, unsigned __int64);
    const Scaleform::String & GetUrl() const;
    const char * GetUrlCStr() const;
    void ClearUrl();
    bool IsBoldSet() const;
    bool IsItalicSet() const;
    bool IsUnderlineSet() const;
    bool IsKerningSet() const;
    bool IsFontSizeSet() const;
    bool IsFontListSet() const;
    bool IsSingleFontNameSet() const;
    bool IsFontHandleSet() const;
    bool IsImageDescSet() const;
    bool IsColorSet() const;
    bool IsAlphaSet() const;
    bool IsLetterSpacingSet() const;
    bool IsUrlSet() const;
    bool IsUrlCleared() const;
    Scaleform::Render::Text::TextFormat Merge(const Scaleform::Render::Text::TextFormat &) const;
    Scaleform::Render::Text::TextFormat Intersection(const Scaleform::Render::Text::TextFormat &) const;
    bool operator==(const Scaleform::Render::Text::TextFormat &) const;
    bool IsFontSame(const Scaleform::Render::Text::TextFormat &) const;
    bool IsHTMLFontTagSame(const Scaleform::Render::Text::TextFormat &) const;
    void InitByDefaultValues();
private:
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
    ParagraphFormat(const Scaleform::Render::Text::ParagraphFormat &, Scaleform::Render::Text::Allocator *);
    ParagraphFormat();
    ~ParagraphFormat();
    void AddRef() const { ++RefCount; }
    void Release() const {
        if (--RefCount == 0)
            delete this;
    }
    unsigned int GetRefCount() const;
    Scaleform::Render::Text::Allocator * GetAllocator() const;
    void SetAlignment(Scaleform::Render::Text::ParagraphFormat::AlignType aeAlignType) {
        PresentMask &= ~0x600;
        PresentMask |= (static_cast<unsigned short>(aeAlignType) & 3) << 9 | 1;
    }
    void ClearAlignment() { PresentMask &= ~0x601; }
    bool IsAlignmentSet() const { return (PresentMask & 1) != 0; }
    bool IsLeftAlignment() const;
    bool IsRightAlignment() const;
    bool IsCenterAlignment() const;
    bool IsJustifyAlignment() const;
    Scaleform::Render::Text::ParagraphFormat::AlignType GetAlignment() const;
    void SetBullet(bool);
    void ClearBullet() { PresentMask &= ~0x8080; }
    bool IsBulletSet() const;
    bool IsBullet() const;
    void SetBlockIndent(unsigned int);
    unsigned int GetBlockIndent() const;
    void ClearBlockIndent();
    bool IsBlockIndentSet() const;
    void SetIndent(int);
    int GetIndent() const;
    void ClearIndent();
    bool IsIndentSet() const;
    void SetLeading(int);
    int GetLeading() const;
    void ClearLeading() {
        Leading = 0;
        PresentMask &= ~0x8;
    }
    bool IsLeadingSet() const;
    void SetLeftMargin(unsigned int);
    unsigned int GetLeftMargin() const;
    void ClearLeftMargin();
    bool IsLeftMarginSet() const;
    void SetRightMargin(unsigned int);
    unsigned int GetRightMargin() const;
    void ClearRightMargin() {
        RightMargin = 0;
        PresentMask &= ~0x20;
    }
    bool IsRightMarginSet() const;
    void SetTabStops(const unsigned int *);
    void SetTabStops(unsigned int, ...);
    const unsigned int * GetTabStops() const;
    const unsigned int * GetTabStops(unsigned int *) const;
    void SetTabStopsNum(unsigned int);
    void SetTabStopsElement(unsigned int, unsigned int);
    void ClearTabStops();
    bool IsTabStopsSet() const;
    void SetDisplay(Scaleform::Render::Text::ParagraphFormat::DisplayType);
    void ClearDisplay();
    bool IsDisplaySet() const;
    Scaleform::Render::Text::ParagraphFormat::DisplayType GetDisplay() const;
    Scaleform::Render::Text::ParagraphFormat Merge(const Scaleform::Render::Text::ParagraphFormat &) const;
    Scaleform::Render::Text::ParagraphFormat Intersection(const Scaleform::Render::Text::ParagraphFormat &) const;
    Scaleform::Render::Text::ParagraphFormat & operator=(const Scaleform::Render::Text::ParagraphFormat &);
    bool operator==(const Scaleform::Render::Text::ParagraphFormat &) const;
    void InitByDefaultValues();
protected:
    void AllocTabStops(unsigned int);
    void FreeTabStops();
    bool TabStopsEqual(const unsigned int *) const;
    void CopyTabStops(const unsigned int *);
private:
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
        virtual ~TextFormatVisitor();
        virtual bool Visit(const Scaleform::Render::Text::TextFormat &) = 0;
    };
    typedef Scaleform::HashSetLH<Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::TextFormat::HashFunctor, Scaleform::Render::Text::TextFormat::HashFunctor, 74, Scaleform::HashsetCachedEntry<Scaleform::Render::Text::TextFormat *, Scaleform::Render::Text::TextFormat::HashFunctor> > TextFormatStorageType;
    typedef Scaleform::HashSetLH<Scaleform::Render::Text::ParagraphFormat *, Scaleform::Render::Text::ParagraphFormat::HashFunctor, Scaleform::Render::Text::ParagraphFormat::HashFunctor, 74, Scaleform::HashsetCachedEntry<Scaleform::Render::Text::ParagraphFormat *, Scaleform::Render::Text::ParagraphFormat::HashFunctor> > ParagraphFormatStorageType;
protected:
    void Remove(Scaleform::Render::Text::ParagraphFormat *);
    void Remove(Scaleform::Render::Text::TextFormat *);
    Scaleform::Render::Text::Allocator * _GetThis();
public:
    Allocator(Scaleform::MemoryHeap *, unsigned char);
    virtual ~Allocator();
    Scaleform::MemoryHeap * GetHeap() const;
    wchar_t * AllocText(unsigned __int64);
    wchar_t * ReallocText(wchar_t *, unsigned __int64, unsigned __int64);
    void FreeText(wchar_t *);
    void * AllocRaw(unsigned __int64);
    void FreeRaw(void *);
    Scaleform::Render::Text::TextFormat * AllocateTextFormat(const Scaleform::Render::Text::TextFormat &);
    Scaleform::Render::Text::TextFormat * AllocateDefaultTextFormat();
    Scaleform::Render::Text::ParagraphFormat * AllocateParagraphFormat(const Scaleform::Render::Text::ParagraphFormat &);
    bool FlushTextFormatCache(bool);
    bool FlushParagraphFormatCache(bool);
    void VisitTextFormatCache(Scaleform::Render::Text::Allocator::TextFormatVisitor &);
    Scaleform::Render::Text::Paragraph * AllocateParagraph(const Scaleform::Render::Text::Paragraph &);
    Scaleform::Render::Text::Paragraph * AllocateParagraph();
    unsigned long AllocateParagraphId();
    unsigned long GetNextParagraphId();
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

template <class T>
struct CachedPrimValue {
    // TODO CachedPrimValue: DEPENDENT CachedPrimValue(T, DEPENDENT)
    // TODO CachedPrimValue: DEPENDENT CachedPrimValue(T)
    // TODO CachedPrimValue: DEPENDENT CachedPrimValue()
    // TODO SetValue: DEPENDENT SetValue(T, DEPENDENT)
    operator T() const;
    // TODO IsValid: DEPENDENT IsValid(DEPENDENT)
    // TODO FormatCounter: its type differs between instantiations, such as unsigned short
    T Value;
};

template <class T>
struct CachedValue {
    // TODO CachedValue: DEPENDENT CachedValue(const T &, DEPENDENT)
    // TODO CachedValue: DEPENDENT CachedValue(const T &)
    // TODO CachedValue: DEPENDENT CachedValue()
    // TODO SetValue: DEPENDENT SetValue(const T &, DEPENDENT)
    T & GetValue() const;
    T & operator*() const;
    T * operator->() const;
    // TODO IsValid: DEPENDENT IsValid(DEPENDENT)
    // TODO Invalidate: DEPENDENT Invalidate()
    // TODO FormatCounter: its type differs between instantiations, such as unsigned short
    T Value;
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
