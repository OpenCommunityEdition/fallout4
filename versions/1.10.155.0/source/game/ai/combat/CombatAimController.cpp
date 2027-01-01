#include <float.h>
#include <math.h>
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/bspointerhandle.h"
#include "game/ai/actor.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combataimcontroller.h"
#include "game/ai/combat/combatcontroller.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatinventory.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatutilities.h"
#include "game/ai/combat/projectile.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/ai/actordefshared.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

namespace ActorUtils { float GetActorAimHeading(const NiPoint3 &arActorRotation, const NiPoint2 &arAimAngles); }

namespace {

AutoRegisterCombatObject<CombatAimController> registerCombatAimController;
AutoRegisterCombatObject<CombatTrackTargetAimController> registerCombatTrackTargetAimController;
AutoRegisterCombatObject<CombatMeleeAimController> registerCombatMeleeAimController;
AutoRegisterCombatObject<CombatProjectileAimController> registerCombatProjectileAimController;
AutoRegisterCombatObject<CombatDisableAimController> registerCombatDisableAimController;
AutoRegisterCombatObject<CombatMatchTargetAimController> registerCombatMatchTargetAimController;
AutoRegisterCombatObject<CombatProjectileDebugData> registerCombatProjectileDebugData;

}  // namespace

CombatAimControllerBase::~CombatAimControllerBase() {}

bool CombatAimController::CheckAim(const NiPoint3 &) {
    return true;
}

bool CombatAimController::CheckAim(const NiPoint3 &, const NiPoint3 &) {
    return true;
}

bool CombatAimController::CheckAim(const ActorStance &, const NiPoint3 &arLocation) {
    return CheckAim(arLocation);
}

bool CombatAimController::CheckAim(const ActorStance &, const NiPoint3 &arLocation, const NiPoint3 &arTargetLocation) {
    return CheckAim(arLocation, arTargetLocation);
}

bool CombatAimController::CheckAim(const ActorStance &, const NiPoint3 &arLocation, TESObjectREFR &arTarget) {
    return CheckAim(arLocation, arTarget.GetLocationOnReference());
}

bool CombatAimController::CheckExactAim(const ActorStance &, const NiPoint3 &arLocation, const NiPoint3 &, const NiPoint3 &arAimLocation) {
    return CheckAim(arLocation, arAimLocation);
}

CombatAimController *CombatAimController::Clone() const {
    CombatAimController *paimController = new CombatAimController(*this);
    if (paimController->pCombatController)
        paimController->pCombatController->AddAimController(paimController);
    return paimController;
}

void CombatAimController::FinishLoadGame(BGSLoadGameBuffer *) {
}

CombatTrackTargetAimController *CombatTrackTargetAimController::Clone() const {
    CombatTrackTargetAimController *paimController = new CombatTrackTargetAimController(*this);
    if (paimController->pCombatController)
        paimController->pCombatController->AddAimController(paimController);
    return paimController;
}

CombatProjectileAimController *CombatProjectileAimController::Clone() const {
    CombatProjectileAimController *paimController = new CombatProjectileAimController(*this);
    if (paimController->pCombatController)
        paimController->pCombatController->AddAimController(paimController);
    return paimController;
}

void CombatAimController::Register() {
    if (pCombatController)
        pCombatController->AddAimController(this);
}

void CombatAimController::Unregister() {
    if (pCombatController)
        pCombatController->RemoveAimController(this);
}

void CombatAimController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&AimLocation, sizeof(AimLocation), 0);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
    apSaveGameBuffer->SaveDataEndian(&ePriority, sizeof(ePriority), sizeof(ePriority), 0);
    apSaveGameBuffer->SaveDataEndian(&eCurrentPriority, sizeof(eCurrentPriority), sizeof(eCurrentPriority), 0);
    apSaveGameBuffer->SaveData(&uiOwnerID, sizeof(uiOwnerID), 0);
    Flags.SaveGame(apSaveGameBuffer);
    UpdateTimer.SaveGame(apSaveGameBuffer);
}

#ifdef BETAVERSION
void CombatAimController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("AimController: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}
#endif

CombatTrackTargetAimController::CombatTrackTargetAimController(CombatController *apCombatController,
    CombatAimController::PRIORITY aePriority, float afMaxDistance, bool abTrackLastSeen) : CombatAimController(apCombatController,
    aePriority), fMaxDistance(afMaxDistance), bTrackLastSeen(abTrackLastSeen) {
}

void CombatTrackTargetAimController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatAimController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fMaxDistance, sizeof(fMaxDistance), 0);
    apSaveGameBuffer->SaveData(&bTrackLastSeen, sizeof(bTrackLastSeen), 0);
}

void CombatTrackTargetAimController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatAimController::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fMaxDistance, sizeof(fMaxDistance));
    apLoadGameBuffer->LoadData(&bTrackLastSeen, sizeof(bTrackLastSeen));
}

#ifdef BETAVERSION
void CombatTrackTargetAimController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("TrackTargetAimController: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}
#endif

void CombatMeleeAimController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatTrackTargetAimController::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fMinDistance, sizeof(fMinDistance), 0);
}

void CombatMeleeAimController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatTrackTargetAimController::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fMinDistance, sizeof(fMinDistance));
}

#ifdef BETAVERSION
void CombatMeleeAimController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("MeleeAimController: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}
#endif

bool CombatProjectileAimController::CheckRange() {
    ForceUpdate();
    float factorExtents = pCombatController->QCombatInventory()->QActorExtents();
    float fdistanceSquared = factorExtents + Range.QMaxRange();
    float minDist = factorExtents + Range.QMinRange();
    float dx = AnticipatedLocation.x - TargetLocation.x;
    float dy = AnticipatedLocation.y - TargetLocation.y;
    float dz = AnticipatedLocation.z - TargetLocation.z;
    float distSq = dx * dx + dy * dy + dz * dz;
    return distSq >= minDist * minDist && distSq <= fdistanceSquared * fdistanceSquared;
}

bool CombatProjectileAimController::CheckFiringArc(float afMaxAngle) {
    if (AITimer::QTimer() > UpdateTimer.QStartTime())
        Update();
    float fanticipatedHeading = ActorUtils::GetActorAimHeading(AnticipatedRotation, AnticipatedAimAngles);
    return CombatUtilities::CheckFiringArc(AnticipatedFireLocation, AimLocation, fanticipatedHeading, DEG_1 * afMaxAngle);
}

bool CombatProjectileAimController::CheckAim(const ActorStance &arStance, const NiPoint3 &arLocation) {
    NiPoint3 point(0.0f, 0.0f, FLT_MAX);
    return CheckExactAim(arStance, arLocation, point, TargetLocation);
}

void CombatProjectileAimController::CalculateAimLocation(const NiPoint3 &arFireLocation, const NiPoint3 &arTargetAimLocation,
    NiPoint3 &arAimLocation) {
    arAimLocation = arTargetAimLocation;
    if (!pProjectile || fProjectileSpeed >= FLT_MAX)
        return;
    float fgravity = pProjectile->GetGravity() * CombatUtilities::GetWorldGravity();
    if (fgravity > 0.0f) {
        float fangle = arTargetAimLocation.x - arFireLocation.x;
        float fDeltaY = arTargetAimLocation.y - arFireLocation.y;
        float fDeltaZ = arTargetAimLocation.z - arFireLocation.z;
        float fDistance = BSSqrt(fDeltaY * fDeltaY + fangle * fangle);
        float fAngle = CombatUtilities::FindAngleOfProjectile(fDistance, fDeltaZ, fProjectileSpeed, fgravity, false);
        arAimLocation.z = tanf(fAngle) * fDistance + AnticipatedFireLocation.z;
    }
}

void CombatProjectileAimController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatAimController::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(pProjectile);
    apLoadGameBuffer->LoadData(&fProjectileSpeed, 4);
    apLoadGameBuffer->LoadData(&fProjectileRadius, 4);
    apLoadGameBuffer->LoadData(&fProjectileDelay, 4);
    apLoadGameBuffer->LoadData(&AnticipatedLocation, 12);
    apLoadGameBuffer->LoadData(&AnticipatedRotation, 12);
    apLoadGameBuffer->LoadData(&AnticipatedAimAngles, 8);
    apLoadGameBuffer->LoadData(&AnticipatedFireLocation, 12);
    apLoadGameBuffer->LoadData(&TargetLocation, 12);
    apLoadGameBuffer->LoadData(&TargetLocationOffset, 12);
    apLoadGameBuffer->LoadData(&AimOffset, 12);
    apLoadGameBuffer->LoadData(&fAimVariance, 4);
    apLoadGameBuffer->LoadData(&fImpactTime, 4);
    apLoadGameBuffer->LoadData(&fFireTime, 4);
    Range.LoadGame(apLoadGameBuffer);
    fBlockedTimeStamp.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadStringA(FireNodeName);
}

#ifdef BETAVERSION
void CombatProjectileAimController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("ProjectileAimController: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}

void CombatProjectileAimController::DisplayDebugTextInternal(const CombatDebugText &arDebugText) const {
    CombatAimController::DisplayDebugTextInternal(arDebugText);
    arDebugText.Print("Projectile: %s Fire Time: %.2f Impact Time: %.2f", pProjectile ? pProjectile->GetFormEditorID() : "None", fFireTime,
        fImpactTime);
}

void CombatDisableAimController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("DisableAimController: ");
    DisplayDebugTextInternal(arDebugText);
    if ((Flags.QFlags() & ~0x7FFFFFFF) != 0)
        arDebugText.Print("DISABLE ATTACKING  ");
    arDebugText.FlushLine();
}
#endif

CombatMatchTargetAimController::CombatMatchTargetAimController(CombatController *apCombatController, BSPointerHandle<Actor> ahTarget,
    CombatAimController::PRIORITY aePriority) : CombatAimController(apCombatController, aePriority) {
    SetTarget(ahTarget);
}

#ifdef BETAVERSION
void CombatMatchTargetAimController::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("MatchTargetAimController: ");
    DisplayDebugTextInternal(arDebugText);
    arDebugText.FlushLine();
}
#endif

CombatProjectileDebugData::ProjectileData::ProjectileData() {
}

CombatProjectileDebugData::ProjectileData::~ProjectileData() {
}
