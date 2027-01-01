#include "scaleform/kernel/sf_array.h"
#include "scaleform/render/render_color.h"
#include "scaleform/render/text/text_highlight.h"
#include "scaleform/render/text/text_highlight.local.h"

namespace Scaleform { namespace Render { namespace Text {

int IdComparator::Compare(const HighlightDesc &arHighlightDesc, unsigned int auiValue) {
    return arHighlightDesc.Id - auiValue;
}

Highlighter::Highlighter() : LastId(0), CorrectionPos(0), CorrectionLen(0), Valid(false), HasUnderline(0) {}

bool Highlighter::SetHighlighter(unsigned int auiValue, const HighlightInfo &arHighlightInfo) {
    HighlightDesc *pHighlighterPtr = GetHighlighterPtr(auiValue);
    if (pHighlighterPtr) {
        pHighlighterPtr->Info.BackgroundColor.Raw = arHighlightInfo.BackgroundColor.Raw;
        pHighlighterPtr->Info.TextColor.Raw = arHighlightInfo.TextColor.Raw;
        pHighlighterPtr->Info.UnderlineColor.Raw = arHighlightInfo.UnderlineColor.Raw;
        pHighlighterPtr->Info.Flags = arHighlightInfo.Flags;
        Valid = false;
        HasUnderline = 0;
        return true;
    }
    return false;
}

HighlightDesc HighlighterRangeIterator::operator*() {
    return CurDesc;
}

void HighlighterPosIterator::operator+=(unsigned __int64 aiValue) {
    if (CurAdjStartPos < NumGlyphs && aiValue != 0) {
        CurAdjStartPos += aiValue;
        InitCurDesc();
    }
}

bool HighlighterPosIterator::IsFinished() const {
    return CurAdjStartPos >= NumGlyphs;
}

}}}  // namespace Scaleform::Render::Text
