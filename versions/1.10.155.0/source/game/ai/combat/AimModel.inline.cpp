// The inline functions and templates of headers that the original's compiler wrote out for AimModel.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ActorValue;

#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bscoremath.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bshavok/bhkconvert.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bspathfinding/movementdefines.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "game/ai/aiprocess.h"
#include "shared/ai/actorvalue.h"
#include "shared/misc/lipsynchanimdb.h"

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
