#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/collide/hknpcollisionflags.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hknpBody;
class hknpCollisionCacheRange;
class hknpCollisionCacheWriter;
class hknpWorld;
struct hkContainerHeapAllocator;
template <class T, class U> class hkArray;
namespace hkBlockStreamBase { class Range; }

class hknpCollisionDispatcher {
public:
    typedef void (*CreateFunc)(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpCollisionDispatcher);
    hknpCollisionDispatcher();
    hknpCollisionFlags getKeyframeCacheCreationMask() const;
    void setKeyframeCacheCreationMask(hknpCollisionFlags);
    void registerCacheCreator(hknpCollisionDispatchType::Enum, hknpCollisionDispatchType::Enum, void (*)(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *));
    void createCollisionCache(hknpCollisionDispatchType::Enum, hknpCollisionDispatchType::Enum, const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *) const;
    void dispatchBodyPairs(const hknpWorld *, const hkBlockStreamBase::Range &, hknpCollisionCacheWriter *, hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> *) const;
protected:
    hknpCollisionFlags m_keyframeCacheCreationMask;
    void (*m_dispatchTable[5][5])(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);
};
