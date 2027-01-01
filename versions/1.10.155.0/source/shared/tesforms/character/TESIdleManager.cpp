#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/niformarray.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/character/tesidleform.h"
#include "shared/tesforms/character/tesidlemanager.h"
#include "shared/tesforms/character/tesidlemanager.local.h"
#include "shared/tesforms/world/tesobjectrefr.h"

EVENT_COLLECT_FILTER::EVENT_COLLECT_FILTER() : AnimationFilter(0xFFFFFFFF), bDefaultCheckConditions(false) {}

EVENT_COLLECT_FILTER::EVENT_COLLECT_FILTER(unsigned int aAnimationFilter) : AnimationFilter(aAnimationFilter),
                                           bDefaultCheckConditions(true) {}

TESIdleManager::TESIdleManager() {
}

void TESIdleManager::AddLoadedIdle(TESIdleForm *apIdle) {
    if (apIdle) {
        LoadedIdleArray.Add(apIdle);
        unsigned int uiparent = static_cast<unsigned int>(reinterpret_cast<unsigned __int64>(apIdle->GetParentIdle()));
        TESForm::AddCompileIndex(uiparent, apIdle->GetFile(-1));
        TESForm *pform = TESForm::GetFormByNumericID(uiparent);
        if (pform && pform->GetFormType() == AACT_ID) {
            AddIdleForAction(apIdle, static_cast<const BGSAction *>(pform), AddIdleAnimRoot(apIdle->QBehaviorGraphName().QString()));
            apIdle->SetParentIdle(0);
        }
    }
}

void TESIdleManager::RemoveLoadedIdle(TESIdleForm *apIdle) {
    RemoveFirstEqual(LoadedIdleArray, *reinterpret_cast<TESIdleForm *const *>(&apIdle));
}

bool TESIdleManager::IsRootIdle(TESIdleForm *apIdle, IDLE_ANIM_ROOT *apRoot) const {
    bool bfound = false;
    if (apIdle && apRoot) {
        unsigned int uicount = apRoot->ActionAnimA.GetSize();
        for (unsigned int i = 0; i < uicount && !bfound; ++i) {
            if (apRoot->ActionAnimA.GetFormAt(i) == apIdle)
                bfound = true;
        }
    }
    return bfound;
}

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
