// The inline functions and templates of headers that the original's compiler wrote out for BSUniqueBehaviorServer.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bsloadedbehavior.h"
#include "bsanimation/bsuniquebehaviorserver.local.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"

template void BSTArray<LoadedBehavior, BSScrapArrayAllocator>::ConstructItems<LoadedBehavior const &>(unsigned int, unsigned int, LoadedBehavior const &);
template BSTSingletonSDM<UniqueBehaviorServerHelper, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<UniqueBehaviorServerHelper, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<UniqueBehaviorServerHelper, BSTSingletonSDMOpStaticBuffer<UniqueBehaviorServerHelper>>>::BSTSingletonSDMBase<BSTSDMTraits<UniqueBehaviorServerHelper, BSTSingletonSDMOpStaticBuffer<UniqueBehaviorServerHelper>>>();
