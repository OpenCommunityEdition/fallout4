#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/actorstate.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/animation/ianimationgraphmanagerholder.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsactiondata.h"
#include "shared/misc/enums.h"
#include "shared/misc/globalfunc.h"
#include "shared/tesforms/character/bgsaction.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern BGSDefaultObject ActionSwimStart;
extern BGSDefaultObject ActionSwimStop;

static const BSFixedString fspa_KillingBlow("pa_KillingBlow");
static const BSFixedString fsAttackRelease("attackRelease");
static const BSFixedString fsAttackStartAuto("attackStartAuto");
static const BSFixedString fsAttackStartAutoOver("attackStartAutoOver");
static const BSFixedString fsblockStart("blockStart");
static const BSFixedString fsblockStop("blockStop");
static const BSFixedString fsBowAttackStart("bowAttackStart");
static const BSFixedString fsReloadStart("reloadStart");

namespace ActorStateManger {

void SetSitSleepState(Actor *apActor, SIT_SLEEP_STATE aeState) {
    if (apActor) {
        AIProcess *pprocess = apActor->GetCurrentAIProcess();
        if (pprocess) {
            if (apActor->GetProcessLevel() <= PROCESS_TYPE_MIDDLE_HIGH) {
                pprocess->SetSitSleepState(apActor, aeState);
                return;
            }
        }
        apActor->SetSitSleepState(aeState);
    }
}

}  // namespace ActorStateManger

namespace ActorStateManager {

void SetStatesBeforeAction(BGSActionData &arData) {
    MEM_CONTEXT actionGraphMemoryContext = MC_GAME_ACTOR;
    AutoMemContext tempMemContext(actionGraphMemoryContext, false, __FILE__, __LINE__);
    if (arData.QRef()) {
        if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_MOVE_START)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncLocomotionState, 1);
            if (arData.QRef()->QIsPlayer() && pPlayer->IsOverEncumbered())
                pPlayer->ForceUpdateCachedMovementType();
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_MOVE_STOP)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncLocomotionState, 0);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_TURN_RIGHT)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncTurnState, 0);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_TURN_STOP)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncTurnState, 1);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_TURN_LEFT)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncTurnState, 2);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_MOVE_FORWARD)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncForwardState, 0);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_MOVE_BACKWARD)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncForwardState, 1);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_MOVE_RIGHT)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncStrafeState, 0);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_MOVE_LEFT)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncStrafeState, 1);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_FALL)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncJumpState, 2);
        } else if (arData.QAction() == BGSDefaultObjectManager::GetDefaultObject(DO_ACTION_LAND)) {
            arData.QRef()->SetGraphVariable(FixedStrings::strSyncJumpState, 0);
        } else {
            TESForm *specialAction = ActionSwimStop.QForm();
            BGSAction *currentAction = arData.QAction();
            if (currentAction == (specialAction && specialAction->GetFormTypeAsChar() == AACT_ID ? specialAction : 0)) {
                arData.QRef()->SetGraphVariable(FixedStrings::strSyncSwimState, 0);
            } else {
                specialAction = ActionSwimStart.QForm();
                if (currentAction == (specialAction && specialAction->GetFormTypeAsChar() == AACT_ID ? specialAction : 0)) {
                    arData.QRef()->SetGraphVariable(FixedStrings::strSyncJumpState, 0);
                    arData.QRef()->SetGraphVariable(FixedStrings::strSyncSwimState, 1);
                }
            }
        }
    }
}

}  // namespace ActorStateManager
