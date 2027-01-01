#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingavoidnode.h"
#include "game/ai/custompackages/spectatorpackage.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> bDebugSpectatorThreats("bDebugSpectatorThreats:General", false);

void SpectatorThreatInfo::GetAvoidNode(BSPathingAvoidNode &nodeOut) const {
    if (bHasSource) {
        if (bHasTarget)
            nodeOut = BSPathingAvoidNode(GetLastKnownPosSource(), GetLastKnownPosTarget(), fRadius, 100.0f);
        else
            nodeOut = BSPathingAvoidNode(GetLastKnownPosSource(), fRadius, 100.0f);
    } else if (bHasTarget)
        nodeOut = BSPathingAvoidNode(GetLastKnownPosTarget(), fRadius, 100.0f);
}

bool SpectatorPackage::IsComplete() const {
    return ThreatInfoList.QSize() == 0 || bFlagCompleted;
}

NiPoint3 SpectatorPackage::GetEventCenter() const {
    return EventCenter;
}

float SpectatorPackage::GetEventRadius() const {
    return fEventRadius;
}
