// The inline functions and templates of headers that the original's compiler wrote out for hkbEventPayload.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEventPayloadList;

#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/common/base/container/array/hkarray.h"

template void hkArrayUtil::destruct<hkbEventPayload *>(hkbEventPayload **, int, hkTrait::TraitBool<1>);
template hkArray<hkbEventPayload *, hkContainerHeapAllocator>::~hkArray<hkbEventPayload *, hkContainerHeapAllocator>();
template hkArrayBase<hkbEventPayload *>::~hkArrayBase<hkbEventPayload *>();
template hkbEventPayload *& hkArrayBase<hkbEventPayload *>::operator[](int);
template void hkArrayBase<hkbEventPayload *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventPayload *>::clear();
template void hkArray<hkbEventPayload *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbEventPayload *>::getCapacity() const;
template int hkArrayBase<hkbEventPayload *>::getSize() const;
