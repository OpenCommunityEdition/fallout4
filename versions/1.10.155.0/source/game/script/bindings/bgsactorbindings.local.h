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

namespace `anonymous-namespace' {

class AttachAshPileFunctor : public GameScript::DelayFunctor {
    AttachAshPileFunctor(const GameScript::`anonymous-namespace'::AttachAshPileFunctor &);
public:
    AttachAshPileFunctor(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &, TESBoundObject *, BSScript::IVirtualMachine *, unsigned int);
    AttachAshPileFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::AttachAshPileFunctor & operator=(const GameScript::`anonymous-namespace'::AttachAshPileFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;  // 0x10
    TESBoundObject * pAshObject;  // 0x18
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x20
};

class ResurrectFunctor : public GameScript::DelayFunctor {
    ResurrectFunctor(const GameScript::`anonymous-namespace'::ResurrectFunctor &);
public:
    ResurrectFunctor(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    ResurrectFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::ResurrectFunctor & operator=(const GameScript::`anonymous-namespace'::ResurrectFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTargetActor;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
};

class MoveToPackLocFunctor : public GameScript::DelayFunctor {
    MoveToPackLocFunctor(const GameScript::`anonymous-namespace'::MoveToPackLocFunctor &);
public:
    MoveToPackLocFunctor(BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSScript::IVirtualMachine *, unsigned int);
    MoveToPackLocFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::MoveToPackLocFunctor & operator=(const GameScript::`anonymous-namespace'::MoveToPackLocFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hkActorToMove;  // 0x10
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x18
};

namespace `anonymous-namespace' {

struct SetSubGraphFloatVariableFunctor {
private:
    SetSubGraphFloatVariableFunctor(const GameScript::`anonymous-namespace'::`anonymous-namespace'::SetSubGraphFloatVariableFunctor &);
public:
    SetSubGraphFloatVariableFunctor(const BSFixedString &, float);
    BSContainer::ForEachResult operator()(BSAnimationGraphManager &);
private:
    GameScript::`anonymous-namespace'::`anonymous-namespace'::SetSubGraphFloatVariableFunctor & operator=(const GameScript::`anonymous-namespace'::`anonymous-namespace'::SetSubGraphFloatVariableFunctor &);
    AnimationSystemUtils::SetGraphVariableFunctor<float> SetVariableFunctor;  // 0x0
};

}  // namespace `anonymous-namespace'

}  // namespace `anonymous-namespace'

}  // namespace GameScript
