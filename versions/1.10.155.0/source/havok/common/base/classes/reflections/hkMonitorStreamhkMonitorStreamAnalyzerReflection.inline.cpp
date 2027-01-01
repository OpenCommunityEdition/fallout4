// The inline functions and templates of headers that the original's compiler wrote out for hkMonitorStreamhkMonitorStreamAnalyzerReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) hkMonitorStreamColorTable;
struct __declspec(dllexport) hkMonitorStreamFrameInfo;
struct __declspec(dllexport) hkMonitorStreamStringMap;

#include <new>
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/monitor/monitorstreamanalyzer/hkmonitorstreamanalyzer.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"

template void hkArrayUtil::destruct<hkMonitorStreamColorTable::ColorPair>(hkMonitorStreamColorTable::ColorPair *, int, hkTrait::TraitBool<0>);
template hkArray<hkMonitorStreamColorTable::ColorPair, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkMonitorStreamColorTable::ColorPair>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkEnum<hkMonitorStreamFrameInfo::AbsoluteTimeCounter, unsigned int>::hkEnum();
template hkArray<hkMonitorStreamColorTable::ColorPair, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkMonitorStreamColorTable::ColorPair>::~hkArrayBase();
template void hkArrayBase<hkMonitorStreamColorTable::ColorPair>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkMonitorStreamColorTable::ColorPair>::clear();
template void hkArray<hkMonitorStreamColorTable::ColorPair, hkContainerHeapAllocator>::clearAndDeallocate();

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkMonitorStreamColorTable::ColorPair(a0); }
#pragma inline_depth()
