// The inline functions and templates of headers that the original's compiler wrote out for BSScriptCompiledScriptLoader.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSScript { class __declspec(dllexport) CompiledScriptLoader; }

#include "bscore/bstbtree.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstscraphashmap.h"
#include "bscore/bstscrapset.h"
#include "bsscript/bsscriptcompiledscriptloader.h"
#include "bsscript/bsscriptifunction.h"
#include "bsscript/bsscriptistore.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

template void BSSwap<BSScript::IFunction::FunctionType>(BSScript::IFunction::FunctionType &, BSScript::IFunction::FunctionType &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Search<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::Node const *, BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &);
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::SearchAtRoot<BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor>(BSFixedString const &, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor &) const;
template BSScript::IFunction::FunctionType && std::move<BSScript::IFunction::FunctionType &>(BSScript::IFunction::FunctionType &);
template BSTBTree<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTree(unsigned int);
template BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::BSTBTreePolicy(unsigned int);
template BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>::BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>();
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::BSTHashMapBase(unsigned int);
template BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>>>::BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTDefaultScrapScatterTable<BSFixedString, BSFixedString>>>();
template BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultKVStorage<BSFixedString, unsigned char>::BSTScatterTableDefaultKVStorage(BSFixedString const &, unsigned char const &);
template BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSFixedString, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScrapHashMap<BSFixedString, BSFixedString>::BSTScrapHashMap<BSFixedString, BSFixedString>();
template BSTScrapSet<BSFixedString>::BSTScrapSet(unsigned int);
template BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSScript::IStore *);
template BSTScatterTableDefaultKVStorage<BSFixedString, unsigned char>::~BSTScatterTableDefaultKVStorage<BSFixedString, unsigned char>();
template BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount> const & BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount>::operator=(BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount> const &);
template bool BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount>::operator!() const;
template BSScript::IStore * BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount>::operator->() const;
template BSScript::IStore & BSTSmartPointer<BSScript::IStore, BSTSmartPointerIntrusiveRefCount>::operator*() const;
template void BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::NoOpFunctor::operator()(BSFixedString const &);
template BSScript::IStore * BSTSmartPointerIntrusiveRefCount<BSScript::IStore>::Acquire(BSScript::IStore *);
template BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> * BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *, BSFixedString const &, unsigned char const &);
template void BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *) const;
template bool BSTScrapSet<BSFixedString>::GetIsElement(BSFixedString const &) const;
template BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *, unsigned int);
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, BSFixedString, BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>>>::QContainsKey(BSFixedString const &) const;
template bool BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(BSFixedString const &) const;
template void BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, unsigned char, BSTDefaultScrapScatterTable<BSFixedString, unsigned char>>>::SetAt(BSFixedString const &, unsigned char const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(BSFixedString const &, unsigned char const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<BSFixedString, unsigned char>::SetValue(unsigned char const &);
template void BSTScatterTableEntry<BSFixedString, unsigned char, BSTScatterTableDefaultKVStorage>::SetValue(unsigned char const &);
