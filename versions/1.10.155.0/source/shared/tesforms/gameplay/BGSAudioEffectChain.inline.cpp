// The inline functions and templates of headers that the original's compiler wrote out for BGSAudioEffectChain.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSMemStorageScrapAllocator;
class __declspec(dllexport) BSMemStorage;

#include "bsaudio/bsiaudioeffect.h"
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bsmemstorage.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsaudioeffectchain.h"
#include "shared/tesforms/objects/tesobjectdef.h"

template void BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::ConstructItems<BSIAudioEffectParameters *const &>(unsigned int, unsigned int, BSIAudioEffectParameters *const &);
template BSContainer::ForEachResult BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::ForEach<BSIAudioEffectVisitorBase>(BSIAudioEffectVisitorBase const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<IBSTCreator<BSIAudioEffectParameters> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<BSIAudioEffectParameters> const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, IBSTCreator<BSIAudioEffectParameters> const *const &)>(void (&)(unsigned int const &, IBSTCreator<BSIAudioEffectParameters> const *const &), bool);
template BSMemStorageAllocated<BSMemStorageScrapAllocator>::BSMemStorageAllocated(unsigned __int64);
template BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<BSIAudioEffectParameters *>::BSTArrayConstIterator(BSIAudioEffectParameters *const *);
template BSTArrayIterator<BSIAudioEffectParameters *>::BSTArrayIterator(BSIAudioEffectParameters **);
template BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTStaticHashMap<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template ConcreteFormFactory<BGSAudioEffectChain, 149>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>::ConcreteObjectFormFactory(char const *);
template BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *>::ScatterTableType();
template BSMemStorageAllocated<BSMemStorageScrapAllocator>::~BSMemStorageAllocated();
template BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BSIAudioEffectParameters *>::~BSTArrayConstIterator();
template BSTArrayIterator<BSIAudioEffectParameters *>::~BSTArrayIterator();
template BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTHashMap<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTStaticHashMap<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template ConcreteFormFactory<BGSAudioEffectChain, 149>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>::~ConcreteObjectFormFactory();
template BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *>::~ScatterTableType();
template bool BSTArrayConstIterator<BSIAudioEffectParameters *>::operator!=(BSTArrayConstIterator<BSIAudioEffectParameters *> const &) const;
template BSIAudioEffectParameters *const & BSTArrayConstIterator<BSIAudioEffectParameters *>::operator*() const;
template BSIAudioEffectParameters *& BSTArrayIterator<BSIAudioEffectParameters *>::operator*() const;
template BSTArrayConstIterator<BSIAudioEffectParameters *> & BSTArrayConstIterator<BSIAudioEffectParameters *>::operator++();
template BSTArrayIterator<BSIAudioEffectParameters *> & BSTArrayIterator<BSIAudioEffectParameters *>::operator++();
template unsigned int BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::Add(BSIAudioEffectParameters *const &);
template unsigned int BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::Clear(bool);
template BSIAudioEffectParameters * BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>::Create(unsigned int const &);
template void StaticAllocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>, 8>::Deallocate(BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTCreateFactoryManager<unsigned int, BSIAudioEffectParameters, 3>::Destroy(unsigned int const &, BSIAudioEffectParameters const *);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *>>>::GetAt(unsigned int const &, IBSTCreator<BSIAudioEffectParameters> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, IBSTCreator<BSIAudioEffectParameters> const *&) const;
template IBSTCreator<BSIAudioEffectParameters> const * BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template ENUM_FORM_ID ConcreteFormFactory<BGSAudioEffectChain, 149>::GetFormID() const;
template char const * ConcreteFormFactory<BGSAudioEffectChain, 149>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSAudioEffectChain, 149, 117, 8>::GetObjectType() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, IBSTCreator<BSIAudioEffectParameters> const *const &);
template BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<BSIAudioEffectParameters>, 3, ::BSTSingletonImplicit>>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, 3, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template IBSTCreator<BSIAudioEffectParameters> const *const & BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *>::QValue() const;
template IBSTCreator<BSIAudioEffectParameters> const *const & BSTScatterTableEntry<unsigned int, IBSTCreator<BSIAudioEffectParameters> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template BSTArrayIterator<BSIAudioEffectParameters *> BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::begin();
template BSTArrayConstIterator<BSIAudioEffectParameters *> BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::begin() const;
template BSTArrayIterator<BSIAudioEffectParameters *> BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::end();
template BSTArrayConstIterator<BSIAudioEffectParameters *> BSTArray<BSIAudioEffectParameters *, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template TESForm * ConcreteFormFactory<BGSAudioEffectChain, 149>::Create();
#endif
