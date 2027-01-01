#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/xinisetting.h"
#include "game/ai/camera/worldcamera.h"
#include "game/ai/camera/worldcamera.local.h"
#include "game/ai/camera/worldcamerastates.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/tesforms/world/tesworldspace.h"

#undef BS_FILE
#define BS_FILE "AI\\Camera\\WorldCamera.cpp"
extern SettingT<INISettingCollection> fWorldTransitionHeight;
extern SettingT<INISettingCollection> fWorldInitialPitch_G;
extern SettingT<INISettingCollection> fWorldTransitionSpeed_G;
extern NiPointer<PlayerCharacter> pPlayer;

namespace {

void NullWorldCameraCallbacks::OnWorldStateEnter() {}

void NullWorldCameraCallbacks::OnExitStateEnter() {}

}  // namespace

WorldCamera::WorldCamera() :
    AppliedRotation(BSTPoint2<float>::ZERO), InitialPosition(BSTPoint3<float>::ZERO), pWorldSpace(nullptr), rCallbacks(NullWorldCameraCallbacks::QInstance()), uiWorldStateIndex(0), b1stPersonCulled(false) {
    Init();
}

WorldCamera::WorldCamera(IWorldCameraCallbacks &arCallbacks) :
    AppliedRotation(BSTPoint2<float>::ZERO), InitialPosition(BSTPoint3<float>::ZERO), pWorldSpace(nullptr), rCallbacks(arCallbacks), uiWorldStateIndex(0), b1stPersonCulled(false) {
    Init();
}

void WorldCamera::Init() {
    WorldState[0] = new WorldCameraStates::World(*this);
    WorldState[1] = new WorldCameraStates::World(*this);
    spExitState = new WorldCameraStates::Exit(*this);
    spTransitionState = new WorldCameraStates::Transition(*this, fWorldTransitionHeight.Float());
}

WorldCamera::~WorldCamera() {}

bool WorldCamera::QIsInWorldState() const { return spCurrentState == WorldState[uiWorldStateIndex]; }

void WorldCamera::SetCameraRoot(NiNode *apCameraRoot) {
    AutoMemContext tempMemContext34(MC_UI_SYSTEM, true, BS_FILE, 94);
    spCameraRoot = apCameraRoot;
    if (spCameraRoot) {
        SetPlayerVisible(false);
        NiMatrix3 initialRotation;
        initialRotation.MakeXRotation(fWorldInitialPitch_G.Float() * DEG_TO_RAD);
        spCameraRoot->SetRotate(initialRotation);
        NiUpdateData updateData;
        spCameraRoot->Update(updateData);
        spCameraRoot->SetWorldTranslate(InitialPosition);
        QWorldState()->Init(InitialPosition);
        BSTSmartPointer<TESCameraState> spcamState(QWorldState());
        spTransitionState->SetDirection(WorldCameraStates::Transition::UP);
        spTransitionState->SetTarget(spcamState, pPlayer->GetInterior() ? 0.0f : fWorldTransitionSpeed_G.Float() * 1000.0f);
        SetState(spTransitionState);
    }
}

NiPoint3 WorldCamera::GetMapPosition(BSPointerHandle<TESObjectREFR> ahPositionRef) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sppositionref(ahPositionRef);
    NiPoint3 mapPosition(NiPoint3::INFINITY_POINT3);
    if (sppositionref) {
        mapPosition = sppositionref->GetLocationOnReference();
        if (sppositionref->GetWorldSpace())
            sppositionref->GetWorldSpace()->AdjustMapMarkerCoord(mapPosition, false);
    }
    return mapPosition;
}

void WorldCamera::SetPlayerVisible(bool abVisible) {
    if (pPlayer) {
        NiAVObject *pfirst3D = pPlayer->Get3D(true);
        if (pfirst3D) {
            if (!abVisible)
                b1stPersonCulled = pfirst3D->GetAppCulled();
            pfirst3D->SetAppCulled(!abVisible || b1stPersonCulled);
        }
    }
}

void WorldCamera::Exit() {
    BSTSmartPointer<TESCameraState> spcamState(spExitState);
    spTransitionState->SetDirection(WorldCameraStates::Transition::DOWN);
    spTransitionState->SetTarget(spcamState, fWorldTransitionSpeed_G.Float() * 1000.0f);
    SetState(spTransitionState);
}

void WorldCamera::TransitionToTarget(const NiPoint3 &arTarget, float afTransitionTime) {
    if (QIsInWorldState()) {
        unsigned int uinewWorldIndex = (uiWorldStateIndex - 1) & 1;
        WorldState[uinewWorldIndex]->Init(arTarget);
        WorldState[uinewWorldIndex]->SetCallbacksEnabled(false);
        BSTSmartPointer<TESCameraState> spcamState(WorldState[uinewWorldIndex]);
        spTransitionState->SetDirection(WorldCameraStates::Transition::NONE);
        spTransitionState->SetTarget(spcamState, afTransitionTime * 1000.0f);
        SetState(spTransitionState);
        uiWorldStateIndex = uinewWorldIndex;
    }
}
