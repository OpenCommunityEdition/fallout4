// The inline functions and templates of headers that the original's compiler wrote out for BarterMenu.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) InventoryUpdateData;
namespace Scaleform { class __declspec(dllexport) Memory; }
class __declspec(dllexport) TESDataHandler;
namespace Scaleform { namespace GFx { class __declspec(dllexport) Value; } }
class __declspec(dllexport) BGSInventoryItem;
class __declspec(dllexport) IMenu;
class __declspec(dllexport) UIMessage;

#include <memory>
#include <xmemory0>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "bsmenu/bsmenuenums.h"
#include "bsmenu/components/bsgfxshaderfxtarget.h"
#include "bsmenu/imenu.h"
#include "bsmenu/ui.h"
#include "bsmenu/uimessage.h"
#include "bsmenu/uimessagequeue.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/uimessagedata.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/misc/bgsinventoryinterface.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/tesforms/objects/tesobject.h"

template void UIMessageQueue::AddMessage<InventoryUpdateData>(BSFixedString const &, UI_MESSAGE_TYPE, std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> &);
template unsigned int BSCRC32::CRC<InventoryInterface::Handle>(InventoryInterface::Handle const &, unsigned int);
template unsigned int BSCRC32::CRC<InventoryInterface::Handle>(InventoryInterface::Handle const &, unsigned int, BSIntToType<4>);
template void BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::ConstructItems<TESBoundObject const *const &>(unsigned int, unsigned int, TESBoundObject const *const &);
template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<int>(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, int &) const;
template bool IsInSortedArray<TESBoundObject const *, BSTArrayHeapAllocator>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> const &, TESBoundObject const *const &);
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::KillTable<void (unsigned int const &, int const &)>(void (&)(unsigned int const &, int const &), bool);
template unsigned int SortedInsert<TESBoundObject const *, BSTArrayHeapAllocator>(BSTArray<TESBoundObject const *, BSTArrayHeapAllocator> &, TESBoundObject const *const &);
template BSGFxShaderFXTarget * std::addressof<BSGFxShaderFXTarget>(BSGFxShaderFXTarget &);
template InventoryUpdateData * std::addressof<InventoryUpdateData>(InventoryUpdateData &);
template std::default_delete<InventoryUpdateData> && std::forward<std::default_delete<InventoryUpdateData>>(std::default_delete<InventoryUpdateData> &);
template std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> && std::move<std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> &>(std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>> &);
template BSTDefaultScatterTable<unsigned int, int>::BSTDefaultScatterTable<unsigned int, int>();
template BSTHashMap<unsigned int, int, BSTDefaultScatterTable>::BSTHashMap<unsigned int, int, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>::BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>();
template BSTScatterTable<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::BSTScatterTable<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const>::BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const>();
template BSTScatterTableDefaultKVStorage<unsigned int, int>::BSTScatterTableDefaultKVStorage(unsigned int const &, int const &);
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>::BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template std::_Unique_ptr_base<InventoryUpdateData, std::default_delete<InventoryUpdateData>, 1>::_Unique_ptr_base(InventoryUpdateData *);
template std::default_delete<InventoryUpdateData>::default_delete<InventoryUpdateData>();
template std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>::unique_ptr(InventoryUpdateData *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> const *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::ConstIterator(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::Iterator(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> const *);
template BSTDefaultScatterTable<unsigned int, int>::~BSTDefaultScatterTable<unsigned int, int>();
template BSTHashMap<unsigned int, int, BSTDefaultScatterTable>::~BSTHashMap<unsigned int, int, BSTDefaultScatterTable>();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>::~BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>();
template BSTScatterTable<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>::~BSTScatterTable<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const>::~BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const>();
template BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>();
template BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>::~BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::~BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>();
template std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>::~unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::~ConstIterator();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::~Iterator();
template void * Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::operator new(unsigned __int64);
template void Scaleform::RefCountBaseStatImpl<Scaleform::RefCountImpl, 2>::operator delete(void *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator!=(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const &) const;
template BSGFxShaderFXTarget * std::unique_ptr<BSGFxShaderFXTarget, std::default_delete<BSGFxShaderFXTarget>>::operator->() const;
template InventoryUpdateData * std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>::operator->() const;
template InventoryUpdateData & std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>::operator*() const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator::operator++();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const & BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator::operator++();
template void std::default_delete<InventoryUpdateData>::operator()(InventoryUpdateData *) const;
template BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::BeginImpl() const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstructEntry(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *, unsigned int const &, int const &);
template UI * BSTSingletonSDMOpStaticBuffer<UI>::Create();
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::DestructEntry(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::ConstIterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::EndImpl() const;
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>::GetAt(unsigned int const &, int &) const;
template BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, int &) const;
template BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetNewEntry(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *);
template BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::GetOccupied(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *, BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> const *);
template unsigned int BSTScatterTableDefaultHashPolicy<InventoryInterface::Handle const>::Hash(InventoryInterface::Handle const &) const;
template BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *, unsigned int);
template BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::HashToIndex(unsigned int) const;
template void BSTSingletonSDM<UI, BSTSingletonSDMOpStaticBuffer>::InitSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<UI, BSTSingletonSDMOpStaticBuffer<UI>>>::InitSDM();
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::InitializeTable(BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> *);
template bool BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::Insert(unsigned int, TESBoundObject const *const &);
template bool BSTArray<TESBoundObject const *, BSTArrayHeapAllocator>::InsertUninitialized(unsigned int);
template void BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::MoveItems(unsigned int, unsigned int, unsigned int);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::NoOpFunctor(unsigned int const &, int const &);
template void * BSTSingletonSDMOpStaticBuffer<UI>::QBuffer();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, int>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>::QKey() const;
template unsigned int BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>::QSize() const;
template unsigned int BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::QSizeImpl() const;
template BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::QTerminatorAddr();
template int const & BSTScatterTableDefaultKVStorage<unsigned int, int>::QValue() const;
template int const & BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>::QValue() const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Rehash();
template void BSTArray<unsigned short, BSTSmallArrayHeapAllocator<8>>::Remove(unsigned int, unsigned int);
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::RemoveAtImpl(BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::Iterator const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, int>::Set(unsigned int const &, int const &);
template void BSTScatterTableDefaultKVStorage<unsigned int, int>::Set(BSTScatterTableDefaultKVStorage<unsigned int, int> const &);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, int, BSTDefaultScatterTable<unsigned int, int>>>::SetAt(unsigned int const &, int const &);
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::SetAtImpl(unsigned int const &, int const &);
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>>, 8>>::SetTableCounters(unsigned int);
template void BSTScatterTableDefaultKVStorage<unsigned int, int>::SetValue(int const &);
template void BSTScatterTableEntry<unsigned int, int, BSTScatterTableDefaultKVStorage>::SetValue(int const &);
template void std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>::_Delete();
template std::default_delete<InventoryUpdateData> & std::_Unique_ptr_base<InventoryUpdateData, std::default_delete<InventoryUpdateData>, 1>::get_deleter();
template BSGFxShaderFXTarget * std::pointer_traits<BSGFxShaderFXTarget *>::pointer_to(BSGFxShaderFXTarget &);
template InventoryUpdateData * std::pointer_traits<InventoryUpdateData *>::pointer_to(InventoryUpdateData &);
template InventoryUpdateData * std::unique_ptr<InventoryUpdateData, std::default_delete<InventoryUpdateData>>::release();
