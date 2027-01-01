// The inline functions and templates of headers that the original's compiler wrote out for hknpEventDispatcher.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hknpEventDispatcher;
struct __declspec(dllexport) hknpEmptyEvent;
struct __declspec(dllexport) hknpEvent;

#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventtype.h"

template hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>();
template hkArrayBase<hknpEventDispatcher::Entry>::hkArrayBase<hknpEventDispatcher::Entry>();
template hkEnum<hknpEventType::Enum, unsigned short>::hkEnum<hknpEventType::Enum, unsigned short>();
template hkArrayBase<hknpEventDispatcher::Entry>::~hkArrayBase<hknpEventDispatcher::Entry>();
template void hkEnum<hknpEventType::Enum, unsigned short>::operator=(hknpEventType::Enum);
template hkResult hkArrayBase<hknpEventDispatcher::Entry>::_reserve(hkMemoryAllocator &, int);
template hknpEventDispatcher::Entry * hkArrayBase<hknpEventDispatcher::Entry>::begin();
template int hkArrayBase<hknpEventDispatcher::Entry>::getCapacity() const;
template int hkArrayBase<hknpEventDispatcher::Entry>::getSize() const;
template hkResult hkArray<hknpEventDispatcher::Entry, hkContainerHeapAllocator>::reserve(int);
