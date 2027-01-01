#include <string.h>
#include "bsmain/xinisetting.h"
#include "bspathfinding/bsnavmeshhandles.h"
#include "game/ai/combat/combatcovermap.h"
#include "game/ai/combat/combatcoverutilities.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> bDebugCombatCoverReservations("bDebugCombatCoverReservations:Combat", false);

bool CombatCoverSegment::CheckFree(float afWidth) const {
    return !pCoverLocation && fEnd - fStart >= afWidth;
}

bool CombatCoverSegment::CheckOffset(float afOffset) const {
    return afOffset >= fStart && afOffset <= fEnd;
}

bool CombatCoverSegment::CheckOffset(float afOffset, float afWidth) const {
    return afOffset - (afWidth * 0.5f - 0.0001f) >= fStart && afWidth * 0.5f - 0.0001f + afOffset <= fEnd;
}

float CombatCoverSegment::CalculateDistance(float afOffset) const {
    if (afOffset > fEnd)
        return afOffset - fEnd;
    if (afOffset < fStart)
        return fStart - afOffset;
    return 0.0f;
}

void CombatCoverSegment::SetData(float afStart, float afEnd, CombatCoverLocation *apCoverLocation) {
    fStart = afStart;
    fEnd = afEnd;
    pCoverLocation = apCoverLocation;
}

CombatCoverReservation::CombatCoverReservation(const CombatCoverEdge &arCoverEdge) : CoverEdge(arCoverEdge) {}

unsigned int CombatCoverReservation::FindSegment(float afOffset) const {
    for (unsigned int i = 0; i < SegmentArray.QSize(); i++) {
        if (afOffset >= SegmentArray[i].QStart() && afOffset <= SegmentArray[i].QEnd())
            return i;
    }
    return UINT_MAX;
}

bool CombatCoverReservation::FindSegmentIntersection(const CombatCoverSegment &arSegment1, const CombatCoverSegment &arSegment2,
    float afWidth, CombatCoverSegment &arIntersectionSegment) const {
    afWidth *= 0.5f;
    float fradius = arSegment1.QStart();
    float fend = afWidth + arSegment2.QStart();
    if (fradius <= fend)
        fradius = fend;
    float fstart = arSegment1.QEnd();
    float upper = arSegment2.QEnd() - afWidth;
    if (fstart >= upper)
        fstart = upper;
    if (fradius < fstart) {
        CombatCoverSegment segment(fradius, fstart);
        memcpy(&arIntersectionSegment, &segment, 16);
        return true;
    }
    return false;
}
