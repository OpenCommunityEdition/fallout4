#pragma once
#include "scaleform/gfx/gfx_loader.h"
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
    IMEStyle() : PresenceMask(0) { }
    const Scaleform::Render::Text::HighlightInfo & GetElement(unsigned __int64 num) const { return HighlightStyles[num]; }
    bool HasElement(unsigned __int64 num) const { return (PresenceMask & (1 << num)) != 0; }
    void SetElement(unsigned __int64 num, const Scaleform::Render::Text::HighlightInfo & styleInfo) {
        PresenceMask |= 1 << num;
        HighlightStyles[num] = styleInfo;
    }

    void Unite(const Scaleform::GFx::Text::IMEStyle & style) {
        for (unsigned i = 0; i < SC_MaxNum; ++i) {
            if (style.HasElement(i))
                SetElement(i, style.GetElement(i));
        }
    }

    Scaleform::Render::Text::HighlightInfo HighlightStyles[5];  // 0x0
    unsigned char PresenceMask;  // 0x50
};

class CompositionString : public Scaleform::Render::Text::CompositionStringBase {
public:
    Scaleform::Render::Text::Paragraph * GetSourceParagraph();
    void Reformat();
    CompositionString(Scaleform::GFx::Text::EditorKit * const);
    virtual ~CompositionString();
    virtual Scaleform::Render::Text::Allocator * GetAllocator() const { return pAllocator; }
    void SetText(const wchar_t *, unsigned __int64);
    virtual const wchar_t * GetText() const { return String.GetText(); }
    void SetPosition(unsigned __int64);
    virtual unsigned __int64 GetPosition() const { return String.GetStartIndex(); }
    virtual unsigned __int64 GetLength() const { return String.GetLength(); }
    Scaleform::Render::Text::Paragraph & GetParagraph() { return String; }
    virtual Scaleform::Render::Text::TextFormat * GetTextFormat(unsigned __int64 index) { return String.GetTextFormatPtr(index); }
    Scaleform::Render::Text::TextFormat * GetDefaultTextFormat() const { return pDefaultFormat; }
    void SetCursorPosition(unsigned __int64);
    unsigned __int64 GetCursorPosition() const { return CursorPos; }
    void HighlightText(unsigned __int64, unsigned __int64, Scaleform::GFx::Text::IMEStyle::Category);
    void UseStyles(const Scaleform::GFx::Text::IMEStyle &);
    void ClearHighlighting();
    bool HasHighlighting() const { return HasHighlightingFlag; }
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
    enum {
        Flags_ReadOnly = 1,
        Flags_Selectable = 2,
        Flags_UseRichClipboard = 4,
        Flags_CursorBlink = 8,
        Flags_CursorTimerBlocked = 0x10,
        Flags_MouseCaptured = 0x20,
        Flags_ShiftPressed = 0x40,
        Flags_OverwriteMode = 0x80,
        Flags_WideCursor = 0x100,
        Flags_LastDoubleClick = 0x200,
        Flags_Focused = 0x400
    };

    virtual void OnDocumentChanged(unsigned int);
    void SetCursorBlink() { Flags |= Flags_CursorBlink; }
    void ClearCursorBlink() { Flags &= ~Flags_CursorBlink; }
    bool IsCursorBlink() const { return (Flags & Flags_CursorBlink) != 0; }
    void SetCursorTimerBlocked() { Flags |= Flags_CursorTimerBlocked; }
    void ClearCursorTimerBlocked() { Flags &= ~Flags_CursorTimerBlocked; }
    bool IsCursorTimerBlocked() const { return (Flags & Flags_CursorTimerBlocked) != 0; }
    void SetMouseCaptured() { Flags |= Flags_MouseCaptured; }
    void ClearMouseCaptured() { Flags &= ~Flags_MouseCaptured; }
    void SetShiftPressed() { Flags |= Flags_ShiftPressed; }
    void ClearShiftPressed() { Flags &= ~Flags_ShiftPressed; }
    bool IsShiftPressed() const { return (Flags & Flags_ShiftPressed) != 0; }
    void SetLastDoubleClickFlag() { Flags |= Flags_LastDoubleClick; }
    void ClearLastDoubleClickFlag() { Flags &= ~Flags_LastDoubleClick; }
    bool IsLastDoubleClickFlagSet() const { return (Flags & Flags_LastDoubleClick) != 0; }
    const Scaleform::Render::Text::LineBuffer::GlyphEntry * GetGlyphEntryAtIndex(unsigned __int64, unsigned __int64 *);
    void InvalidateSelectionColors();
    bool ParseRestrict(const char *, unsigned __int64);
public:
    EditorKit(Scaleform::Render::Text::DocView *);
    virtual ~EditorKit();
    virtual void AddDrawCursorInfo(Scaleform::Render::TextLayout::Builder &);
    virtual bool IsReadOnly() const { return (Flags & Flags_ReadOnly) != 0; }
    virtual unsigned __int64 TextPos2GlyphOffset(unsigned __int64);
    virtual unsigned __int64 TextPos2GlyphPos(unsigned __int64);
    virtual unsigned __int64 GlyphPos2TextPos(unsigned __int64);
    void SetReadOnly() { Flags |= Flags_ReadOnly; }
    void ClearReadOnly() { Flags &= ~Flags_ReadOnly; }
    void SetSelectable() { Flags |= Flags_Selectable; }
    void ClearSelectable() { Flags &= ~Flags_Selectable; }
    bool IsSelectable() const { return (Flags & Flags_Selectable) != 0; }
    void SetUseRichClipboard() { Flags |= Flags_UseRichClipboard; }
    void ClearUseRichClipboard() { Flags &= ~Flags_UseRichClipboard; }
    bool DoesUseRichClipboard() const { return (Flags & Flags_UseRichClipboard) != 0; }
    void SetOverwriteMode() { Flags |= Flags_OverwriteMode; }
    void ClearOverwriteMode() { Flags &= ~Flags_OverwriteMode; }
    bool IsOverwriteMode() const { return (Flags & Flags_OverwriteMode) != 0; }
    void SetWideCursor() { Flags |= Flags_WideCursor; }
    void ClearWideCursor() { Flags &= ~Flags_WideCursor; }
    bool IsWideCursor() const { return (Flags & Flags_WideCursor) != 0; }
    void SetFocused() { Flags |= Flags_Focused; }
    void ClearFocused() { Flags &= ~Flags_Focused; }
    bool IsFocused() const { return (Flags & Flags_Focused) != 0; }
    bool IsMouseCaptured() const { return (Flags & Flags_MouseCaptured) != 0; }
    void Advance(double);
    void UpdateWideCursor();
    void ResetBlink(bool, bool);
    bool HasCursor() const { return !IsReadOnly(); }
    void SetCursorPos(unsigned __int64 pos) { SetCursorPos(pos, IsSelectable()); }
    void SetCursorPos(unsigned __int64, bool);
    unsigned __int64 GetCursorPos() const { return CursorPos; }
    Scaleform::Render::Text::CachedValue<Scaleform::Render::Rect<float> > GetCursorRect() const { return CursorRect; }
    bool ScrollToPosition(unsigned __int64, bool, bool);
    bool ScrollToCursor() { return ScrollToPosition(CursorPos, true, IsWideCursor()); }
    void OnMouseDown(float, float, int);
    void OnMouseUp(float, float, int);
    void OnMouseMove(float, float);
    bool OnKeyDown(int, const Scaleform::KeyModifiers &);
    bool OnKeyUp(int, const Scaleform::KeyModifiers &);
    bool OnChar(unsigned long);
    void OnSetFocus();
    void OnKillFocus();
    Scaleform::Render::Text::DocView * GetDocument() const { return pDocView; }
    void SetClipboard(Scaleform::GFx::Clipboard * pclipbrd) { pClipboard = pclipbrd; }
    void SetKeyMap(Scaleform::GFx::TextKeyMap * pmap) { pKeyMap = pmap; }
    bool CalcCursorRectInLineBuffer(unsigned __int64, Scaleform::Render::Rect<float> *, unsigned int *, unsigned int *, bool, Scaleform::Render::Text::LineBuffer::Line::Alignment *);
    bool CalcAbsCursorRectInLineBuffer(unsigned __int64 charPos, Scaleform::Render::Rect<float> * pcursorRect, unsigned int * plineIndex, unsigned int * pglyphIndex) {
        return CalcCursorRectInLineBuffer(charPos, pcursorRect, plineIndex, pglyphIndex, false, NULL);
    }

    bool CalcCursorRectOnScreen(unsigned __int64, Scaleform::Render::Rect<float> *, unsigned int *, unsigned int *, bool, Scaleform::Render::Text::LineBuffer::Line::Alignment *);
    bool CalcAbsCursorRectOnScreen(unsigned __int64 charPos, Scaleform::Render::Rect<float> * pcursorRect, unsigned int * plineIndex, unsigned int * pglyphIndex) {
        return CalcCursorRectOnScreen(charPos, pcursorRect, plineIndex, pglyphIndex, false, NULL);
    }

    void SetSelection(unsigned __int64, unsigned __int64);
    void ClearSelection() { pDocView->ClearSelection(); }
    unsigned __int64 GetBeginSelection() const { return pDocView->GetBeginSelection(); }
    unsigned __int64 GetEndSelection() const { return pDocView->GetEndSelection(); }
    void SetBeginSelection(unsigned __int64);
    void SetEndSelection(unsigned __int64);
    void SetActiveSelectionTextColor(unsigned long color) {
        ActiveSelectionTextColor = color;
        InvalidateSelectionColors();
    }

    void SetActiveSelectionBackgroundColor(unsigned long color) {
        ActiveSelectionBkColor = color;
        InvalidateSelectionColors();
    }

    void SetInactiveSelectionTextColor(unsigned long color) {
        InactiveSelectionTextColor = color;
        InvalidateSelectionColors();
    }

    void SetInactiveSelectionBackgroundColor(unsigned long color) {
        InactiveSelectionBkColor = color;
        InvalidateSelectionColors();
    }

    unsigned long GetActiveSelectionTextColor() const { return ActiveSelectionTextColor; }
    unsigned long GetActiveSelectionBackgroundColor() const { return ActiveSelectionBkColor; }
    unsigned long GetInactiveSelectionTextColor() const { return InactiveSelectionTextColor; }
    unsigned long GetInactiveSelectionBackgroundColor() const { return InactiveSelectionBkColor; }
    void CopyToClipboard(unsigned __int64, unsigned __int64, bool);
    void CutToClipboard(unsigned __int64, unsigned __int64, bool);
    unsigned __int64 PasteFromClipboard(unsigned __int64, unsigned __int64, bool);
    bool SetRestrict(const Scaleform::String &);
    const Scaleform::String * GetRestrict() const;
    void ClearRestrict();
    bool CheckRestrict(wchar_t) const;
    bool HasRestrict() const { return pRestrict.GetPtr() != NULL; }
    Scaleform::GFx::Text::CompositionString * CreateCompositionString();
    void ReleaseCompositionString();
    virtual bool HasCompositionString() const { return pComposStr && pComposStr->GetText(); }
    virtual Scaleform::GFx::Text::CompositionString * GetCompositionString() { return pComposStr; }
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
