#include "bscore/bstarray.h"
#include "bsmain/xinisetting.h"
#include "game/ai/custompackages/spectatorpackage.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

SettingT<INISettingCollection> bDebugSpectatorThreats("bDebugSpectatorThreats:General", false);

bool SpectatorPackage::IsComplete() const {
    return ThreatInfoList.QSize() == 0 || bFlagCompleted;
}

NiPoint3 SpectatorPackage::GetEventCenter() const {
    return EventCenter;
}

float SpectatorPackage::GetEventRadius() const {
    return fEventRadius;
}
