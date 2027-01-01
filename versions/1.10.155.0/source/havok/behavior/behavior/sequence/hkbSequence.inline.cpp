// The inline functions and templates of headers that the original's compiler wrote out for hkbSequence.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbModifier;
class __declspec(dllexport) hkbSequence;

#include "havok/behavior/behavior/sequence/hkbsequence.h"
#include "havok/behavior/behavior/sequence/hkbsequenceddata.h"
#include "havok/behavior/behavior/sequence/hkbsequencestringdata.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/modifier/hkbmodifier.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"

template void hkArrayUtil::constructWithCopy<hkbBoolVariableSequencedData *>(hkbBoolVariableSequencedData **, int, hkbBoolVariableSequencedData *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbEventSequencedData *>(hkbEventSequencedData **, int, hkbEventSequencedData *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbIntVariableSequencedData *>(hkbIntVariableSequencedData **, int, hkbIntVariableSequencedData *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::constructWithCopy<hkbRealVariableSequencedData *>(hkbRealVariableSequencedData **, int, hkbRealVariableSequencedData *const &, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbBoolVariableSequencedData *>(hkbBoolVariableSequencedData **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbEventSequencedData *>(hkbEventSequencedData **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbIntVariableSequencedData *>(hkbIntVariableSequencedData **, int, hkTrait::TraitBool<1>);
template void hkArrayUtil::destruct<hkbRealVariableSequencedData *>(hkbRealVariableSequencedData **, int, hkTrait::TraitBool<1>);
template hkArray<hkbBoolVariableSequencedData *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbBoolVariableSequencedData *, hkContainerHeapAllocator>::hkArray<hkbBoolVariableSequencedData *, hkContainerHeapAllocator>();
template hkArray<hkbEventSequencedData *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbEventSequencedData *, hkContainerHeapAllocator>::hkArray<hkbEventSequencedData *, hkContainerHeapAllocator>();
template hkArray<hkbIntVariableSequencedData *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbIntVariableSequencedData *, hkContainerHeapAllocator>::hkArray<hkbIntVariableSequencedData *, hkContainerHeapAllocator>();
template hkArray<hkbRealVariableSequencedData *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArray<hkbRealVariableSequencedData *, hkContainerHeapAllocator>::hkArray<hkbRealVariableSequencedData *, hkContainerHeapAllocator>();
template hkArrayBase<hkbBoolVariableSequencedData *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbBoolVariableSequencedData *>::hkArrayBase<hkbBoolVariableSequencedData *>();
template hkArrayBase<hkbEventSequencedData *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEventSequencedData *>::hkArrayBase<hkbEventSequencedData *>();
template hkArrayBase<hkbIntVariableSequencedData *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbIntVariableSequencedData *>::hkArrayBase<hkbIntVariableSequencedData *>();
template hkArrayBase<hkbRealVariableSequencedData *>::hkArrayBase(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbRealVariableSequencedData *>::hkArrayBase<hkbRealVariableSequencedData *>();
template hkRefPtr<hkbSequenceStringData>::hkRefPtr(hkRefPtr<hkbSequenceStringData> const &);
template hkRefPtr<hkbSequenceStringData>::hkRefPtr(hkFinishLoadedObjectFlag);
template hkRefPtr<hkbSequenceStringData>::hkRefPtr<hkbSequenceStringData>();
template hkArray<hkbBoolVariableSequencedData *, hkContainerHeapAllocator>::~hkArray<hkbBoolVariableSequencedData *, hkContainerHeapAllocator>();
template hkArray<hkbEventSequencedData *, hkContainerHeapAllocator>::~hkArray<hkbEventSequencedData *, hkContainerHeapAllocator>();
template hkArray<hkbIntVariableSequencedData *, hkContainerHeapAllocator>::~hkArray<hkbIntVariableSequencedData *, hkContainerHeapAllocator>();
template hkArray<hkbRealVariableSequencedData *, hkContainerHeapAllocator>::~hkArray<hkbRealVariableSequencedData *, hkContainerHeapAllocator>();
template hkArrayBase<hkbBoolVariableSequencedData *>::~hkArrayBase<hkbBoolVariableSequencedData *>();
template hkArrayBase<hkbEventSequencedData *>::~hkArrayBase<hkbEventSequencedData *>();
template hkArrayBase<hkbIntVariableSequencedData *>::~hkArrayBase<hkbIntVariableSequencedData *>();
template hkArrayBase<hkbRealVariableSequencedData *>::~hkArrayBase<hkbRealVariableSequencedData *>();
template hkRefPtr<hkbSequenceStringData>::~hkRefPtr<hkbSequenceStringData>();
template hkbBoolVariableSequencedData *& hkArrayBase<hkbBoolVariableSequencedData *>::operator[](int);
template hkbBoolVariableSequencedData *const & hkArrayBase<hkbBoolVariableSequencedData *>::operator[](int) const;
template hkbEventSequencedData *& hkArrayBase<hkbEventSequencedData *>::operator[](int);
template hkbEventSequencedData *const & hkArrayBase<hkbEventSequencedData *>::operator[](int) const;
template hkbIntVariableSequencedData *& hkArrayBase<hkbIntVariableSequencedData *>::operator[](int);
template hkbIntVariableSequencedData *const & hkArrayBase<hkbIntVariableSequencedData *>::operator[](int) const;
template hkbRealVariableSequencedData *& hkArrayBase<hkbRealVariableSequencedData *>::operator[](int);
template hkbRealVariableSequencedData *const & hkArrayBase<hkbRealVariableSequencedData *>::operator[](int) const;
template void hkArrayBase<hkbBoolVariableSequencedData *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventSequencedData *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbIntVariableSequencedData *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbRealVariableSequencedData *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbBoolVariableSequencedData *>::_pushBack(hkMemoryAllocator &, hkbBoolVariableSequencedData *const &);
template void hkArrayBase<hkbEventSequencedData *>::_pushBack(hkMemoryAllocator &, hkbEventSequencedData *const &);
template void hkArrayBase<hkbIntVariableSequencedData *>::_pushBack(hkMemoryAllocator &, hkbIntVariableSequencedData *const &);
template void hkArrayBase<hkbRealVariableSequencedData *>::_pushBack(hkMemoryAllocator &, hkbRealVariableSequencedData *const &);
template void hkArrayBase<hkbBoolVariableSequencedData *>::clear();
template void hkArrayBase<hkbEventSequencedData *>::clear();
template void hkArrayBase<hkbIntVariableSequencedData *>::clear();
template void hkArrayBase<hkbRealVariableSequencedData *>::clear();
template void hkArray<hkbBoolVariableSequencedData *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbEventSequencedData *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbIntVariableSequencedData *, hkContainerHeapAllocator>::clearAndDeallocate();
template void hkArray<hkbRealVariableSequencedData *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbBoolVariableSequencedData *>::getCapacity() const;
template int hkArrayBase<hkbEventSequencedData *>::getCapacity() const;
template int hkArrayBase<hkbIntVariableSequencedData *>::getCapacity() const;
template int hkArrayBase<hkbRealVariableSequencedData *>::getCapacity() const;
template int hkArrayBase<hkbBoolVariableSequencedData *>::getSize() const;
template int hkArrayBase<hkbEventSequencedData *>::getSize() const;
template int hkArrayBase<hkbIntVariableSequencedData *>::getSize() const;
template int hkArrayBase<hkbRealVariableSequencedData *>::getSize() const;
template void hkArray<hkbBoolVariableSequencedData *, hkContainerHeapAllocator>::pushBack(hkbBoolVariableSequencedData *const &);
template void hkArray<hkbEventSequencedData *, hkContainerHeapAllocator>::pushBack(hkbEventSequencedData *const &);
template void hkArray<hkbIntVariableSequencedData *, hkContainerHeapAllocator>::pushBack(hkbIntVariableSequencedData *const &);
template void hkArray<hkbRealVariableSequencedData *, hkContainerHeapAllocator>::pushBack(hkbRealVariableSequencedData *const &);
