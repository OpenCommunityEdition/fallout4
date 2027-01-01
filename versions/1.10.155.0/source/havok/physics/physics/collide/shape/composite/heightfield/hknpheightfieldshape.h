#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/geometry/aabb/hkaabb.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h"
#include "havok/physics/physics/collide/shape/composite/hknpcompositeshape.h"
#include "havok/physics/physics/collide/shape/hknpshape.h"
#include "havok/physics/physics/collide/shape/hknpshapetype.h"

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
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpHeightFieldShapeCinfo);
    hknpHeightFieldShapeCinfo();
    hknpCollisionDispatchType::Enum m_dispatchType;
    hkVector4f m_scale;
    int m_xRes;
    int m_zRes;
    int m_minMaxTreeCoarseness;
    float m_minHeight;
    float m_maxHeight;
};

class hknpHeightFieldShape : public hknpCompositeShape {
public:
    virtual void getQuadInfoAt(int, int, hkVector4f *, unsigned short *, unsigned int *) const = 0;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f *minOut, hkVector4f *maxOut) const;
    HK_DECLARE_CLASS_ALLOCATOR(hknpHeightFieldShape);
    static const hkClass &staticClass();
    hknpHeightFieldShape(hkFinishLoadedObjectFlag flag) : hknpCompositeShape(flag), m_minMaxTree(flag) {}
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo &cinfo);
    void buildMinMaxTree();
    virtual hknpShapeType::Enum getType() const { return hknpShapeType::HEIGHT_FIELD; }
    virtual void calcAabb(const hkTransformf &transform, hkAabb &aabbOut) const;
    virtual int getShapeKeys(unsigned int *shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig &config) const;
    virtual int getLeafShapes(const unsigned int *keys, int numKeys, hknpShapeCollector *collector) const;
    virtual void getSignedDistances(const hknpShape::SdfQuery &query, hknpShape::SdfContactPoint *contactsOut) const;
    virtual void castRayImpl(hknpCollisionQueryContext *queryContext, const hknpRayCastQuery &query, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hknpCollisionQueryCollector *hits, hkAabb *nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, hkArray<unsigned int, hkContainerHeapAllocator> *hits, hkAabb *nmpInOut) const;
    virtual hkResult buildSurfaceGeometry(const hknpShape::BuildSurfaceGeometryConfig &config, hkGeometry *geometryOut) const;
    static void castShapeImpl(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector);
    static void getClosestPointsImpl(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpHeightFieldShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    static void getClosestPointsToHeightfieldImpl(hknpCollisionQueryContext *queryContext, const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo, const hknpHeightFieldShape *targetShape, const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);
    unsigned int calcClosestDistanceSquaredLowerEstimate(const hkAabb &queryAabb, const hkSimdFloat32 &maxSquaredDist, hkSimdFloat32 *distSquaredOut) const;
    unsigned int calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf &heightfieldToWorld, const hkTransformf &worldToHeightfield, const hkAabb &queryAabbWs, const hkSimdFloat32 &maxSquaredDist, hkSimdFloat32 *distSquaredOut) const;
    static const hkInternalClassMember Members[];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};
