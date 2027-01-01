#include "bscore/bscoremath.h"
#include "bscore/bscoremath.inl"
#include "bscore/bstimer.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bsmain/bsmultiboundnode.h"
#include "bsmain/bsutilities.h"
#include "bsmain/xinisetting.h"
#include "game/ai/camera/worldcamera.h"
#include "game/ai/camera/worldcameramode.h"
#include "game/ai/camera/worldcamerastates.h"
#include "gamebryo/corelibs/nicollision/nipick.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/fileio/tes.h"
#include "shared/regions/tesregionpointlist.h"
#include "shared/tesforms/world/tesworldspace.h"

#undef BS_FILE
#define BS_FILE "AI\\Camera\\WorldCameraStates.cpp"
extern BSTimer appTimer;
namespace WorldCameraStates { 
const float PI2 = 1.5707964f;
const float fInitialHeightOffsetC = 0.25f;
const float fLandPickHeightC = 500000.0f;
}

SettingT<INISettingCollection> fWorldTransitionSpeed_G("fWorldTransitionSpeed:Camera", 0.75f);

SettingT<INISettingCollection> fWorldMinPanSpeed_G("fWorldMinPanSpeed:Camera", 6e+04f);

SettingT<INISettingCollection> fWorldMaxPanSpeed_G("fWorldMaxPanSpeed:Camera", 7.5e+04f);

SettingT<INISettingCollection> fWorldZoomSpeed_G("fWorldZoomSpeed:Camera", 2.0f);

SettingT<INISettingCollection> fWorldMinHeight_G("fWorldMinHeight:Camera", 5e+04f);

SettingT<INISettingCollection> fWorldMaxHeight_G("fWorldMaxHeight:Camera", 8e+04f);

SettingT<INISettingCollection> fWorldInitialPitch_G("fWorldInitialPitch:Camera", 5e+01f);

SettingT<INISettingCollection> fWorldMinPitch_G("fWorldMinPitch:Camera", 15.0f);

SettingT<INISettingCollection> fWorldMaxPitch_G("fWorldMaxPitch:Camera", 75.0f);

SettingT<INISettingCollection> fWorldYawRange_G("fWorldYawRange:Camera", 8e+01f);

SettingT<INISettingCollection> fWorldHeightAdjustmentForce_G("fWorldHeightAdjustmentForce:Camera", 4.0f);

namespace WorldCameraStates {

World::World(WorldCamera &arCamera) : TESCameraState(arCamera, STATE_WORLD), pRegionPoints(nullptr), bCallbacksEnabled(true) {
    InitMembers();
}

World::~World() {
    delete pRegionPoints;
}

void World::InitMembers() {
    InitialPosition = NiPoint3::ZERO;
    PanTranslation = NiPoint3::ZERO;
    OffsetMin = NiPoint3::ZERO;
    OffsetRange = NiPoint3::ZERO;
    Rotation = BSTPoint2<float>::ZERO;
    fOffsetValue = fInitialHeightOffsetC;
    fDesiredOffsetValue = 0.0f;
    fFilteredLandHeight = 0.0f;
}

void World::Init(const NiPoint3 &arInitialPos) {
    InitMembers();
    InitialPosition = arInitialPos;
    WorldCamera &rmapCamera = static_cast<WorldCamera &>(rCamera);
    TESWorldSpace *pworldSpace = rmapCamera.QWorldSpace();
    if (pworldSpace) {
        WORLD_MAP_DATA *pmapData = pworldSpace->GetWorldMapData();
        if (pmapData && (pmapData->sNWCellX || pmapData->sNWCellY || pmapData->sSECellX || pmapData->sSECellY)) {
            delete pRegionPoints;
            pRegionPoints = new TESRegionPointList(true);
            pRegionPoints->Add(new TESRegionPoint(CellToWorldCoord(pmapData->sNWCellX), CellToWorldCoord(pmapData->sSECellY)), 0.0f);
            pRegionPoints->Add(new TESRegionPoint(CellToWorldCoord(pmapData->sNWCellX), CellToWorldCoord(pmapData->sNWCellY)), 0.0f);
            pRegionPoints->Add(new TESRegionPoint(CellToWorldCoord(pmapData->sSECellX), CellToWorldCoord(pmapData->sNWCellY)), 0.0f);
            pRegionPoints->Add(new TESRegionPoint(CellToWorldCoord(pmapData->sSECellX), CellToWorldCoord(pmapData->sSECellY)), 0.0f);
        }
    }
    OffsetMin.z = fWorldMinHeight_G.Float();
    OffsetRange.z = fWorldMaxHeight_G.Float() - fWorldMinHeight_G.Float();
    const float fpitchTan = tanf(PI2 - fWorldInitialPitch_G.Float() * DEG_TO_RAD);
    const float fzOffset = OffsetMin.z + OffsetRange.z * fOffsetValue;
    PanTranslation.y = -(fpitchTan * fzOffset);
    NiPoint3 cameraPosition = InitialPosition + PanTranslation;
    NiPoint2 boundaryAdjustment;
    RestrictPosition(boundaryAdjustment, NiPoint2(cameraPosition.x, cameraPosition.y));
    PanTranslation.x += boundaryAdjustment.x;
    PanTranslation.y += boundaryAdjustment.y;
    UpdateLandHeightPick();
}

void World::Begin() {
    NiPointer<NiNode> spcamRoot;
    rCamera.GetCameraRoot(spcamRoot);
    NiPoint3 camFacing;
    spcamRoot->GetWorldRotate().GetCol(1, camFacing);
    Rotation.x = BSASin(camFacing.x);
    Rotation.y = -BSASin(camFacing.z);
    if (bCallbacksEnabled) {
        IWorldCameraCallbacks &rcallbacks = static_cast<WorldCamera &>(rCamera).QCallbacks();
        rcallbacks.OnWorldStateEnter();
    }
}

void World::GetTranslation(NiPoint3 &arTranslation) const {
    NiPoint3 initialPosition(InitialPosition.x, InitialPosition.y, fFilteredLandHeight);
    arTranslation = initialPosition + PanTranslation + OffsetMin + fOffsetValue * OffsetRange;
}

void World::GetRotation(NiQuaternion &arRotation) const {
    NiPoint3 camPos;
    GetTranslation(camPos);
    NiPoint3 camFacing = InitialPosition - camPos;
    camFacing.Unitize();
    NiMatrix3 camRot;
    camRot.FromEulerAnglesZYX(BSASin(camFacing.x), 0.0f, -BSASin(camFacing.z));
    arRotation.FromRotation(camRot);
}

void World::UpdateLandHeightPick() {
    WorldCamera &rmapCamera = static_cast<WorldCamera &>(rCamera);
    NiPoint3 pickPosition = InitialPosition + PanTranslation;
    NiPoint2 boundaryAdjustment;
    RestrictPosition(boundaryAdjustment, NiPoint2(pickPosition.x, pickPosition.y));
    pickPosition.x += boundaryAdjustment.x;
    pickPosition.y += boundaryAdjustment.y;
    PickLand(rmapCamera.QWorldSpace(), pickPosition.x, pickPosition.y, fFilteredLandHeight);
}



void Exit::Begin() {
    IWorldCameraCallbacks &rcallbacks = static_cast<WorldCamera &>(rCamera).QCallbacks();
    rcallbacks.OnExitStateEnter();
}

void Exit::GetRotation(NiQuaternion &arRotation) const {
    arRotation.FromAngleAxisX(-fWorldInitialPitch_G.Float() * DEG_TO_RAD);
}

void Exit::GetTranslation(NiPoint3 &arTranslation) const {
    arTranslation = static_cast<WorldCamera &>(rCamera).QInitialPosition();
}

void Exit::Update(BSTSmartPointer<TESCameraState> &) {
    AutoMemContext tempMemContext34(MC_UI_SYSTEM, true, BS_FILE, 421);
}

void Transition::Begin() {
    TransitionState::Begin();
    bTransitionDone = false;
}

void Transition::Update(BSTSmartPointer<TESCameraState> &aspNextState) {
    if (spTargetState && spTargetState->QID() == STATE_WORLD) {
        World *pworldCamState = static_cast<World *>(spTargetState.GetPtr());
        pworldCamState->UpdateLandHeightPick();
        pworldCamState->GetTranslation(EndTranslation);
        pworldCamState->GetRotation(EndRotation);
    }
    TransitionState::Update(aspNextState);
    NiPoint3 pos;
    GetTranslation(pos);
    if (!bTransitionDone) {
        if (eDirection == UP && pos.z > fLODTransitionPoint) {
            WorldCameraMode::DoCameraMoveTransition();
            bTransitionDone = true;
        } else if (eDirection == DOWN && pos.z < fLODTransitionPoint) {
            WorldCameraMode::UndoCameraMoveTransition();
            bTransitionDone = true;
        }
    }
}

}  // namespace WorldCameraStates
