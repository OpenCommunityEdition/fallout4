// The inline functions and templates of headers that the original's compiler wrote out for hkbContext.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) hkbWorld;
class __declspec(dllexport) hkbCharacter;
struct __declspec(dllexport) hkbNodeInfo;
class __declspec(dllexport) hkbBehaviorGraph;
class __declspec(dllexport) hkbPhysicsInterface;
class __declspec(dllexport) hkbEventBase;

#include "havok/behavior/behavior/event/hkbsharedeventqueue.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/array/hkarrayutil.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkpointermap.h"
#include "havok/common/base/memory/allocator/hkmemoryallocator.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkrefptr.h"
#include "havok/common/base/types/hktrait.h"
#include "havok/source/behavior/behavior/behaviorgraph/hkbbehaviorgraph.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/event/hkbevent.h"
#include "havok/source/behavior/behavior/node/hkbnode.h"
#include "havok/source/behavior/behavior/node/hkbnodeinfo.h"
#include "havok/source/behavior/behavior/world/hkbworld.h"
#include "havok/source/behavior/utilities/physics/interface/hkbphysicsinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/common/base/container/queue/hkqueue.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/source/common/base/container/queue/hkqueue.h"

// A conversion operator is only compiled where its address is used: an explicit instantiation of one has no effect.
template <class Class, class Type>
struct EmitConversion {
    static Type (Class::*pAddress)() const;
};
template <class Class, class Type>
Type (Class::*EmitConversion<Class, Type>::pAddress)() const = &Class::operator Type;

template unsigned __int64 hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::StoreCast<hkbNode const *>(hkbNode const *);
template void hkArrayUtil::constructWithCopy<hkbSharedEventQueue::QueueEntry>(hkbSharedEventQueue::QueueEntry *, int, hkbSharedEventQueue::QueueEntry const &, hkTrait::TraitBool<0>);
template hkbSharedEventQueue::QueueEntry const * hkAddByteOffsetConst<hkbSharedEventQueue::QueueEntry>(hkbSharedEventQueue::QueueEntry const *, __int64);
template hkRefPtr<hkbPhysicsInterface>::hkRefPtr(hkbPhysicsInterface *);
template hkRefPtr<hkbPhysicsInterface>::hkRefPtr();
template hkRefPtr<hkbPhysicsInterface>::~hkRefPtr();
template void hkRefPtr<hkbPhysicsInterface>::operator=(hkRefPtr<hkbPhysicsInterface> const &);
template void hkRefPtr<hkbPhysicsInterface>::operator=(hkbPhysicsInterface *);
template struct EmitConversion<hkRefPtr<hkbPhysicsInterface>, hkbPhysicsInterface *>;
template unsigned __int64 hkPointerMapCast<hkbNode const *, unsigned __int64>::StoreCast(hkbNode const *);
template void hkArrayBase<hkbSharedEventQueue::QueueEntry>::_pushBack(hkMemoryAllocator &, hkbSharedEventQueue::QueueEntry const &);
template unsigned int hkFlags<hkbNodeInfo::Flags, signed char>::anyIsSet(signed char) const;
template int hkArrayBase<hkbSharedEventQueue::QueueEntry>::getCapacity() const;
template hkBool hkPointerMap<hkbNode const *, int, hkContainerHeapAllocator>::hasKey(hkbNode const *) const;
template void hkArray<hkbSharedEventQueue::QueueEntry, hkContainerHeapAllocator>::pushBack(hkbSharedEventQueue::QueueEntry const &);
template hkbPhysicsInterface * hkRefPtr<hkbPhysicsInterface>::val() const;

template hkbEvent * hkAllocateChunk<hkbEvent>(int, int);
template void hkQueue<hkbEvent>::enqueue(hkbEvent const &);
template void hkQueue<hkbEvent>::increaseCapacity();
template void hkQueue<hkbEvent>::setCapacity(int);
