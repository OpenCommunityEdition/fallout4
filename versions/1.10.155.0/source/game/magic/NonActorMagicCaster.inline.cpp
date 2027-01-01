// The inline functions and templates of headers that the original's compiler wrote out for NonActorMagicCaster.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/magic/nonactormagiccaster.h"

template BSTSingletonSDM<NonActorMagicCaster::Manager, ::BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager, BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>>>::BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>::BSTSingletonSDMOpStaticBuffer();
template BSTSingletonSDM<NonActorMagicCaster::Manager, ::BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM();
template BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager, BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>>>::~BSTSingletonSDMBase();
template BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>::~BSTSingletonSDMOpStaticBuffer();
template NonActorMagicCaster::Manager & BSTSingletonSDM<NonActorMagicCaster::Manager, ::BSTSingletonSDMOpStaticBuffer>::QInstance();
template NonActorMagicCaster::Manager & BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager, BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>>>::QInstance();
template NonActorMagicCaster::Manager *& BSTSingletonSDMBase<BSTSDMTraits<NonActorMagicCaster::Manager, BSTSingletonSDMOpStaticBuffer<NonActorMagicCaster::Manager>>>::QInstancePtr();
