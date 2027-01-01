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

namespace {

class ScrollCastFunctor : public DelayFunctor {
    ScrollCastFunctor(const ScrollCastFunctor &);
public:
    ScrollCastFunctor(ScrollItem *, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    ScrollCastFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    ScrollCastFunctor &operator=(const ScrollCastFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    ScrollItem *pScroll;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCaster;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

}  // namespace

}  // namespace GameScript
