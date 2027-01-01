#include "bscore/bstarray.h"
#include "shared/tesforms/character/bgsheadpart.h"

extern const char *ppHeadPartTypeNamesA[10];

void BGSHeadPart::CopyExtraPartsTo(BSTArray<BGSHeadPart *, BSTArrayHeapAllocator> &arExtraParts) {
    ExtraParts.CopyTo(arExtraParts);
}

void BGSHeadPart::SetPlayable(bool abVal) {
    if (abVal)
        cFlags |= 1;
    else
        cFlags &= ~0x1;
}

const char *BGSHeadPart::QHeadPartTypeName(BGSHeadPart::HeadPartType aeType) {
    return ppHeadPartTypeNamesA[aeType];
}
