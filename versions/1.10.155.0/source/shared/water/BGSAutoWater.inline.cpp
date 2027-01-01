// The inline functions and templates of headers that the original's compiler wrote out for BGSAutoWater.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bsmultiboundaabb.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/water/bgsautowater.h"

template unsigned int BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::Add<BSMultiBoundAABB *>(BSMultiBoundAABB *);
template void BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::ConstructItems<BSMultiBoundAABB *>(unsigned int, unsigned int, BSMultiBoundAABB *);
template BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>();
template BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>();
template BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::BSTSingletonSDMOpStaticBuffer<BGSAutoWater>();
template NiPointer<BSMultiBoundAABB>::NiPointer(BSMultiBoundAABB *);
template BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>();
template BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BGSAutoWater, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>::~BSTSingletonSDMBase<BSTSDMTraits<BGSAutoWater, BSTSingletonSDMOpStaticBuffer<BGSAutoWater>>>();
template BSTSingletonSDMOpStaticBuffer<BGSAutoWater>::~BSTSingletonSDMOpStaticBuffer<BGSAutoWater>();
template NiPointer<BSMultiBoundAABB>::~NiPointer<BSMultiBoundAABB>();
template BSMultiBoundAABB * NiPointer<BSMultiBoundAABB>::Acquire(BSMultiBoundAABB *);
template unsigned int BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void NiPointer<BSMultiBoundAABB>::Release(BSMultiBoundAABB *);
