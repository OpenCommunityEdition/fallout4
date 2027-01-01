#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hknpCollisionQueryCollector;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpAabbQuery;
struct hknpCollisionQueryContext;
struct hknpPointQuery;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;

class hknpDummyShape : public hknpShape {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpDummyShape);
    static const hkClass &staticClass();
    hknpDummyShape(hkFinishLoadedObjectFlag);
    hknpDummyShape();
    virtual ~hknpDummyShape();
    void setAabb(const hkAabb &);
    void setHalfExtents(const hkVector4f &);
    void setSphere(const hkVector4f &, float);
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::DUMMY; }
    virtual hknpShapeSignals *getMutationSignals() { return &m_signals; }
    virtual int calcSize() const { return 96; }
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const {
    }
    virtual void queryPointImpl(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const {
    }
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const {
    }
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const {
    }
    static const hkInternalClassMember Members[];
protected:
    hkAabb m_aabb;
    hknpShapeSignals m_signals;
};
