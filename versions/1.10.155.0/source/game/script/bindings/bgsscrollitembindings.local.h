#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"

class BSStorage;
class ScrollItem;
class TESObjectREFR;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSScript { class IVirtualMachine; class Variable; }

namespace GameScript {

namespace `anonymous-namespace' {

class ScrollCastFunctor : public GameScript::DelayFunctor {
    ScrollCastFunctor(const GameScript::`anonymous-namespace'::ScrollCastFunctor &);
public:
    ScrollCastFunctor(ScrollItem *, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    ScrollCastFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual GameScript::DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    GameScript::`anonymous-namespace'::ScrollCastFunctor & operator=(const GameScript::`anonymous-namespace'::ScrollCastFunctor &);
public:
    static const GameScript::DelayFunctor::FunctorType eFunctorTypeC;
private:
    ScrollItem * pScroll;  // 0x10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCaster;  // 0x18
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x1c
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;  // 0x20
};

}  // namespace `anonymous-namespace'

}  // namespace GameScript
