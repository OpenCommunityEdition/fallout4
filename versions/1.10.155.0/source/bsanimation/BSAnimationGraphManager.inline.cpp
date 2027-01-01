// The inline functions and templates of headers that the original's compiler wrote out for BSAnimationGraphManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSAnimationGraphChannel;

#include "bsanimation/bsanimationgraph.h"
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationstream.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstsmartpointer.h"

template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSFixedString, BSFixedString> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, BSFixedString> const &);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BSFixedString, BSFixedString> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, BSFixedString> const &);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSAnimationGraphLoadScrapper const *>(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSAnimationGraphLoadScrapper const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSAnimationGraphLoadScrapper const *const &)>(void (&)(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &), bool);
template bool IAnimationStreamRead::Read<BSFixedString>(BSFixedString &);
template bool IAnimationStreamWrite::Write<BSFixedString>(BSFixedString const &);
template BSScrapArray<BSTTuple<BSFixedString, BSFixedString>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>>>::BSTHashMapBase();
template BSTScatterTable<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTStaticHashMap<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTTuple<BSFixedString, BSFixedString>::BSTTuple(BSTTuple<BSFixedString, BSFixedString> const &);
template BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>::ScatterTableType();
template BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTHashMap<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>>>::~BSTHashMapBase();
template BSTScatterTable<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTStaticHashMap<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>::~ScatterTableType();
template bool BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSAnimationGraphChannel * BSTSmartPointerIntrusiveRefCount<BSAnimationGraphChannel>::Acquire(BSAnimationGraphChannel *);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::Add(BSTTuple<BSFixedString, BSFixedString> const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::Add(BSTTuple<BSFixedString, BSFixedString> const &);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>, 8>::Deallocate(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>>>::GetAt(BSFixedString const &, BSAnimationGraphLoadScrapper const *&) const;
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(BSFixedString const &, BSAnimationGraphLoadScrapper const *&) const;
template BSAnimationGraphLoadScrapper const * BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template bool BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::QAllocSize() const;
template BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>>::QInstance();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSAnimationGraphLoadScrapper const *const & BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::QValue() const;
template BSAnimationGraphLoadScrapper const *const & BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSAnimationGraphChannel const *) const;
template bool BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSAnimationGraphChannel const *) const;
#endif
