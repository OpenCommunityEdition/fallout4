#pragma once
#include "bscore/bscoretypes.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "shared/animation/animationsystemutils.h"

class Actor;
class BSAnimationGraphManager;
class BSFixedString;
class BSStorage;
class TESBoundObject;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSScript { class IVirtualMachine; class Variable; }

namespace GameScript {

namespace {

class AttachAshPileFunctor : public DelayFunctor {
    AttachAshPileFunctor(const AttachAshPileFunctor &);
public:
    AttachAshPileFunctor(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &, TESBoundObject *, BSScript::IVirtualMachine *, unsigned int);
    AttachAshPileFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    AttachAshPileFunctor &operator=(const AttachAshPileFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;
    TESBoundObject *pAshObject;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class ResurrectFunctor : public DelayFunctor {
    ResurrectFunctor(const ResurrectFunctor &);
public:
    ResurrectFunctor(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    ResurrectFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    ResurrectFunctor &operator=(const ResurrectFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

class MoveToPackLocFunctor : public DelayFunctor {
    MoveToPackLocFunctor(const MoveToPackLocFunctor &);
public:
    MoveToPackLocFunctor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSScript::IVirtualMachine *, unsigned int);
    MoveToPackLocFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    MoveToPackLocFunctor &operator=(const MoveToPackLocFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hkActorToMove;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

namespace {

struct SetSubGraphFloatVariableFunctor {
private:
    SetSubGraphFloatVariableFunctor(const SetSubGraphFloatVariableFunctor &);
public:
    SetSubGraphFloatVariableFunctor(const BSFixedString &, float);
    BSContainer::ForEachResult operator()(BSAnimationGraphManager &);
private:
    SetSubGraphFloatVariableFunctor &operator=(const SetSubGraphFloatVariableFunctor &);
    AnimationSystemUtils::SetGraphVariableFunctor<float> SetVariableFunctor;
};

}  // namespace

}  // namespace

}  // namespace GameScript
