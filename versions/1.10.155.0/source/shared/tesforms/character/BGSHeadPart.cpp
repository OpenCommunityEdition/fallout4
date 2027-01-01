#include "bscore/bstarray.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgslistform.h"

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

bool BGSHeadPart::GetIsValidForRace(TESRace *apRace) const {
    if (pValidRaces)
        return pValidRaces->ContainsItem(apRace);
    return true;
}

BGSHeadPart::HeadPartType BGSHeadPart::GetUniqueHeadPartTypeAtIndex(unsigned int auiIndex) {
    unsigned int uicursor = 0;
    unsigned int i = 10;
    unsigned int type = 0;
    do {
        if (type >= 10)
            break;
        if (static_cast<int>(type) > 0 && (static_cast<int>(type) <= 4 || type == 6 || type - 8 <= 1)) {
            if (uicursor == auiIndex)
                i = type;
            else
                ++uicursor;
        }
        ++type;
    } while (i == 10);
    return static_cast<HeadPartType>(i);
}

const char *BGSHeadPart::QHeadPartTypeName(BGSHeadPart::HeadPartType aeType) {
    return ppHeadPartTypeNamesA[aeType];
}
