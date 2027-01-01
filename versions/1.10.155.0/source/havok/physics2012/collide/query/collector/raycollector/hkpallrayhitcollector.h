#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/collide/query/castutil/hkpworldraycastoutput.h"
#include "havok/physics2012/collide/shape/query/hkprayhitcollector.h"

class hkpCdBody;
struct hkpShapeRayCastCollectorOutput;
template <class T, class U> class hkArray;

class hkpAllRayHitCollector : public hkpRayHitCollector {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpAllRayHitCollector);
    hkpAllRayHitCollector();
    void reset();
    virtual ~hkpAllRayHitCollector();
    const hkArray<hkpWorldRayCastOutput, hkContainerHeapAllocator> &getHits() const;
    void sortHits();
protected:
    virtual void addRayHit(const hkpCdBody &, const hkpShapeRayCastCollectorOutput &);
    hkInplaceArray<hkpWorldRayCastOutput, 8, hkContainerHeapAllocator> m_hits;
};
