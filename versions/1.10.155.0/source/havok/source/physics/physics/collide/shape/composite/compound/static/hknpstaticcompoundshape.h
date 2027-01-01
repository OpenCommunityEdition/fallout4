#pragma once
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hknpCollisionQueryCollector;
class hknpShape;
class hknpStaticCompoundShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpAabbQuery;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpCompoundShapeCinfo;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyMask;
struct hknpShapeQueryInfo;
struct hknpStaticCompoundShapeData;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;

class hknpStaticCompoundShape : public hknpCompoundShape {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpStaticCompoundShape(hkFinishLoadedObjectFlag);
    hknpStaticCompoundShape(const hknpCompoundShapeCinfo &);
    virtual ~hknpStaticCompoundShape();
    virtual const hkClass * getClassType() const;
    virtual bool updateAabb();
    virtual void getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb & aabbOut) const;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void castRayImpl(hknpCollisionQueryContext * queryContext, const hknpRayCastQuery & query, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator> * collector, hkAabb * nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector, hkAabb * nmpInOut) const;
    virtual hknpShapeKeyMask * createShapeKeyMask() const;
    static void castShapeImpl(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
    static void getClosestPointsImpl(hknpCollisionQueryContext * queryContext, const hknpClosestPointsQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpStaticCompoundShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector);
protected:
    void buildBoundingVolume();
public:
    static const hkInternalClassMember Members[0];
protected:
    hknpStaticCompoundShapeData * m_boundingVolumeData;  // 0xc0
};
