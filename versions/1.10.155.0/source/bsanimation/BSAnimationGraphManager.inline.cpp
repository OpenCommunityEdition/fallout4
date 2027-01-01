// The inline functions and templates of headers that the original's compiler wrote out for BSAnimationGraphManager.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSActiveGraphIfInactiveEvent;
class __declspec(dllexport) BShkbAnimationGraph;
class __declspec(dllexport) BSAnimationGraphChannel;
class __declspec(dllexport) IPostAnimationChannelUpdateFunctor;
class __declspec(dllexport) BSAnimationGraphLoadScrapper;

#include <new>
#include "bsanimation/bsanimationgraph.h"
#include "bsanimation/bsanimationgraphchannel.h"
#include "bsanimation/bsanimationgraphevent.h"
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bsanimationupdatedata.h"
#include "bsanimation/bshkbanimationgraph.h"
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bststatichashmap.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstfactory.h"
#include "bssystem/bstpointerandflags.h"
#include "bssystem/bstsmartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount> &);
template unsigned int BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::Add<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, bool>(BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, bool);
template void AllocateSufficient<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator> &, unsigned int);
template void AllocateSufficient<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>(BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator> &, unsigned int);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<BSTTuple<BSFixedString, BSFixedString> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, BSFixedString> const &);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::ConstructItems<BSTTuple<BSFixedString, BSFixedString> const &>(unsigned int, unsigned int, BSTTuple<BSFixedString, BSFixedString> const &);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::ConstructItems<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::ConstructItems<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &>(unsigned int, unsigned int, BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &);
template void BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::ConstructItems<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, bool>(unsigned int, unsigned int, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, bool);
template unsigned int Find<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, bool (BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &), BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSFixedString const &, unsigned int, bool (&)(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &));
template unsigned int Find<BSAnimationGraphManager::DependentManagerSmartPtr, ArrayEqualFunctor<BSAnimationGraphManager::DependentManagerSmartPtr, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>>, BSTArrayHeapAllocator, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const &, unsigned int, ArrayEqualFunctor<BSAnimationGraphManager::DependentManagerSmartPtr, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>> const &);
template unsigned int Find<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>>(BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator> const &, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSAnimationGraphLoadScrapper const *>(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, BSAnimationGraphLoadScrapper const *&) const;
template bool IsInArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, bool (BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &), BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSFixedString const &, bool (&)(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &));
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (BSFixedString const &, BSAnimationGraphLoadScrapper const *const &)>(void (&)(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &), bool);
template bool IAnimationStreamRead::Read<BSFixedString>(BSFixedString &);
template unsigned int ReverseFind<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, bool (BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &), BSTArrayHeapAllocator, BSFixedString>(BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> const &, BSFixedString const &, bool (&)(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSFixedString const &));
template bool IAnimationStreamWrite::Write<BSFixedString>(BSFixedString const &);
template BSScrapArray<BSTTuple<BSFixedString, BSFixedString>>::BSScrapArray(unsigned int);
template BSScrapArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>>::BSScrapArray(unsigned int, unsigned int);
template BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::BSTArray(unsigned int, unsigned int);
template BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::BSTArray();
template BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *>::BSTArrayConstIterator(BSTEventSink<BSActiveGraphIfInactiveEvent> *const *);
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *>::BSTArrayIterator(BSTEventSink<BSActiveGraphIfInactiveEvent> **);
template BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>>>::BSTHashMapBase();
template BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>::BSTPointerAndFlags(BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTScatterTable<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTSmallArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, 1>::BSTSmallArray();
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTStaticHashMap<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTTuple<BSFixedString, BSFixedString>::BSTTuple(BSTTuple<BSFixedString, BSFixedString> const &);
template BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, BSAnimationGraphLoadScrapper const *>::ScatterTableType();
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> *, BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::~BSTArray();
template BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::~BSTArray();
template BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *>::~BSTArrayConstIterator();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *>::~BSTArrayIterator();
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
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template bool BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTArrayConstIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *>::operator!=(BSTArrayConstIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *> const &) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> & BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> & BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const & BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSAnimationGraphManager::DependentManagerSmartPtr & BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSAnimationGraphManager::DependentManagerSmartPtr const & BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BSAnimationGraphManager * BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>::operator->() const;
template BSAnimationGraphChannel * BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const & BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTEventSink<BSActiveGraphIfInactiveEvent> *& BSTArrayIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *>::operator*() const;
template BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> & BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *> & BSTArrayIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *>::operator++();
template BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template bool ArrayEqualFunctor<BSAnimationGraphManager::DependentManagerSmartPtr, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>>::operator()(BSAnimationGraphManager::DependentManagerSmartPtr const &, BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount> const &) const;
template BSAnimationGraphChannel * BSTSmartPointerIntrusiveRefCount<BSAnimationGraphChannel>::Acquire(BSAnimationGraphChannel *);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::Add(BSTTuple<BSFixedString, BSFixedString> const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::Add(BSTTuple<BSFixedString, BSFixedString> const &);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::Add(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Add(BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::Add(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const &);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::AddUninitialized();
template unsigned int BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::AddUninitialized();
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::Clear(bool);
template void BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::ConstructDefaultItems(unsigned int, unsigned int);
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>, 8>::Deallocate(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::End() const;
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
template void BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(BSFixedString const &, BSAnimationGraphLoadScrapper const *const &);
template void BSTEventSource<BSActiveGraphIfInactiveEvent>::Notify(BSActiveGraphIfInactiveEvent const &);
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const * BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::QAllocSize() const;
template unsigned int BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::QAllocSize() const;
template struct Emit<bool (BSAnimationGraphManager::DependentManagerSmartPtr::*)() const, &BSAnimationGraphManager::DependentManagerSmartPtr::QChannelsLinked>;
template bool BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>::QFlag(unsigned int) const;
template BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, BSAnimationGraphLoadScrapper, 2, ::BSTSingletonImplicit>>::QInstance();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, BSAnimationGraphLoadScrapper const *, 2, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSAnimationGraphLoadScrapper const *const & BSTScatterTableDefaultKVStorage<BSFixedString, BSAnimationGraphLoadScrapper const *>::QValue() const;
template BSAnimationGraphLoadScrapper const *const & BSTScatterTableEntry<BSFixedString, BSAnimationGraphLoadScrapper const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template void BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::SetAllocSize(unsigned int);
template void BSTPointerAndFlags<BSTSmartPointer<BSAnimationGraphManager, ::BSTSmartPointerIntrusiveRefCount>, 1>::SetFlag(unsigned int, bool);
template bool BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::SetSize(unsigned int);
template BSTArrayIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *> BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::begin() const;
template BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::begin() const;
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::begin() const;
template BSTArrayIterator<BSTEventSink<BSActiveGraphIfInactiveEvent> *> BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent> *, BSTArrayHeapAllocator>::end();
template BSTArrayIterator<BSTTuple<BSFixedString, BSFixedString>> BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>::end() const;
template BSTArrayIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::end() const;
template BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32>::end() const;

#ifdef BETAVERSION
template BSTArrayConstIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayConstIterator(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> const *);
template BSTArrayIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>>::BSTArrayIterator(BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> *);
template BSTArrayConstIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayConstIterator();
template BSTArrayIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>>::~BSTArrayIterator();
template bool BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::operator==(BSAnimationGraphChannel const *) const;
template bool BSTArrayConstIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>>::operator!=(BSTArrayConstIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>> const &) const;
template bool BSTSmartPointer<BSAnimationGraphChannel, ::BSTSmartPointerIntrusiveRefCount>::operator!=(BSAnimationGraphChannel const *) const;
template BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount> & BSTArrayIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>>::operator*() const;
template BSTArrayIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>> & BSTArrayIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>>::operator++();
template BSTArrayIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::begin();
template BSTArrayIterator<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>> BSTArray<BSTSmartPointer<BShkbAnimationGraph, ::BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<8>>::end();
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> & a0, bool a1) { ::new (p) BSAnimationGraphManager::DependentManagerSmartPtr(a0, a1); }
#pragma inline_depth()
