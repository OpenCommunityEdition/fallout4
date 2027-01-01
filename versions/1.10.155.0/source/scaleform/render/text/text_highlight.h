#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_color.h"

namespace Scaleform { struct ArrayDefaultPolicy; }
namespace Scaleform { namespace Render { class Color; }}
namespace Scaleform { namespace Render { namespace Text { class CompositionStringBase; class Highlighter; class HighlighterPosIterator; class HighlighterRangeIterator; struct HighlightDesc; struct HighlightInfo; }}}

namespace Scaleform {

namespace Render {

namespace Text {

struct HighlightInfo : public Scaleform::NewOverrideBase<74> {
    enum UnderlineStyle {
        Underline_None,
        Underline_Single,
        Underline_Thick,
        Underline_Dotted,
        Underline_DottedThick,
        Underline_DitheredSingle,
        Underline_DitheredThick,
    };
    HighlightInfo(Scaleform::Render::Text::HighlightInfo::UnderlineStyle);
    HighlightInfo();
    void Reset() {
        TextColor.Raw = 0;
        UnderlineColor.Raw = 0;
        BackgroundColor.Raw = 0;
        Flags = 0;
    }
    void Append(const Scaleform::Render::Text::HighlightInfo &);
    void Prepend(const Scaleform::Render::Text::HighlightInfo &);
    bool IsEqualWithFlags(const Scaleform::Render::Text::HighlightInfo &, unsigned int);
    void SetSingleUnderline();
    bool IsSingleUnderline() const;
    void SetThickUnderline();
    bool IsThickUnderline() const;
    void SetDottedUnderline();
    bool IsDottedUnderline() const;
    void SetDottedThickUnderline();
    bool IsDottedThickUnderline() const;
    void SetDitheredSingleUnderline();
    bool IsDitheredSingleUnderline() const;
    void SetDitheredThickUnderline();
    bool IsDitheredThickUnderline() const;
    Scaleform::Render::Text::HighlightInfo::UnderlineStyle GetUnderlineStyle() const {
        return static_cast<Scaleform::Render::Text::HighlightInfo::UnderlineStyle>(Flags & 7);
    }
    bool HasUnderlineStyle() const { return (Flags & 7) != 0; }
    void ClearUnderlineStyle() { Flags &= ~0x7; }
    void SetUnderlineStyle(Scaleform::Render::Text::HighlightInfo::UnderlineStyle);
    void SetBackgroundColor(const Scaleform::Render::Color &);
    Scaleform::Render::Color GetBackgroundColor() const;
    void ClearBackgroundColor();
    bool HasBackgroundColor() const;
    void SetTextColor(const Scaleform::Render::Color &arColor) {
        Flags |= 0x10;
        TextColor.Raw = arColor.Raw;
    }
    Scaleform::Render::Color GetTextColor() const;
    void ClearTextColor();
    bool HasTextColor() const;
    void SetUnderlineColor(const Scaleform::Render::Color &);
    Scaleform::Render::Color GetUnderlineColor() const;
    void ClearUnderlineColor();
    bool HasUnderlineColor() const { return (Flags >> 5) & 1; }
    Scaleform::Render::Color BackgroundColor;  // 0x0
    Scaleform::Render::Color TextColor;  // 0x4
    Scaleform::Render::Color UnderlineColor;  // 0x8
    unsigned char Flags;  // 0xc
};

struct HighlightDesc {
    HighlightDesc(__int64, unsigned __int64);
    HighlightDesc();
    bool ContainsPos(unsigned __int64 aiValue) const { return Length != 0 && aiValue >= StartPos && aiValue < StartPos + Length; }
    bool ContainsIndex(unsigned __int64 aiValue) const {
        return GlyphNum != 0 && aiValue >= AdjStartPos && aiValue < AdjStartPos + GlyphNum;
    }
    bool IsEmpty() const { return Length == 0; }
    unsigned __int64 StartPos;  // 0x0
    unsigned __int64 Length;  // 0x8
    __int64 Offset;  // 0x10
    unsigned __int64 AdjStartPos;  // 0x18
    unsigned __int64 GlyphNum;  // 0x20
    unsigned int Id;  // 0x28
    Scaleform::Render::Text::HighlightInfo Info;  // 0x2c
};

class HighlighterPosIterator {
    void InitCurDesc();
public:
    HighlighterPosIterator(const Scaleform::Render::Text::Highlighter *, unsigned __int64, unsigned __int64);
    HighlighterPosIterator();
    const Scaleform::Render::Text::HighlightDesc & operator*() const { return CurDesc; }
    void operator++();
    void operator++(int);
    void operator+=(unsigned __int64);
    bool IsFinished() const;
private:
    const Scaleform::Render::Text::Highlighter * pManager;  // 0x0
    unsigned __int64 CurAdjStartPos;  // 0x8
    unsigned __int64 NumGlyphs;  // 0x10
    Scaleform::Render::Text::HighlightDesc CurDesc;  // 0x18
};

class HighlighterRangeIterator {
    void InitCurDesc();
public:
    HighlighterRangeIterator(const Scaleform::Render::Text::Highlighter *, unsigned __int64, unsigned int);
    HighlighterRangeIterator(const Scaleform::Render::Text::Highlighter *, unsigned int);
    Scaleform::Render::Text::HighlightDesc operator*();
    void operator++();
    void operator++(int);
    bool IsFinished() const;
private:
    const Scaleform::Render::Text::Highlighter * pManager;  // 0x0
    unsigned __int64 CurTextPos;  // 0x8
    unsigned __int64 CurRangeIndex;  // 0x10
    Scaleform::Render::Text::HighlightDesc CurDesc;  // 0x18
    unsigned int Flags;  // 0x58
};

class Highlighter : public Scaleform::NewOverrideBase<74> {
public:
    Highlighter();
    bool IsEmpty() const;
    Scaleform::Render::Text::HighlightDesc * CreateNewHighlighter(Scaleform::Render::Text::HighlightDesc *);
    Scaleform::Render::Text::HighlightDesc * CreateHighlighter(const Scaleform::Render::Text::HighlightDesc &);
    Scaleform::Render::Text::HighlightDesc * CreateEmptyHighlighter(unsigned int *);
    Scaleform::Render::Text::HighlightDesc GetHighlighter(unsigned int) const;
    Scaleform::Render::Text::HighlightDesc * GetHighlighterPtr(unsigned int);
    bool SetHighlighter(unsigned int, const Scaleform::Render::Text::HighlightInfo &);
    bool FreeHighlighter(unsigned int);
    Scaleform::Render::Text::HighlighterPosIterator GetPosIterator(unsigned __int64, unsigned __int64) const;
    Scaleform::Render::Text::HighlighterRangeIterator GetRangeIterator(unsigned __int64, unsigned int) const;
    void UpdateGlyphIndices(const Scaleform::Render::Text::CompositionStringBase *);
    void Invalidate() {
        Valid = false;
        HasUnderline = 0;
    }
    void Validate() { Valid = true; }
    bool IsValid() const { return Valid; }
    bool HasUnderlineHighlight() const;
    void Add(Scaleform::Render::Text::HighlightDesc &);
    void Remove(const Scaleform::Render::Text::HighlightDesc &);
    void SetSelectColor(const Scaleform::Render::Color &);
    bool IsAnyCharSelected(unsigned __int64, unsigned __int64);
protected:
    Scaleform::ArrayLH<Scaleform::Render::Text::HighlightDesc, 2, Scaleform::ArrayDefaultPolicy> Highlighters;  // 0x0
    unsigned int LastId;  // 0x18
    unsigned __int64 CorrectionPos;  // 0x20
    unsigned __int64 CorrectionLen;  // 0x28
    bool Valid;  // 0x30
    char HasUnderline;  // 0x31
};

}  // namespace Text

}  // namespace Render

}  // namespace Scaleform
