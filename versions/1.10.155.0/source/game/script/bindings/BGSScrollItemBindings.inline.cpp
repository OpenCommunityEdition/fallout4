// The inline functions and templates of headers that the original's compiler wrote out for BGSScrollItemBindings.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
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
#include "game/script/bgsgamescriptdelayfunctor.h"
#include "game/script/bgsgamescriptutils.h"
#include "game/script/bindings/bgsscrollitembindings.local.h"
#include "shared/magic/scrollitem.h"

template BSTSmartPointer<GameScript::DelayFunctor, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(GameScript::ScrollCastFunctor *);
template GameScript::ConcreteDelayFunctorFactory<GameScript::ScrollCastFunctor, 22>::ConcreteDelayFunctorFactory();
template GameScript::ConcreteDelayFunctorFactory<GameScript::ScrollCastFunctor, 22>::~ConcreteDelayFunctorFactory();
template GameScript::DelayFunctor::FunctorType GameScript::ConcreteDelayFunctorFactory<GameScript::ScrollCastFunctor, 22>::GetFunctorType() const;
template bool BSScript::SelfTraits<ScrollItem>::IsValid(ScrollItem *&);
template ScrollItem * BSScript::SelfTraits<ScrollItem>::TypeToPointer(ScrollItem *&);
