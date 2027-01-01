#include <float.h>
#include <intrin.h>
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combattargetselector.h"
#include "game/ai/combat/combattargetselector.local.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> fCombatTargetSelectorScorePreferredTarget;

SettingT<INISettingCollection> bEncounterZoneTargetRestrict("bEncounterZoneTargetRestrict:Combat", true);

namespace {

AutoRegisterCombatObject<CombatTargetSelectorStandard> registerCombatTargetSelectorStandard;
AutoRegisterCombatObject<CombatTargetSelectorPreferred> registerCombatTargetSelectorPreferred;
AutoRegisterCombatObject<CombatTargetSelectorFixed> registerCombatTargetSelectorFixed;
AutoRegisterCombatObject<CombatTargetSelectorRandom> registerCombatTargetSelectorRandom;

}  // namespace

void CombatTargetSelector::Update() {
}

BSPointerHandle<Actor> CombatTargetSelectorFixed::SelectTarget() {
    return hTarget;
}

CombatTargetSelector::CombatTargetSelector(CombatController *apCombatController,
    CombatTargetSelector::PRIORITY aePriority) : pCombatController(apCombatController), ePriority(aePriority), Flags(1) {
    pCombatController->AddTargetSelector(this);
}

void CombatTargetSelector::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveDataEndian(&ePriority, sizeof(ePriority), sizeof(ePriority), 0);
    Flags.SaveGame(apSaveGameBuffer);
}

void CombatTargetSelector::FinishLoadGame(BGSLoadGameBuffer *) {
}

void CombatTargetSelectorStandard::ProcessEvent(const CombatUnreachableTargetAddedEvent &arEvent) {
    if (arEvent.QUnreachableTarget()->GetActorHandle() == hTarget)
        UpdateTimer.ForceTrigger();
}

void CombatTargetSelectorStandard::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatTargetSelector::SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

float CombatTargetSelectorPreferred::CalculateTargetScore(Actor *apAttacker, const CombatTarget *apCombatTarget,
    const CombatTargetSelectorData &arData) const {
    float ftargetScore = CombatTargetSelectorStandard::CalculateTargetScore(apAttacker, apCombatTarget, arData);
    if (ftargetScore > -FLT_MAX && apCombatTarget->QActor() == hPreferredTarget)
        ftargetScore += fCombatTargetSelectorScorePreferredTarget.uValue.f;
    return ftargetScore;
}
