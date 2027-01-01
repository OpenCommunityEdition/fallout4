#pragma once
#include "bscore/bstpoint2.h"
#include "bscore/bstpointbase.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/camera/tescamera.h"

class NiNode;
class TESObjectREFR;
class TESWorldSpace;
class WorldCamera;
struct IWorldCameraCallbacks;
namespace WorldCameraStates { class Exit; class Transition; class World; }

struct IWorldCameraCallbacks {
    virtual void OnWorldStateEnter() = 0;
    virtual void OnExitStateEnter() = 0;
    virtual ~IWorldCameraCallbacks() {}
};

class WorldCamera : public TESCamera {
    WorldCamera(const WorldCamera &arCallbacks);
public:
    WorldCamera(IWorldCameraCallbacks &arCallbacks);
    WorldCamera();
    void Init();
    virtual ~WorldCamera();
    void SetWorldSpace(TESWorldSpace *apWorldSpace) { pWorldSpace = apWorldSpace; }
    TESWorldSpace *QWorldSpace() const { return pWorldSpace; }
    IWorldCameraCallbacks &QCallbacks() const { return rCallbacks; }
    void SetAppliedRotation(float, float);
    const BSTPoint2<float, BSTPointDefaultOps<float> > &QAppliedRotation() const;
    void SetInitialPosition(const NiPoint3 &arInitialPos) { InitialPosition = arInitialPos; }
    const NiPoint3 &QInitialPosition() const { return InitialPosition; }
    virtual void SetCameraRoot(NiNode *apCameraRoot);
    bool QIsInWorldState() const;
    void Exit();
    void SetPlayerVisible(bool abVisible);
    NiPoint3 GetMapPosition(BSPointerHandle<TESObjectREFR> ahPositionRef);
    void TransitionToTarget(const NiPoint3 &arTarget, float afTransitionTime);
protected:
    BSTSmartPointer<WorldCameraStates::World> &QWorldState() { return WorldState[uiWorldStateIndex]; }
private:
    const WorldCamera &operator=(const WorldCamera &);
protected:
    BSTPoint2<float, BSTPointDefaultOps<float> > AppliedRotation;
    NiPoint3 InitialPosition;
    TESWorldSpace *pWorldSpace;
    IWorldCameraCallbacks &rCallbacks;
    unsigned int uiWorldStateIndex;
    BSTSmartPointer<WorldCameraStates::World> WorldState[2];
    BSTSmartPointer<WorldCameraStates::Exit> spExitState;
    BSTSmartPointer<WorldCameraStates::Transition> spTransitionState;
    bool b1stPersonCulled;
};
