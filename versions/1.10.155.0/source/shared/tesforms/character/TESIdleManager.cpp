#include "bscore/bsscraparray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/niformarray.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesidlemanager.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

EVENT_COLLECT_FILTER::EVENT_COLLECT_FILTER() : AnimationFilter(0xFFFFFFFF), bDefaultCheckConditions(false) {}

EVENT_COLLECT_FILTER::EVENT_COLLECT_FILTER(unsigned int aAnimationFilter) : AnimationFilter(aAnimationFilter),
                                           bDefaultCheckConditions(true) {}

IDLE_ANIM_ROOT *TESIdleManager::AddIdleAnimRoot(TESIdleForm *apBehaviorGraphName) {
    if (apBehaviorGraphName)
        return AddIdleAnimRoot(apBehaviorGraphName->QBehaviorGraphName().QString());
    return 0;
}

NiFormArray *TESIdleManager::GetLooseIdleArray(TESForm *apBehaviorGraphName) const {
    if (apBehaviorGraphName) {
        IDLE_ANIM_ROOT *pIdleAnimRoot = GetIdleAnimRoot(apBehaviorGraphName);
        if (pIdleAnimRoot)
            return &pIdleAnimRoot->LooseAnimA;
        return 0;
    }
    return 0;
}

bool TESIdleManager::CollectIdles(BGSActionData &arActionData, BSScrapArray<const TESIdleForm *> &arIdleArray) {
    pCurrentActionData = &arActionData;
    bool bCollectIdles = CollectIdles(*arActionData.QRef(), arActionData.QTargetRef(), *arActionData.QAction(), arIdleArray);
    pCurrentActionData = 0;
    return bCollectIdles;
}

ConditionItemIsTrueForActivateObjectCheck::ConditionItemIsTrueForActivateObjectCheck(const EVENT_COLLECT_FILTER *apFilter) :
                                                                                     pFilter(apFilter) {}

namespace {

bool ObjectEventFinder::QSuccess() const {
    return bSuccess;
}

}  // namespace
