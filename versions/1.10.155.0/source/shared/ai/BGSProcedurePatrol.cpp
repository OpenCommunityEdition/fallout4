#include "bscore/bsscraparray.h"
#include "bspathfinding/bspathinglocation.h"
#include "game/ai/custompackages/patrolpackage.h"
#include "shared/ai/bgsprocedurepatrol.h"
#include "shared/ai/bgsprocedurepatrol.local.h"

namespace {

BuildPathingLocationArrayFromRefs::BuildPathingLocationArrayFromRefs(BSScrapArray<BSPathingLocation> &arLocationsA) : rLocationsA(arLocationsA) {}

}  // namespace

bool BGSProcedurePatrolExecState::QHasPatrolPoints() const {
    return pPatrolData->QHasPatrolPoints();
}
