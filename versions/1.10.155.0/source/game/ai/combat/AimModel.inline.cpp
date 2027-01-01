// The inline functions and templates of headers that the original's compiler wrote out for AimModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorValue;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/actorvalue.h"

template unsigned int BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::Add<float, float>(float, float);
template void BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::ConstructItems<float, float>(unsigned int, unsigned int, float, float);
template BSScrapArray<BSTTuple<float, float>>::BSScrapArray(unsigned int);
template BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTTuple<float, float>::BSTTuple(float const &, float const &);
template BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::~BSTArray();
template BSTTuple<float, float> & BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<float, float>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
