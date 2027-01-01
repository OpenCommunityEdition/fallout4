#include "bscore/bsscraparray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementavoidancemanager.h"
#include "bspathfinding/movementavoidancepriority.h"
#include "game/ai/actor.h"
#include "game/ai/movement/movementavoidancemanager.h"
#include "game/ai/movement/movementavoidancemanager.local.h"
#include "shared/formcomponents/tesform.h"

MovementAvoidanceManager::~MovementAvoidanceManager() {
}

SettingT<INISettingCollection> fActorAvoidanceDialogRadiusMult("fActorAvoidanceDialogRadiusMult:Pathing", 2.0f);

namespace {

CollectHighActorsAvoidanceData::CollectHighActorsAvoidanceData(BSScrapArray<IMovementAvoidanceManager::AvoidanceData> &arOutArray) :
                                                               rOutArray(arOutArray) {}

}  // namespace

void MovementAvoidanceManager::GetAvoidancePriority(unsigned int aFormIDC, float aHeightC, float aSpeedC,
    MovementAvoidancePriority &arRetPriority) const {
    arRetPriority = MovementAvoidancePriority::MaxPrioritySC;
    TESForm *pactorForm = TESForm::GetFormByNumericID(aFormIDC);
    if (pactorForm && pactorForm->GetFormTypeAsChar() == ACHR_ID)
        const_cast<MovementAvoidanceManager *>(this)->GetAvoidancePriorityHelper(*static_cast<const Actor *>(pactorForm), aFormIDC,
            aHeightC, aSpeedC, arRetPriority);
}
