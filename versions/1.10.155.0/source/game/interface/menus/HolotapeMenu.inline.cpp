// The inline functions and templates of headers that the original's compiler wrote out for HolotapeMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) HolotapeMenu;

#include "bsaudio/bssoundhandle.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "game/interface/menus/holotapemenu.h"

template void BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::ConstructItems<HolotapeSaveData const &>(unsigned int, unsigned int, HolotapeSaveData const &);
template BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>();
template BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::BSTArray<BSSoundHandle, BSTArrayHeapAllocator>();
template BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>();
template BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>();
template BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::~BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>();
template BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::~BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>();
template BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>::~BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>();
template HolotapeSaveData & BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSSoundHandle & BSTArray<BSSoundHandle, BSTArrayHeapAllocator>::operator[](unsigned int);
template unsigned int BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::Add(HolotapeSaveData const &);
template unsigned int BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<HolotapeSaveData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template HolotapeDataManager & BSTSingletonSDM<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer>::QInstance();
template HolotapeDataManager & BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::QInstance();
template HolotapeDataManager *& BSTSingletonSDMBase<BSTSDMTraits<HolotapeDataManager, BSTSingletonSDMOpStaticBuffer<HolotapeDataManager>>>::QInstancePtr();
