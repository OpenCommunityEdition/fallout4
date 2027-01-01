// The inline functions and templates of headers that the original's compiler wrote out for BGSSceneActionStartScene.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSceneAction;
class __declspec(dllexport) BGSScene;
class __declspec(dllexport) BGSSceneActionStartScene;

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgssceneaction.h"
#include "shared/tesforms/character/bgssceneactionstartscene.h"
#include "shared/tesforms/character/bgsscenephase.h"

template unsigned int BSCRC32::CRC<BGSScene *>(BGSScene *const &, unsigned int);
template unsigned int BSCRC32::CRC<BGSScene *>(BGSScene *const &, unsigned int, BSIntToType<8>);
template void ClearArray<STARTSCENEACTIONDATA, BSTArrayHeapAllocator>(BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator> &, bool);
template void BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::ConstructItems<STARTSCENEACTIONDATA *const &>(unsigned int, unsigned int, STARTSCENEACTIONDATA *const &);
template BSContainer::ForEachResult BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>>(BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA> &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<float>(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene *const &, float &) const;
template BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>::ArrayElementDeleter<STARTSCENEACTIONDATA>();
template BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<STARTSCENEACTIONDATA *>::BSTArrayConstIterator(STARTSCENEACTIONDATA *const *);
template BSTArrayIterator<STARTSCENEACTIONDATA *>::BSTArrayIterator(STARTSCENEACTIONDATA **);
template BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::~BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>();
template BSTArrayConstIterator<STARTSCENEACTIONDATA *>::~BSTArrayConstIterator<STARTSCENEACTIONDATA *>();
template BSTArrayIterator<STARTSCENEACTIONDATA *>::~BSTArrayIterator<STARTSCENEACTIONDATA *>();
template bool BSTArrayConstIterator<STARTSCENEACTIONDATA *>::operator!=(BSTArrayConstIterator<STARTSCENEACTIONDATA *> const &) const;
template STARTSCENEACTIONDATA *& BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSScenePhase *const & BSTArray<BGSScenePhase *, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template STARTSCENEACTIONDATA *& BSTArrayIterator<STARTSCENEACTIONDATA *>::operator*() const;
template BSTArrayIterator<STARTSCENEACTIONDATA *> & BSTArrayIterator<STARTSCENEACTIONDATA *>::operator++();
template BSContainer::ForEachResult BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>::operator()(STARTSCENEACTIONDATA *);
template unsigned int BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::Add(STARTSCENEACTIONDATA *const &);
template unsigned int BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BGSScene *, float, BSTDefaultScatterTable<BGSScene *, float>>>::GetAt(BGSScene *const &, float &) const;
template BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> const *, unsigned int, BGSScene *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BGSScene *const &, float &) const;
template unsigned int BSTScatterTableDefaultHashPolicy<BGSScene *>::Hash(BGSScene *const &) const;
template BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSScene *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template BGSScene *const & BSTScatterTableDefaultKVStorage<BGSScene *, float>::QKey() const;
template BGSScene *const & BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>::QKey() const;
template float const & BSTScatterTableDefaultKVStorage<BGSScene *, float>::QValue() const;
template float const & BSTScatterTableEntry<BGSScene *, float, BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArrayIterator<STARTSCENEACTIONDATA *> BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<STARTSCENEACTIONDATA *> BSTArray<STARTSCENEACTIONDATA *, BSTArrayHeapAllocator>::end();
