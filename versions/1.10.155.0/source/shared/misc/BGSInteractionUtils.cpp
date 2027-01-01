#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "shared/misc/bgsinteractionutils.h"
#include "shared/misc/bgsinteractionutils.local.h"
#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fFurnitureUprightAngle("fFurnitureUprightAngle", 10.0f);
SettingT<GameSettingCollection> fFurnitureCurbHeightPerc("fFurnitureCurbHeightPerc", 0.1f);

namespace {

bool CollectQualifyingSubgraphsFunctor::QSuccess() const {
    return bSuccess;
}

}  // namespace

InteractionCombatDataCollectFunctor::InteractionCombatDataCollectFunctor(const SubgraphIdentifier &arIdentifier, BSScrapArray<InteractionUtils::InteractionCombatData> &arCombatData) : Identifier(arIdentifier), rCombatData(arCombatData), bSuccess(false) {}

bool InteractionCombatDataCollectFunctor::QSuccess() const {
    return bSuccess;
}
