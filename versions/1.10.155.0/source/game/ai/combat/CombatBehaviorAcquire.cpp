#include <float.h>
#include "bsmain/setting.h"
#include "game/ai/combat/combatbehavioracquire.h"
#include "game/ai/combat/combatbehavioracquire.local.h"
#include "game/ai/combat/combatbehaviortree.h"
#include "game/ai/combat/combatdefs.h"
#include "shared/misc/xgamesetting.h"

extern SettingT<GameSettingCollection> fCombatAcquireObjectScoreRatioMax;

CombatBehaviorTreeAcquireObject::CombatBehaviorTreeAcquireObject() : CombatBehaviorTree("AcquireObject") {}

CombatBehaviorFindObject::SearchData::~SearchData() {}

float CombatBehaviorFindObject::SearchData::CalculateModifiedMaxRadius(float afObjectScore, float afCurrentScore) const {
    float fValue = afCurrentScore > 0.0f ? afObjectScore / afCurrentScore : FLT_MAX;
    if (fValue < fCombatAcquireObjectScoreRatioMax.Float())
        return (fValue - 1.0f) / (fCombatAcquireObjectScoreRatioMax.Float() - 1.0f) * (AcquireRange.QMaxRange() - AcquireRange.QMinRange()) + AcquireRange.QMinRange();
    return AcquireRange.QMaxRange();
}

bool CombatBehaviorFindObject::ObjectData::operator>(const CombatBehaviorFindObject::ObjectData &arObjectData) const {
    return fScore < arObjectData.fScore;
}

void CombatBehaviorUseTurret::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatBehaviorUseTurret::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    UpdateTimer.LoadGame(apLoadGameBuffer);
}
