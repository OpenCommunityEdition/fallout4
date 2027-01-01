#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/text/text_core.h"

namespace Scaleform { unsigned __int64 SFwcslen(const wchar_t *); }

namespace Scaleform { namespace Render { namespace Text {

void TextFormat::SetFontName(const String &arString) {
    SetFontList(arString);
}

void TextFormat::SetFontName(const wchar_t *apValue, unsigned __int64 aiValue) {
    SetFontList(apValue, aiValue == 0xFFFFFFFFFFFFFFFF ? SFwcslen(apValue) : aiValue);
}

void TextFormat::SetUrl(const wchar_t *apValue, unsigned __int64 aiValue) {
    unsigned __int64 uiValue = aiValue == 0xFFFFFFFFFFFFFFFF ? SFwcslen(apValue) : aiValue;
    Url.Clear();
    Url.AppendString(apValue, uiValue);
    PresentMask |= 0x100;
}

void TextFormat::SetUnderline(bool abValue) {
    if (abValue)
        FormatFlags |= 4;
    else
        FormatFlags &= ~0x4;
    PresentMask |= 0x40;
}

void TextFormat::SetKerning(bool abValue) {
    if (abValue)
        FormatFlags |= 8;
    else
        FormatFlags &= ~0x8;
    PresentMask |= 0x80;
}

void ParagraphFormat::SetTabStops(const unsigned int *apValue) {
    if (apValue && *apValue > 0) {
        CopyTabStops(apValue);
        PresentMask |= 0x40;
    } else {
        Memory::pGlobalHeap->Free(pTabStops);
        pTabStops = 0;
        PresentMask &= ~0x40;
    }
}

const unsigned int *ParagraphFormat::GetTabStops(unsigned int *apValue) const {
    if (pTabStops) {
        if (apValue)
            *apValue = *pTabStops;
        return &pTabStops[1];
    }
    return 0;
}

void ParagraphFormat::SetTabStopsElement(unsigned int auiValue, unsigned int auiValue2) {
    if (pTabStops && auiValue < *pTabStops)
        pTabStops[auiValue + 1] = auiValue2;
}

void ParagraphFormat::FreeTabStops() {
    Memory::pGlobalHeap->Free(pTabStops);
    pTabStops = 0;
}

ParagraphFormat &ParagraphFormat::operator=(const ParagraphFormat &arParagraphFormat) {
    BlockIndent = arParagraphFormat.BlockIndent;
    Indent = arParagraphFormat.Indent;
    Leading = arParagraphFormat.Leading;
    LeftMargin = arParagraphFormat.LeftMargin;
    RightMargin = arParagraphFormat.RightMargin;
    PresentMask = arParagraphFormat.PresentMask;
    CopyTabStops(arParagraphFormat.pTabStops);
    return *this;
}

}}}  // namespace Scaleform::Render::Text
