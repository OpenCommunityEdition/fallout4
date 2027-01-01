#include "bspathfinding/bsfastnavmeshhandles.h"
#include "bspathfinding/bsnavmesh.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "game/ai/combat/combatdefs.h"

CombatCoverData::CombatCoverData(COVER_TYPE aeCoverType, unsigned char aucMinCoverHeight, unsigned char aucMaxCoverHeight,
                                 CombatFlagsT<short> aFlags) : eCoverType(aeCoverType), ucMinCoverHeight(aucMinCoverHeight),
                                 ucMaxCoverHeight(aucMaxCoverHeight), Flags(aFlags) {}

bool CombatNavmeshCoverEdge::IsDynamic() const {
    return hEdge.pNavMesh->IsCoverEdgeDynamic(usCoverEdgeIndex);
}

CombatCoverEdgeLocation::CombatCoverEdgeLocation(unsigned int auiCoverEdgeIndex, unsigned int auiCoverEdgeSegmentIndex,
                                                 float afCoverOffset) : usCoverEdgeIndex(auiCoverEdgeIndex),
                                                 usCoverEdgeSegmentIndex(auiCoverEdgeSegmentIndex), fCoverOffset(afCoverOffset) {}

bool CombatCoverSearchData::CheckCrouch(const CombatCoverData &arCoverData) const {
    return arCoverData.QCoverType() != COVER_HIGH;
}

void CombatCoverSearchData::ClearAimController() {
    spAimController = 0;
}

unsigned int CombatCoverUtilities::CalculateCoverKey(unsigned int aiNavmeshID, unsigned short ausCoverIndex) {
    return ausCoverIndex | aiNavmeshID << 16;
}
