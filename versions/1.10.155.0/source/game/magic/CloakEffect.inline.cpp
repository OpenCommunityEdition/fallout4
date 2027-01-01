// The inline functions and templates of headers that the original's compiler wrote out for CloakEffect.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActiveEffect;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/actor.h"
#include "game/magic/activeeffect.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template BSScrapArray<NiPointer<Actor>>::BSScrapArray(unsigned int);
template BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::~BSTArray();
template NiPointer<Actor> & BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::operator[](unsigned int);
template void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<NiPointer<Actor>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
