// The inline functions and templates of headers that the original's compiler wrote out for hkbSequencedData.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbSequencedData;

#include "havok/behavior/behavior/sequence/hkbsequenceddata.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::constructWithArray<hkbBoolVariableSequencedData::Sample>(hkbBoolVariableSequencedData::Sample *, int, hkbBoolVariableSequencedData::Sample const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkbIntVariableSequencedData::Sample>(hkbIntVariableSequencedData::Sample *, int, hkbIntVariableSequencedData::Sample const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkbRealVariableSequencedData::Sample>(hkbRealVariableSequencedData::Sample *, int, hkbRealVariableSequencedData::Sample const *, hkTrait::TraitBool<0>);
template void hkArrayUtil::constructWithArray<hkbEventSequencedData::SequencedEvent>(hkbEventSequencedData::SequencedEvent *, int, hkbEventSequencedData::SequencedEvent const *, hkTrait::TraitBool<0>);
template hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>::hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>();
template hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>::hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>();
template hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>::hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>();
template hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator>::hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator>();
template hkArrayBase<hkbBoolVariableSequencedData::Sample>::hkArrayBase<hkbBoolVariableSequencedData::Sample>();
template hkArrayBase<hkbIntVariableSequencedData::Sample>::hkArrayBase<hkbIntVariableSequencedData::Sample>();
template hkArrayBase<hkbRealVariableSequencedData::Sample>::hkArrayBase<hkbRealVariableSequencedData::Sample>();
template hkArrayBase<hkbEventSequencedData::SequencedEvent>::hkArrayBase<hkbEventSequencedData::SequencedEvent>();
template hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator> & hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(hkArray<hkbBoolVariableSequencedData::Sample, hkContainerHeapAllocator> const &);
template hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator> & hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(hkArray<hkbIntVariableSequencedData::Sample, hkContainerHeapAllocator> const &);
template hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator> & hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator>::operator=(hkArray<hkbRealVariableSequencedData::Sample, hkContainerHeapAllocator> const &);
template hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator> & hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator>::operator=(hkArray<hkbEventSequencedData::SequencedEvent, hkContainerHeapAllocator> const &);
template hkbBoolVariableSequencedData::Sample & hkArrayBase<hkbBoolVariableSequencedData::Sample>::operator[](int);
template hkbIntVariableSequencedData::Sample & hkArrayBase<hkbIntVariableSequencedData::Sample>::operator[](int);
template hkbRealVariableSequencedData::Sample & hkArrayBase<hkbRealVariableSequencedData::Sample>::operator[](int);
template hkbEventSequencedData::SequencedEvent & hkArrayBase<hkbEventSequencedData::SequencedEvent>::operator[](int);
template hkResult hkArrayBase<hkbBoolVariableSequencedData::Sample>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbIntVariableSequencedData::Sample>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbRealVariableSequencedData::Sample>::_reserve(hkMemoryAllocator &, int);
template hkResult hkArrayBase<hkbEventSequencedData::SequencedEvent>::_reserve(hkMemoryAllocator &, int);
template void hkArrayBase<hkbBoolVariableSequencedData::Sample>::copy(hkbBoolVariableSequencedData::Sample *, hkbBoolVariableSequencedData::Sample const *, int);
template void hkArrayBase<hkbIntVariableSequencedData::Sample>::copy(hkbIntVariableSequencedData::Sample *, hkbIntVariableSequencedData::Sample const *, int);
template void hkArrayBase<hkbRealVariableSequencedData::Sample>::copy(hkbRealVariableSequencedData::Sample *, hkbRealVariableSequencedData::Sample const *, int);
template void hkArrayBase<hkbEventSequencedData::SequencedEvent>::copy(hkbEventSequencedData::SequencedEvent *, hkbEventSequencedData::SequencedEvent const *, int);
template hkArrayBase<hkbBoolVariableSequencedData::Sample> & hkArrayBase<hkbBoolVariableSequencedData::Sample>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbBoolVariableSequencedData::Sample> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkbIntVariableSequencedData::Sample> & hkArrayBase<hkbIntVariableSequencedData::Sample>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbIntVariableSequencedData::Sample> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkbRealVariableSequencedData::Sample> & hkArrayBase<hkbRealVariableSequencedData::Sample>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbRealVariableSequencedData::Sample> const &, hkTrait::TraitBool<0>);
template hkArrayBase<hkbEventSequencedData::SequencedEvent> & hkArrayBase<hkbEventSequencedData::SequencedEvent>::copyFromArray(hkMemoryAllocator &, hkArrayBase<hkbEventSequencedData::SequencedEvent> const &, hkTrait::TraitBool<0>);
template int hkArrayBase<hkbBoolVariableSequencedData::Sample>::getSize() const;
template int hkArrayBase<hkbIntVariableSequencedData::Sample>::getSize() const;
template int hkArrayBase<hkbRealVariableSequencedData::Sample>::getSize() const;
template int hkArrayBase<hkbEventSequencedData::SequencedEvent>::getSize() const;
