// The inline functions and templates of headers that the original's compiler wrote out for bhkLiquidAction.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) hkLiquidActionCinfo;
class __declspec(dllexport) hkpUnaryAction;
class __declspec(dllexport) hkLiquidAction;
#endif

#ifdef BETAVERSION
#include "bscore/bsthashmap.h"
#include "bscore/bstlist.h"
#include "bscore/bstlistalg.inl"
#include "bscore/bstscattertable.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#endif

#ifdef BETAVERSION
// template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiAVObject *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *&) const;
#endif
#ifndef BETAVERSION
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &)>(void (&)(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &), bool);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &, BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
#endif
#ifndef BETAVERSION
template BSTDefaultScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>::BSTDefaultScatterTable();
#endif
#ifndef BETAVERSION
template BSTHashMap<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTDefaultScatterTable>::BSTHashMap();
#endif
#ifndef BETAVERSION
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, BSTDefaultScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>>>::BSTHashMapBase();
#endif
#ifndef BETAVERSION
template BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::BSTList();
#endif
#ifndef BETAVERSION
template BSTListConstIterator<bhkLiquidAction *>::BSTListConstIterator(BSTListNode<bhkLiquidAction *> *);
#endif
#ifndef BETAVERSION
template BSTListConstIterator<bhkLiquidAction *>::BSTListConstIterator(BSTListConstIterator<bhkLiquidAction *> const &);
#endif
#ifndef BETAVERSION
template BSTListHeapAllocator<bhkLiquidAction *>::BSTListHeapAllocator();
#endif
#ifndef BETAVERSION
template BSTListIterator<bhkLiquidAction *>::BSTListIterator(BSTListNode<bhkLiquidAction *> *);
#endif
#ifndef BETAVERSION
template BSTListIterator<bhkLiquidAction *>::BSTListIterator(BSTListIterator<bhkLiquidAction *> const &);
#endif
#ifndef BETAVERSION
template BSTScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
#endif
#ifndef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
#endif
#ifndef BETAVERSION
template BSTScatterTableDefaultKVStorage<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>::BSTScatterTableDefaultKVStorage(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
#endif
template BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> **);
template BSTDefaultScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>::~BSTDefaultScatterTable();
template BSTHashMap<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, BSTDefaultScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>>>::~BSTHashMapBase();
template BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::~BSTList();
template BSTListConstIterator<bhkLiquidAction *>::~BSTListConstIterator();
template BSTListIterator<bhkLiquidAction *>::~BSTListIterator();
template BSTScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template BSTListConstIterator<bhkLiquidAction *> const & BSTListConstIterator<bhkLiquidAction *>::operator=(BSTListConstIterator<bhkLiquidAction *> const &);
template BSTListIterator<bhkLiquidAction *> const & BSTListIterator<bhkLiquidAction *>::operator=(BSTListIterator<bhkLiquidAction *> const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
template bool BSTListConstIterator<bhkLiquidAction *>::operator==(BSTListConstIterator<bhkLiquidAction *> const &) const;
template bool BSTListConstIterator<bhkLiquidAction *>::operator!=(BSTListConstIterator<bhkLiquidAction *> const &) const;
template bhkLiquidAction *const & BSTListConstIterator<bhkLiquidAction *>::operator*() const;
template bhkLiquidAction *& BSTListIterator<bhkLiquidAction *>::operator*() const;
template BSTListConstIterator<bhkLiquidAction *> & BSTListConstIterator<bhkLiquidAction *>::operator++();
template BSTListIterator<bhkLiquidAction *> & BSTListIterator<bhkLiquidAction *>::operator++();
template bool ListEqualFunctor<bhkLiquidAction *, bhkLiquidAction *>::operator()(bhkLiquidAction *const &, bhkLiquidAction *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &) const;
template void BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::AddFront(BSTListNode<bhkLiquidAction *> *);
template BSTListNode<bhkLiquidAction *> * BSTListHeapAllocator<bhkLiquidAction *>::Allocate();
template BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTListIterator<bhkLiquidAction *> BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::Begin();
template void BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::Clear();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
template void BSTListNode<bhkLiquidAction *>::ConstructT(bhkLiquidAction *const &);
template bool BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::CreateList();
template BSTListNode<bhkLiquidAction *> * BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::CreateNode(bhkLiquidAction *const &);
template void BSTListHeapAllocator<bhkLiquidAction *>::Deallocate(BSTListNode<bhkLiquidAction *> *);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::DestroyList();
template void BSTListNode<bhkLiquidAction *>::DestroyT();
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTListIterator<bhkLiquidAction *> BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::End();
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, BSTDefaultScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>>>::GetAt(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *&) const;
template BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, NiAVObject *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *&) const;
template BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
template bool BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::QEmpty() const;
template NiAVObject *const & BSTScatterTableDefaultKVStorage<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>::QKey() const;
template NiAVObject *const & BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const & BSTScatterTableDefaultKVStorage<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>::QValue() const;
template BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const & BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::Remove(BSTListNode<bhkLiquidAction *> *);
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, BSTDefaultScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>>>::RemoveAt(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *&);
template BSTListIterator<bhkLiquidAction *> BSTList<bhkLiquidAction *, ::BSTListHeapAllocator>::RemoveAt(BSTListIterator<bhkLiquidAction *>);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *&);
template bool BSTHashMapBase<BSTHashMapTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, BSTDefaultScatterTable<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>>>::SetAt(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(NiAVObject *const &, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<NiAVObject *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *>::SetValue(BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
template void BSTScatterTableEntry<NiAVObject *, BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSTList<bhkLiquidAction *, ::BSTListHeapAllocator> *const &);
#endif
