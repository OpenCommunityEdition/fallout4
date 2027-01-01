#pragma once
#include "bscore/bstarray.h"
#include "bsmain/bsspring.h"
#include "game/ai/camera/vatscamera.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class Actor;
class BSTArrayHeapAllocator;
class NiAVObject;
class NiPoint2;
class NiPoint3;
class TESObjectREFR;
template <class T> class NiPointer;
namespace BSSpring { template <class T> class SpringState; }
namespace VATSCamera { class ModifierBase; struct ModFuncEulerAngleSpring; struct ModFuncFOVSpring; struct ModFuncLookAtEuler; struct ModFuncLookAtObject; struct ModFuncLookAtRefr; struct ModFuncStateCopy; struct StateOutput; template <class T, class U> class Modifier; template <class T> class ModFuncSpringData; }

namespace VATSCamera {

struct ModFuncStateCopy {
    static void Execute(VATSCamera::StateOutput & arOutput, const VATSCamera::StateOutput & arInput);
};

struct ModFuncLookAtRefr {
    struct Data {
        Data(const VATSCamera::ModFuncLookAtRefr::Data &);
        Data(const NiPointer<TESObjectREFR> & arspTarget, BSSpring::SpringState<NiPoint3> & arPositionSpring, BSSpring::SpringState<float> & arMaxExtentSpring);
        ~Data();
        VATSCamera::ModFuncLookAtRefr::Data & operator=(const VATSCamera::ModFuncLookAtRefr::Data &);
        const NiPointer<TESObjectREFR> & spTarget;  // 0x0
        BSSpring::SpringState<NiPoint3> & rPositionSpring;  // 0x8
        BSSpring::SpringState<float> & rMaxExtentSpring;  // 0x10
        float fTimeDelta;  // 0x18
    };
    static void Execute(VATSCamera::StateOutput & arOutput, VATSCamera::ModFuncLookAtRefr::Data & arInput);
};

struct ModFuncLookAtObject {
    static void Execute(VATSCamera::StateOutput & arOutput, const NiPointer<NiAVObject> & arspInput);
};

struct ModFuncLookAtEuler {
    static void Execute(VATSCamera::StateOutput & arOutput, const NiPoint3 & arInput);
};

struct ModFuncInputLookAt {
    static void Execute(VATSCamera::StateOutput & arOutput, const NiPoint2 & arInput);
};

struct ModFuncSetPositionObject {
    static void Execute(VATSCamera::StateOutput & arOutput, const NiPointer<NiAVObject> & arspInput);
};

template <class T>
class ModFuncSpringData {
    // TODO ModFuncSpringData: its parameters differ between instantiations
public:
    BSSpring::SpringState<T> SpringState;
    float fTimeDelta;
};

struct ModFuncFOVSpring {
    static void Execute(VATSCamera::StateOutput & arOutput, VATSCamera::ModFuncSpringData<float> & arInput);
};

struct ModFuncEulerAngleSpring {
    static void Execute(VATSCamera::StateOutput & arOutput, VATSCamera::ModFuncSpringData<NiPoint3> & arInput);
};

class ModifierBase {
public:
    virtual void Call(VATSCamera::StateOutput &) = 0;
};

template <class T, class U>
class Modifier : public VATSCamera::ModifierBase {
public:
    Modifier(U & apData);
    VATSCamera::Modifier<T, U> & operator=(const VATSCamera::Modifier<T, U> &);
    virtual void Call(VATSCamera::StateOutput & arOutput);
private:
    U & rData;
};

class BaseState {
public:
    virtual ~BaseState();
    virtual void PreUpdate(const VATSCamera::StateOutput &, float);
    virtual void PostUpdate();
    virtual void Deactivate();
    void Update(VATSCamera::StateOutput & arCurrentData);
protected:
    BSTArray<VATSCamera::ModifierBase *, BSTArrayHeapAllocator> Mods;  // 0x8
};

class StationaryCameraState : public VATSCamera::BaseState {
public:
    StationaryCameraState();
    void Activate(const VATSCamera::StateOutput & arStateData);
protected:
    VATSCamera::StateOutput StateData;  // 0x20
    VATSCamera::Modifier<VATSCamera::ModFuncStateCopy, VATSCamera::StateOutput> CopyStateMod;  // 0x60
};

class LookAtCameraState : public VATSCamera::BaseState {
public:
    struct Data {
        Data(const VATSCamera::LookAtCameraState::Data &);
        Data(const NiPointer<NiAVObject> & aspREFRTarget, const VATSCamera::StateOutput & arState);
        Data(const NiPointer<TESObjectREFR> & aspREFRTarget, const VATSCamera::StateOutput & arState);
        ~Data();
        VATSCamera::LookAtCameraState::Data & operator=(const VATSCamera::LookAtCameraState::Data &);
        NiPointer<TESObjectREFR> spREFRTarget;  // 0x0
        NiPointer<NiAVObject> spObjectTarget;  // 0x8
        const VATSCamera::StateOutput & State;  // 0x10
    };
    LookAtCameraState();
    virtual ~LookAtCameraState();
    void Activate(const VATSCamera::LookAtCameraState::Data & arData);
    virtual void PreUpdate(const VATSCamera::StateOutput & arPrevState, float afTimeDelta);
protected:
    NiPointer<TESObjectREFR> spLookAtTarget;  // 0x20
    NiPointer<NiAVObject> spLookAtPart;  // 0x28
    VATSCamera::ModFuncSpringData<NiPoint3> RotationSpringData;  // 0x30
    VATSCamera::ModFuncSpringData<float> FOVSpringData;  // 0x50
    VATSCamera::ModFuncLookAtRefr::Data LookAtRefrData;  // 0x60
    VATSCamera::StateOutput SavedOutput;  // 0x80
    BSSpring::SpringState<NiPoint3> TargetPositionSpring;  // 0xc0
    BSSpring::SpringState<float> TargetMaxExtentSpring;  // 0xdc
    VATSCamera::Modifier<VATSCamera::ModFuncStateCopy, VATSCamera::StateOutput> CopyStateMod;  // 0xe8
    VATSCamera::Modifier<VATSCamera::ModFuncLookAtRefr, VATSCamera::ModFuncLookAtRefr::Data> LookAtRefrMod;  // 0xf8
    VATSCamera::Modifier<VATSCamera::ModFuncLookAtObject, NiPointer<NiAVObject> > LookAtObjMod;  // 0x108
    VATSCamera::Modifier<VATSCamera::ModFuncEulerAngleSpring, VATSCamera::ModFuncSpringData<NiPoint3> > RotationSpringMod;  // 0x118
    VATSCamera::Modifier<VATSCamera::ModFuncFOVSpring, VATSCamera::ModFuncSpringData<float> > FOVSpringMod;  // 0x128
};

class ActorLookCameraState : public VATSCamera::BaseState {
public:
    struct Data {
        Data(const NiPointer<Actor> & aspActor, const VATSCamera::StateOutput & arState);
        void operator=(const VATSCamera::ActorLookCameraState::Data &);
        const NiPointer<Actor> & spActor;  // 0x0
        const VATSCamera::StateOutput & State;  // 0x8
    };
    ActorLookCameraState();
    virtual ~ActorLookCameraState();
    void Activate(const VATSCamera::ActorLookCameraState::Data & arData);
    virtual void PreUpdate(const VATSCamera::StateOutput &, float);
protected:
    VATSCamera::StateOutput SavedOutput;  // 0x20
    NiPoint3 ActorEuler;  // 0x60
    NiPointer<Actor> spActor;  // 0x70
    VATSCamera::Modifier<VATSCamera::ModFuncStateCopy, VATSCamera::StateOutput> CopyStateMod;  // 0x78
    VATSCamera::Modifier<VATSCamera::ModFuncLookAtEuler, NiPoint3> LookEulerMod;  // 0x88
};

}  // namespace VATSCamera
