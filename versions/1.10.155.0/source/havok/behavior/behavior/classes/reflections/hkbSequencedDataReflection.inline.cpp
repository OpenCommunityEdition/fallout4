// The inline functions and templates of headers that the original's compiler wrote out for hkbSequencedDataReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbBoolVariableSequencedData;
class __declspec(dllexport) hkbEventSequencedData;
class __declspec(dllexport) hkbIntVariableSequencedData;
class __declspec(dllexport) hkbRealVariableSequencedData;
class __declspec(dllexport) hkbSequencedData;

#include "havok/behavior/behavior/sequence/hkbsequenceddata.h"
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
template hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>::~hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>();
template hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>::~hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>();
template hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>::~hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>();
template hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator>::~hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator>();
template hkArrayBase<hkbBoolVariableSequencedData::Sample>::~hkArrayBase<hkbBoolVariableSequencedData::Sample>();
template hkArrayBase<hkbIntVariableSequencedData::Sample>::~hkArrayBase<hkbIntVariableSequencedData::Sample>();
template hkArrayBase<hkbRealVariableSequencedData::Sample>::~hkArrayBase<hkbRealVariableSequencedData::Sample>();
template hkArrayBase<hkbEventSequencedData::SequencedEvent>::~hkArrayBase<hkbEventSequencedData::SequencedEvent>();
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
