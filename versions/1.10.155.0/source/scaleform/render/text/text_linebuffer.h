#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_textlayout.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_highlight.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class Color; class Font; struct TextFieldParam; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace Text { class FontHandle; class Highlighter; class LineBuffer; struct ImageDesc; }}}

namespace Scaleform {

namespace Render {

namespace Text {

struct LineBufferGeometry {
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    LineBufferGeometry();
    void InvalidateCache();
    void ValidateCache();
    bool IsCacheInvalid() const;
    void SetBatchHasUnderline();
    void ClearBatchHasUnderline();
    bool HasBatchUnderline() const;
    void SetStaticText();
    bool IsStaticText() const;
    void SetReadability();
    void ClearReadability();
    bool IsReadability() const;
    void SetCheckPreciseScale();
    void ClearCheckPreciseScale();
    bool NeedsCheckPreciseScale() const;
    void SetNoClipping();
    void ClearNoClipping();
    bool IsNoClipping() const;
    unsigned int FirstVisibleLinePos;  // 0x0
    Scaleform::Render::Rect<float> VisibleRect;  // 0x10
    unsigned int HScrollOffset;  // 0x20
    unsigned char Flags;  // 0x24
};

class LineBuffer {
public:
    enum LineType {
        Line8,
        Line32,
    };
    class GlyphEntry {
    protected:
        void SetNegAdvance() { Flags |= 0x40; }
        void ClearNegAdvance() { Flags &= ~0x40; }
        bool IsNegAdvance() const;
    public:
        GlyphEntry();
        void Init() {
            Index = 0;
            Advance = 0;
            LenAndFontSize = 0;
            Flags = 0;
        }
        void SetIndex(unsigned int auiValue) { Index = static_cast<unsigned short>(auiValue); }
        unsigned int GetIndex() const {
            if (Index < 0xFFFF)
                return Index;
            return 0xFFFFFFFF;
        }
        unsigned int GetLength() const { return LenAndFontSize >> 12; }
        void SetLength(unsigned int auiValue) {
            LenAndFontSize &= ~0xF000;
            LenAndFontSize |= static_cast<unsigned short>(auiValue) << 12;
        }
        void SetFontSize(float afValue) {
            __int64 iValue;
            if (256.0f > afValue) {
                __int64 iValue2;
                if ((static_cast<unsigned char>(static_cast<__int64>(afValue * 16.0f)) & 0xF) != 0) {
                    Flags |= 0x10;
                    iValue2 = static_cast<__int64>(afValue * 16.0f);
                } else {
                    Flags &= ~0x10;
                    iValue2 = static_cast<__int64>(afValue);
                }
                iValue = iValue2;
            } else {
                Flags &= ~0x10;
                iValue = static_cast<__int64>(afValue);
            }
            LenAndFontSize &= ~0xFFF;
            LenAndFontSize |= static_cast<unsigned short>(iValue) & 0xFFF;
        }
        void SetFontSize(unsigned int auiValue) {
            LenAndFontSize &= ~0xFFF;
            LenAndFontSize |= static_cast<unsigned short>(auiValue) & 0xFFF;
        }
        void SetFontSizeInFixp(unsigned int);
        float GetFontSize() const;
        void SetComposStrGlyph() { Flags |= 4; }
        void ClearComposStrGlyph();
        bool IsComposStrGlyph() const;
        void SetNextFormat() { Flags |= 0x4000; }
        void ClearNextFormat();
        bool IsNextFormat() const;
        void SetFmtHasFont() { Flags |= 0x2000; }
        void ClearFmtHasFont();
        bool HasFmtFont() const;
        void SetFmtHasColor() { Flags |= 0x1000; }
        void ClearFmtHasColor();
        bool HasFmtColor() const;
        void SetFmtHasImage() { Flags |= 0x800; }
        void ClearFmtHasImage();
        bool HasFmtImage() const;
        void ClearFmtData() { Flags &= ~0x7800; }
        unsigned int GetFormatDataElementsCount() const;
        void SetUnderline() { Flags |= 0x400; }
        void ClearUnderline() { Flags &= ~0x400; }
        bool IsUnderline() const;
        void SetInvisibleChar() { Flags |= 0x200; }
        void ClearInvisibleChar();
        bool IsCharInvisible() const;
        void SetNewLineChar();
        void ClearNewLineChar();
        bool IsNewLineChar() const;
        bool IsEOFChar() const;
        void SetUrl() { Flags |= 0x80; }
        void ClearUrl() { Flags &= ~0x80; }
        bool IsUrl() const;
        void SetWordWrapSeparator();
        void ClearWordWrapSeparator();
        bool IsWordWrapSeparator() const;
        void SetSpaceChar() { Flags |= 2; }
        void ClearSpaceChar();
        bool IsSpaceChar() const;
        void SetAdvance(int);
        int GetAdvance() const;
        void ClearFlags();
    protected:
        unsigned short Index;  // 0x0
        unsigned short Advance;  // 0x2
        unsigned short LenAndFontSize;  // 0x4
        unsigned short Flags;  // 0x6
    };
    union FormatDataEntry {
        union {
            Scaleform::Render::Text::FontHandle * pFont;  // 0x0
            Scaleform::Render::Text::ImageDesc * pImage;  // 0x0
            unsigned long ColorV;  // 0x0
        };
    };
    class GlyphIterator {
        void UpdateDesc();
    public:
        GlyphIterator(void *, unsigned int, Scaleform::Render::Text::LineBuffer::FormatDataEntry *, const Scaleform::Render::Text::Highlighter &, unsigned __int64);
        GlyphIterator(void *, unsigned int, Scaleform::Render::Text::LineBuffer::FormatDataEntry *);
        bool IsFinished() const;
        void operator++();
        Scaleform::Render::Font * GetFont() const;
        Scaleform::Render::Text::FontHandle * GetFontHandle() const { return pFontHandle; }
        bool IsFauxBold() const;
        bool IsFauxItalic() const;
        bool IsFauxBoldItalic() const;
        unsigned int GetFauxFontStyle();
        bool IsAutoFitDisabled() const;
        Scaleform::Render::Color GetColor() const { return Scaleform::Render::Color(ColorV); }
        Scaleform::Render::Text::LineBuffer::GlyphEntry & GetGlyph() const { return *pGlyphs; }
        Scaleform::Render::Text::ImageDesc * GetImage() const { return pImage; }
        bool HasImage() const;
        bool IsUnderline() const;
        bool IsSingleUnderline() const;
        bool IsThickUnderline() const;
        bool IsDottedUnderline() const;
        bool IsDitheredSingleUnderline() const;
        bool IsDitheredThickUnderline() const;
        Scaleform::Render::Color GetUnderlineColor() const;
        Scaleform::Render::Text::HighlightInfo::UnderlineStyle GetUnderlineStyle() const;
        bool IsSelected() const;
        Scaleform::Render::Color GetSelectionColor() const;
    private:
        Scaleform::Render::Text::LineBuffer::GlyphEntry * pGlyphs;  // 0x0
        Scaleform::Render::Text::LineBuffer::GlyphEntry * pEndGlyphs;  // 0x8
        Scaleform::Render::Text::LineBuffer::FormatDataEntry * pNextFormatData;  // 0x10
        Scaleform::Render::Text::HighlighterPosIterator HighlighterIter;  // 0x18
        unsigned long ColorV;  // 0x70
        unsigned long OrigColor;  // 0x74
        unsigned long UnderlineColor;  // 0x78
        unsigned long SelectionColor;  // 0x7c
        Scaleform::Ptr<Scaleform::Render::Text::FontHandle> pFontHandle;  // 0x80
        Scaleform::Ptr<Scaleform::Render::Text::ImageDesc> pImage;  // 0x88
        Scaleform::Render::Text::HighlightInfo::UnderlineStyle UnderlineStyle;  // 0x90
        unsigned int Delta;  // 0x94
    };
    class GlyphInserter {
    public:
        GlyphInserter(const Scaleform::Render::Text::LineBuffer::GlyphInserter &);
        GlyphInserter(Scaleform::Render::Text::LineBuffer::GlyphEntry *, unsigned int, Scaleform::Render::Text::LineBuffer::FormatDataEntry *);
        GlyphInserter();
        Scaleform::Render::Text::LineBuffer::GlyphInserter &operator=(const Scaleform::Render::Text::LineBuffer::GlyphInserter &arGlyphInserter) {
            pGlyphs = arGlyphInserter.pGlyphs;
            pNextFormatData = arGlyphInserter.pNextFormatData;
            GlyphIndex = arGlyphInserter.GlyphIndex;
            GlyphsCount = arGlyphInserter.GlyphsCount;
            FormatDataIndex = arGlyphInserter.FormatDataIndex;
            return *this;
        }
        void Reset() {
            FormatDataIndex = 0;
            GlyphIndex = 0;
        }
        bool IsFinished() const;
        void operator++(int);
        void operator++() {
            if (pGlyphs && GlyphIndex < GlyphsCount)
                ++GlyphIndex;
        }
        Scaleform::Render::Text::LineBuffer::GlyphEntry & GetGlyph();
        void AddFont(Scaleform::Render::Text::FontHandle *);
        void AddColor(Scaleform::Render::Color);
        void AddImage(Scaleform::Render::Text::ImageDesc *);
        unsigned int GetFormatDataElementsCount() const { return FormatDataIndex; }
        unsigned int GetGlyphIndex() const { return GlyphIndex; }
        void ResetTo(const Scaleform::Render::Text::LineBuffer::GlyphInserter &);
        Scaleform::Render::Text::LineBuffer::GlyphEntry *GetReadyGlyphs(unsigned int *apValue) {
            *apValue = GlyphIndex;
            return pGlyphs;
        }
    private:
        Scaleform::Render::Text::LineBuffer::GlyphEntry * pGlyphs;  // 0x0
        Scaleform::Render::Text::LineBuffer::FormatDataEntry * pNextFormatData;  // 0x8
        unsigned int GlyphIndex;  // 0x10
        unsigned int GlyphsCount;  // 0x14
        unsigned int FormatDataIndex;  // 0x18
    };
    struct LineData32 {
        void Init() {
            GlyphsCount = 0;
            TextPos = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = 0;
            OffsetY = 0;
            Width = 0;
            Height = 0;
            TextLength = 0;
        }
        static unsigned int GetLineStructSize() { return 38; }
        unsigned int GetTextPos() const { return TextPos; }
        void SetTextPos(unsigned int auiValue) { TextPos = auiValue; }
        unsigned int GetNumGlyphs() const;
        void SetNumGlyphs(unsigned int auiValue) { GlyphsCount = auiValue; }
        Scaleform::Render::Text::LineBuffer::GlyphEntry * GetGlyphs() const;
        void SetTextLength(unsigned int auiValue) { TextLength = auiValue; }
        unsigned int GetTextLength() const { return TextLength; }
        void SetBaseLineOffset(float);
        float GetBaseLineOffset() const;
        void SetLeading(int);
        int GetLeading() const { return Leading; }
        int GetNonNegLeading() const;
        void SetDimensions(int aiValue, int aiValue2) {
            Width = aiValue;
            Height = aiValue2;
        }
        int GetWidth() const { return Width; }
        int GetHeight() const;
        void SetOffset(int aiValue, int aiValue2) {
            OffsetX = aiValue;
            OffsetY = aiValue2;
        }
        Scaleform::Render::Point<int> GetOffset() const;
        int GetOffsetX() const;
        int GetOffsetY() const;
        void SetOffsetX(int aiValue) { OffsetX = aiValue; }
        void SetOffsetY(int aiValue) { OffsetY = aiValue; }
        unsigned int GetParagraphId() const;
        void SetParagraphId(unsigned int auiValue) { ParagraphId = auiValue; }
        unsigned short GetParagraphModId() const { return ParagraphModId; }
        void SetParagraphModId(unsigned short ausValue) { ParagraphModId = ausValue; }
        unsigned long GlyphsCount;  // 0x0
        unsigned long TextPos;  // 0x4
        long OffsetX;  // 0x8
        long OffsetY;  // 0xc
        unsigned long Width;  // 0x10
        unsigned long Height;  // 0x14
        unsigned long ParagraphId;  // 0x18
        unsigned long TextLength;  // 0x1c
        unsigned short ParagraphModId;  // 0x20
        unsigned short BaseLineOffset;  // 0x22
        short Leading;  // 0x24
    };
    struct LineData8 {
        void Init();
        static unsigned int GetLineStructSize();
        unsigned int GetTextPos() const { return (TextPosAndLength & 0xFFFFFF) == 0xFFFFFF ? -1 : TextPosAndLength & 0xFFFFFF; }
        void SetTextPos(unsigned int auiValue) {
            TextPosAndLength &= ~0xFFFFFF;
            TextPosAndLength |= auiValue & 0xFFFFFF;
        }
        unsigned int GetNumGlyphs() const;
        void SetNumGlyphs(unsigned int auiValue) { GlyphsCount = static_cast<unsigned char>(auiValue); }
        Scaleform::Render::Text::LineBuffer::GlyphEntry * GetGlyphs() const;
        void SetTextLength(unsigned int);
        unsigned int GetTextLength() const;
        void SetBaseLineOffset(float);
        float GetBaseLineOffset() const;
        void SetLeading(int aiValue) { Leading = aiValue; }
        int GetLeading() const { return Leading; }
        int GetNonNegLeading() const;
        void SetDimensions(int aiValue, int aiValue2) {
            Width = static_cast<unsigned short>(aiValue);
            Height = static_cast<unsigned short>(aiValue2);
        }
        int GetWidth() const { return Width; }
        int GetHeight() const;
        void SetOffset(int aiValue, int aiValue2) {
            OffsetX = aiValue;
            OffsetY = aiValue2;
        }
        Scaleform::Render::Point<int> GetOffset() const;
        int GetOffsetX() const;
        int GetOffsetY() const;
        void SetOffsetX(int aiValue) { OffsetX = aiValue; }
        void SetOffsetY(int aiValue) { OffsetY = aiValue; }
        unsigned int GetParagraphId() const;
        void SetParagraphId(unsigned int auiValue) { ParagraphId = auiValue; }
        unsigned short GetParagraphModId() const { return ParagraphModId; }
        void SetParagraphModId(unsigned short ausValue) { ParagraphModId = ausValue; }
        unsigned long ParagraphId;  // 0x0
        unsigned long TextPosAndLength;  // 0x4
        long OffsetX;  // 0x8
        long OffsetY;  // 0xc
        unsigned short Width;  // 0x10
        unsigned short Height;  // 0x12
        unsigned short ParagraphModId;  // 0x14
        unsigned short BaseLineOffset;  // 0x16
        unsigned char GlyphsCount;  // 0x18
        char Leading;  // 0x19
    };
    class Line {
    public:
        enum Flags {
            Flags_Data8 = -2147483648,
            Flags_Initialized = 0x40000000,
            Flags_RightToLeft = 0x20000000,
            Mask_MemSize = 0x7ffffff,
            Shift_MemSize = 0,
            Mask_Alignment = 3,
            Shift_Alignment = 27,
        };
        enum Alignment {
            Align_Left,
            Align_Right,
            Align_Center,
        };
        Line();
        void InitLine8();
        void InitLine32() {
            MemSize &= ~0xF8000000;
            MemSize |= 0x40000000;
            Data8.ParagraphId = 0;
            Data8.TextPosAndLength = 0;
            Data32.BaseLineOffset = 0;
            Data32.Leading = 0;
            Data8.OffsetX = 0;
            Data8.OffsetY = 0;
            Data32.Width = 0;
            Data32.Height = 0;
            Data32.TextLength = 0;
        }
        void ClearInitialized() { MemSize &= ~0x40000000; }
        bool IsInitialized() const;
        static unsigned int GetLineStructSize(Scaleform::Render::Text::LineBuffer::LineType);
        void Release();
        bool IsData8() const;
        bool IsData32() const;
        void SetMemSize(unsigned int);
        unsigned int GetMemSize() const { return MemSize & 0x7FFFFFF; }
        void SetRightToLeft() { MemSize |= 0x20000000; }
        bool IsRightToLeft() const;
        void SetAlignment(Scaleform::Render::Text::LineBuffer::Line::Alignment aeAlignment) {
            MemSize &= ~0x18000000;
            MemSize |= (aeAlignment & 3) << 27;
        }
        Scaleform::Render::Text::LineBuffer::Line::Alignment GetAlignment() const;
        bool IsLeftAlignment() const;
        bool IsRightAlignment() const;
        bool IsCenterAlignment() const;
        unsigned int GetTextPos() const;
        void SetTextPos(unsigned int);
        unsigned int GetNumGlyphs() const;
        void SetNumGlyphs(unsigned int);
        Scaleform::Render::Text::LineBuffer::GlyphEntry * GetGlyphs() const;
        Scaleform::Render::Text::LineBuffer::FormatDataEntry * GetFormatData() const;
        void SetTextLength(unsigned int);
        unsigned int GetTextLength() const;
        void SetBaseLineOffset(float);
        float GetBaseLineOffset() const;
        float GetAscent() const;
        float GetDescent() const;
        void SetLeading(int);
        int GetLeading() const;
        int GetNonNegLeading() const;
        void SetDimensions(int, int);
        int GetWidth() const;
        int GetHeight() const;
        void SetOffset(int, int);
        Scaleform::Render::Point<int> GetOffset() const;
        int GetOffsetX() const;
        int GetOffsetY() const;
        void SetOffsetX(int aiValue) { Data8.OffsetX = aiValue; }
        void SetOffsetY(int aiValue) { Data8.OffsetY = aiValue; }
        unsigned int GetParagraphId() const;
        unsigned short GetParagraphModId() const;
        void SetParagraphId(unsigned int);
        void SetParagraphModId(unsigned short);
        Scaleform::Render::Text::LineBuffer::GlyphIterator Begin(const Scaleform::Render::Text::Highlighter *) const;
        Scaleform::Render::Text::LineBuffer::GlyphIterator Begin() const;
        bool HasNewLine() const;
    private:
        unsigned long MemSize;  // 0x0
        union {
            Scaleform::Render::Text::LineBuffer::LineData32 Data32;  // 0x4
            Scaleform::Render::Text::LineBuffer::LineData8 Data8;  // 0x4
        };
    };
    struct LineIndexComparator {
        static int Compare(const Scaleform::Render::Text::LineBuffer::Line *, int);
        static int Less(const Scaleform::Render::Text::LineBuffer::Line *, int);
    };
    struct LineYOffsetComparator {
        static int Compare(const Scaleform::Render::Text::LineBuffer::Line *, float);
        static int Less(const Scaleform::Render::Text::LineBuffer::Line *, float);
    };
    class ConstIterator {
    public:
        ConstIterator(const Scaleform::Render::Text::LineBuffer &, unsigned int, float);
        ConstIterator(const Scaleform::Render::Text::LineBuffer::ConstIterator &);
        ConstIterator();
    private:
        ConstIterator(const Scaleform::Render::Text::LineBuffer &);
    public:
        bool IsFinished() const { return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || static_cast<int>(CurrentPos) < 0; }
        bool IsVisible() const;
        Scaleform::Render::Text::LineBuffer::ConstIterator operator++(int);
        Scaleform::Render::Text::LineBuffer::ConstIterator & operator++() {
            if (CurrentPos < pLineBuffer->Lines.GetSize())
                ++CurrentPos;
            return *this;
        }
        Scaleform::Render::Text::LineBuffer::ConstIterator operator--(int);
        Scaleform::Render::Text::LineBuffer::ConstIterator & operator--();
        Scaleform::Render::Text::LineBuffer::ConstIterator operator+(unsigned int) const;
        Scaleform::Render::Text::LineBuffer::ConstIterator operator-(unsigned int) const;
        const Scaleform::Render::Text::LineBuffer::Line & operator*() const { return *pLineBuffer->Lines[CurrentPos]; }
        const Scaleform::Render::Text::LineBuffer::Line * operator->() const { return pLineBuffer->Lines[CurrentPos]; }
        const Scaleform::Render::Text::LineBuffer::Line * GetPtr() const;
        unsigned int GetIndex() const;
        void SetHighlighter(const Scaleform::Render::Text::Highlighter *);
        const Scaleform::Render::Text::Highlighter * GetGighlighter() const;
    private:
        const Scaleform::Render::Text::LineBuffer * pLineBuffer;  // 0x0
        const Scaleform::Render::Text::Highlighter * pHighlight;  // 0x8
        unsigned int CurrentPos;  // 0x10
        float YOffset;  // 0x14
        bool StaticText;  // 0x18
    };
    class Iterator {
    public:
        Iterator(const Scaleform::Render::Text::LineBuffer::Iterator &arIterator) :
            pLineBuffer(arIterator.pLineBuffer),
            pHighlight(arIterator.pHighlight),
            CurrentPos(arIterator.CurrentPos),
            YOffset(arIterator.YOffset),
            StaticText(arIterator.StaticText) {
        }
        Iterator() : pLineBuffer(0), pHighlight(0), CurrentPos(0), YOffset(0.0f), StaticText(false) {}
    private:
        Iterator(Scaleform::Render::Text::LineBuffer &, unsigned int, float);
        Iterator(Scaleform::Render::Text::LineBuffer &);
    public:
        bool IsFinished() const;
        bool IsVisible() const {
            if (pLineBuffer && CurrentPos < pLineBuffer->Lines.GetSize() && static_cast<int>(CurrentPos) >= 0) {
                if (StaticText)
                    return true;
                return pLineBuffer->IsLineVisible(CurrentPos, YOffset);
            }
            return false;
        }
        Scaleform::Render::Text::LineBuffer::Iterator operator++(int);
        Scaleform::Render::Text::LineBuffer::Iterator & operator++() {
            if (CurrentPos < pLineBuffer->Lines.GetSize())
                ++CurrentPos;
            return *this;
        }
        Scaleform::Render::Text::LineBuffer::Iterator operator--(int);
        Scaleform::Render::Text::LineBuffer::Iterator & operator--() {
            if (static_cast<int>(CurrentPos) >= 0)
                --CurrentPos;
            return *this;
        }
        Scaleform::Render::Text::LineBuffer::Line & operator*() const;
        Scaleform::Render::Text::LineBuffer::Line * operator->() const { return pLineBuffer->Lines[CurrentPos]; }
        Scaleform::Render::Text::LineBuffer::Line * GetPtr() const { return pLineBuffer->Lines[CurrentPos]; }
        void Remove(unsigned int auiValue) {
            if (pLineBuffer && CurrentPos < pLineBuffer->Lines.GetSize() && static_cast<int>(CurrentPos) >= 0)
                pLineBuffer->RemoveLines(CurrentPos, auiValue);
        }
        Scaleform::Render::Text::LineBuffer::Iterator operator+(unsigned int) const;
        Scaleform::Render::Text::LineBuffer::Iterator operator-(unsigned int) const;
        Scaleform::Render::Text::LineBuffer::Line * InsertNewLine(unsigned int, unsigned int, Scaleform::Render::Text::LineBuffer::LineType);
        unsigned int GetIndex() const { return static_cast<int>(CurrentPos) >= 0 ? CurrentPos : -1; }
        void SetHighlighter(const Scaleform::Render::Text::Highlighter *);
        const Scaleform::Render::Text::Highlighter * GetHighlighter() const;
        Scaleform::Render::Text::LineBuffer::ConstIterator GetConstIterator() const;
    private:
        Scaleform::Render::Text::LineBuffer * pLineBuffer;  // 0x0
        const Scaleform::Render::Text::Highlighter * pHighlight;  // 0x8
        unsigned int CurrentPos;  // 0x10
        float YOffset;  // 0x14
        bool StaticText;  // 0x18
    };
    class TextLineAllocator {
    public:
        Scaleform::Render::Text::LineBuffer::Line * AllocLine(unsigned int, Scaleform::Render::Text::LineBuffer::LineType);
        void FreeLine(Scaleform::Render::Text::LineBuffer::Line *);
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    static void ReleasePartOfLine(Scaleform::Render::Text::LineBuffer::GlyphEntry *, unsigned int, Scaleform::Render::Text::LineBuffer::FormatDataEntry *);
    LineBuffer();
    ~LineBuffer();
    void CreateVisibleTextLayout(Scaleform::Render::TextLayout::Builder &, const Scaleform::Render::Text::Highlighter *, const Scaleform::Render::TextFieldParam &);
    const Scaleform::Render::Text::LineBuffer::Line &operator[](unsigned int auiValue) const { return *Lines[auiValue]; }
    Scaleform::Render::Text::LineBuffer::Line &operator[](unsigned int auiValue) { return *Lines[auiValue]; }
    unsigned int GetSize() const;
    void ResetCache();
    void ClearLines();
    Scaleform::Render::Text::LineBuffer::ConstIterator Begin() const;
    Scaleform::Render::Text::LineBuffer::Iterator Begin();
    Scaleform::Render::Text::LineBuffer::ConstIterator BeginVisible(float) const;
    Scaleform::Render::Text::LineBuffer::Iterator BeginVisible(float);
    Scaleform::Render::Text::LineBuffer::ConstIterator Last() const;
    Scaleform::Render::Text::LineBuffer::Iterator Last();
    Scaleform::Render::Text::LineBuffer::ConstIterator FindLineByTextPos(unsigned __int64) const;
    Scaleform::Render::Text::LineBuffer::Iterator FindLineByTextPos(unsigned __int64);
    Scaleform::Render::Text::LineBuffer::ConstIterator FindLineAtYOffset(float) const;
    Scaleform::Render::Text::LineBuffer::Iterator FindLineAtYOffset(float);
    Scaleform::Render::Text::LineBuffer::Iterator FindLineAtOffset(const Scaleform::Render::Point<float> &);
    void SetVisibleRect(const Scaleform::Render::Rect<float> &);
    const Scaleform::Render::Text::LineBuffer::Line * GetLine(unsigned int) const;
    Scaleform::Render::Text::LineBuffer::Line * GetLine(unsigned int);
    Scaleform::Render::Text::LineBuffer::Line * InsertNewLine(unsigned int, unsigned int, unsigned int, Scaleform::Render::Text::LineBuffer::LineType);
    void RemoveLines(unsigned int, unsigned int);
    static unsigned int CalcLineSize(unsigned int, unsigned int, Scaleform::Render::Text::LineBuffer::LineType);
    void SetFirstVisibleLine(unsigned int);
    unsigned int GetFirstVisibleLineIndex() const;
    unsigned int GetVScrollOffsetInFixp() const;
    void SetHScrollOffset(unsigned int);
    unsigned int GetHScrollOffset() const;
    void InvalidateCache();
    void ValidateCache();
    bool IsCacheInvalid() const;
    void SetBatchHasUnderline();
    void ClearBatchHasUnderline();
    bool HasBatchUnderline() const;
    void SetStaticText();
    bool IsStaticText() const;
    bool IsLineVisible(unsigned int, float) const;
    bool IsLineVisible(unsigned int) const;
    bool IsPartiallyVisible(float) const;
    void Scale(float);
    int GetMinLineHeight() const;
    Scaleform::Render::Text::FontHandle * FindFirstFontInfo() const;
    void Dump() const;
    void CheckIntegrity() const {}
    Scaleform::ArrayLH<Scaleform::Render::Text::LineBuffer::Line *, 2, Scaleform::ArrayDefaultPolicy> Lines;  // 0x0
    Scaleform::Render::Text::LineBufferGeometry Geom;  // 0x20
    Scaleform::Render::Text::LineBuffer::TextLineAllocator LineAllocator;  // 0x50
    unsigned int LastHScrollOffset;  // 0x54
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
