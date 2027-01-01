#pragma once
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_range.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/render_textlayout.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_linebuffer.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { class KeyModifiers; class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class ArrayLH; template <class T> class RangeData; }
namespace Scaleform { namespace GFx { class Clipboard; class TextKeyMap; }}
namespace Scaleform { namespace GFx { namespace Text { class CompositionString; class EditorKit; struct IMEStyle; }}}
namespace Scaleform { namespace Render { template <class T> class Matrix2x4; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace Text { class Allocator; class DocView; class TextFormat; }}}

namespace Scaleform {

namespace GFx {

namespace Text {

struct IMEStyle : public Scaleform::NewOverrideBase<325> {
    enum Category {
        SC_CompositionSegment,
        SC_ClauseSegment,
        SC_ConvertedSegment,
        SC_PhraseLengthAdj,
        SC_LowConfSegment,
        SC_MaxNum,
    };
    IMEStyle();
    const Scaleform::Render::Text::HighlightInfo & GetElement(unsigned __int64) const;
    bool HasElement(unsigned __int64) const;
    void SetElement(unsigned __int64, const Scaleform::Render::Text::HighlightInfo &);
    void Unite(const Scaleform::GFx::Text::IMEStyle &);
    Scaleform::Render::Text::HighlightInfo HighlightStyles[5];  // 0x0
    unsigned char PresenceMask;  // 0x50
};

class CompositionString : public Scaleform::Render::Text::CompositionStringBase {
public:
    Scaleform::Render::Text::Paragraph * GetSourceParagraph();
    void Reformat();
    CompositionString(Scaleform::GFx::Text::EditorKit * const);
    virtual ~CompositionString();
    virtual Scaleform::Render::Text::Allocator * GetAllocator() const;
    void SetText(const wchar_t *, unsigned __int64);
    virtual const wchar_t * GetText() const;
    void SetPosition(unsigned __int64);
    virtual unsigned __int64 GetPosition() const;
    virtual unsigned __int64 GetLength() const { return String.GetLength(); }
    Scaleform::Render::Text::Paragraph & GetParagraph();
    virtual Scaleform::Render::Text::TextFormat * GetTextFormat(unsigned __int64 index) { return String.GetTextFormatPtr(index); }
    Scaleform::Render::Text::TextFormat * GetDefaultTextFormat() const;
    void SetCursorPosition(unsigned __int64);
    unsigned __int64 GetCursorPosition() const { return CursorPos; }
    void HighlightText(unsigned __int64, unsigned __int64, Scaleform::GFx::Text::IMEStyle::Category);
    void UseStyles(const Scaleform::GFx::Text::IMEStyle &);
    void ClearHighlighting();
    bool HasHighlighting() const;
    static Scaleform::GFx::Text::IMEStyle GetDefaultStyles();
    Scaleform::Ptr<Scaleform::Render::Text::TextFormat> pDefaultFormat;  // 0x10
    Scaleform::GFx::Text::EditorKit * pEditorKit;  // 0x18
    Scaleform::Ptr<Scaleform::Render::Text::Allocator> pAllocator;  // 0x20
    Scaleform::Render::Text::Paragraph String;  // 0x28
    unsigned __int64 CursorPos;  // 0x70
    bool HasHighlightingFlag;  // 0x78
    Scaleform::GFx::Text::IMEStyle Styles;  // 0x7c
    unsigned int HighlightIds[10];  // 0xd0
    unsigned char HighlightIdsUsed;  // 0xf8
};

class EditorKit : public Scaleform::Render::Text::EditorKitBase {
public:
    struct RestrictParams : public Scaleform::NewOverrideBase<325> {
        typedef Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy> > RestrictRangesArrayType;
        Scaleform::RangeDataArray<void *, Scaleform::ArrayLH<Scaleform::RangeData<void *>, 2, Scaleform::ArrayDefaultPolicy> > RestrictRanges;  // 0x0
        Scaleform::StringLH RestrictString;  // 0x18
    };
    typedef Scaleform::Render::Matrix2x4<float> Matrix;
protected:
    virtual void OnDocumentChanged(unsigned int);
    void SetCursorBlink();
    void ClearCursorBlink();
    bool IsCursorBlink() const;
    void SetCursorTimerBlocked();
    void ClearCursorTimerBlocked();
    bool IsCursorTimerBlocked() const;
    void SetMouseCaptured();
    void ClearMouseCaptured();
    void SetShiftPressed();
    void ClearShiftPressed();
    bool IsShiftPressed() const;
    void SetLastDoubleClickFlag();
    void ClearLastDoubleClickFlag();
    bool IsLastDoubleClickFlagSet() const;
    const Scaleform::Render::Text::LineBuffer::GlyphEntry * GetGlyphEntryAtIndex(unsigned __int64, unsigned __int64 *);
    void InvalidateSelectionColors();
    bool ParseRestrict(const char *, unsigned __int64);
public:
    EditorKit(Scaleform::Render::Text::DocView *);
    virtual ~EditorKit();
    virtual void AddDrawCursorInfo(Scaleform::Render::TextLayout::Builder &);
    virtual bool IsReadOnly() const;
    virtual unsigned __int64 TextPos2GlyphOffset(unsigned __int64);
    virtual unsigned __int64 TextPos2GlyphPos(unsigned __int64);
    virtual unsigned __int64 GlyphPos2TextPos(unsigned __int64);
    void SetReadOnly();
    void ClearReadOnly();
    void SetSelectable();
    void ClearSelectable();
    bool IsSelectable() const;
    void SetUseRichClipboard();
    void ClearUseRichClipboard();
    bool DoesUseRichClipboard() const;
    void SetOverwriteMode();
    void ClearOverwriteMode();
    bool IsOverwriteMode() const;
    void SetWideCursor();
    void ClearWideCursor();
    bool IsWideCursor() const;
    void SetFocused();
    void ClearFocused();
    bool IsFocused() const;
    bool IsMouseCaptured() const;
    void Advance(double);
    void UpdateWideCursor();
    void ResetBlink(bool, bool);
    bool HasCursor() const;
    void SetCursorPos(unsigned __int64);
    void SetCursorPos(unsigned __int64, bool);
    unsigned __int64 GetCursorPos() const;
    Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float> > GetCursorRect() const;
    bool ScrollToPosition(unsigned __int64, bool, bool);
    bool ScrollToCursor();
    void OnMouseDown(float, float, int);
    void OnMouseUp(float, float, int);
    void OnMouseMove(float, float);
    bool OnKeyDown(int, const Scaleform::KeyModifiers &);
    bool OnKeyUp(int, const Scaleform::KeyModifiers &);
    bool OnChar(unsigned long);
    void OnSetFocus();
    void OnKillFocus();
    Scaleform::Render::Text::DocView * GetDocument() const;
    void SetClipboard(Scaleform::GFx::Clipboard *);
    void SetKeyMap(Scaleform::GFx::TextKeyMap *);
    bool CalcCursorRectInLineBuffer(unsigned __int64, Scaleform::Render::Rect<float> *, unsigned int *, unsigned int *, bool, Scaleform::Render::Text::LineBuffer::Line::Alignment *);
    bool CalcAbsCursorRectInLineBuffer(unsigned __int64, Scaleform::Render::Rect<float> *, unsigned int *, unsigned int *);
    bool CalcCursorRectOnScreen(unsigned __int64, Scaleform::Render::Rect<float> *, unsigned int *, unsigned int *, bool, Scaleform::Render::Text::LineBuffer::Line::Alignment *);
    bool CalcAbsCursorRectOnScreen(unsigned __int64, Scaleform::Render::Rect<float> *, unsigned int *, unsigned int *);
    void SetSelection(unsigned __int64, unsigned __int64);
    void ClearSelection();
    unsigned __int64 GetBeginSelection() const;
    unsigned __int64 GetEndSelection() const;
    void SetBeginSelection(unsigned __int64);
    void SetEndSelection(unsigned __int64);
    void SetActiveSelectionTextColor(unsigned long);
    void SetActiveSelectionBackgroundColor(unsigned long);
    void SetInactiveSelectionTextColor(unsigned long);
    void SetInactiveSelectionBackgroundColor(unsigned long);
    unsigned long GetActiveSelectionTextColor() const;
    unsigned long GetActiveSelectionBackgroundColor() const;
    unsigned long GetInactiveSelectionTextColor() const;
    unsigned long GetInactiveSelectionBackgroundColor() const;
    void CopyToClipboard(unsigned __int64, unsigned __int64, bool);
    void CutToClipboard(unsigned __int64, unsigned __int64, bool);
    unsigned __int64 PasteFromClipboard(unsigned __int64, unsigned __int64, bool);
    bool SetRestrict(const Scaleform::String &);
    const Scaleform::String * GetRestrict() const;
    void ClearRestrict();
    bool CheckRestrict(wchar_t) const;
    bool HasRestrict() const;
    Scaleform::GFx::Text::CompositionString * CreateCompositionString();
    void ReleaseCompositionString();
    virtual bool HasCompositionString() const;
    virtual Scaleform::GFx::Text::CompositionString * GetCompositionString();
protected:
    Scaleform::Ptr<Scaleform::Render::Text::DocView> pDocView;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::Clipboard> pClipboard;  // 0x18
    Scaleform::Ptr<Scaleform::GFx::TextKeyMap> pKeyMap;  // 0x20
    Scaleform::Ptr<Scaleform::GFx::Text::CompositionString> pComposStr;  // 0x28
    Scaleform::AutoPtr<Scaleform::GFx::Text::EditorKit::RestrictParams> pRestrict;  // 0x30
    unsigned __int64 CursorPos;  // 0x40
    Scaleform::Render::Color CursorColor;  // 0x48
    int SelectPos;  // 0x4c
    Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float> > CursorRect;  // 0x50
    double CursorTimer;  // 0x70
    double LastAdvanceTime;  // 0x78
    float LastHorizCursorPos;  // 0x80
    Scaleform::Render::Point<float> LastMousePos;  // 0x84
    unsigned long LastClickTime;  // 0x8c
    unsigned long ActiveSelectionBkColor;  // 0x90
    unsigned long ActiveSelectionTextColor;  // 0x94
    unsigned long InactiveSelectionBkColor;  // 0x98
    unsigned long InactiveSelectionTextColor;  // 0x9c
    unsigned short Flags;  // 0xa0
};

}  // namespace Text

}  // namespace GFx

}  // namespace Scaleform
