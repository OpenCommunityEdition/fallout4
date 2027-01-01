// The inline functions and templates of headers that the original's compiler wrote out for hkbEventPayloadReflection.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbEventPayload;
class __declspec(dllexport) hkbEventPayloadList;
class __declspec(dllexport) hkbIntEventPayload;
class __declspec(dllexport) hkbNamedEventPayload;
class __declspec(dllexport) hkbNamedIntEventPayload;
class __declspec(dllexport) hkbNamedRealEventPayload;
class __declspec(dllexport) hkbNamedStringEventPayload;
class __declspec(dllexport) hkbRealEventPayload;
class __declspec(dllexport) hkbStringEventPayload;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/event/hkbeventpayload.h"
#include "havok/source/common/base/container/array/hkarray.h"
#ifdef BETAVERSION
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hktrait.h"
#endif

template hkArray<hkbEventPayload *, hkContainerHeapAllocator>::hkArray(hkFinishLoadedObjectFlag);
template hkArrayBase<hkbEventPayload *>::hkArrayBase(hkFinishLoadedObjectFlag);

#ifdef BETAVERSION
template void hkArrayUtil::destruct<hkbEventPayload *>(hkbEventPayload **, int, hkTrait::TraitBool<1>);
template hkArray<hkbEventPayload *, hkContainerHeapAllocator>::~hkArray<hkbEventPayload *, hkContainerHeapAllocator>();
template hkArrayBase<hkbEventPayload *>::~hkArrayBase<hkbEventPayload *>();
template void hkArrayBase<hkbEventPayload *>::_clearAndDeallocate(hkMemoryAllocator &);
template void hkArrayBase<hkbEventPayload *>::clear();
template void hkArray<hkbEventPayload *, hkContainerHeapAllocator>::clearAndDeallocate();
template int hkArrayBase<hkbEventPayload *>::getCapacity() const;
#endif
