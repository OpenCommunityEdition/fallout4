// The inline functions and templates of headers that the original's compiler wrote out for BSPortalGraph.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#ifdef BETAVERSION
class __declspec(dllexport) BSCompoundFrustum;
#endif

#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsportalgraph.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template unsigned int BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::Add<BSMultiBoundRoom *>(BSMultiBoundRoom *);
template unsigned int BSCRC32::CRC<void const *>(void const *const &, unsigned int);
template unsigned int BSCRC32::CRC<void const *>(void const *const &, unsigned int, BSIntToType<8>);
template void BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::ClearEach<DoClearVisibilityMap>(DoClearVisibilityMap &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<DoClearVisibilityMap>(DoClearVisibilityMap &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> *, unsigned int, void const *const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::ConstructItems<BSMultiBoundRoom *>(unsigned int, unsigned int, BSMultiBoundRoom *);
template unsigned int Find<NiPointer<BSMultiBoundRoom>, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &, unsigned int, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *> const &);
template unsigned int Find<NiPointer<BSMultiBoundRoom>, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>>, BSTArrayHeapAllocator, NiPointer<BSMultiBoundRoom>>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, NiPointer<BSMultiBoundRoom> const &, unsigned int, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>> const &);
template unsigned int Find<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &, unsigned int);
template unsigned int Find<NiPointer<NiNode>, ArrayEqualFunctor<NiPointer<NiNode>, NiNode *>, BSTArrayHeapAllocator, NiNode *>(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> const &, NiNode *const &, unsigned int, ArrayEqualFunctor<NiPointer<NiNode>, NiNode *> const &);
template unsigned int Find<NiPointer<NiNode>, BSTArrayHeapAllocator, NiNode *>(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> const &, NiNode *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSCompoundFrustum *>(BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> const *, unsigned int, void const *const &, BSCompoundFrustum *&) const;
template bool IsInArray<NiPointer<BSMultiBoundRoom>, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *> const &);
template bool IsInArray<NiPointer<BSMultiBoundRoom>, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>>, BSTArrayHeapAllocator, NiPointer<BSMultiBoundRoom>>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, NiPointer<BSMultiBoundRoom> const &, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>> const &);
template bool IsInArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &);
template bool IsInArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator, NiPointer<BSMultiBoundRoom>>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, NiPointer<BSMultiBoundRoom> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (void const *const &, BSCompoundFrustum *const &)>(void (&)(void const *const &, BSCompoundFrustum *const &), bool);
template NiPointer<BSMultiBoundRoom> && std::move<NiPointer<BSMultiBoundRoom> &>(NiPointer<BSMultiBoundRoom> &);
template BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>>::BSTArrayConstIterator(NiPointer<BSMultiBoundRoom> const *);
template BSTDefaultScatterTable<void const *, BSCompoundFrustum *>::BSTDefaultScatterTable();
template BSTHashMap<void const *, BSCompoundFrustum *, BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>();
template BSTScatterTable<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<void const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BSCompoundFrustum **);
template BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>>::~BSTArrayConstIterator();
template BSTDefaultScatterTable<void const *, BSCompoundFrustum *>::~BSTDefaultScatterTable();
template BSTHashMap<void const *, BSCompoundFrustum *, BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::~BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>();
template BSTScatterTable<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<void const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>();
template bool NiPointer<BSMultiBoundRoom>::operator==(NiPointer<BSMultiBoundRoom> const &) const;
template bool NiPointer<BSMultiBoundRoom>::operator==(BSMultiBoundRoom *) const;
template bool BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>>::operator!=(BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>> const &) const;
template NiPointer<NiNode> const & BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template bool ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>>::operator()(NiPointer<BSMultiBoundRoom> const &, NiPointer<BSMultiBoundRoom> const &) const;
template unsigned int BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::Add(NiPointer<BSMultiBoundRoom> &&);
template unsigned int BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<void const *>::Hash(void const *const &) const;
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> *);
template void const *const & BSTScatterTableDefaultKVStorage<void const *, BSCompoundFrustum *>::QKey() const;
template void const *const & BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSCompoundFrustum *const & BSTScatterTableDefaultKVStorage<void const *, BSCompoundFrustum *>::QValue() const;
template BSCompoundFrustum *const & BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<void const *, BSCompoundFrustum *>::SetValue(BSCompoundFrustum *const &);
template void BSTScatterTableEntry<void const *, BSCompoundFrustum *, BSTScatterTableDefaultKVStorage>::SetValue(BSCompoundFrustum *const &);
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>> BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>> BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>>::BSTArrayIterator(NiPointer<BSMultiBoundRoom> *);
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>>::~BSTArrayIterator();
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>> BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>> BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::end();
#endif
