// The inline functions and templates of headers that the original's compiler wrote out for BGSTESFactionBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bsscript/bsscriptconstants.h"
#include "bsscript/bsscripttypetraits.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/aiprocess.h"
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgstesfactionbindings.local.h"
#include "shared/misc/lipsynchanimdb.h"
#include "shared/tesforms/character/tesfaction.h"

template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::SendPlayerToJailFunctor *);
template GameScript::ConcreteDelayFunctorFactory<GameScript::SendPlayerToJailFunctor, 18>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::SendPlayerToJailFunctor, 18>::~ConcreteDelayFunctorFactory();
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::SendPlayerToJailFunctor, 18>::GetFunctorType() const;
template bool BSScript::SelfTraits<TESFaction>::IsValid(TESFaction *&);
template TESFaction * BSScript::SelfTraits<TESFaction>::TypeToPointer(TESFaction *&);
