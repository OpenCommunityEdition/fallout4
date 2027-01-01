#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_font.h"
#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_docview.local.h"
#include "scaleform/render/text/text_fontmanager.h"
#include "scaleform/render/text/text_linebuffer.h"
#include "scaleform/render/text/text_styledtext.h"

namespace Scaleform { unsigned __int64 SFwcslen(const wchar_t *); }

namespace Scaleform { namespace Render { namespace Text {

ImageSubstCmp::Comparable::Comparable(const wchar_t *apValue, unsigned __int64 aiValue) : Str(apValue), MaxSize(aiValue) {}

void DocView::SetText(const char *apString, unsigned __int64 aiValue) {
    pDocument->SetText(apString, aiValue);
    OnDocumentChanged(262);
}

void DocView::SetText(const wchar_t *apValue, unsigned __int64 aiValue) {
    pDocument->SetText(apValue, aiValue);
    OnDocumentChanged(262);
}

void DocView::SetTextFormat(const TextFormat &arTextFormat, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    RTFlags &= ~0x10;
    pDocument->SetTextFormat(arTextFormat, aiValue, aiValue2);
    OnDocumentChanged(1);
}

void DocView::SetParagraphFormat(const ParagraphFormat &arParagraphFormat, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    pDocument->SetParagraphFormat(arParagraphFormat, aiValue, aiValue2);
    OnDocumentChanged(1);
}

void DocView::DocumentText::OnParagraphRemoving(const Paragraph &arParagraph) {
    pDocument->OnDocumentParagraphRemoving(arParagraph);
}

void DocView::DocumentText::OnTextInserting(unsigned __int64 aiValue, unsigned __int64 aiValue2, const wchar_t *apValue) {
    pDocument->OnDocumentChanged(2);
}

void DocView::DocumentText::OnTextInserting(unsigned __int64 aiValue, unsigned __int64 aiValue2, const char *apString) {
    pDocument->OnDocumentChanged(2);
}

void DocView::DocumentText::OnTextRemoving(unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    pDocument->OnDocumentChanged(2);
}

String DocView::GetText() const {
    return pDocument->GetText();
}

String &DocView::GetText(String *apString) const {
    return pDocument->GetText(apString);
}

String DocView::GetHtml() const {
    return pDocument->GetHtml();
}

String &DocView::GetHtml(String *apString) const {
    return pDocument->GetHtml(apString);
}

StringBuffer &DocView::GetHtml(StringBuffer *apStringBuffer) const {
    return pDocument->GetHtml(apStringBuffer);
}

void DocView::AppendHtml(const wchar_t *apValue, unsigned __int64 aiValue, bool abValue,
                         ArrayDH<StyledText::HTMLImageTagInfo, 2, ArrayDefaultPolicy> *apArrayDH) {
    pDocument->ParseHtml(apValue, aiValue == 0xFFFFFFFFFFFFFFFF ? SFwcslen(apValue) : aiValue, apArrayDH,
        (Flags & ViewNotify_ScrollingParamsChange) ? true : false, abValue, 0, 0, 0);
    OnDocumentChanged(6);
}

unsigned __int64 DocView::InsertText(const wchar_t *apValue, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return pDocument->InsertString(apValue, aiValue, aiValue2, StyledText::NLP_ReplaceCRLF);
}

unsigned __int64 DocView::ReplaceTextA(const wchar_t *apValue, unsigned __int64 aiValue, unsigned __int64 aiValue2,
                                       unsigned __int64 aiValue3) {
    pDocument->Remove(aiValue, aiValue2 >= aiValue ? aiValue2 - aiValue : 0);
    return pDocument->InsertString(apValue, aiValue, aiValue3, StyledText::NLP_ReplaceCRLF);
}

void DocView::OnDocumentChanged(unsigned int auiValue) {
    if ((auiValue & 0x100) != 0)
        RTFlags |= ViewNotify_TextChange;
    else
        RTFlags |= ViewNotify_FormatChange;
}

RightToLeftIterator::RightToLeftIterator() : pParagraph(0), ParaText(0), IndexMap(0), MirroredBits(0), ParaLen(0), Index(-1), VIndex(0) {
    PlaceHolder.Index = 0;
    PlaceHolder.Character = 0;
}

void RightToLeftIterator::Init(const Paragraph &arParagraph, const wchar_t *apValue, unsigned int auiValue, const unsigned int *apValue2,
                               const bool *apValue3) {
    pParagraph = &arParagraph;
    ParaText = apValue;
    IndexMap = apValue2;
    ParaLen = auiValue;
    MirroredBits = apValue3;
    VIndex = 0;
    Index = auiValue - 1;
}

const wchar_t *RightToLeftIterator::GetRemainingTextPtr(unsigned __int64 *apValue) const {
    *apValue = 0;
    return 0;
}

GFxLineCursor::~GFxLineCursor() {}

bool GFxLineCursor::IsRightToLeft() const {
    return RightToLeft;
}

float GFxLineCursor::GetPrevGlyphAdvanceAdj(wchar_t aiValue) const {
    if (pPrevGrec)
        return pLastFont->GetFont()->GetKerningAdjustment(LastCharCode, aiValue);
    return 0.0f;
}

void GFxLineCursor::Reset() {
    pPrevGrec = 0;
    MaxFontDescent = 0.0f;
    MaxFontLeading = 0.0f;
    LineLength = 0;
    MaxFontAscent = 0.0f;
    LastAdvance = 0.0f;
    LastKerning = false;
    LineHasNewLine = false;
    LineWidthWithoutTrailingSpaces = 0;
    NumOfSpaces = 0;
    NumOfTrailingSpaces = 0;
    NumChars = 0;
    LastCharCode = 0;
}

const wchar_t *GFxLineCursor::GetRemainingTextPtr(unsigned __int64 *apValue) const {
    if (RightToLeft) {
        *apValue = 0;
        return 0;
    }
    return CharIter.GetRemainingTextPtr(apValue);
}

bool DocView::SetHScrollOffset(unsigned int auiValue) {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    unsigned int uiMaxHScrollValue = GetMaxHScrollValue();
    unsigned int uiValue = auiValue > uiMaxHScrollValue ? uiMaxHScrollValue : auiValue;
    if (mLineBuffer.Geom.HScrollOffset != uiValue) {
        mLineBuffer.SetHScrollOffset(uiValue);
        if (pDocumentListener)
            pDocumentListener->View_OnHScroll(*this, uiValue);
        return true;
    }
    return false;
}

bool DocView::SetVScrollOffset(unsigned int auiValue) {
    unsigned int uiMaxVScroll = GetMaxVScroll();
    unsigned int uiValue = auiValue > uiMaxVScroll ? uiMaxVScroll : auiValue;
    if (mLineBuffer.Geom.FirstVisibleLinePos != uiValue) {
        mLineBuffer.SetFirstVisibleLine(uiValue);
        if (pDocumentListener)
            pDocumentListener->View_OnVScroll(*this, uiValue);
        return true;
    }
    return false;
}

unsigned int DocView::GetHScrollOffset() {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    return mLineBuffer.Geom.HScrollOffset;
}

unsigned int DocView::GetVScrollOffset() {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    return mLineBuffer.Geom.FirstVisibleLinePos;
}

float DocView::GetTextWidth() {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    if (TextWidth != 0)
        return static_cast<float>(TextWidth);
    return 0.0f;
}

float DocView::GetTextHeight() {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    if (TextHeight != 0)
        return static_cast<float>(TextHeight);
    return 0.0f;
}

unsigned int DocView::GetLinesCount() {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    return mLineBuffer.GetSize();
}

unsigned int DocView::GetMaxVScrollValue() const {
    return MaxVScroll.Value;
}

unsigned int DocView::GetMaxHScroll() {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    return GetMaxHScrollValue();
}

bool DocView::IsReadOnly() const {
    return !pEditorKit || pEditorKit->IsReadOnly();
}

bool DocView::ForceReformat() {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
        return true;
    }
    return false;
}

const Rect<float> &DocView::GetViewRect() {
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    return ViewRect;
}

unsigned __int64 DocView::GetCursorPosInLine(unsigned int auiValue, float afValue) {
    if (auiValue >= mLineBuffer.GetSize())
        return 0xFFFFFFFFFFFFFFFF;
    if ((RTFlags & 3) != 0) {
        Format();
        RTFlags &= ~0x3;
    }
    return GetCursorPosInLineByOffset(auiValue, afValue);
}

bool DocView::RemoveHighlight(int aiValue) {
    if (pHighlight)
        return pHighlight->HighlightManager.FreeHighlighter(aiValue);
    return false;
}

unsigned __int64 DocView::TextPos2GlyphOffset(unsigned __int64 aiValue) {
    if (pEditorKit)
        return pEditorKit->TextPos2GlyphOffset(aiValue);
    return aiValue;
}

unsigned __int64 DocView::TextPos2GlyphPos(unsigned __int64 aiValue) {
    if (pEditorKit)
        return pEditorKit->TextPos2GlyphPos(aiValue);
    return aiValue;
}

unsigned __int64 DocView::GlyphPos2TextPos(unsigned __int64 aiValue) {
    if (pEditorKit)
        return pEditorKit->GlyphPos2TextPos(aiValue);
    return aiValue;
}

}}}  // namespace Scaleform::Render::Text
