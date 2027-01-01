#include "bsmain/xinisetting.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/combat/hazard.local.h"

namespace {

CheckHazardLimitVisitor::CheckHazardLimitVisitor(const SpawnData &arSpawnData) : pSpawnData(&arSpawnData), pOldestHazard(0), uiCount(0) {}

Hazard *CheckHazardLimitVisitor::QOldestHazard() const {
    return pOldestHazard;
}

unsigned int CheckHazardLimitVisitor::QCount() const {
    return uiCount;
}

RadiusCheckVisitor::RadiusCheckVisitor(const SpawnData &arSpawnData) : pSpawnData(&arSpawnData), bResult(false) {}

bool RadiusCheckVisitor::QResult() const {
    return bResult;
}

}  // namespace

SettingT<INISettingCollection> bHazardDebug("bHazardDebug:Combat", false);

void Hazard::StopSounds() {
    hSound.Stop();
}
