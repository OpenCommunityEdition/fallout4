// The inline functions and templates of headers that the original's compiler wrote out for BarterMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include <memory>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/tesforms/objects/tesobject.h"

template std::_Unique_ptr_base<UIMessage, std::default_delete<UIMessage>, 1>::_Unique_ptr_base(InventoryUpdateData *, std::default_delete<InventoryUpdateData>);
template std::default_delete<UIMessage>::default_delete(std::default_delete<InventoryUpdateData> const &, void **);
template std::unique_ptr<UIMessage, std::default_delete<UIMessage>>::unique_ptr(std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> &&, void **);
template void UIMessageQueue::AddMessage<InventoryUpdateData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> &);
template unsigned int BSCRC32::CRC<InventoryInterface::Handle>(InventoryInterface::Handle const &, unsigned int);
template unsigned int BSCRC32::CRC<InventoryInterface::Handle>(InventoryInterface::Handle const &, unsigned int, BSIntToType<4>);
template void BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject const *const &>(unsigned int, unsigned int, TESBoundObject const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<int>(BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, int &) const;
template bool IsInSortedArray<TESBoundObject const *, BSTArrayHeapAllocator>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> const &, TESBoundObject const *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, int const &)>(void (&)(unsigned int const &, int const &), bool);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAt<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int, unsigned int const &, int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl<BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor>(unsigned int const &, int const &, BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor &);
template unsigned int SortedInsert<TESBoundObject const *, BSTArrayHeapAllocator>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> &, TESBoundObject const *const &);
template BSGFxShaderFXTarget * std::addressof<BSGFxShaderFXTarget>(BSGFxShaderFXTarget &);
template InventoryUpdateData * std::addressof<InventoryUpdateData>(InventoryUpdateData &);
template std::default_delete<InventoryUpdateData> && std::forward<std::default_delete<InventoryUpdateData>>(std::default_delete<InventoryUpdateData> &);
template std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> && std::move<std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> &>(std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> &);
template BSTDefaultScatterTable<unsigned int, int>::BSTDefaultScatterTable();
template BSTHashMap<unsigned int, int, ::BSTDefaultScatterTable>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const>::BSTScatterTableDefaultHashPolicy();
template BSTScatterTableDefaultKVStorage<unsigned int, int>::BSTScatterTableDefaultKVStorage(unsigned int const &, int const &);
template BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> *, unsigned int const &, int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel();
template std::_Unique_ptr_base<InventoryUpdateData, std::default_delete<InventoryUpdateData>, 1>::_Unique_ptr_base(InventoryUpdateData *);
template std::default_delete<InventoryUpdateData>::default_delete();
template std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>::unique_ptr(InventoryUpdateData *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> const *);
template BSTDefaultScatterTable<unsigned int, int>::~BSTDefaultScatterTable();
template BSTHashMap<unsigned int, int, ::BSTDefaultScatterTable>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, int, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, ::BSTScatterTableHeapAllocator, 8>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase();
template BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const>::~BSTScatterTableDefaultHashPolicy();
template BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel();
template std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>::~unique_ptr();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::operator new(unsigned __int64);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::operator delete(void *);
template BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> const & BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>::operator=(BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::NoOpPreviousValueFunctor::operator=(int const &);

#ifdef BETAVERSION
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, int, ::BSTScatterTableDefaultKVStorage> const *, unsigned int);
#endif
