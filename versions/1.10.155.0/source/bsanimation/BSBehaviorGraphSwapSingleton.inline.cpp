// The inline functions and templates of headers that the original's compiler wrote out for BSBehaviorGraphSwapSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IBehaviorGraphSwapSingleton;
class __declspec(dllexport) IBehaviorGraphSymbolSwapSingleton;
class __declspec(dllexport) hkbSymbolIdMap;
struct __declspec(dllexport) SubgraphHandle;

#include "bsanimation/bsbehaviorgraphswapsingleton.h"
#include "bsanimation/bsloadedbehavior.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstsingleton.h"
#include "bscore/bstsmallarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/ibehaviorgraphsymbolswapsingleton.h"
#include "havok/source/behavior/behavior/linker/hkbsymbolidmap.h"
#include "havok/source/behavior/custom/generator/bsbehaviorgraphswap/ibehaviorgraphswapsingleton.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkrefptr.h"

template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Add<int>(int);
template short hkPointerMap<int, short, hkContainerHeapAllocator>::LoadCast<short>(unsigned __int64);
template int hkPointerMap<int, short, hkContainerHeapAllocator>::LoadCast<int>(unsigned __int64);
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::LoadCast<hkArray<int, hkContainerHeapAllocator> *>(unsigned __int64);
template unsigned __int64 hkPointerMap<int, short, hkContainerHeapAllocator>::StoreCast<short>(short);
template unsigned __int64 hkPointerMap<int, short, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::StoreCast<int>(int);
template unsigned __int64 hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::StoreCast<hkArray<int, hkContainerHeapAllocator> *>(hkArray<int, hkContainerHeapAllocator> *);
template int * hkMemoryAllocator::_bufAlloc<int>(int &);
template void hkArray<short, hkContainerHeapAllocator>::append<short>(hkArrayBase<short> const &);
template void hkArrayUtil::constructWithArray<short>(short *, int, short const *, hkTrait::TraitBool<1>);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>();
template BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>();
template BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>();
template hkPointerMap<int, short, hkContainerHeapAllocator>::hkPointerMap<int, short, hkContainerHeapAllocator>();
template hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(unsigned int *, BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page *);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::Iterator(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator const &);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page::Page(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page **&);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>();
template BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::~BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>();
template BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::~BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>();
template hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::~hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>();
template void * hkArrayBase<short>::operator new(unsigned __int64);
template void * hkArrayBase<int>::operator new(unsigned __int64);
template void * hkPointerMap<int, short, hkContainerHeapAllocator>::operator new(unsigned __int64);
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::operator==(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::operator!=(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator const &) const;
template LoadedBehavior const & BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>>::operator[](unsigned int) const;
template hkbSymbolIdMap * hkRefPtr<hkbSymbolIdMap>::operator->() const;
template unsigned int & BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::operator*();
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator & BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator::operator++();
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Add(unsigned int const &);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Begin() const;
template void BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Clear(bool);
template void BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::Destroy(BSBehaviorGraphSwapSingleton *);
template BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Iterator BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::End() const;
template void BSTSingletonSDM<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<BSBehaviorGraphSwapSingleton, BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>>>::KillSDM();
template short hkPointerMapCast<short, unsigned __int64>::LoadCast(unsigned __int64);
template hkArray<int, hkContainerHeapAllocator> * hkPointerMapCast<hkArray<int, hkContainerHeapAllocator> *, unsigned __int64>::LoadCast(unsigned __int64);
template char const * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::PageEnd(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page const *);
template unsigned int const * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::PageEndT(BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Page const *);
template void * BSTSingletonSDMOpStaticBuffer<BSBehaviorGraphSwapSingleton>::QBuffer();
template bool BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::QEmpty() const;
template unsigned int BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::QSize() const;
template void BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage(bool);
template void * BSTObjectArena<unsigned int, BSTObjectArenaScrapAlloc, 32>::Reserve();
template unsigned __int64 hkPointerMapCast<short, unsigned __int64>::StoreCast(short);
template unsigned __int64 hkPointerMapCast<unsigned short, unsigned __int64>::StoreCast(unsigned short);
template unsigned __int64 hkPointerMapCast<hkArray<int, hkContainerHeapAllocator> *, unsigned __int64>::StoreCast(hkArray<int, hkContainerHeapAllocator> *);
template void hkArrayBase<short>::_append(hkMemoryAllocator &, short const *, int);
template hkResult hkArrayBase<short>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<int>::_reserveExactly(hkMemoryAllocator &, int);
template void hkArrayBase<int>::_setDataUnchecked(int *, int, int);
template void hkArray<short, hkContainerHeapAllocator>::append(short const *, int);
template int * hkArrayBase<int>::end();
template Dummy * hkPointerMap<int, short, hkContainerHeapAllocator>::getIterator() const;
template int hkPointerMap<int, short, hkContainerHeapAllocator>::getKey(Dummy *) const;
template Dummy * hkPointerMap<int, short, hkContainerHeapAllocator>::getNext(Dummy *) const;
template short hkPointerMap<int, short, hkContainerHeapAllocator>::getValue(Dummy *) const;
template hkArray<int, hkContainerHeapAllocator> * hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::getWithDefault(int, hkArray<int, hkContainerHeapAllocator> *) const;
template unsigned int hkPointerMap<int, short, hkContainerHeapAllocator>::insert(int, short);
template unsigned int hkPointerMap<int, hkArray<int, hkContainerHeapAllocator> *, hkContainerHeapAllocator>::insert(int, hkArray<int, hkContainerHeapAllocator> *);
template hkBool hkPointerMap<int, short, hkContainerHeapAllocator>::isValid(Dummy *) const;
template hkResult hkArray<int, hkContainerHeapAllocator>::reserveExactly(int);
