// The inline functions and templates of headers that the original's compiler wrote out for BGSNamedPackageData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <new>
#include "bscore/bscoreutils.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/ai/bgsnamedpackagedata.h"
#include "shared/ai/ipackagedata.h"
#ifdef BETAVERSION
#include "bssystem/bstsmartpointer.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template void BSSwap<unsigned char>(unsigned char &, unsigned char &);
template void BSTArray<IPackageData *, BSScrapArrayAllocator>::ConstructItems<IPackageData *const &>(unsigned int, unsigned int, IPackageData *const &);
template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructItems<BGSPackageDataNameMap::NameMapData const &>(unsigned int, unsigned int, BGSPackageDataNameMap::NameMapData const &);
template unsigned int Find<BGSPackageDataNameMap::NameMapData, BGSPackageDataNameMap::NameMapData::FindUIDFunctor, BSTArrayHeapAllocator, unsigned char>(BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator> const &, unsigned char const &, unsigned int, BGSPackageDataNameMap::NameMapData::FindUIDFunctor const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAt<IBSTCreator<IPackageData> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<IPackageData> const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::KillTable<void (BSFixedString const &, IBSTCreator<IPackageData> const *const &)>(void (&)(BSFixedString const &, IBSTCreator<IPackageData> const *const &), bool);
template BSScrapArray<IPackageData *>::BSScrapArray(unsigned int);
template BSTArray<IPackageData *, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData>::BSTArrayConstIterator(BGSPackageDataNameMap::NameMapData const *);
template BSTArrayIterator<BGSPackageDataNameMap::NameMapData>::BSTArrayIterator(BGSPackageDataNameMap::NameMapData *);
template BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<BSFixedString, IBSTCreator<IPackageData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IPackageData> const *>>>::BSTHashMapBase();
template BSTScatterTable<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator, 256>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTStaticHashMap<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IPackageData> const *>::ScatterTableType();
template BSTArray<IPackageData *, BSScrapArrayAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSPackageDataNameMap::NameMapData>::~BSTArrayIterator();
template BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTHashMap<BSFixedString, IBSTCreator<IPackageData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IPackageData> const *>>>::~BSTHashMapBase();
template BSTScatterTable<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator, 256>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableBase();
template BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IPackageData> const *>::~BSTScatterTableDefaultKVStorage();
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTStaticHashMap<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IPackageData> const *>::~ScatterTableType();
template bool BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData>::operator!=(BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData> const &) const;
template IPackageData *& BSTArray<IPackageData *, BSScrapArrayAllocator>::operator[](unsigned int);
template BGSPackageDataNameMap::NameMapData & BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::operator[](unsigned int);
template BGSPackageDataNameMap::NameMapData const & BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template BGSPackageDataNameMap::NameMapData const & BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData>::operator*() const;
template BGSPackageDataNameMap::NameMapData & BSTArrayIterator<BGSPackageDataNameMap::NameMapData>::operator*() const;
template BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData> & BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData>::operator++();
template BSTArrayIterator<BGSPackageDataNameMap::NameMapData> & BSTArrayIterator<BGSPackageDataNameMap::NameMapData>::operator++();
template struct Emit<bool (BGSPackageDataNameMap::NameMapData::FindUIDFunctor::*)(const BGSPackageDataNameMap::NameMapData &, unsigned char) const, &BGSPackageDataNameMap::NameMapData::FindUIDFunctor::operator()>;
template unsigned int BSTArray<IPackageData *, BSScrapArrayAllocator>::Add(IPackageData *const &);
template unsigned int BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::Add(BGSPackageDataNameMap::NameMapData const &);
template unsigned int BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::Add();
template unsigned int BSTArray<IPackageData *, BSScrapArrayAllocator>::AddUninitialized();
template unsigned int BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<IPackageData *, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template IPackageData * BSTCreateFactoryManager<BSFixedString, IPackageData, 256>::Create(BSFixedString const &);
template void StaticAllocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>, 256>::Deallocate(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::DestructEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<IPackageData *, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BGSPackageDataNameMap::NameMapData const & BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::GetAt(unsigned int) const;
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<IPackageData> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<IPackageData> const *>>>::GetAt(BSFixedString const &, IBSTCreator<IPackageData> const *&) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::GetAtImpl(BSFixedString const &, IBSTCreator<IPackageData> const *&) const;
template IBSTCreator<IPackageData> const * BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::HashToIndex(unsigned int) const;
template bool BSTArray<IPackageData *, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::NoOpFunctor(BSFixedString const &, IBSTCreator<IPackageData> const *const &);
template BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<BSFixedString, IBSTCreator<IPackageData>, 256, ::BSTSingletonImplicit>>::QInstance();
template BSFixedString const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IPackageData> const *>::QKey() const;
template BSFixedString const & BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<IPackageData> const *, 256, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>>, 256>>::QTerminatorAddr();
template IBSTCreator<IPackageData> const *const & BSTScatterTableDefaultKVStorage<BSFixedString, IBSTCreator<IPackageData> const *>::QValue() const;
template IBSTCreator<IPackageData> const *const & BSTScatterTableEntry<BSFixedString, IBSTCreator<IPackageData> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);
template bool BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template BSTArrayIterator<BGSPackageDataNameMap::NameMapData> BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData> BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BGSPackageDataNameMap::NameMapData> BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BGSPackageDataNameMap::NameMapData> BSTArray<BGSPackageDataNameMap::NameMapData, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template bool BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BGSPackageDataNameMap * BSTSmartPointer<BGSPackageDataNameMap, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSPackageDataNameMap::NameMapData(); }
#pragma inline_depth()
