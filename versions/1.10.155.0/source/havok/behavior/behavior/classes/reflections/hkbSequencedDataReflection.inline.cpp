// The inline functions and templates of headers that the original's compiler wrote out for hkbSequencedDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBoolVariableSequencedData;
class __declspec(dllexport) hkbEventSequencedData;
class __declspec(dllexport) hkbIntVariableSequencedData;
class __declspec(dllexport) hkbRealVariableSequencedData;
class __declspec(dllexport) hkbSequencedData;

#include <new>
#include "havok/behavior/behavior/sequence/hkbsequenceddata.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkbBoolVariableSequencedData::Sample>(hkbBoolVariableSequencedData::Sample *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbIntVariableSequencedData::Sample>(hkbIntVariableSequencedData::Sample *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbRealVariableSequencedData::Sample>(hkbRealVariableSequencedData::Sample *, int, hkTrait::TraitBool<0>);
template void hkArrayUtil::destruct<hkbEventSequencedData::SequencedEvent>(hkbEventSequencedData::SequencedEvent *, int, hkTrait::TraitBool<0>);
template hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbBoolVariableSequencedData::Sample>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbIntVariableSequencedData::Sample>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbRealVariableSequencedData::Sample>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEventSequencedData::SequencedEvent>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>::~hkArray();
template hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator>::~hkArray();
template hkArrayBase<hkbBoolVariableSequencedData::Sample>::~hkArrayBase();
template hkArrayBase<hkbIntVariableSequencedData::Sample>::~hkArrayBase();
template hkArrayBase<hkbRealVariableSequencedData::Sample>::~hkArrayBase();
template hkArrayBase<hkbEventSequencedData::SequencedEvent>::~hkArrayBase();
template void hkArrayBase<hkbBoolVariableSequencedData::Sample>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbIntVariableSequencedData::Sample>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbRealVariableSequencedData::Sample>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventSequencedData::SequencedEvent>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBoolVariableSequencedData::Sample>::clear();
template void hkArrayBase<hkbIntVariableSequencedData::Sample>::clear();
template void hkArrayBase<hkbRealVariableSequencedData::Sample>::clear();
template void hkArrayBase<hkbEventSequencedData::SequencedEvent>::clear();
template void hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbBoolVariableSequencedData::Sample>::getCapacity() const;
template int hkArrayBase<hkbIntVariableSequencedData::Sample>::getCapacity() const;
template int hkArrayBase<hkbRealVariableSequencedData::Sample>::getCapacity() const;
template int hkArrayBase<hkbEventSequencedData::SequencedEvent>::getCapacity() const;

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbRealVariableSequencedData::Sample(a0); }
void EmitCall2(void *p, hkFinishLoadedObjectFlag a0) { ::new (p) hkbEventSequencedData::SequencedEvent(a0); }
#pragma inline_depth()
