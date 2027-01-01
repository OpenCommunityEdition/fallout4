#include "bscore/bstarray.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/combatbehaviorcontroller.h"
#include "game/ai/combat/combatbehaviorthread.h"
#include "game/ai/combat/combatblackboard.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatgroup.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatstate.h"
#include "shared/tesforms/objects/tescombatstyle.h"

CombatBehaviorController::~CombatBehaviorController() {
    Abort();
}

void CombatBehaviorController::UpdateThread(CombatBehaviorThread *apThread) {
    if (apThread->StartUpdate()) {
        CombatBehaviorThread *pCurrentThread2 = pCurrentThread;
        pCurrentThread = apThread;
        do {
        } while (!apThread->Update());
        if (!apThread->QCurrentNode())
            RemoveThread(apThread);
        pCurrentThread = pCurrentThread2;
    }
}

CombatBehaviorThread *CombatBehaviorController::GetThread(unsigned int auiThreadID) const {
    CombatBehaviorThread *found = 0;
    for (unsigned int i = 0; i < ThreadArray.QSize(); ++i) {
        if (ThreadArray[i]->QThreadID() == auiThreadID) {
            found = ThreadArray[i];
            break;
        }
    }
    return found;
}

CombatState *CombatBehaviorController::GetCurrentCombatState() {
    return pCurrentThread->QController()->pCombatController->GetCombatState();
}

CombatInventory *CombatBehaviorController::GetCurrentCombatInventory() {
    return pCurrentThread->QController()->pCombatController->QCombatInventory();
}

CombatGroup *CombatBehaviorController::GetCurrentCombatGroup() {
    return pCurrentThread->QController()->pCombatController->GetCombatGroup();
}

TESCombatStyle *CombatBehaviorController::GetCurrentCombatStyle() {
    return pCurrentThread->QController()->pCombatController->GetCurrentCombatStyle();
}

CombatController *CombatBehaviorController::GetCurrentCombatController() {
    return pCurrentThread->QController()->pCombatController;
}

CombatBlackboard *CombatBehaviorController::GetCurrentCombatBlackboard() {
    return pCurrentThread->QController()->pCombatController->QCombatBlackboard();
}

AIProcess *CombatBehaviorController::GetCurrentAttackerProcess() {
    return GetCurrentAttacker()->GetCurrentAIProcess();
}
