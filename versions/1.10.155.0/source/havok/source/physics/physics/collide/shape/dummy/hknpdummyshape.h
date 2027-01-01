#pragma once
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapesignals.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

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
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpDummyShape(hkFinishLoadedObjectFlag);
    hknpDummyShape();
    virtual ~hknpDummyShape();
    void setAabb(const hkAabb &);
    void setHalfExtents(const hkVector4f &);
    void setSphere(const hkVector4f &, float);
    virtual hknpShapeType::Enum getType() const;
    virtual hknpShapeSignals * getMutationSignals();
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    virtual void castRayImpl(hknpCollisionQueryContext *, const hknpRayCastQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const hknpPointQuery &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hknpCollisionQueryCollector *, hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &, const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned int, hkContainerHeapAllocator> *, hkAabb *) const;
    static const hkInternalClassMember Members[0];
protected:
    hkAabb m_aabb;  // 0x30
    hknpShapeSignals m_signals;  // 0x50
};
