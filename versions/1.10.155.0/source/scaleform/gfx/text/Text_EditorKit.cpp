#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/text/text_editorkit.h"
#include "scaleform/kernel/sf_autoptr.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_types2d.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_styledtext.h"

Scaleform::GFx::Text::EditorKit::EditorKit(Scaleform::Render::Text::DocView *pdocview) : pDocView(pdocview), Flags(0) {
    CursorTimer = 0.0;
    CursorPos = 0;
    CursorColor = 0xFF000000;
    LastAdvanceTime = 0.0;
    LastHorizCursorPos = -1.0f;
    LastClickTime = 0;
    CursorRect.Value.SetRect(0.0f, 0.0f, Scaleform::Render::Size<float>(0.0f, 0.0f));
    ActiveSelectionBkColor = 0xFF000000;
    ActiveSelectionTextColor = 0xFFFFFFFF;
    InactiveSelectionBkColor = 4286611584;
    InactiveSelectionTextColor = 0xFFFFFFFF;
    pdocview->SetEditorKit(this);
}

namespace Scaleform { namespace GFx { namespace Text {

EditorKit::~EditorKit() {}

}}}  // namespace Scaleform::GFx::Text

void Scaleform::GFx::Text::EditorKit::Advance(double timer) {
    double delta = timer - LastAdvanceTime;
    LastAdvanceTime = timer;
    if (HasCursor()) {
        if (CursorTimer + delta > 0.5) {
            if (!IsCursorTimerBlocked()) {
                if (IsCursorBlink())
                    ClearCursorBlink();
                else
                    SetCursorBlink();
                if (pDocView->GetDocumentListener())
                    pDocView->GetDocumentListener()->Editor_OnCursorBlink(*this, IsCursorBlink());
            }
            CursorTimer = 0.0;
            ClearCursorTimerBlocked();
        } else {
            CursorTimer += delta;
        }
    }
    if (IsMouseCaptured()) {
        if (LastMousePos.y <= pDocView->GetViewRect().y1) {
            unsigned int line = pDocView->GetVScrollOffsetValue();
            if (line > 0) {
                unsigned __int64 pos = pDocView->GetCursorPosInLine(line - 1, LastMousePos.y);
                if (pos != CursorPos)
                    SetCursorPos(pos);
            }
        } else if (LastMousePos.y >= pDocView->GetViewRect().y2) {
            unsigned int uiValue = pDocView->GetBottomVScroll() + 1;
            if (uiValue < pDocView->GetLinesCount()) {
                unsigned __int64 otherPos = pDocView->GetCursorPosInLine(uiValue, LastMousePos.y);
                if (otherPos != CursorPos)
                    SetCursorPos(otherPos);
            }
        }
    }
}

namespace Scaleform { namespace GFx { namespace Text {

void EditorKit::ResetBlink(bool abValue, bool abValue2) {
    if (!IsReadOnly() && abValue)
        Flags |= 8;
    else
        Flags &= ~0x8;
    CursorTimer = 0.0;
    if (abValue2)
        Flags |= 0x10;
}

void EditorKit::OnMouseUp(float afValue, float afValue2, int aiValue) {
    if ((static_cast<unsigned char>(aiValue) & 1) == 0)
        Flags &= ~0x20;
}

void EditorKit::OnSetFocus() {
    pDocView->SetSelectionTextColor(ActiveSelectionTextColor);
    pDocView->SetSelectionBackgroundColor(ActiveSelectionBkColor);
    Flags |= 0x400;
}

void EditorKit::OnKillFocus() {
    pDocView->SetSelectionTextColor(InactiveSelectionTextColor);
    pDocView->SetSelectionBackgroundColor(InactiveSelectionBkColor);
    Flags &= ~0x460;
}

void EditorKit::InvalidateSelectionColors() {
    if ((Flags & 0x400) != 0) {
        pDocView->SetSelectionTextColor(ActiveSelectionTextColor);
        pDocView->SetSelectionBackgroundColor(ActiveSelectionBkColor);
    } else {
        pDocView->SetSelectionTextColor(InactiveSelectionTextColor);
        pDocView->SetSelectionBackgroundColor(InactiveSelectionBkColor);
    }
}

}}}  // namespace Scaleform::GFx::Text

void Scaleform::GFx::Text::EditorKit::ReleaseCompositionString() {
    CompositionString *pCompositionString = pComposStr;
    if (pCompositionString) {
        pCompositionString->AddRef();
        CompositionString *pOtherCompositionString = pComposStr;
        pComposStr.Clear();
        pOtherCompositionString->Reformat();
        if (pOtherCompositionString)
            pOtherCompositionString->Release();
    }
}

namespace Scaleform { namespace GFx { namespace Text {

unsigned __int64 EditorKit::TextPos2GlyphOffset(unsigned __int64 aiValue) {
    if (HasCompositionString() && aiValue > pComposStr->GetPosition())
        return pComposStr->GetLength() + aiValue;
    return aiValue;
}

unsigned __int64 EditorKit::TextPos2GlyphPos(unsigned __int64 aiValue) {
    if (HasCompositionString() && aiValue >= pComposStr->GetPosition())
        return pComposStr->GetLength() + aiValue;
    return aiValue;
}

unsigned __int64 EditorKit::GlyphPos2TextPos(unsigned __int64 aiValue) {
    if (HasCompositionString() && aiValue > pComposStr->GetPosition()) {
        if (aiValue >= pComposStr->GetPosition() + pComposStr->GetLength())
            return aiValue - pComposStr->GetLength();
        return pComposStr->GetPosition();
    }
    return aiValue;
}

const String *EditorKit::GetRestrict() const {
    if (pRestrict.GetPtr())
        return &pRestrict.GetPtr()->RestrictString;
    return 0;
}

void CompositionString::SetText(const wchar_t *apValue, unsigned __int64 aiValue) {
    ClearHighlighting();
    String.Clear();
    String.SetText(GetAllocator(), apValue, aiValue);
    String.SetTextFormat(GetAllocator(), *pDefaultFormat, 0, String.GetSize());
    String.AppendTermNull(GetAllocator(), pDefaultFormat);
    Reformat();
}

void CompositionString::SetPosition(unsigned __int64 aiValue) {
    String.SetStartIndex(aiValue);
    Reformat();
}

void CompositionString::UseStyles(const IMEStyle &arIMEStyle) {
    Styles.Unite(arIMEStyle);
}

void CompositionString::ClearHighlighting() {
    HasHighlightingFlag = false;
    Render::Text::Highlighter *pCreateHighlighterManager = pEditorKit->GetDocument()->CreateHighlighterManager();
    for (unsigned __int64 i = 0; i < HighlightIdsUsed; ++i) {
        Render::Text::HighlightDesc *pHighlighterPtr = pCreateHighlighterManager->GetHighlighterPtr(HighlightIds[i]);
        pHighlighterPtr->StartPos = 0;
        pHighlighterPtr->Length = 0;
        pEditorKit->GetDocument()->UpdateHighlight(*pHighlighterPtr);
    }
    HighlightIdsUsed = 0;
}

}}}  // namespace Scaleform::GFx::Text
