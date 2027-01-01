#include "scaleform/render/text/text_docview.h"
#include "scaleform/render/text/text_docview.local.h"

namespace Scaleform { namespace Render { namespace Text {

ImageSubstCmp::Comparable::Comparable(const wchar_t *apValue, unsigned __int64 aiValue) : Str(apValue), MaxSize(aiValue) {}

String &DocView::GetHtml(String *apString) const {
    return pDocument->GetHtml(apString);
}

StringBuffer &DocView::GetHtml(StringBuffer *apStringBuffer) const {
    return pDocument->GetHtml(apStringBuffer);
}

void RightToLeftIterator::Init(const Paragraph &arParagraph, const wchar_t *apValue, unsigned int auiValue, const unsigned int *apValue2, const bool *apValue3) {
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

}}}  // namespace Scaleform::Render::Text
