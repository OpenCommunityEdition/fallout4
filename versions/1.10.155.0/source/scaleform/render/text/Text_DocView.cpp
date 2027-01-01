#include "scaleform/render/text/text_core.h"
#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_docview.local.h"
#include "scaleform/render/text/text_linebuffer.h"
#include "scaleform/render/text/text_styledtext.h"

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

unsigned __int64 DocView::InsertText(const wchar_t *apValue, unsigned __int64 aiValue, unsigned __int64 aiValue2) {
    return pDocument->InsertString(apValue, aiValue, aiValue2, StyledText::NLP_ReplaceCRLF);
}

unsigned __int64 DocView::ReplaceTextA(const wchar_t *apValue, unsigned __int64 aiValue, unsigned __int64 aiValue2,
                                       unsigned __int64 aiValue3) {
    pDocument->Remove(aiValue, aiValue2 >= aiValue ? aiValue2 - aiValue : 0);
    return pDocument->InsertString(apValue, aiValue, aiValue3, StyledText::NLP_ReplaceCRLF);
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

bool GFxLineCursor::IsRightToLeft() const {
    return RightToLeft;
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

bool DocView::RemoveHighlight(int aiValue) {
    if (pHighlight)
        return pHighlight->HighlightManager.FreeHighlighter(aiValue);
    return false;
}

}}}  // namespace Scaleform::Render::Text
