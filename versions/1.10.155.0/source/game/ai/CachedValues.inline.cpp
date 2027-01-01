// The inline functions and templates of headers that the original's compiler wrote out for CachedValues.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) CachedValueData;
class __declspec(dllexport) ActorValue;

#include "bscore/bstarray.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/cachedvalues.h"
#include "shared/ai/actorvalue.h"

template BSTArray<CachedValueData, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<CachedValueData, BSTArrayHeapAllocator>::~BSTArray();
template CachedValueData & BSTArray<CachedValueData, BSTArrayHeapAllocator>::operator[](unsigned int);
template CachedValueData const & BSTArray<CachedValueData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template void BSTArray<CachedValueData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<CachedValueData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<CachedValueData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<CachedValueData, BSTArrayHeapAllocator>::SetSize(unsigned int);
