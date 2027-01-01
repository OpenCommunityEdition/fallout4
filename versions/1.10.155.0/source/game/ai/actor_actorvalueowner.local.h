#pragma once
#include "bscore/bscoretypes.h"
#include "shared/sharedenums.h"

class ActiveEffect;
class Actor;
class ActorMagicCaster;
class ActorValueInfo;
class ModBaseActorValueFunctor;
class SetBaseActorValueFunctor;
struct Modifiers;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class SetBaseActorValueFunctor {
    SetBaseActorValueFunctor(const SetBaseActorValueFunctor &);
public:
    SetBaseActorValueFunctor(Actor * apOwner, const ActorValueInfo & arInfo, float afNewValue);
    float operator()();
private:
    const SetBaseActorValueFunctor & operator=(const SetBaseActorValueFunctor &);
public:
    Actor * pOwner;  // 0x0
    const ActorValueInfo * pInfo;  // 0x8
    float fNewValue;  // 0x10
};

class ModBaseActorValueFunctor {
    ModBaseActorValueFunctor(const ModBaseActorValueFunctor &);
public:
    ModBaseActorValueFunctor(Actor * apOwner, const ActorValueInfo & arInfo, float afDelta);
    float operator()();
private:
    const ModBaseActorValueFunctor & operator=(const ModBaseActorValueFunctor &);
public:
    Actor * pOwner;  // 0x0
    const ActorValueInfo * pInfo;  // 0x8
    float fDelta;  // 0x10
};

class ModActorValueFunctor {
public:
    ModActorValueFunctor(Modifiers * apModifiers, ACTOR_VALUE_MODIFIER aeModifier, float afNewValue);
    float operator()();
    Modifiers * pModifiers;  // 0x0
    ACTOR_VALUE_MODIFIER eModifier;  // 0x8
    float fNewValue;  // 0xc
};

class InterruptConcentrationSpellsMagicCasterVisitor {
public:
    bool operator()(ActorMagicCaster *);
};

class InterruptWardSpellsMagicCasterVisitor {
public:
    bool operator()(ActorMagicCaster * apCaster);
};

class HoldWardSpellsActiveEffectVisitor {
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
};
