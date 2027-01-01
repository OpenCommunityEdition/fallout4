#include <intrin.h>
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathingstream.h"
#include "bspathfinding/bstpathingfactory.h"
#include "bspathfinding/imovementstate.h"
#include "bspathfinding/movementmessage.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatcoveredpath.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatevents.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingpolicy.h"
#include "game/ai/combat/combatpathingrequestgeneric.h"
#include "game/ai/combat/combatpathutilities.h"
#include "game/ai/combat/combatpathutilities.local.h"
#include "game/ai/combat/combatsharedpath.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

SettingT<INISettingCollection> bCombatPathSprinting("bCombatPathSprinting:Combat", true);

namespace {

AutoRegisterCombatPath<CombatPathRequestStandard, CombatPathDestinationLocation> registerCombatPath_Standard_Location;
AutoRegisterCombatPath<CombatPathRequestStandard, CombatPathDestinationRef> registerCombatPath_Standard_Ref;
AutoRegisterCombatPath<CombatPathRequestStandard, CombatPathDestinationActor> registerCombatPath_Standard_Actor;
AutoRegisterCombatPath<CombatPathRequestMultiGoal, CombatPathDestinationLocations> registerCombatPath_Multi_Locations;
AutoRegisterCombatPath<CombatPathRequestMultiGoal, CombatPathDestinationRefs> registerCombatPath_Multi_Refs;
AutoRegisterCombatPath<CombatPathRequestWeightedMultiGoal, CombatPathDestinationLocations> registerCombatPath_WeightedMulti_Locations;
AutoRegisterCombatPath<CombatPathRequestWeightedMultiGoal, CombatPathDestinationRefs> registerCombatPath_WeightedMulti_Refs;
AutoRegisterCombatPath<CombatPathRequestStraightPath, CombatPathDestinationLocation> registerCombatPath_Straight_Location;
AutoRegisterCombatPath<CombatPathRequestRotatePath, CombatPathDestinationLocation> registerCombatPath_Rotate_Location;
AutoRegisterCombatPath<CombatPathRequestFlight, CombatPathDestinationLocation> registerCombatPath_Flight_Location;
AutoRegisterCombatPath<CombatPathRequestFlight, CombatPathDestinationRef> registerCombatPath_Flight_Ref;
AutoRegisterCombatPath<CombatPathRequestFlight, CombatPathDestinationActor> registerCombatPath_Flight_Actor;
AutoRegisterCombatPath<CombatPathRequestOrbit, CombatPathDestinationLocation> registerCombatPath_Orbit_Location;
AutoRegisterCombatPath<CombatPathRequestLanding, CombatPathDestinationLocation> registerCombatPath_Landing_Location;
AutoRegisterCombatPath<CombatPathRequestHover, CombatPathDestinationNone> registerCombatPath_Hover_None;
AutoRegisterCombatPath<CombatPathRequestFlyingAttack, CombatPathDestinationNone> registerCombatPath_FlyingAttack_None;
AutoRegisterCombatObject<CombatApproachTargetPathController> registerCombatApproachTargetPathController;
AutoRegisterCombatObject<CombatFollowTargetPathController> registerCombatFollowTargetPathController;
AutoRegisterCombatObject<CombatPathingTweener> registerCombatPathingTweener;
AutoRegisterPathing<CombatPathMovementMessageEvent<CombatPathTeleportEvent>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64> > autoRegisterCombatPathMovementMessageTeleportEvent(CombatPathMovementMessageEvent<CombatPathTeleportEvent>::GetClassType());

}  // namespace

CombatPath::SPEED CombatPathUtilities::GetCurrentSpeed(Actor *apActor) {
    if (apActor->GetSprinting())
        return CombatPath::SPEED_SPRINT;
    float fValue = apActor->NormalizeSpeed(apActor->GetCurrentSpeed());
    CombatPath::SPEED espeed = CombatPath::SPEED_NONE;
    for (int i = 5; i >= 1; --i) {
        if (fValue >= CombatPath::GetNormalizedSpeed(static_cast<CombatPath::SPEED>(i))) {
            espeed = static_cast<CombatPath::SPEED>(i);
            break;
        }
    }
    return espeed;
}

CombatPath::SPEED CombatPathUtilities::GetSpeed(float afNormalizedSpeed) {
    for (int i = 5; i >= 1; --i) {
        if (afNormalizedSpeed >= CombatPath::GetNormalizedSpeed(static_cast<CombatPath::SPEED>(i)))
            return static_cast<CombatPath::SPEED>(i);
    }
    return CombatPath::SPEED_NONE;
}

float CombatPathUtilities::CalculateFollowDistance(const Actor &arActor, const Actor &arTarget, float afDistance) {
    float ffollowDistance = arActor.GetRadius();
    float total = ffollowDistance + afDistance;
    float secondValue = arTarget.GetRadius();
    return secondValue + total;
}

bool CombatPathingSolution::CalculateLocation(float afPosition, NiPoint3A &arLocation) const {
    BSPathingSolution *pPathingSolution = spPath.GetPtr();
    if (pPathingSolution) {
        if (pPathingSolution->GetNodeCount() >= 2) {
            bool r = pPathingSolution->ComputeLocationFromParameter(afPosition, arLocation);
            unsigned __int64 uiValue = r;
            if (static_cast<unsigned char>(uiValue))
                return true;
        }
    }
    return false;
}

#ifdef BETAVERSION
void CombatApproachTargetPathController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    if ((Flags.QFlags() & 1) != 0)
        arDebugText.Print("SLOWDOWN ");
}
#endif

void CombatApproachTargetPathController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveData(&fInnerRadius, sizeof(fInnerRadius), 0);
    apSaveGameBuffer->SaveData(&fOuterRadius, sizeof(fOuterRadius), 0);
    apSaveGameBuffer->SaveData(&fPathingDistance, sizeof(fPathingDistance), 0);
    Flags.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

void CombatApproachTargetPathController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathController::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadData(&fInnerRadius, 4);
    apLoadGameBuffer->LoadData(&fOuterRadius, 4);
    apLoadGameBuffer->LoadData(&fPathingDistance, 4);
    Flags.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(reinterpret_cast<int *>(&eSpeed), 4);
    UpdateTimer.LoadGame(apLoadGameBuffer);
}

CombatFollowTargetPathController::CombatFollowTargetPathController() : Flags(0) {}

void CombatFollowTargetPathController::Shutdown(CombatPath *apPath) {
    apPath->ResetSpeed();
}

void CombatFollowTargetPathController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveData(&fDistance, sizeof(fDistance), 0);
    UpdateTimer.SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    Flags.SaveGame(apSaveGameBuffer);
}

void CombatFollowTargetPathController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathController::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hTarget);
    apLoadGameBuffer->LoadData(&fDistance, sizeof(fDistance));
    UpdateTimer.LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spAimController);
    Flags.LoadGame(apLoadGameBuffer);
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard, CombatPathDestinationNone> autoRegisterCombatPathingRequestRetreat;

void CombatPathingGoalPolicyRetreat::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    apSaveGameBuffer->SaveData(&Location, sizeof(Location), 0);
    apSaveGameBuffer->SaveData(&fMinDistance, sizeof(fMinDistance), 0);
}

void CombatPathingGoalPolicyRetreat::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    apLoadGameBuffer->LoadData(&Location, 12);
    apLoadGameBuffer->LoadData(&fMinDistance, 4);
}

AutoRegisterCombatPathingRequestGeneric<CombatPathingGoalPolicyFollow, CombatPathingSearchPolicyStandard, CombatPathDestinationFollowActor> autoRegisterCombatPathingRequestFollowActor;

CombatPathingTweener::CombatPathingTweener(Actor *apActor, const NiPoint3 &arTargetLocation, float afTargetAngle, float afStartTime,
    float afEndTime) : TargetLocation(arTargetLocation), fCurrentTime(0.0f) {
    fTargetAngle = afTargetAngle;
    fStartTime = afStartTime;
    fEndTime = afEndTime;
    hActor = apActor->GetActorHandle();
}

void CombatPathingTweener::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveData(&TargetLocation, sizeof(TargetLocation), 0);
    apSaveGameBuffer->SaveData(&fTargetAngle, sizeof(fTargetAngle), 0);
    apSaveGameBuffer->SaveData(&fStartTime, sizeof(fStartTime), 0);
    apSaveGameBuffer->SaveData(&fEndTime, sizeof(fEndTime), 0);
    apSaveGameBuffer->SaveData(&fCurrentTime, sizeof(fCurrentTime), 0);
}

void CombatPathingTweener::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadData(&TargetLocation, sizeof(TargetLocation));
    apLoadGameBuffer->LoadData(&fTargetAngle, sizeof(fTargetAngle));
    apLoadGameBuffer->LoadData(&fStartTime, sizeof(fStartTime));
    apLoadGameBuffer->LoadData(&fEndTime, sizeof(fEndTime));
    apLoadGameBuffer->LoadData(&fCurrentTime, sizeof(fCurrentTime));
}

void CombatPathMovementMessage::Write(BSPathingStreamWrite &) const {
}

void CombatPathMovementMessage::Read(BSPathingStreamRead &) {
}
