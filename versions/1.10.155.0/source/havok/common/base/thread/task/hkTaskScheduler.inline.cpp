// The inline functions and templates of headers that the original's compiler wrote out for hkTaskScheduler.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/localarray/hklocalarray.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/thread/task/hktaskgraph.h"
#include "havok/common/base/thread/task/hktaskscheduler.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/localarray/hklocalarray.h"
#include "havok/source/common/base/thread/task/hktask.h"
#include "havok/source/common/base/thread/task/hktaskgraph.h"
#include "havok/source/common/base/thread/task/hktaskscheduler.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template hkTaskScheduler::TaskInfo * hkMemoryAllocator::_bufAlloc<hkTaskScheduler::TaskInfo>(int &);
template void hkArrayUtil::construct<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::construct<hkTaskScheduler::TaskDepth>(hkTaskScheduler::TaskDepth *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::construct<hkTaskScheduler::TaskInfo>(hkTaskScheduler::TaskInfo *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithCopy<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> *, int, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkTaskScheduler::TaskDepth>(hkTaskScheduler::TaskDepth *, int, hkTrait::TraitBool<0>);
template hkTaskScheduler::TaskDepth * hkAllocateStack<hkTaskScheduler::TaskDepth>(int, char const *);
template void hkDeallocateStack<hkTaskScheduler::TaskDepth>(hkTaskScheduler::TaskDepth *, int);
template void hkAlgorithm::quickSort<hkTaskScheduler::TaskDepth, bool (*)(hkTaskScheduler::TaskDepth const &, hkTaskScheduler::TaskDepth const &)>(hkTaskScheduler::TaskDepth *, int, bool (*)(hkTaskScheduler::TaskDepth const &, hkTaskScheduler::TaskDepth const &));
template void hkAlgorithm::quickSortRecursive<hkTaskScheduler::TaskDepth, bool (*)(hkTaskScheduler::TaskDepth const &, hkTaskScheduler::TaskDepth const &)>(hkTaskScheduler::TaskDepth *, int, int, bool (*)(hkTaskScheduler::TaskDepth const &, hkTaskScheduler::TaskDepth const &));
template hkArray<hkTaskScheduler::TaskDepth, hkContainerHeapAllocator>::hkArray();
template hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator>::hkArray(int);
template hkArrayBase<hkTaskScheduler::TaskDepth>::hkArrayBase();
template hkLocalArray<hkTaskScheduler::TaskDepth>::hkLocalArray(int);
template hkArray<hkTaskScheduler::TaskDepth, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkTaskScheduler::TaskDepth>::~hkArrayBase();
template hkLocalArray<hkTaskScheduler::TaskDepth>::~hkLocalArray();
template hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> & hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::operator[](int);
template hkTaskGraph::Dependency const & hkArrayBase<hkTaskGraph::Dependency>::operator[](int) const;
template hkTaskScheduler::TaskDepth & hkArrayBase<hkTaskScheduler::TaskDepth>::operator[](int);
template hkTaskScheduler::TaskInfo & hkArrayBase<hkTaskScheduler::TaskInfo>::operator[](int);
template struct EmitConversion<hkRefPtr<hkTask>, hkTask *>;
template void hkArrayBase<hkTaskScheduler::TaskDepth>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_pushBack(hkMemoryAllocator &, hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &);
template hkResult hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkTaskScheduler::TaskDepth>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkTaskScheduler::TaskInfo>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkTaskScheduler::TaskInfo>::_setDataUnchecked(hkTaskScheduler::TaskInfo *, int, int);
template void hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkTaskScheduler::TaskDepth>::_setSize(hkMemoryAllocator &, int);
template void hkArrayBase<hkTaskScheduler::TaskInfo>::_setSize(hkMemoryAllocator &, int);
template hkTaskScheduler::TaskDepth * hkArrayBase<hkTaskScheduler::TaskDepth>::begin();
template void hkArrayBase<hkTaskScheduler::TaskDepth>::clear();
template void hkArray<hkTaskScheduler::TaskDepth, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkTaskScheduler::TaskDepth>::getCapacity() const;
template struct Emit<const hkArray<hkTaskGraph::Dependency, hkContainerHeapAllocator> & (hkTaskGraph::*)() const, &hkTaskGraph::getDependencies>;
template int hkArrayBase<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>>::getSize() const;
template int hkArrayBase<hkTaskGraph::Dependency>::getSize() const;
template int hkArrayBase<hkTaskScheduler::TaskDepth>::getSize() const;
template int hkArrayBase<hkTaskScheduler::TaskInfo>::getSize() const;
template struct Emit<bool (*)(const hkTaskScheduler::TaskDepth &, const hkTaskScheduler::TaskDepth &), &hkTaskScheduler::TaskDepth::lessBreadthFirst>;
template struct Emit<bool (*)(const hkTaskScheduler::TaskDepth &, const hkTaskScheduler::TaskDepth &), &hkTaskScheduler::TaskDepth::lessDepthFirst>;
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::pushBack(hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> const &);
template hkResult hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::reserve(int);
template struct Emit<void (hkTaskScheduler::TaskInfo::*)(const hkTaskGraph::TaskInfo &), &hkTaskScheduler::TaskInfo::set>;
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkTaskScheduler::TaskDepth, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator>::setSize(int);
template void hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator>::swap(hkArray<hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant>, hkContainerHeapAllocator> &);
template void hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator>::swap(hkArray<hkTaskScheduler::TaskInfo, hkContainerHeapAllocator> &);
template hkTask * hkRefPtr<hkTask>::val() const;
template hkBool hkLocalArray<hkTaskScheduler::TaskDepth>::wasReallocated() const;
