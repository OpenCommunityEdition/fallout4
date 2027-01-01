// The inline functions and templates of headers that the original's compiler wrote out for BSPortalGraph.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BSPortalGraphEntry;
#ifdef BETAVERSION
class __declspec(dllexport) BSCompoundFrustum;
class __declspec(dllexport) BSPortal;
#endif

#include "bscore/bscoretypes.h"
#include "bscore/bscrc32.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmain/bscompoundfrustum.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsportalgraph.h"
#include "bsmain/bsportalgraph.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "bsmain/bsportal.h"
#endif

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template unsigned int BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::Add<BSMultiBoundRoom *>(BSMultiBoundRoom *);
template unsigned int BSCRC32::CRC<void const *>(void const *const &, unsigned int);
template unsigned int BSCRC32::CRC<void const *>(void const *const &, unsigned int, BSIntToType<8>);
template void BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::ClearEach<DoClearVisibilityMap>(DoClearVisibilityMap &, bool);
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ClearEachImpl<DoClearVisibilityMap>(DoClearVisibilityMap &, bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConditionalRemoveAt<BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor>(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, void const *const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor &);
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::ConstructItems<BSMultiBoundRoom *>(unsigned int, unsigned int, BSMultiBoundRoom *);
template unsigned int Find<NiPointer<BSMultiBoundRoom>, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &, unsigned int, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *> const &);
template unsigned int Find<NiPointer<BSMultiBoundRoom>, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>>, BSTArrayHeapAllocator, NiPointer<BSMultiBoundRoom>>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, NiPointer<BSMultiBoundRoom> const &, unsigned int, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>> const &);
template unsigned int Find<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &, unsigned int);
template unsigned int Find<NiPointer<NiNode>, ArrayEqualFunctor<NiPointer<NiNode>, NiNode *>, BSTArrayHeapAllocator, NiNode *>(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> const &, NiNode *const &, unsigned int, ArrayEqualFunctor<NiPointer<NiNode>, NiNode *> const &);
template unsigned int Find<NiPointer<NiNode>, BSTArrayHeapAllocator, NiNode *>(BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator> const &, NiNode *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<BSCompoundFrustum *>(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, void const *const &, BSCompoundFrustum *&) const;
template bool IsInArray<NiPointer<BSMultiBoundRoom>, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *> const &);
template bool IsInArray<NiPointer<BSMultiBoundRoom>, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>>, BSTArrayHeapAllocator, NiPointer<BSMultiBoundRoom>>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, NiPointer<BSMultiBoundRoom> const &, ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>> const &);
template bool IsInArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator, BSMultiBoundRoom *>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, BSMultiBoundRoom *const &);
template bool IsInArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator, NiPointer<BSMultiBoundRoom>>(BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> const &, NiPointer<BSMultiBoundRoom> const &);
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (void const *const &, BSCompoundFrustum *const &)>(void (&)(void const *const &, BSCompoundFrustum *const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, void const *const &, BSCompoundFrustum *const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(void const *const &, BSCompoundFrustum *const &, BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template NiPointer<BSMultiBoundRoom> && std::move<NiPointer<BSMultiBoundRoom> &>(NiPointer<BSMultiBoundRoom> &);
template BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::BSTArray();
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>>::BSTArrayConstIterator(NiPointer<BSMultiBoundRoom> const *);
template BSTDefaultScatterTable<void const *, BSCompoundFrustum *>::BSTDefaultScatterTable();
template BSTHashMap<void const *, BSCompoundFrustum *, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::BSTHashMapBase();
template BSTScatterTable<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<void const *>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<void const *, BSCompoundFrustum *>::BSTScatterTableDefaultKVStorage(void const *const &, BSCompoundFrustum *const &);
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *, void const *const &, BSCompoundFrustum *const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::AlwaysMatchExtractValueFunctor(BSCompoundFrustum **);
template BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>>::~BSTArrayConstIterator();
template BSTDefaultScatterTable<void const *, BSCompoundFrustum *>::~BSTDefaultScatterTable();
template BSTHashMap<void const *, BSCompoundFrustum *, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::~BSTHashMapBase();
template BSTScatterTable<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<void const *>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(BSCompoundFrustum *const &);
template bool NiPointer<BSMultiBoundRoom>::operator==(NiPointer<BSMultiBoundRoom> const &) const;
template bool NiPointer<BSMultiBoundRoom>::operator==(BSMultiBoundRoom *) const;
template bool BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>>::operator!=(BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>> const &) const;
template NiPointer<NiNode> const & BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::operator[](unsigned int) const;
template NiPointer<BSMultiBoundRoom> const & BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>>::operator*() const;
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>> & BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>>::operator++();
template bool ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, BSMultiBoundRoom *>::operator()(NiPointer<BSMultiBoundRoom> const &, BSMultiBoundRoom *const &) const;
template bool ArrayEqualFunctor<NiPointer<BSMultiBoundRoom>, NiPointer<BSMultiBoundRoom>>::operator()(NiPointer<BSMultiBoundRoom> const &, NiPointer<BSMultiBoundRoom> const &) const;
template bool ArrayEqualFunctor<NiPointer<NiNode>, NiNode *>::operator()(NiPointer<NiNode> const &, NiNode *const &) const;
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::AlwaysMatchExtractValueFunctor::operator()(void const *const &, BSCompoundFrustum *const &) const;
template unsigned int BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::Add(NiPointer<BSMultiBoundRoom> &&);
template unsigned int BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::AddUninitialized();
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::Clear(bool);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *, void const *const &, BSCompoundFrustum *const &);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::GetAt(void const *const &, BSCompoundFrustum *&) const;
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, void const *const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(void const *const &, BSCompoundFrustum *&) const;
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *);
template unsigned int BSTScatterTableDefaultHashPolicy<void const *>::Hash(void const *const &) const;
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *);
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(void const *const &, BSCompoundFrustum *const &);
template void const *const & BSTScatterTableDefaultKVStorage<void const *, BSCompoundFrustum *>::QKey() const;
template void const *const & BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template struct Emit<const BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator> & (BSPortalGraphEntry::*)(), &BSPortalGraphEntry::QRoomAccumList>;
template BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template BSCompoundFrustum *const & BSTScatterTableDefaultKVStorage<void const *, BSCompoundFrustum *>::QValue() const;
template BSCompoundFrustum *const & BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template bool BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::RemoveAt(void const *const &, BSCompoundFrustum *&);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAt(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, void const *const &, BSCompoundFrustum *&);
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(void const *const &, BSCompoundFrustum *&);
template void BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template void BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
template bool BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template bool BSTHashMapBase<BSTHashMapTraits<void const *, BSCompoundFrustum *, BSTDefaultScatterTable<void const *, BSCompoundFrustum *>>>::SetAt(void const *const &, BSCompoundFrustum *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt(BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *, unsigned int, BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTScatterTableBase<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(void const *const &, BSCompoundFrustum *const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<void const *>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<void const *, BSCompoundFrustum *>::SetValue(BSCompoundFrustum *const &);
template void BSTScatterTableEntry<void const *, BSCompoundFrustum *, ::BSTScatterTableDefaultKVStorage>::SetValue(BSCompoundFrustum *const &);
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>> BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::begin() const;
template BSTArrayConstIterator<NiPointer<BSMultiBoundRoom>> BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::end() const;

#ifdef BETAVERSION
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>>::BSTArrayIterator(NiPointer<BSMultiBoundRoom> *);
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>>::~BSTArrayIterator();
template NiPointer<BSMultiBoundRoom> & BSTArrayIterator<NiPointer<BSMultiBoundRoom>>::operator*() const;
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>> & BSTArrayIterator<NiPointer<BSMultiBoundRoom>>::operator++();
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>> BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<NiPointer<BSMultiBoundRoom>> BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>::end();
#endif
