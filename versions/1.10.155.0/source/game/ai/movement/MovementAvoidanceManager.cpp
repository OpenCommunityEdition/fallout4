#include "bscore/bsscraparray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/imovementavoidancemanager.h"
#include "game/ai/movement/movementavoidancemanager.local.h"

SettingT<INISettingCollection> fActorAvoidanceDialogRadiusMult("fActorAvoidanceDialogRadiusMult:Pathing", 2.0f);

namespace {

CollectHighActorsAvoidanceData::CollectHighActorsAvoidanceData(BSScrapArray<IMovementAvoidanceManager::AvoidanceData> &arOutArray) :
                                                               rOutArray(arOutArray) {}

}  // namespace
