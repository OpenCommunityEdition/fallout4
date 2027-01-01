#pragma once
#include "havok/source/physics/physics/collide/hknpcollisionflags.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpCollisionDispatcher();
    hknpCollisionFlags getKeyframeCacheCreationMask() const;
    void setKeyframeCacheCreationMask(hknpCollisionFlags);
    void registerCacheCreator(hknpCollisionDispatchType::Enum, hknpCollisionDispatchType::Enum, void (*)(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *));
    void createCollisionCache(hknpCollisionDispatchType::Enum, hknpCollisionDispatchType::Enum, const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *) const;
    void dispatchBodyPairs(const hknpWorld *, const hkBlockStreamBase::Range &, hknpCollisionCacheWriter *, hkArray<hknpCollisionCacheRange, hkContainerHeapAllocator> *) const;
protected:
    hknpCollisionFlags m_keyframeCacheCreationMask;  // 0x0
    void (*m_dispatchTable[5][5])(const hknpWorld &, const hknpBody &, const hknpBody &, hknpCollisionCacheWriter *);  // 0x8
};
