#pragma once
#include <stdlib.h>
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/render_textlayout.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_fontmanager.h"
#include "scaleform/render/text/text_highlight.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class Color; class Font; struct TextFieldParam; template <class T> class Matrix2x4; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace Text { class FontHandle; class Highlighter; class LineBuffer; struct ImageDesc; }}}

namespace Scaleform {

namespace Render {

namespace Text {

struct LineBufferGeometry {
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
    LineBufferGeometry() : FirstVisibleLinePos(0), HScrollOffset(0), Flags(0) { }
    void InvalidateCache() { Flags |= Flag_InvalidCache; }
    void ValidateCache() { Flags &= ~Flag_InvalidCache; }
    bool IsCacheInvalid() const { return (Flags & Flag_InvalidCache) != 0; }
    void SetBatchHasUnderline() { Flags |= Flag_BatchHasUnderline; }
    void ClearBatchHasUnderline() { Flags &= ~Flag_BatchHasUnderline; }
    bool HasBatchUnderline() const { return (Flags & Flag_BatchHasUnderline) != 0; }
    void SetStaticText() { Flags |= Flag_StaticText; }
    bool IsStaticText() const { return (Flags & Flag_StaticText) != 0; }
    void SetReadability() { Flags |= Flag_Readability; }
    void ClearReadability() { Flags &= ~Flag_Readability; }
    bool IsReadability() const { return (Flags & Flag_Readability) != 0; }
    void SetCheckPreciseScale() { Flags |= Flag_CheckPreciseScale; }
    void ClearCheckPreciseScale() { Flags &= ~Flag_CheckPreciseScale; }
    bool NeedsCheckPreciseScale() const { return (Flags & Flag_CheckPreciseScale) != 0; }
    void SetNoClipping() { Flags |= Flag_NoClipping; }
    void ClearNoClipping() { Flags &= ~Flag_NoClipping; }
    bool IsNoClipping() const { return (Flags & Flag_NoClipping) != 0; }

    enum {
        Flag_InvalidCache = 1,
        Flag_BatchHasUnderline = 2,
        Flag_StaticText = 4,
        Flag_Readability = 8,
        Flag_CheckPreciseScale = 0x10,
        Flag_NoClipping = 0x20,
    };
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
    enum {
        Mask_Length = 0xF,
        Shift_Length = 12,
        Mask_FontSize = 0xFFF,
        Shift_FontSize = 0,
        Flags_NextFormat = 0x4000,
        Flags_FmtHasFont = 0x2000,
        Flags_FmtHasColor = 0x1000,
        Flags_FmtHasImage = 0x800,
        Flags_Underline = 0x400,
        Flags_InvisibleChar = 0x200,
        Flags_NewLineChar = 0x100,
        Flags_Url = 0x80,
        Flags_NegAdvance = 0x40,
        Flags_FractionalFontSize = 0x10,
        Flags_WordWrapSeparator = 8,
        Flags_ComposStrGlyph = 4,
        Flags_SpaceChar = 2,
    };

        void SetNegAdvance() { Flags |= Flags_NegAdvance; }
        void ClearNegAdvance() { Flags &= ~Flags_NegAdvance; }
        bool IsNegAdvance() const { return (Flags & Flags_NegAdvance) != 0; }

    public:
        GlyphEntry() : Index(0), Advance(0), LenAndFontSize(0), Flags(0) { }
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
        unsigned GetLength() const { return (LenAndFontSize >> Shift_Length) & Mask_Length; }
        void SetLength(unsigned int auiValue) {
            LenAndFontSize &= ~(Mask_Length << Shift_Length);
            LenAndFontSize |= (UInt16)((auiValue & Mask_Length) << Shift_Length);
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
        float GetFontSize() const {
            unsigned fontSize = LenAndFontSize & Mask_FontSize;
            return (Flags & Flags_FractionalFontSize) ? (float)fontSize / 16.0f : (float)fontSize;
        }
        void SetComposStrGlyph() { Flags |= Flags_ComposStrGlyph; }
        void ClearComposStrGlyph() { Flags &= ~Flags_ComposStrGlyph; }
        bool IsComposStrGlyph() const { return (Flags & Flags_ComposStrGlyph) != 0; }
        void SetNextFormat() { Flags |= Flags_NextFormat; }
        void ClearNextFormat() { Flags &= ~Flags_NextFormat; }
        bool IsNextFormat() const { return (Flags & Flags_NextFormat) != 0; }
        void SetFmtHasFont() { Flags |= Flags_FmtHasFont; }
        void ClearFmtHasFont() { Flags &= ~Flags_FmtHasFont; }
        bool HasFmtFont() const { return (Flags & Flags_FmtHasFont) != 0; }
        void SetFmtHasColor() { Flags |= Flags_FmtHasColor; }
        void ClearFmtHasColor() { Flags &= ~Flags_FmtHasColor; }
        bool HasFmtColor() const { return (Flags & Flags_FmtHasColor) != 0; }
        void SetFmtHasImage() { Flags |= Flags_FmtHasImage; }
        void ClearFmtHasImage() { Flags &= ~Flags_FmtHasImage; }
        bool HasFmtImage() const { return (Flags & Flags_FmtHasImage) != 0; }
        void ClearFmtData() { Flags &= ~(Flags_NextFormat | Flags_FmtHasFont | Flags_FmtHasColor | Flags_FmtHasImage); }
        unsigned int GetFormatDataElementsCount() const;
        void SetUnderline() { Flags |= Flags_Underline; }
        void ClearUnderline() { Flags &= ~Flags_Underline; }
        bool IsUnderline() const { return (Flags & Flags_Underline) != 0; }
        void SetInvisibleChar() { Flags |= Flags_InvisibleChar; }
        void ClearInvisibleChar() { Flags &= ~Flags_InvisibleChar; }
        bool IsCharInvisible() const { return (Flags & Flags_InvisibleChar) != 0; }
        void SetNewLineChar() { Flags |= Flags_NewLineChar; }
        void ClearNewLineChar() { Flags &= ~Flags_NewLineChar; }
        bool IsNewLineChar() const { return (Flags & Flags_NewLineChar) != 0; }
        bool IsEOFChar() const { return IsNewLineChar() && GetLength() == 0; }
        void SetUrl() { Flags |= Flags_Url; }
        void ClearUrl() { Flags &= ~Flags_Url; }
        bool IsUrl() const { return (Flags & Flags_Url) != 0; }
        void SetWordWrapSeparator() { Flags |= Flags_WordWrapSeparator; }
        void ClearWordWrapSeparator() { Flags &= ~Flags_WordWrapSeparator; }
        bool IsWordWrapSeparator() const { return (Flags & Flags_WordWrapSeparator) != 0; }
        void SetSpaceChar() { Flags |= Flags_SpaceChar; }
        void ClearSpaceChar() { Flags &= ~Flags_SpaceChar; }
        bool IsSpaceChar() const { return (Flags & Flags_SpaceChar) != 0; }
        void SetAdvance(int advance) {
            if (advance >= 0) {
                Advance = (UInt16)advance;
                ClearNegAdvance();
            } else {
                Advance = (UInt16)abs(advance);
                SetNegAdvance();
            }
        }
        int GetAdvance() const { return IsNegAdvance() ? -(int)Advance : (int)Advance; }
        void ClearFlags() { Flags = 0; }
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
        GlyphIterator(void *pglyphs, unsigned glyphsCount, FormatDataEntry *pnextFormatData, const Highlighter &highlighter, UPInt lineStartPos) :
            ColorV(0),
            OrigColor(0),
            UnderlineColor(0),
            SelectionColor(0),
            UnderlineStyle(HighlightInfo::Underline_None),
            Delta(0) {
            HighlighterIter = highlighter.GetPosIterator(lineStartPos, SF_MAX_UPINT);
            pGlyphs = reinterpret_cast<GlyphEntry *>(pglyphs);
            pEndGlyphs = pGlyphs + glyphsCount;
            pNextFormatData = pnextFormatData;
            UpdateDesc();
        }
        GlyphIterator(void *pglyphs, unsigned glyphsCount, FormatDataEntry *pnextFormatData) :
            ColorV(0),
            OrigColor(0),
            UnderlineColor(0),
            SelectionColor(0),
            UnderlineStyle(HighlightInfo::Underline_None),
            Delta(0) {
            pGlyphs = reinterpret_cast<GlyphEntry *>(pglyphs);
            pEndGlyphs = pGlyphs + glyphsCount;
            pNextFormatData = pnextFormatData;
            UpdateDesc();
        }
        bool IsFinished() const { return !pGlyphs || pGlyphs >= pEndGlyphs; }
        void operator++();
        Font *GetFont() const { return pFontHandle ? pFontHandle->GetFont() : 0; }
        Scaleform::Render::Text::FontHandle * GetFontHandle() const { return pFontHandle; }
        bool IsFauxBold() const { return pFontHandle ? pFontHandle->IsFauxBold() : false; }
        bool IsFauxItalic() const { return pFontHandle ? pFontHandle->IsFauxItalic() : false; }
        bool IsFauxBoldItalic() const { return pFontHandle ? pFontHandle->IsFauxBoldItalic() : false; }
        unsigned GetFauxFontStyle() { return pFontHandle ? pFontHandle->GetFauxFontStyle() : 0; }
        bool IsAutoFitDisabled() const { return pFontHandle ? pFontHandle->IsAutoFitDisabled() : false; }
        Scaleform::Render::Color GetColor() const { return Scaleform::Render::Color(ColorV); }
        Scaleform::Render::Text::LineBuffer::GlyphEntry & GetGlyph() const { return *pGlyphs; }
        Scaleform::Render::Text::ImageDesc * GetImage() const { return pImage; }
        bool HasImage() const { return pImage != 0; }
        bool IsUnderline() const { return UnderlineStyle != HighlightInfo::Underline_None; }
        bool IsSingleUnderline() const { return UnderlineStyle == HighlightInfo::Underline_Single; }
        bool IsThickUnderline() const { return UnderlineStyle == HighlightInfo::Underline_Thick; }
        bool IsDottedUnderline() const { return UnderlineStyle == HighlightInfo::Underline_Dotted; }
        bool IsDitheredSingleUnderline() const { return UnderlineStyle == HighlightInfo::Underline_DitheredSingle; }
        bool IsDitheredThickUnderline() const { return UnderlineStyle == HighlightInfo::Underline_DitheredThick; }
        Color GetUnderlineColor() const { return Color(UnderlineColor); }
        HighlightInfo::UnderlineStyle GetUnderlineStyle() const { return UnderlineStyle; }
        bool IsSelected() const { return SelectionColor != 0; }
        Color GetSelectionColor() const { return Color(SelectionColor); }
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
        GlyphInserter(const GlyphInserter &other) :
            pGlyphs(other.pGlyphs),
            pNextFormatData(other.pNextFormatData),
            GlyphIndex(other.GlyphIndex),
            GlyphsCount(other.GlyphsCount),
            FormatDataIndex(other.FormatDataIndex) {
        }
        GlyphInserter(GlyphEntry *pglyphs, unsigned glyphsCount, FormatDataEntry *pnextFormatData) :
            pGlyphs(pglyphs),
            pNextFormatData(pnextFormatData),
            GlyphIndex(0),
            GlyphsCount(glyphsCount),
            FormatDataIndex(0) {
        }
        GlyphInserter() : pGlyphs(0), pNextFormatData(0), GlyphIndex(0), GlyphsCount(0), FormatDataIndex(0) { }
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
        bool IsFinished() const { return !pGlyphs || GlyphIndex >= GlyphsCount; }
        void operator++(int) { operator++(); }
        void operator++() {
            if (pGlyphs && GlyphIndex < GlyphsCount)
                ++GlyphIndex;
        }
        GlyphEntry &GetGlyph() {
            GlyphEntry &glyph = pGlyphs[GlyphIndex];
            glyph.Init();
            return glyph;
        }
        void AddFont(FontHandle *pfont) {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasFont();
            pNextFormatData[FormatDataIndex].pFont = pfont;
            ++FormatDataIndex;
            pfont->AddRef();
        }
        void AddColor(Color color) {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasColor();
            pNextFormatData[FormatDataIndex].ColorV = color.Raw;
            ++FormatDataIndex;
        }
        void AddImage(ImageDesc *pimage) {
            pGlyphs[GlyphIndex].SetNextFormat();
            pGlyphs[GlyphIndex].SetFmtHasImage();
            pNextFormatData[FormatDataIndex].pImage = pimage;
            ++FormatDataIndex;
            pimage->AddRef();
        }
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
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        void SetNumGlyphs(unsigned int auiValue) { GlyphsCount = auiValue; }
        GlyphEntry *GetGlyphs() const { return (GlyphEntry *)((UByte *)this + GetLineStructSize()); }
        void SetTextLength(unsigned int auiValue) { TextLength = auiValue; }
        unsigned int GetTextLength() const { return TextLength; }
        void SetBaseLineOffset(float offset) { BaseLineOffset = (UInt16)(unsigned)offset; }
        float GetBaseLineOffset() const { return (float)BaseLineOffset; }
        void SetLeading(int leading) { Leading = (SInt16)leading; }
        int GetLeading() const { return Leading; }
        int GetNonNegLeading() const { return Leading > 0 ? Leading : 0; }
        void SetDimensions(int aiValue, int aiValue2) {
            Width = aiValue;
            Height = aiValue2;
        }
        int GetWidth() const { return Width; }
        int GetHeight() const { return Height; }
        void SetOffset(int aiValue, int aiValue2) {
            OffsetX = aiValue;
            OffsetY = aiValue2;
        }
        Point<int> GetOffset() const { return Point<int>(OffsetX, OffsetY); }
        int GetOffsetX() const { return OffsetX; }
        int GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int aiValue) { OffsetX = aiValue; }
        void SetOffsetY(int aiValue) { OffsetY = aiValue; }
        unsigned GetParagraphId() const { return ParagraphId; }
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
    enum {
            Mask_TextPos = 0xFFFFFF,
            Shift_TextPos = 0,
            Mask_TextLength = 0xFF,
            Shift_TextLength = 24,
        };

        void Init() {
            GlyphsCount = 0;
            TextPosAndLength = 0;
            BaseLineOffset = 0;
            Leading = 0;
            OffsetX = OffsetY = 0;
            Width = Height = 0;
        }
        static unsigned GetLineStructSize() { return 26; }
        unsigned GetTextPos() const { return (TextPosAndLength & Mask_TextPos) == Mask_TextPos ? ~0u : TextPosAndLength & Mask_TextPos; }
        void SetTextPos(unsigned int auiValue) {
            TextPosAndLength &= ~Mask_TextPos;
            TextPosAndLength |= auiValue & Mask_TextPos;
        }
        unsigned GetNumGlyphs() const { return GlyphsCount; }
        void SetNumGlyphs(unsigned int auiValue) { GlyphsCount = static_cast<unsigned char>(auiValue); }
        GlyphEntry *GetGlyphs() const { return (GlyphEntry *)((UByte *)this + GetLineStructSize()); }
        void SetTextLength(unsigned length) {
            TextPosAndLength = (TextPosAndLength & ~(Mask_TextLength << Shift_TextLength)) | ((length & Mask_TextLength) << Shift_TextLength);
        }
        unsigned GetTextLength() const { return (TextPosAndLength >> Shift_TextLength) & Mask_TextLength; }
        void SetBaseLineOffset(float offset) { BaseLineOffset = (UInt16)(unsigned)offset; }
        float GetBaseLineOffset() const { return (float)BaseLineOffset; }
        void SetLeading(int aiValue) { Leading = aiValue; }
        int GetLeading() const { return Leading; }
        int GetNonNegLeading() const { return Leading > 0 ? Leading : 0; }
        void SetDimensions(int aiValue, int aiValue2) {
            Width = static_cast<unsigned short>(aiValue);
            Height = static_cast<unsigned short>(aiValue2);
        }
        int GetWidth() const { return Width; }
        int GetHeight() const { return Height; }
        void SetOffset(int aiValue, int aiValue2) {
            OffsetX = aiValue;
            OffsetY = aiValue2;
        }
        Point<int> GetOffset() const { return Point<int>(OffsetX, OffsetY); }
        int GetOffsetX() const { return OffsetX; }
        int GetOffsetY() const { return OffsetY; }
        void SetOffsetX(int aiValue) { OffsetX = aiValue; }
        void SetOffsetY(int aiValue) { OffsetY = aiValue; }
        unsigned GetParagraphId() const { return ParagraphId; }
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
        Line() : MemSize(0) { }
        void InitLine8() {
            MemSize &= Mask_MemSize;
            MemSize |= Flags_Data8 | Flags_Initialized;
            Data8.Init();
        }
        void InitLine32() {
            MemSize &= Mask_MemSize;
            MemSize |= Flags_Initialized;
            Data32.Init();
        }
        void ClearInitialized() { MemSize &= ~Flags_Initialized; }
        bool IsInitialized() const { return (MemSize & Flags_Initialized) != 0; }
        static unsigned GetLineStructSize(LineType lineType) {
            return sizeof(unsigned long) + (lineType == Line8 ? LineData8::GetLineStructSize() : LineData32::GetLineStructSize());
        }
        void Release();
        bool IsData8() const { return (MemSize & Flags_Data8) != 0; }
        bool IsData32() const { return !IsData8(); }
        void SetMemSize(unsigned size) {
            MemSize &= ~Mask_MemSize;
            MemSize |= size & Mask_MemSize;
        }
        unsigned GetMemSize() const { return MemSize & Mask_MemSize; }
        void SetRightToLeft() { MemSize |= Flags_RightToLeft; }
        bool IsRightToLeft() const { return (MemSize & Flags_RightToLeft) != 0; }
        void SetAlignment(Scaleform::Render::Text::LineBuffer::Line::Alignment aeAlignment) {
            MemSize &= ~(Mask_Alignment << Shift_Alignment);
            MemSize |= (aeAlignment & Mask_Alignment) << Shift_Alignment;
        }
        Alignment GetAlignment() const { return (Alignment)((MemSize >> Shift_Alignment) & Mask_Alignment); }
        bool IsLeftAlignment() const { return GetAlignment() == Align_Left; }
        bool IsRightAlignment() const { return GetAlignment() == Align_Right; }
        bool IsCenterAlignment() const { return GetAlignment() == Align_Center; }
        unsigned GetTextPos() const { return IsData8() ? Data8.GetTextPos() : Data32.GetTextPos(); }
        void SetTextPos(unsigned pos) {
            if (IsData8())
                Data8.SetTextPos(pos);
            else
                Data32.SetTextPos(pos);
        }
        unsigned GetNumGlyphs() const { return IsData8() ? Data8.GetNumGlyphs() : Data32.GetNumGlyphs(); }
        void SetNumGlyphs(unsigned n) {
            if (IsData8())
                Data8.SetNumGlyphs(n);
            else
                Data32.SetNumGlyphs(n);
        }
        GlyphEntry *GetGlyphs() const { return IsData8() ? Data8.GetGlyphs() : Data32.GetGlyphs(); }
        Scaleform::Render::Text::LineBuffer::FormatDataEntry * GetFormatData() const;
        void SetTextLength(unsigned length) {
            if (IsData8())
                Data8.SetTextLength(length);
            else
                Data32.SetTextLength(length);
        }
        unsigned GetTextLength() const { return IsData8() ? Data8.GetTextLength() : Data32.GetTextLength(); }
        void SetBaseLineOffset(float offset) {
            if (IsData8())
                Data8.SetBaseLineOffset(offset);
            else
                Data32.SetBaseLineOffset(offset);
        }
        float GetBaseLineOffset() const { return IsData8() ? Data8.GetBaseLineOffset() : Data32.GetBaseLineOffset(); }
        float GetAscent() const { return GetBaseLineOffset(); }
        float GetDescent() const { return float(GetHeight()) - GetBaseLineOffset(); }
        void SetLeading(int leading) {
            if (IsData8())
                Data8.SetLeading(leading);
            else
                Data32.SetLeading(leading);
        }
        int GetLeading() const { return IsData8() ? Data8.GetLeading() : Data32.GetLeading(); }
        int GetNonNegLeading() const { return IsData8() ? Data8.GetNonNegLeading() : Data32.GetNonNegLeading(); }
        void SetDimensions(int w, int h) {
            if (IsData8())
                Data8.SetDimensions(w, h);
            else
                Data32.SetDimensions(w, h);
        }
        int GetWidth() const { return IsData8() ? Data8.GetWidth() : Data32.GetWidth(); }
        int GetHeight() const { return IsData8() ? Data8.GetHeight() : Data32.GetHeight(); }
        void SetOffset(int x, int y) {
            if (IsData8())
                Data8.SetOffset(x, y);
            else
                Data32.SetOffset(x, y);
        }
        Point<int> GetOffset() const { return IsData8() ? Data8.GetOffset() : Data32.GetOffset(); }
        int GetOffsetX() const { return IsData8() ? Data8.GetOffsetX() : Data32.GetOffsetX(); }
        int GetOffsetY() const { return IsData8() ? Data8.GetOffsetY() : Data32.GetOffsetY(); }
        void SetOffsetX(int aiValue) { Data8.OffsetX = aiValue; }
        void SetOffsetY(int aiValue) { Data8.OffsetY = aiValue; }
        unsigned GetParagraphId() const { return IsData8() ? Data8.GetParagraphId() : Data32.GetParagraphId(); }
        UInt16 GetParagraphModId() const { return IsData8() ? Data8.GetParagraphModId() : Data32.GetParagraphModId(); }
        void SetParagraphId(unsigned id) {
            if (IsData8())
                Data8.SetParagraphId(id);
            else
                Data32.SetParagraphId(id);
        }
        void SetParagraphModId(UInt16 id) {
            if (IsData8())
                Data8.SetParagraphModId(id);
            else
                Data32.SetParagraphModId(id);
        }
        GlyphIterator Begin(const Highlighter *phighlighter) const {
            if (phighlighter)
                return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData(), *phighlighter, GetTextPos());
            return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData());
        }
        GlyphIterator Begin() const { return GlyphIterator(GetGlyphs(), GetNumGlyphs(), GetFormatData()); }
        bool HasNewLine() const;
    private:
        unsigned long MemSize;  // 0x0
        union {
            Scaleform::Render::Text::LineBuffer::LineData32 Data32;  // 0x4
            Scaleform::Render::Text::LineBuffer::LineData8 Data8;  // 0x4
        };
    };
    struct LineIndexComparator {
        static int Compare(const Line *pline, int index) {
            int textPos = (int)pline->GetTextPos();
            if (index >= textPos && index < textPos + (int)pline->GetTextLength())
                return 0;
            return textPos - index;
        }
        static int Less(const Line *pline, int index) { return Compare(pline, index) < 0; }
    };
    struct LineYOffsetComparator {
        static int Compare(const Line *pline, float yoffset) {
            float lineY = (float)pline->GetOffsetY();
            if (yoffset >= lineY && yoffset < lineY + (float)pline->GetHeight() + (float)pline->GetLeading())
                return 0;
            return int(lineY - yoffset);
        }
        static int Less(const Line *pline, float yoffset) { return Compare(pline, yoffset) < 0; }
    };
    class ConstIterator {
    public:
        ConstIterator(const LineBuffer &lineBuffer, unsigned lineIndex, float yOffset) :
            pLineBuffer(&lineBuffer),
            CurrentPos(lineIndex),
            YOffset(yOffset),
            StaticText(lineBuffer.IsStaticText()) {
        }
        ConstIterator(const Scaleform::Render::Text::LineBuffer::ConstIterator &);
        ConstIterator();
    private:
        ConstIterator(const LineBuffer &lineBuffer) : pLineBuffer(&lineBuffer), CurrentPos(0), YOffset(0), StaticText(lineBuffer.IsStaticText()) { }
        friend class LineBuffer;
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
        Iterator(LineBuffer &lineBuffer, unsigned lineIndex, float yOffset = 0) :
            pLineBuffer(&lineBuffer),
            pHighlight(0),
            CurrentPos(lineIndex),
            YOffset(yOffset),
            StaticText(lineBuffer.IsStaticText()) {
        }
        Iterator(LineBuffer &lineBuffer) : pLineBuffer(&lineBuffer), pHighlight(0), CurrentPos(0), YOffset(0), StaticText(lineBuffer.IsStaticText()) { }
        friend class LineBuffer;
    public:
        bool IsFinished() const { return !pLineBuffer || CurrentPos >= pLineBuffer->Lines.GetSize() || (int)CurrentPos < 0; }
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
        Line &operator*() const { return *pLineBuffer->Lines[CurrentPos]; }
        Scaleform::Render::Text::LineBuffer::Line * operator->() const { return pLineBuffer->Lines[CurrentPos]; }
        Scaleform::Render::Text::LineBuffer::Line * GetPtr() const { return pLineBuffer->Lines[CurrentPos]; }
        void Remove(unsigned int auiValue) {
            if (pLineBuffer && CurrentPos < pLineBuffer->Lines.GetSize() && static_cast<int>(CurrentPos) >= 0)
                pLineBuffer->RemoveLines(CurrentPos, auiValue);
        }
        Iterator operator+(unsigned n) const { return Iterator(*pLineBuffer, CurrentPos + n, YOffset); }
        Iterator operator-(unsigned n) const { return Iterator(*pLineBuffer, CurrentPos - n, YOffset); }
        Line *InsertNewLine(unsigned glyphCount, unsigned formatDataElementsCount, LineType lineType) {
            unsigned index = GetIndex();
            if (index == ~0u)
                index = (unsigned)pLineBuffer->Lines.GetSize();
            Line *pline = pLineBuffer->InsertNewLine(index, glyphCount, formatDataElementsCount, lineType);
            ++CurrentPos;
            return pline;
        }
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
    unsigned GetSize() const { return (unsigned)Lines.GetSize(); }
    void ResetCache();
    void ClearLines() {
        InvalidateCache();
        RemoveLines(0, (unsigned)Lines.GetSize());
    }
    ConstIterator Begin() const { return ConstIterator(*this); }
    Iterator Begin() { return Iterator(*this); }
    ConstIterator BeginVisible(float yOffset) const { return ConstIterator(*this, Geom.FirstVisibleLinePos, yOffset); }
    Iterator BeginVisible(float yOffset) { return Iterator(*this, Geom.FirstVisibleLinePos, yOffset); }
    Scaleform::Render::Text::LineBuffer::ConstIterator Last() const;
    Iterator Last() { return Iterator(*this, (unsigned)Lines.GetSize() - 1); }
    Scaleform::Render::Text::LineBuffer::ConstIterator FindLineByTextPos(unsigned __int64) const;
    Scaleform::Render::Text::LineBuffer::Iterator FindLineByTextPos(unsigned __int64);
    Scaleform::Render::Text::LineBuffer::ConstIterator FindLineAtYOffset(float) const;
    Scaleform::Render::Text::LineBuffer::Iterator FindLineAtYOffset(float);
    Scaleform::Render::Text::LineBuffer::Iterator FindLineAtOffset(const Scaleform::Render::Point<float> &);
    void SetVisibleRect(const Rect<float> &rect) { Geom.VisibleRect = rect; }
    const Scaleform::Render::Text::LineBuffer::Line * GetLine(unsigned int) const;
    Scaleform::Render::Text::LineBuffer::Line * GetLine(unsigned int);
    Scaleform::Render::Text::LineBuffer::Line * InsertNewLine(unsigned int, unsigned int, unsigned int, Scaleform::Render::Text::LineBuffer::LineType);
    void RemoveLines(unsigned int, unsigned int);
    static unsigned int CalcLineSize(unsigned int, unsigned int, Scaleform::Render::Text::LineBuffer::LineType);
    void SetFirstVisibleLine(unsigned int);
    unsigned GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }
    unsigned int GetVScrollOffsetInFixp() const;
    void SetHScrollOffset(unsigned int);
    unsigned GetHScrollOffset() const { return Geom.HScrollOffset; }
    void InvalidateCache() { Geom.InvalidateCache(); }
    void ValidateCache() { Geom.ValidateCache(); }
    bool IsCacheInvalid() const { return Geom.IsCacheInvalid(); }
    void SetBatchHasUnderline() { Geom.SetBatchHasUnderline(); }
    void ClearBatchHasUnderline() { Geom.ClearBatchHasUnderline(); }
    bool HasBatchUnderline() const { return Geom.HasBatchUnderline(); }
    void SetStaticText() { Geom.SetStaticText(); }
    bool IsStaticText() const { return Geom.IsStaticText(); }
    bool IsLineVisible(unsigned int, float) const;
    bool IsLineVisible(unsigned lineIndex) const { return IsLineVisible(lineIndex, -(float)GetVScrollOffsetInFixp()); }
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
