// The inline functions and templates of headers that the original's compiler wrote out for ExtraInitActions.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) ExtraInitActions;
class __declspec(dllexport) InitActionI;
class __declspec(dllexport) ExtraDataList;

#include <memory>
#include <xmemory0>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extrainitactions.h"
#include "shared/tesforms/world/tesobjectrefr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::GetAt<IBSTCreator<InitActionI> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<InitActionI> const *&) const;
template void BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::KillTable<void (unsigned int const &, IBSTCreator<InitActionI> const *const &)>(void (&)(unsigned int const &, IBSTCreator<InitActionI> const *const &), bool);
template InitActionI *&& std::_Move<InitActionI *&>(InitActionI *&);
template std::default_delete<InitActionI> && std::_Move<std::default_delete<InitActionI> &>(std::default_delete<InitActionI> &);
template void std::_Swap_adl<InitActionI *>(InitActionI *&, InitActionI *&);
template void std::_Swap_adl<std::default_delete<InitActionI>>(std::default_delete<InitActionI> &, std::default_delete<InitActionI> &);
template InitActionI * std::addressof<InitActionI>(InitActionI &);
template std::default_delete<InitActionI> && std::forward<std::default_delete<InitActionI>>(std::default_delete<InitActionI> &);
template std::unique_ptr<InitActionI, std::default_delete<InitActionI>> && std::move<std::unique_ptr<InitActionI, std::default_delete<InitActionI>> &>(std::unique_ptr<InitActionI, std::default_delete<InitActionI>> &);
template void std::swap<InitActionI *>(InitActionI *&, InitActionI *&);
template void std::swap<std::default_delete<InitActionI>>(std::default_delete<InitActionI> &, std::default_delete<InitActionI> &);
template BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit>::BSTFactoryManager();
template BSTHashMap<unsigned int, IBSTCreator<InitActionI> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<InitActionI> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<InitActionI> const *>>>::BSTHashMapBase();
template BSTScatterTable<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator, 16>::BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::BSTScatterTableBase();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit>>::BSTSingletonImplicit();
template BSTStaticHashMap<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::BSTStaticHashMap();
template BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<InitActionI> const *>::ScatterTableType();
template std::_Unique_ptr_base<InitActionI, std::default_delete<InitActionI>, 1>::_Unique_ptr_base(InitActionI *);
template std::_Unique_ptr_base<InitActionI, std::default_delete<InitActionI>, 1>::_Unique_ptr_base(InitActionI *, std::default_delete<InitActionI>);
template std::default_delete<InitActionI>::default_delete();
template std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::unique_ptr(std::unique_ptr<InitActionI, std::default_delete<InitActionI>> &&);
template std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::unique_ptr(InitActionI *);
template std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::unique_ptr();
template BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit>::~BSTFactoryManager();
template BSTHashMap<unsigned int, IBSTCreator<InitActionI> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType>::~BSTHashMap();
template BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<InitActionI> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<InitActionI> const *>>>::~BSTHashMapBase();
template BSTScatterTable<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, ::BSTScatterTableDefaultHashPolicy, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator, 16>::~BSTScatterTable();
template BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::~BSTScatterTableBase();
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>::~BSTScatterTableEntry();
template BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::~BSTScatterTableKernel();
template BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit>>::~BSTSingletonImplicit();
template BSTStaticHashMap<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::~BSTStaticHashMap();
template BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<InitActionI> const *>::~ScatterTableType();
template std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::~unique_ptr();
template std::unique_ptr<InitActionI, std::default_delete<InitActionI>> & std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::operator=(std::unique_ptr<InitActionI, std::default_delete<InitActionI>> &&);
template std::unique_ptr<InitActionI, std::default_delete<InitActionI>> & std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::operator=(std::nullptr_t);
template InitActionI * std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::operator->() const;
template InitActionI & std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::operator*() const;
template void std::default_delete<InitActionI>::operator()(InitActionI *) const;
template InitActionI * BSTCreateFactoryManager<unsigned int, InitActionI, 16>::Create(unsigned int const &);
template void StaticAllocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>, 16>::Deallocate(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::DestructEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<InitActionI> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<InitActionI> const *>>>::GetAt(unsigned int const &, IBSTCreator<InitActionI> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::GetAtImpl(unsigned int const &, IBSTCreator<InitActionI> const *&) const;
template struct Emit<BSExtraData * (TESObjectREFR::*)(unsigned char) const, &TESObjectREFR::GetExtraData>;
template IBSTCreator<InitActionI> const * BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
template unsigned int BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::HashToIndex(unsigned int) const;
template void BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::NoOpFunctor(unsigned int const &, IBSTCreator<InitActionI> const *const &);
template BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit> & BSTSingletonImplicit<BSTFactoryManager<unsigned int, IBSTCreator<InitActionI>, 16, ::BSTSingletonImplicit>>::QInstance();
template unsigned int const & BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<InitActionI> const *>::QKey() const;
template unsigned int const & BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>::QKey() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage> * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<InitActionI> const *, 16, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>>, 16>>::QTerminatorAddr();
template IBSTCreator<InitActionI> const *const & BSTScatterTableDefaultKVStorage<unsigned int, IBSTCreator<InitActionI> const *>::QValue() const;
template IBSTCreator<InitActionI> const *const & BSTScatterTableEntry<unsigned int, IBSTCreator<InitActionI> const *, ::BSTScatterTableDefaultKVStorage>::QValue() const;
template void std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::_Delete();
template InitActionI * std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::get() const;
template std::default_delete<InitActionI> & std::_Unique_ptr_base<InitActionI, std::default_delete<InitActionI>, 1>::get_deleter();
template InitActionI * std::pointer_traits<InitActionI *>::pointer_to(InitActionI &);
template InitActionI * std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::release();
template void std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::reset(InitActionI *);
template void std::unique_ptr<InitActionI, std::default_delete<InitActionI>>::swap(std::unique_ptr<InitActionI, std::default_delete<InitActionI>> &);
