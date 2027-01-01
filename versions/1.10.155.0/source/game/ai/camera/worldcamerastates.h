#pragma once
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/camera/worldcamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/tescamerastate.h"

class NiPoint2;
class NiPoint3;
class NiQuaternion;
class TESCamera;
class TESCameraState;
class TESRegionPointList;
class TESWorldSpace;

namespace WorldCameraStates {

enum StateTypes {
    STATE_WORLD,
    STATE_EXIT,
    STATE_TRANSITION,
};

class World : public TESCameraState {
public:
    World(WorldCamera &arCamera);
    virtual ~World();
    static bool PickLand(TESWorldSpace *apWorldSpace, float afXPos, float afYPos, float &arfLandHeight);
    virtual void GetRotation(NiQuaternion &arRotation) const;
    virtual void GetTranslation(NiPoint3 &arTranslation) const;
    virtual void Update(BSTSmartPointer<TESCameraState> &);
    virtual void Begin();
    void Init(const NiPoint3 &arInitialPos);
    void SetCallbacksEnabled(bool abEnabled) { bCallbacksEnabled = abEnabled; }
    void UpdateLandHeightPick();
protected:
    void InitMembers();
    void RestrictPosition(NiPoint2 &arAdjustment, const NiPoint2 &arCurrentPos);
    NiPoint3 InitialPosition;
    NiPoint3 PanTranslation;
    NiPoint3 OffsetMin;
    NiPoint3 OffsetRange;
    BSTPoint2<float, BSTPointDefaultOps<float> > Rotation;
    float fOffsetValue;
    float fDesiredOffsetValue;
    float fFilteredLandHeight;
    TESRegionPointList *pRegionPoints;
    bool bCallbacksEnabled;
};

class Transition : public TransitionState {
public:
    enum Direction {
        NONE,
        UP,
        DOWN,
    };
    Transition(TESCamera &arCamera, const float &afTransitionPoint) :
        TransitionState(arCamera, STATE_TRANSITION), fLODTransitionPoint(afTransitionPoint), eDirection(NONE), bTransitionDone(false) {}
    void SetDirection(WorldCameraStates::Transition::Direction aeDir) { eDirection = aeDir; }
protected:
    virtual void Begin();
    virtual void Update(BSTSmartPointer<TESCameraState> &aspNextState);
private:
    float fLODTransitionPoint;
    WorldCameraStates::Transition::Direction eDirection;
    bool bTransitionDone;
};

class Exit : public TESCameraState {
public:
    Exit(WorldCamera &arCamera) : TESCameraState(arCamera, STATE_EXIT) {}
protected:
    virtual void Begin();
    virtual void Update(BSTSmartPointer<TESCameraState> &);
    virtual void GetRotation(NiQuaternion &arRotation) const;
    virtual void GetTranslation(NiPoint3 &arTranslation) const;
};

}  // namespace WorldCameraStates
