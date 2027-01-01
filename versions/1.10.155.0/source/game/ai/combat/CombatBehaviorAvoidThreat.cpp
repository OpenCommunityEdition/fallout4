#include "game/ai/aitimer.h"
#include "game/ai/combat/combatbehavioravoidthreat.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"

void CombatBehaviorEvadeThreat::LoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    CombatBehaviorAvoidThreatBase::LoadGame(apLoadGameBuffer);
}

void CombatBehaviorAvoidThreatCover::Update() {
    if (AITimer::QTimer() - WaitTimer.QStartTime() >= WaitTimer.QTargetTime())
        CombatBehaviorController::QCurrentThread()->Ascend();
}
