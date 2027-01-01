#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "shared/formcomponents/bgsperkrankarray.h"
#include "shared/formcomponents/bgsperkrankarray.local.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgsperk.h"
#include "shared/tesforms/character/tesnpc.h"

BGSPerkRankArray::BGSPerkRankArray() : pPerksA(0), uiPerkCount(0) {}

BGSPerkRankArray::~BGSPerkRankArray() {
    ClearPerks(false);
}

void BGSPerkRankArray::InitializeDataComponent() {}

void BGSPerkRankArray::ClearDataComponent() {
    ClearPerks(false);
}

namespace {

InitItemPerkRankDataVisitor::InitItemPerkRankDataVisitor(TESForm *apOwner) : pOwner(apOwner) {}

}  // namespace

void BGSPerkRankArray::AllocatePerkRankArray(unsigned int auiCount) {
    if (pPerksA)
        ClearPerks(false);
    pPerksA = new PerkRankData[auiCount];
    uiPerkCount = auiCount;
}

BGSPerkRankArray *BGSPerkRankArray::GetFormAsPerkRankArray(TESForm *apForm) {
    BGSPerkRankArray *pretcomp = nullptr;
    if (apForm) {
        switch (apForm->GetFormType()) {
        case NPC__ID:
            pretcomp = static_cast<TESNPC *>(apForm);
            break;
        }
#ifdef BETAVERSION
        BGSPerkRankArray *ptestcomp = dynamic_cast<BGSPerkRankArray *>(apForm);
        if (pretcomp != ptestcomp)
            BSWARNING(WARN_FORMS, "Form type %s needs to be added to GetFormAsPerkRankArray.", apForm->GetFormTypeString());
#endif
    }
    return pretcomp;
}

void BGSPerkRankArray::ForEachPerk(PerkRankVisitor &arVisitor) {
    if (pPerksA) {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        unsigned int i = 0;
        while (i < uiPerkCount && eresult == BSContainer::Continue) {
            eresult = arVisitor(&pPerksA[i]);
            ++i;
        }
    }
}
