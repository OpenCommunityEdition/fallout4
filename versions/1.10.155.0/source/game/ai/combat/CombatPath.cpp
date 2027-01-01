#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bspathfinding/bspathinggoal.h"
#include "bspathfinding/imovementstate.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/combat/combatdefs.h"
#include "game/ai/combat/combatobject.h"
#include "game/ai/combat/combatpath.h"
#include "game/ai/combat/combatpathingrequest.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/world/bgsworldlocation.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "game/ai/combat/combatdebugtext.h"
#endif

static SettingT<GameSettingCollection> *pCombatPathSpeedValues[8];

#ifdef BETAVERSION
extern const float RAD_TO_DEG;
#endif

void CombatPath::SetLastState(CombatPath::STATE aeState) {
    eLastState = aeState;
}

void CombatPath::Repath() {
    UpdateRequest();
    CombatPath::STATE mode = eState;
    if (mode == BUILT)
        mode = NONE;
    SetState(mode);
    if (QRequeuing())
        Queue();
    else
        Start();
}

void CombatPath::SetSpeed(CombatPath::SPEED aeSpeed) {
    if (eSpeed == aeSpeed)
        return;
    eSpeed = aeSpeed;
    SetNormalizedSpeed(pCombatPathSpeedValues[aeSpeed]->uValue.f);
}

void CombatPath::ResetSpeed() {
    float fspeed = CalculateSpeed(eSpeed);
    SetSpeed(fspeed);
}

float CombatPath::CalculateSpeed(Actor *apActor, CombatPath::SPEED aeSpeed) {
    return apActor->DenormalizeSpeed(pCombatPathSpeedValues[aeSpeed]->Float());
}

float CombatPath::GetNormalizedSpeed(CombatPath::SPEED aeSpeed) {
    SettingT<GameSettingCollection> *ptr = pCombatPathSpeedValues[aeSpeed];
    SettingT<GameSettingCollection> *target = ptr;
    return target->uValue.f;
}

void CombatPath::SetSearchRadius(float afRadius) {
    GetRequest()->SetSearchRadius(afRadius);
}

void CombatPath::SetSearchDistance(float afDistance) {
    GetRequest()->SetSearchDistance(afDistance);
}

void CombatPath::RestartPath() {
    if (eState == REQUEUING)
        Queue();
    else
        Start();
}

CombatPathController *CombatPath::GetPathController(unsigned int auiType) const {
    CombatPathController *pcurrentPathController;
    for (pcurrentPathController = spPathController; pcurrentPathController; pcurrentPathController = pcurrentPathController->QNextController()) {
        if (pcurrentPathController->GetObjectType() == auiType)
            break;
    }
    return pcurrentPathController;
}

void CombatPath::AddPathController(CombatPathController *apPathController) {
    if (apPathController) {
        if (!spPathController) {
            spPathController = apPathController;
        } else {
            CombatPathController *pcurrentPathController = spPathController;
            while (pcurrentPathController->QNextController())
                pcurrentPathController = pcurrentPathController->QNextController();
            pcurrentPathController->SetNextController(apPathController);
        }
        apPathController->Init(this);
        if (eState >= BUILDING && eState <= PAUSED)
            apPathController->Start(this);
    }
}

void CombatPath::StartPathControllers() {
    CombatPathController *pcurrentPathController = spPathController;
    if (pcurrentPathController) {
        do {
            CombatPathController *pnextPathController = pcurrentPathController->QNextController();
            pcurrentPathController->Start(this);
            pcurrentPathController = pnextPathController;
        } while (pcurrentPathController);
    }
}

void CombatPath::UpdatePathControllers() {
    CombatPathController *pcurrentPathController = spPathController;
    if (pcurrentPathController) {
        do {
            CombatPathController *pnextPathController = pcurrentPathController->QNextController();
            pcurrentPathController->Update(this);
            pcurrentPathController = pnextPathController;
        } while (pcurrentPathController);
    }
}

void CombatPath::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hActor, 0);
    apSaveGameBuffer->SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->SaveDataEndian(&eLastState, sizeof(eLastState), sizeof(eLastState), 0);
    apSaveGameBuffer->SaveDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed), 0);
    WaitTimer.SaveGame(apSaveGameBuffer);
    RetryTimer.SaveGame(apSaveGameBuffer);
    Flags.SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spPathController);
}

void CombatPath::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadDataEndian(&eState, sizeof(eState), sizeof(eState));
    apLoadGameBuffer->LoadDataEndian(&eLastState, sizeof(eLastState), sizeof(eLastState));
    apLoadGameBuffer->LoadDataEndian(&eSpeed, sizeof(eSpeed), sizeof(eSpeed));
    WaitTimer.LoadGame(apLoadGameBuffer);
    RetryTimer.LoadGame(apLoadGameBuffer);
    Flags.LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spPathController);
}

CombatPathRequestWeightedMultiGoal::CombatPathRequestWeightedMultiGoal() {
}

CombatPathRequestWeightedMultiGoal::CombatPathRequestWeightedMultiGoal(const BSScrapArray<float> &arCostArray) : CostArray(arCostArray) {
}

CombatPathRequestFlight::CombatPathRequestFlight() {
}

CombatPathRequestOrbit::CombatPathRequestOrbit() {
}

CombatPathRequestOrbit::CombatPathRequestOrbit(float afOrbitRadius) : fOrbitRadius(afOrbitRadius) {
}

void CombatPathRequestOrbit::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathRequest<CombatPathingRequestAdapter>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fOrbitRadius, sizeof(fOrbitRadius), 0);
}

void CombatPathRequestOrbit::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestAdapter>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fOrbitRadius, sizeof(fOrbitRadius));
}

CombatPathRequestLanding::CombatPathRequestLanding() {
}

void CombatPathRequestLanding::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathRequest<CombatPathingRequestAdapter>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hLandingRef, 0);
    apSaveGameBuffer->SaveData(&fHeading, sizeof(fHeading), 0);
    apSaveGameBuffer->SaveDataEndian(&eLandingType, sizeof(eLandingType), sizeof(eLandingType), 0);
    apSaveGameBuffer->SaveData(&fSearchRadius, sizeof(fSearchRadius), 0);
}

void CombatPathRequestLanding::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestAdapter>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hLandingRef);
    apLoadGameBuffer->LoadData(&fHeading, sizeof(fHeading));
    apLoadGameBuffer->LoadDataEndian(&eLandingType, sizeof(eLandingType), sizeof(eLandingType));
    apLoadGameBuffer->LoadData(&fSearchRadius, sizeof(fSearchRadius));
}

CombatPathRequestHover::CombatPathRequestHover() {
}

CombatPathRequestHover::CombatPathRequestHover(const BSScrapArray<BSPathingGoal> &arDestinationArray) : DestinationArray(arDestinationArray) {
}

CombatPathRequestFlyingAttack::CombatPathRequestFlyingAttack() {
}

void CombatPathRequestFlyingAttack::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathRequest<CombatPathingRequestAdapter>::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(hTarget, 0);
}

void CombatPathRequestFlyingAttack::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPathRequest<CombatPathingRequestAdapter>::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(hTarget);
}

#ifdef BETAVERSION
void CombatPathDestinationLocation::DisplayDebugText(const CombatDebugText &arDebugText) const {
    arDebugText.Print("Radius: %.2f", fRadius);
}
#endif

void CombatPathDestinationLocation::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    Destination.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&fRadius, 4);
}

CombatPathDestinationActor::CombatPathDestinationActor(Actor *apActor, float afRadius) : CombatPathDestinationRef(apActor, afRadius),
    fHeight(apActor->GetHeight()) {
}

void CombatPathDestinationActor::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPathDestinationRef::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&fHeight, sizeof(fHeight), 0);
}

#ifdef BETAVERSION
void CombatPathDestinationFollowActor::DisplayDebugText(const CombatDebugText &arDebugText) const {
    CombatPathDestinationActor::DisplayDebugText(arDebugText);
    arDebugText.Print(" Aim Heading: %.2f", RAD_TO_DEG * fAimHeading);
}
#endif

void CombatPathController::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::SaveGame(apSaveGameBuffer);
    CombatObject::Save(apSaveGameBuffer, spNextController);
}

void CombatPathController::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::LoadGame(apLoadGameBuffer);
    CombatObject::Load(apLoadGameBuffer, spNextController);
}

AutoRegisterCombatObject<CombatAnimatedPath> registerCombatAnimatedPath;

CombatAnimatedPath::CombatAnimatedPath(Actor *apActor, const NiPoint3 &arDestination,
    CombatFlagsT<__int64> aParameters) : CombatPath(apActor, aParameters), Destination(arDestination) {
}

void CombatAnimatedPath::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const {
    CombatPath::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveData(&Destination, sizeof(Destination), 0);
}

void CombatAnimatedPath::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    CombatPath::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadData(&Destination, sizeof(Destination));
}
