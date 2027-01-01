#pragma once
#include "havok/source/physics/physics/collide/shape/composite/compound/hknpcompoundshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkAabb;
class hkClass;
class hkFinishLoadedObjectFlag;
class hkTransformf;
class hkVector4f;
class hknpCollisionQueryCollector;
class hknpDynamicCompoundShape;
class hknpShape;
struct hkContainerHeapAllocator;
struct hkInternalClassMember;
struct hknpAabbQuery;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpCompoundShapeCinfo;
struct hknpDynamicCompoundShapeData;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;
template <class T, int U, class V> struct hkHandle;

class hknpDynamicCompoundShape : public hknpCompoundShape {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64 nbytes);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpDynamicCompoundShape(hkFinishLoadedObjectFlag);
    hknpDynamicCompoundShape(const hknpCompoundShapeCinfo &);
    virtual ~hknpDynamicCompoundShape();
    virtual const hkClass * getClassType() const;
    void addInstances(const hknpShapeInstance *, int, hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> *);
    void removeInstances(const hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> *, int);
    void updateInstances(const hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> *, int, const hknpShapeInstance *);
    void setInstanceTransforms(const hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> *, int, const hkTransformf *, const hkVector4f *);
    void optimize();
    void rebuild();
    virtual bool updateAabb();
    virtual void getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb & aabbOut) const;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void castRayImpl(hknpCollisionQueryContext * queryContext, const hknpRayCastQuery & query, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * hits, hkAabb * nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
    static void castShapeImpl(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
    static void getClosestPointsImpl(hknpCollisionQueryContext * queryContext, const hknpClosestPointsQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpDynamicCompoundShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector);
protected:
    void buildBoundingVolume();
    void addInstancesToBoundingVolume(const hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> * instanceIds, int numIds);
    void removeInstancesFromBoundingVolume(const hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> * instanceIds, int numIds);
    void updateInstancesInBoundingVolume(const hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> * instanceIds, int numIds);
public:
    static const hkInternalClassMember Members[0];
protected:
    hknpDynamicCompoundShapeData * m_boundingVolumeData;  // 0xc0
};
