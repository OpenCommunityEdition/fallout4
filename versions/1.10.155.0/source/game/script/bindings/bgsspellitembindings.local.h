#pragma once
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/script/bgsgamescriptdelayfunctor.h"

class Actor;
class BSStorage;
class SpellItem;
class TESObjectREFR;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace BSScript { class IVirtualMachine; class Variable; }

namespace GameScript {

namespace {

class CastFunctor : public DelayFunctor {
    CastFunctor(const CastFunctor &);
public:
    CastFunctor(SpellItem *, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &, const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > &, BSScript::IVirtualMachine *, unsigned int);
    CastFunctor();
    virtual BSScript::Variable operator()();
    virtual bool IsLatent() const;
protected:
    virtual DelayFunctor::FunctorType GetType() const;
    virtual bool SaveImpl(BSStorage &) const;
    virtual bool LoadImpl(const BSStorage &, unsigned int, bool &);
private:
    CastFunctor &operator=(const CastFunctor &);
public:
    static const DelayFunctor::FunctorType eFunctorTypeC;
private:
    SpellItem *pSpell;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCaster;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hBlameActor;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

}  // namespace

}  // namespace GameScript
