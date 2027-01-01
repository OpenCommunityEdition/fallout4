#pragma once
#include "scaleform/kernel/sf_hash.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_linebuffer.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { class Log; template <class T> class IdentityHash; }
namespace Scaleform { namespace Render { class Font; }}
namespace Scaleform { namespace Render { namespace Text { class CompositionStringBase; class DocView; class FontHandle; class Paragraph; class ParagraphFormat; class TextFormat; }}}

namespace Scaleform {

namespace Render {

namespace Text {

struct ImageSubstCmp {
    struct Comparable {
        Comparable(const wchar_t *, unsigned __int64);
        const wchar_t * Str;  // 0x0
        unsigned __int64 MaxSize;  // 0x8
    };
    static int StrCompare(const wchar_t *, unsigned __int64, const wchar_t *, unsigned __int64, bool);
    static int InsLess(const Scaleform::Render::Text::DocView::ImageSubstitutor::Element &, const Scaleform::Render::Text::ImageSubstCmp::Comparable &);
    static int Less(const Scaleform::Render::Text::DocView::ImageSubstitutor::Element &, const Scaleform::Render::Text::ImageSubstCmp::Comparable &);
    static int Equals(const Scaleform::Render::Text::DocView::ImageSubstitutor::Element &, const Scaleform::Render::Text::ImageSubstCmp::Comparable &);
};

class RightToLeftIterator {
public:
    RightToLeftIterator(const Scaleform::Render::Text::Paragraph &, const wchar_t *, unsigned int, const unsigned int *, const bool *);
    RightToLeftIterator();
    void Init(const Scaleform::Render::Text::Paragraph &, const wchar_t *, unsigned int, const unsigned int *, const bool *);
    bool IsFinished() const;
    const Scaleform::Render::Text::Paragraph::CharacterInfo & operator*() const;
    Scaleform::Render::Text::Paragraph::CharacterInfo & operator*();
    const Scaleform::Render::Text::Paragraph::CharacterInfo * operator->() const;
    Scaleform::Render::Text::Paragraph::CharacterInfo * operator->();
    void operator++(int);
    void operator++();
    void operator+=(unsigned __int64);
    const wchar_t * GetRemainingTextPtr(unsigned __int64 *) const;
    unsigned __int64 GetCurTextIndex() const;
protected:
    const Scaleform::Render::Text::Paragraph * pParagraph;  // 0x0
    const wchar_t * ParaText;  // 0x8
    const unsigned int * IndexMap;  // 0x10
    const bool * MirroredBits;  // 0x18
    unsigned int ParaLen;  // 0x20
    int Index;  // 0x24
    unsigned int VIndex;  // 0x28
    Scaleform::Render::Text::Paragraph::CharacterInfo PlaceHolder;  // 0x30
};

class GFxLineCursor {
public:
    GFxLineCursor(Scaleform::Render::Text::DocView *, const Scaleform::Render::Text::Paragraph *);
    GFxLineCursor();
    ~GFxLineCursor();
    bool IsRightToLeft() const;
    bool IsFinished() const;
    void operator++();
    void operator+=(unsigned int);
    bool IsInsideComposStr() const;
    const Scaleform::Render::Text::Paragraph::CharacterInfo & operator*();
    float GetPrevGlyphAdvanceAdj(wchar_t) const;
    void Reset();
    void TrackFontParams(Scaleform::Render::Font *, float);
    const wchar_t * GetRemainingTextPtr(unsigned __int64 *) const;
    Scaleform::Render::Text::LineBuffer::GlyphEntry * pPrevGrec;  // 0x0
    Scaleform::Ptr<Scaleform::Render::Text::FontHandle> pLastFont;  // 0x8
    unsigned int LastCharCode;  // 0x10
    unsigned int LastGlyphIndex;  // 0x14
    float LastAdvance;  // 0x18
    int LastGlyphWidth;  // 0x1c
    int FirstGlyphWidth;  // 0x20
    unsigned long LastColor;  // 0x24
    Scaleform::Ptr<Scaleform::Render::Text::CompositionStringBase> pComposStr;  // 0x28
    unsigned __int64 ComposStrPosition;  // 0x30
    unsigned __int64 ComposStrLength;  // 0x38
    unsigned __int64 ComposStrCurPos;  // 0x40
    Scaleform::Render::Text::DocView * pDocView;  // 0x48
    const Scaleform::Render::Text::Paragraph * pParagraph;  // 0x50
    int LineWidth;  // 0x58
    int LineWidthWithoutTrailingSpaces;  // 0x5c
    unsigned int LineLength;  // 0x60
    float MaxFontAscent;  // 0x64
    float MaxFontDescent;  // 0x68
    float MaxFontLeading;  // 0x6c
    Scaleform::Render::Text::Paragraph::CharactersIterator CharIter;  // 0x70
    Scaleform::Render::Text::Paragraph::CharacterInfo CharInfoHolder;  // 0xb0
    int Indent;  // 0xc8
    int LeftMargin;  // 0xcc
    int RightMargin;  // 0xd0
    Scaleform::Render::Text::LineBuffer::GlyphInserter GlyphIns;  // 0xd8
    unsigned int NumOfSpaces;  // 0xf8
    unsigned int NumOfTrailingSpaces;  // 0xfc
    float FontScaleFactor;  // 0x100
    Scaleform::Render::Text::RightToLeftIterator RLCharIter;  // 0x108
    bool RightToLeft;  // 0x150
    bool LastKerning;  // 0x151
    bool LineHasNewLine;  // 0x152
    unsigned __int64 NumChars;  // 0x158
};

class ParagraphFormatter {
public:
    void FinalizeLine();
    void InitParagraph(const Scaleform::Render::Text::Paragraph &);
    void InitBidiText();
    void InitCustomWordWrapping();
    float GetActualFontSize();
    bool CheckWordWrap();
    bool HandleCustomWordWrap();
    void TreatBidirectionalTextInLine();
    ParagraphFormatter(Scaleform::Render::Text::DocView *, Scaleform::Log *);
    ~ParagraphFormatter();
    void Format(const Scaleform::Render::Text::Paragraph &);
private:
    Scaleform::Render::Text::DocView * pDocView;  // 0x0
    const Scaleform::Render::Text::Paragraph * pParagraph;  // 0x8
    const Scaleform::Render::Text::ParagraphFormat * pParaFormat;  // 0x10
    Scaleform::Render::Text::LineBuffer::Line * pTempLine;  // 0x18
    Scaleform::Render::Text::GFxLineCursor LineCursor;  // 0x20
    Scaleform::HashIdentityDH<const Scaleform::Render::Text::TextFormat *, Scaleform::Ptr<Scaleform::Render::Text::FontHandle>, 74, Scaleform::IdentityHash<const Scaleform::Render::Text::TextFormat *> > FontCache;  // 0x180
    Scaleform::Render::Text::DocView::FindFontInfo FindFontInfo;  // 0x190
    Scaleform::Render::Text::GFxLineCursor StartPoint;  // 0x1b0
    Scaleform::Render::Text::GFxLineCursor HalfPoint;  // 0x310
    Scaleform::Render::Text::GFxLineCursor WordWrapPoint;  // 0x470
    float TextRectWidth;  // 0x5d0
    unsigned int TabStopsNum;  // 0x5d4
    unsigned int TabStopsIndex;  // 0x5d8
    unsigned int DeltaText;  // 0x5dc
    int Pass;  // 0x5e0
    bool HyphenationRequested;  // 0x5e4
    unsigned int RequestedWordWrapPos;  // 0x5e8
    bool HasLineFormatHandler;  // 0x5ec
    wchar_t TextBufForCustomFormat[256];  // 0x5ee
    wchar_t * pTextBufForCustomFormat;  // 0x7f0
    unsigned __int64 TextBufLen;  // 0x7f8
    unsigned int NewLen;  // 0x800
    unsigned int NewSize;  // 0x804
    wchar_t * NewParaText;  // 0x808
    unsigned int * IndexMap;  // 0x810
    bool * MirroredBits;  // 0x818
    Scaleform::Render::Font * pFont;  // 0x820
    Scaleform::Ptr<Scaleform::Render::Text::FontHandle> pFontHandle;  // 0x828
    float Scale;  // 0x830
    int GlyphIndex;  // 0x834
    float GlyphAdvance;  // 0x838
    int LastAdvance;  // 0x83c
    int GlyphWidth;  // 0x840
    int AdjLineWidth;  // 0x844
    int NewLineWidth;  // 0x848
    float FontSize;  // 0x84c
    bool isSpace;  // 0x850
    bool isNbsp;  // 0x851
public:
    Scaleform::Render::Text::LineBuffer::Iterator * pLinesIter;  // 0x858
    unsigned char TempLineBuff[1024];  // 0x860
    Scaleform::Render::Text::LineBuffer::Line * pDynLine;  // 0xc60
    int NextOffsetY;  // 0xc68
    int ParaYOffset;  // 0xc6c
    Scaleform::Log * pLog;  // 0xc70
    int ParaWidth;  // 0xc78
    int ParaHeight;  // 0xc7c
    unsigned int ParaLines;  // 0xc80
    bool NeedRecenterLines;  // 0xc84
    bool ForceVerticalCenterAutoSize;  // 0xc85
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
