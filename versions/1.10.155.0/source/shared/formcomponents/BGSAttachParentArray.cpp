#include "bscore/bscrc32.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsttuple.h"
#include "shared/formcomponents/bgsattachparentarray.h"
#include "shared/tesforms/character/bgskeyword.h"

namespace  {
extern BSTHashMap<const BGSAttachParentArray *, BSTArray<BSTTuple<BGSKeyword *, unsigned int> > *> AttachParentGroupArrayMap;
}

namespace {

unsigned int FindGroupForParent(BGSKeyword *apParent, BSTArray<BSTTuple<BGSKeyword *, unsigned int> > *apArray) {
    unsigned int uigroup = 0;
    if (apParent && apArray) {
        unsigned int uiindex = Find(*apArray, apParent, 0, TupleUtils::FirstObjectComparisonFunctor<BGSKeyword *, unsigned int>());
        if (uiindex != 0xFFFFFFFF)
            uigroup = (*apArray)[uiindex].Second;
    }
    return uigroup;
}

}  // namespace

BGSAttachParentArray::BGSAttachParentArray() {}

void BGSAttachParentArray::CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner) {
    if (apCopyFC && apCopyFC->GetFormComponentType() == GetFormComponentType()) {
        BGSAttachParentArray *pcopy = static_cast<BGSAttachParentArray *>(apCopyFC);
        Copy(*pcopy, apOwner);
        ClearAllParentGroups();
        pcopy->ForEachKeyword([&, this](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
            unsigned int uigroup = pcopy->GetParentGroupNumber(apKeyword);
            if (uigroup)
                SetParentGroupNumber(apKeyword, uigroup);
            return BSContainer::Continue;
        });
    }
}

unsigned int BGSAttachParentArray::GetParentGroupNumber(BGSKeyword *apParent) const {
    BSTArray<BSTTuple<BGSKeyword *, unsigned int> > *pgroupA;
    unsigned int uigroup = 0;
    if (AttachParentGroupArrayMap.GetAt(this, pgroupA))
        uigroup = FindGroupForParent(apParent, pgroupA);
    return uigroup;
}

bool BGSAttachParentArray::GetParentGroup(BGSKeyword *apParent, BSScrapArray<BGSKeyword *> &arOutArray) const {
    bool bretval = false;
    BSTArray<BSTTuple<BGSKeyword *, unsigned int> > *pgroupA;
    if (AttachParentGroupArrayMap.GetAt(this, pgroupA)) {
        unsigned int uigroupnum = FindGroupForParent(apParent, pgroupA);
        pgroupA->ForEach([&](BSTTuple<BGSKeyword *, unsigned int> &arPair) -> BSContainer::ForEachResult {
            if (arPair.Second == uigroupnum) {
                AddUnique(arOutArray, arPair.First);
                bretval = true;
            }
            return BSContainer::Continue;
        });
    }
    return bretval;
}
