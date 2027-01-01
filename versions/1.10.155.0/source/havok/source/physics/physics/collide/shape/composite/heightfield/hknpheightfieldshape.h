#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/source/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/collide/shape/hknpshapetype.h"

class hkClass;
class hkFinishLoadedObjectFlag;
class hkSimdFloat32;
class hkTransformf;
class hknpCollisionQueryCollector;
class hknpHeightFieldShape;
class hknpHeightFieldShapeCinfo;
struct hkContainerHeapAllocator;
struct hkGeometry;
struct hkInternalClassMember;
struct hkResult;
struct hknpAabbQuery;
struct hknpClosestPointsQuery;
struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
struct hknpShapeCastQuery;
struct hknpShapeCollector;
struct hknpShapeQueryInfo;
template <class T, class U> class hkArray;

class hknpHeightFieldShapeCinfo {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpHeightFieldShapeCinfo();
    hknpCollisionDispatchType::Enum m_dispatchType;  // 0x0
    hkVector4f m_scale;  // 0x10
    int m_xRes;  // 0x20
    int m_zRes;  // 0x24
    int m_minMaxTreeCoarseness;  // 0x28
    float m_minHeight;  // 0x2c
    float m_maxHeight;  // 0x30
};

class hknpHeightFieldShape : public hknpCompositeShape {
public:
    virtual void getQuadInfoAt(int, int, hkVector4f *, unsigned short *, unsigned int *) const = 0;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f * minOut, hkVector4f * maxOut) const;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void * p, void * nbytes);
    static void operator delete(void * p, unsigned __int64 nbytes);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    static const hkClass & staticClass();
    hknpHeightFieldShape(hkFinishLoadedObjectFlag cinfo);
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo & cinfo);
    void buildMinMaxTree();
    virtual hknpShapeType::Enum getType() const;
    virtual void calcAabb(const hkTransformf & transform, hkAabb & aabbOut) const;
    virtual int getShapeKeys(unsigned int * shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig & config) const;
    virtual int getLeafShapes(const unsigned int * keys, int numKeys, hknpShapeCollector * collector) const;
    virtual void getSignedDistances(const hknpShape::SdfQuery & query, hknpShape::SdfContactPoint * contactsOut) const;
    virtual void castRayImpl(hknpCollisionQueryContext * queryContext, const hknpRayCastQuery & query, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hknpCollisionQueryCollector * hits, hkAabb * nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext * queryContext, const hknpAabbQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator> * hits, hkAabb * nmpInOut) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig & config, hkGeometry * geometryOut) const;
    static void castShapeImpl(hknpCollisionQueryContext * queryContext, const hknpShapeCastQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector, hknpCollisionQueryCollector * startCollector);
    static void getClosestPointsImpl(hknpCollisionQueryContext * queryContext, const hknpClosestPointsQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpHeightFieldShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector);
    static void getClosestPointsToHeightfieldImpl(hknpCollisionQueryContext * queryContext, const hknpClosestPointsQuery & query, const hknpShapeQueryInfo & queryShapeInfo, const hknpHeightFieldShape * targetShape, const hknpQueryFilterData & targetShapeFilterData, const hknpShapeQueryInfo & targetShapeInfo, const hkTransformf & queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector * collector);
    unsigned int calcClosestDistanceSquaredLowerEstimate(const hkAabb & queryAabb, const hkSimdFloat32 & maxSquaredDist, hkSimdFloat32 * distSquaredOut) const;
    unsigned int calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf & heightfieldToWorld, const hkTransformf & worldToHeightfield, const hkAabb & queryAabbWs, const hkSimdFloat32 & maxSquaredDist, hkSimdFloat32 * distSquaredOut) const;
    static const hkInternalClassMember Members[0];
    hkAabb m_aabb;  // 0x60
    hkVector4f m_floatToIntScale;  // 0x80
    hkVector4f m_intToFloatScale;  // 0x90
    int m_intSizeX;  // 0xa0
    int m_intSizeZ;  // 0xa4
    int m_numBitsX;  // 0xa8
    int m_numBitsZ;  // 0xac
    hknpMinMaxQuadTree m_minMaxTree;  // 0xb0
    int m_minMaxTreeCoarseness;  // 0xe0
    hkBool m_includeShapeKeyInSdfContacts;  // 0xe4
};
