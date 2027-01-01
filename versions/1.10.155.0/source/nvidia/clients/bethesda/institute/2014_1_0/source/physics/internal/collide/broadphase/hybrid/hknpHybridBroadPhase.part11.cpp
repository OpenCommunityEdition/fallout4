#include "f4_common.h"
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hkAabb16.h"
#include <intrin.h>

// @f4 0x14178c450
// hknpHybridBroadPhase::castShape   hknphybridbroadphase.cpp:703
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178c460 {
// src: PC_PDB_2019 0x14178c460 (hknpHybridBroadPhase.cpp)
// Hybrid tree and visitor declarations follow 0x141793b40 and the sibling getClosestPoints.
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;   // 0x00
        hkUint32 m_time0;   // 0x08
        hkUint32 m_time1;   // 0x0c
    };

    inline bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    inline void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = (hkUint32)__rdtsc();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;   // 0x00
    char* m_end;   // 0x08
    char* m_capacity;   // 0x10
    char* m_capacityMinus16;   // 0x18
    hkBool m_isBufferAllocatedOnTheHeap;   // 0x20
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: PC_PDB_2019 0x14178c460 and SDK hkIntSpaceUtil.h
class hkIntSpaceUtil
{
public:
    inline void transformDirectionIntoIntSpace(hkVector4fParameter dir, hkVector4f& dirOut) const
    {
        dirOut = dir;
        dirOut.mul(m_bitScale);
    }

    hkVector4f m_bitOffsetLow;   // 0x00
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (shape query info and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members and the constructor)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x14178c460. Unused handle fields are shown as their storage types.
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

// src: PDB 1.10.155 (the collision filter: isCollisionEnabled overloads)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;   // 0x08
    hkUint8 m_levelOfDetail;   // 0x18
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkcdRay m_ray;   // 0x30
    hkPadSpu<hkReal> m_accuracy;   // 0x60
    hkPadSpu<hkReal> m_startTolerance;   // 0x64
    hkPadSpu<hkReal> m_hitTolerance;   // 0x68
    hkPadSpu<const hknpBody*> m_body;   // 0x70
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdReal m_earlyOutThreshold;   // 0x10
};

class hknpTriangleShape;
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(hkReal radius = 0.0f);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }
    __declspec(align(16)) hkUint8 m_buffer[240];
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(1)
    {
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x08
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryShapeIsTarget, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpWorld : public hkReferencedObject
{
public:
    uint8_t unknown010[0x1f0];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    uint8_t unknown208[0x430];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    uint8_t unknown640[0x90];
};

template <typename KEY, typename IDX, typename AABB>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        inline bool isLeaf() const { return m_childIdx[1] == INVALID_IDX; }

        __declspec(align(16)) AABB m_volume;   // 0x00
        int m_childIdx[2];   // 0x10
        int m_totalNumberOfLeafs;   // 0x18
    };

    struct LeafData
    {
        int m_numAabbs;   // 0x00
        hkUint32 m_age;   // 0x04
        __declspec(align(16)) AABB m_aabbs[31];   // 0x10
    };

    struct NodeManager
    {
        inline const Node& getNode(IDX idx) const { return m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;   // 0x00
        hkArray<IDX, hkContainerHeapAllocator> m_freeList;   // 0x10
    };

    NodeManager m_nodeManager;   // 0x00
    IDX m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<IDX, hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridBroadPhaseTree;

class hknpBroadPhaseConfig;
class hknpHybridBroadPhaseTaskContext;

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;   // 0x08
};

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies,
        const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;

    hknpHybridBroadPhaseTree* m_trees[8];   // 0x10
    hkBool m_isTreeVolatile[8];   // 0x50
    hkBool m_isTreeDirty[8];   // 0x58
    int m_numLayers;   // 0x60
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;   // 0x68
    hkUint8 unknown078[0x18];   // m_dirtyBodies (hkBitField)
    hkUint32 m_minDirtyBodiesBit;   // 0x90
    hkUint32 m_maxDirtyBodiesBit;   // 0x94
    hknpHybridBroadPhaseTaskContext* m_taskContext;   // 0x98
};

class hknpHybridBroadPhaseUtils
{
public:
    static void castShape(const hknpHybridBroadPhaseTree* tree, unsigned int rootIdx, const hkcdRay& rayInTreeSpace,
        const hkVector4f& halfExtentInTreeSpace, const hknpShapeCastQuery& query, const hkTransformf& queryToWorld,
        const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

// src: Havok SDK hkcdRay.inl. Normalize signed zero before computing reciprocals.
static inline void setRayDirection(hkcdRay& ray, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkVector4f zero; zero.setZero();
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equal(zero));
    ray.m_direction = directionV;

    // Q14: Expand HK_DIV_SET_MAX to reuse the zero vector for both comparisons.
    const hkVector4fComparison mask = directionV.equal(zero);
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(directionV);
    hkVector4f limit;
    limit.setAll(3.40282e+38f);  // Same finite limit as the SDK reciprocal helper.
    limit.setFlipSign(limit, directionV);
    hkVector4f invDirection;
    invDirection.setSelect(mask, limit, inv);
    invDirection.setInt24W(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_invDirection = invDirection;
}

static inline void restoreExpandedAabb(const hkAabb16& aabb16, hkVector4fParameter halfExtent, hkAabb& aabbOut)
{
    hkIntVector iZero; iZero.setZero();
    hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabb16);
    hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
    hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
    iMi.convertS32ToF32(aabbOut.m_min);
    iMa.convertS32ToF32(aabbOut.m_max);
    aabbOut.m_max.add(halfExtent);
    aabbOut.m_min.sub(halfExtent);
}

// Q14: Take the node limit by value so both children see the same threshold.
static __forceinline hkBool32 intersectRayAabb(const hkcdRay& rayInTreeSpace, const hkAabb& bounds,
    hkSimdFloat32 limit, hkSimdFloat32& nearest)
{
    hkAabb relative;
    relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
    relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
    hkVector4f ta;
    ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
    hkVector4f tb;
    tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
    hkVector4f low;
    low.setMin(ta, tb);
    hkVector4f high;
    high.setMax(ta, tb);
    nearest = low.horizontalMax<3>();
    hkSimdFloat32 farthest = high.horizontalMin<3>();
    nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farthest.setMin(farthest, limit);
    return nearest.isLessEqual(farthest);
}

// Leaf visits use the live threshold because each hit can update the collector.
static inline hkBool32 intersectLeafAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32Parameter maxFraction,
    hkSimdFloat32& nearFraction)
{
    hkVector4f tMin; tMin.setSub(aabb.m_min, ray.m_origin);
    hkVector4f tMax; tMax.setSub(aabb.m_max, ray.m_origin);
    const hkVector4f invDirection = ray.m_invDirection;
    tMin.setMul(invDirection, tMin);
    tMax.setMul(invDirection, tMax);
    hkVector4f tNear; tNear.setMin(tMin, tMax);
    hkVector4f tFar; tFar.setMax(tMin, tMax);
    nearFraction.setMax(tNear.horizontalMax<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 farFraction; farFraction.setMin(tFar.horizontalMin<3>(), maxFraction);
    return nearFraction.isLessEqual(farFraction);
}

static __forceinline void queryCastShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfoIn, const hknpShape* targetShape, const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hkMonitorStream* stream = hkMonitorStream__m_instance.getData();
    stream->timerCommand("TtCastShape");

    hkTransformf queryTransform;
    queryTransform = *queryShapeInfoIn.m_shapeToWorld;
    queryTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_ray.m_origin);
    hknpShapeQueryInfo queryShapeInfo(queryShapeInfoIn);
    queryShapeInfo.m_shapeToWorld = &queryTransform;

    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.m_direction.getComponent<3>());

    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfoIn.m_shapeToWorld);

    queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfo, targetShape,
        targetFilterData, targetShapeInfo, queryToTarget, false, collector, startCollector);

    stream->timerCommand("Et");
}

namespace
{
    struct ShapeCastVisitor
    {
        __forceinline ShapeCastVisitor(const hknpShapeCastQuery& query, const hkcdRay& rayInTreeSpace, const hkVector4f& halfExtent,
            const hkTransformf& queryToWorld, const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
            hknpCollisionQueryCollector* startCollector)
            : m_halfExtent(halfExtent), m_queryContext(m_queryTriangle.getTriangleShape(), m_targetTriangle.getTriangleShape()), m_query(query),
              m_rayInTreeSpace(&rayInTreeSpace), m_bodies(bodies), m_collector(collector), m_startCollector(startCollector)
        {
            m_origin = query.m_ray.m_origin;
            m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
            m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
            m_queryShapeInfo.m_body = query.m_body;
            m_direction = query.m_ray.m_direction;
            m_maxFraction.setMin(m_direction.getComponent<3>(), collector->m_earlyOutThreshold);
            m_queryShapeInfo.m_rootShape = query.m_shape;
            m_queryShapeInfo.m_shapeToWorld = &queryToWorld;
        }
        ~ShapeCastVisitor();

        __forceinline void visit(const hknpHybridBroadPhaseTree::LeafData& leaf)
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetFilterData;
            const int numAabbs = leaf.m_numAabbs;
            for (int i = 0; i < numAabbs; i++)
            {
                const hkAabb16& aabb16 = leaf.m_aabbs[i];
                hkAabb aabb;
                restoreExpandedAabb(aabb16, m_halfExtent, aabb);
                hkSimdFloat32 nearFraction;
                if (!intersectLeafAabb(*m_rayInTreeSpace, aabb, m_collector->m_earlyOutThreshold, nearFraction))
                    continue;

                const hkUint32 bodyId = (hkUint32(aabb16.m_key1) << 16) | aabb16.m_key;
                const hknpBody& body = m_bodies[bodyId];

                const hknpBody* queryBody = m_query.m_body;
                if (queryBody && body.m_id.value() == queryBody->m_id.value())
                    continue;
                if (m_query.m_filter)
                {
                    if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, queryBody->m_id, body.m_id))
                        continue;
                    if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, m_query.m_filterData, body))
                        continue;
                }

                hkVector4f originInBody;
                hkVector4f directionInBody;
                originInBody._setTransformedInversePos(body.m_transform, m_origin);

                // src: SDK hkVector4f::_setRotatedInverseDir, using the transposed rotation.
                // Q14: Broadcast the direction components before unpacking the columns.
                hkVector4f dx; dx.setAll(m_direction.getComponent<0>());
                hkVector4f dy; dy.setAll(m_direction.getComponent<1>());
                hkVector4f dz; dz.setAll(m_direction.getComponent<2>());
                hkVector4f x, y, z;
                body.m_transform.getRotation().getCols(x, y, z);
                const hkQuadFloat32 xy = _mm_unpacklo_ps(x.m_quad, y.m_quad);
                const hkQuadFloat32 zz = _mm_shuffle_ps(_mm_unpackhi_ps(x.m_quad, y.m_quad), z.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
                x.m_quad = _mm_movelh_ps(xy, z.m_quad);
                y.m_quad = _mm_shuffle_ps(_mm_movehl_ps(x.m_quad, xy), z.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                z.m_quad = zz;
                hkVector4f prod0; prod0.setMul(x, dx);
                hkVector4f prod1; prod1.setMul(y, dy);
                hkVector4f prod2; prod2.setMul(z, dz);
                directionInBody.setAdd(prod0, prod1);
                directionInBody.add(prod2);

                setRayDirection(m_query.m_ray, directionInBody, m_maxFraction);
                m_query.m_ray.m_origin = originInBody;

                const hknpShape* targetShape = body.m_shape;
                targetFilterData.m_materialId = body.m_materialId;
                targetFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
                targetFilterData.m_userData = body.m_userData;
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, &body, targetShape, &targetFilterData);

                targetShapeInfo.m_body = &body;
                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_shapeToWorld = &body.m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;
                queryCastShape(&m_queryContext, m_query, m_queryShapeInfo, targetShape, targetFilterData, targetShapeInfo,
                    m_collector, m_startCollector);
                m_maxFraction = m_collector->m_earlyOutThreshold;
            }
        }

        hkVector4f m_origin;   // 0x00
        hkVector4f m_direction;   // 0x10
        hkVector4f m_halfExtent;   // 0x20
        hkSimdFloat32 m_maxFraction;   // 0x30
        hknpInplaceTriangleShape m_queryTriangle;   // 0x40
        hknpInplaceTriangleShape m_targetTriangle;   // 0x130
        hknpCollisionQueryContext m_queryContext;   // 0x220
        hknpShapeCastQuery m_query;   // 0x250
        const hkcdRay* m_rayInTreeSpace;   // 0x2d0
        const hknpBody* m_bodies;   // 0x2d8
        hknpCollisionQueryCollector* m_collector;   // 0x2e0
        hknpCollisionQueryCollector* m_startCollector;   // 0x2e8
        hknpShapeQueryInfo m_queryShapeInfo;   // 0x2f0
    };
}

__forceinline void hknpHybridBroadPhaseUtils::castShape(const hknpHybridBroadPhaseTree* tree, unsigned int rootIdx,
    const hkcdRay& rayInTreeSpace, const hkVector4f& halfExtentInTreeSpace, const hknpShapeCastQuery& query,
    const hkTransformf& queryToWorld, const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    typedef hknpHybridBroadPhaseTree Tree;

    ShapeCastVisitor visitor(query, rayInTreeSpace, halfExtentInTreeSpace, queryToWorld, bodies, world, collector, startCollector);

    if (tree->m_rootNodeIdx != Tree::INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int iIdx = rootIdx;
        for (;;)
        {
            const Tree::Node& node = tree->m_nodeManager.getNode(iIdx);
            if (!node.isLeaf())
            {
                int iIdx0 = node.m_childIdx[0];
                int iIdx1 = node.m_childIdx[1];
                const Tree::Node& node1 = tree->m_nodeManager.getNode(iIdx1);
                const Tree::Node& node0 = tree->m_nodeManager.getNode(iIdx0);
                hkAabb aabb0; restoreExpandedAabb(node0.m_volume, halfExtentInTreeSpace, aabb0);
                hkAabb aabb1; restoreExpandedAabb(node1.m_volume, halfExtentInTreeSpace, aabb1);
                hkSimdFloat32 near0, near1;
                hkBool32 intersect0 = intersectRayAabb(rayInTreeSpace, aabb0, visitor.m_maxFraction, near0);
                hkBool32 intersect1 = intersectRayAabb(rayInTreeSpace, aabb1, visitor.m_maxFraction, near1);
                if (intersect0 & intersect1)
                {
                    if (near0 < near1)
                    {
                        iIdx = iIdx0;
                        stack.pushBack(iIdx1);
                    }
                    else
                    {
                        iIdx = iIdx1;
                        stack.pushBack(iIdx0);
                    }
                    continue;
                }
                else if (intersect0)
                {
                    iIdx = iIdx0;
                    continue;
                }
                else if (intersect1)
                {
                    iIdx = iIdx1;
                    continue;
                }
            }
            else
            {
                visitor.visit(tree->m_leafDatas[node.m_childIdx[0]]);
            }

            if (stack.isEmpty())
                break;
            iIdx = stack.back();
            stack.popBack();
        }
    }
}

// src: PC_PDB_2019 0x14178c460
void hknpHybridBroadPhase::castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
    const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector) const
{
    hkTransformf queryToWorld;
    queryToWorld.set(queryShapeOrientation, query.m_ray.m_origin);

    hkAabb aabb;
    query.m_shape->calcAabb(queryToWorld, aabb);
    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(query.m_startTolerance));
    aabb.expandBy(aabbExpansion);

    // Both endpoints are continuous positions in tree space, without integer rounding.
    const hkVector4f offset = intSpaceUtil.m_bitOffsetLow;
    hkAabb intAabb;
    intAabb.m_min.setAdd(aabb.m_min, offset);
    intAabb.m_max.setAdd(aabb.m_max, offset);
    intAabb.m_min.setMul(intAabb.m_min, intSpaceUtil.m_bitScale);
    intAabb.m_max.setMul(intAabb.m_max, intSpaceUtil.m_bitScale);
    hkVector4f intHalfExtents;
    intAabb.getHalfExtents(intHalfExtents);
    hkVector4f intOrigin;
    intAabb.getCenter(intOrigin);

    // Q14: Copy the direction after computing the bounds, then transform it in place.
    const hkVector4f direction = query.m_ray.m_direction;
    hkVector4f intDirection;
    intSpaceUtil.transformDirectionIntoIntSpace(direction, intDirection);
    hkcdRay intRay;
    setRayDirection(intRay, intDirection, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    intRay.m_origin = intOrigin;

    for (hkUint8 i = 0; i < m_numLayers; i++)
    {
        if (query.m_filter && !query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, i))
            continue;

        const hknpHybridBroadPhaseTree* tree = m_trees[i];
        hknpHybridBroadPhaseUtils::castShape(tree, tree->m_rootNodeIdx, intRay, intHalfExtents, query, queryToWorld,
            bodies, world, collector, startCollector);
    }
}
}   // namespace f4m_14178c460
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14178d910
// hknpHybridBroadPhase::getClosestPoints   hknphybridbroadphase.cpp:778
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178d920 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (shared layout + getKey helper)
static inline void hkAabb16_getKey(const hkAabb16& a, unsigned int& key) { key = (a.m_key1 << 16) | a.m_key; }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one used member)
class hkIntSpaceUtil
{
public:
    inline hkAabb restoreAabb(const hkAabb16& aabbI) const
    {
        hkAabb aabbOut;
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
        return aabbOut;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl
inline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, const hkVector4f& center, const hkVector4f& halfExtents)
{
    hkVector4f expandedMin; expandedMin.setSub(a.m_min, halfExtents);
    hkVector4f expandedMax; expandedMax.setAdd(a.m_max, halfExtents);

    hkVector4f projection;
    projection.setMin(expandedMax, center);
    projection.setMax(expandedMin, projection);

    return projection.distanceToSquared(center);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static inline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    inline char* getEnd() { return m_end.val(); }
    inline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    inline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    inline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    inline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    inline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->m_time0 = (unsigned int)__rdtsc();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: the convex radius at its offset; the rest is a gap named by its offset)
class hknpShape : public hkReferencedObject
{
public:
    virtual void unknownSlot020();
    virtual void unknownSlot028();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
    hkUint64 unknown028;
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t unknown040[4];
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    uint8_t unknown068[4];
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    uint8_t unknown072;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    uint8_t unknown07c[3];
    unsigned char m_shapeSizeDiv16;
    uint8_t unknown080[8];
    unsigned __int64 m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(struct hknpTriangleShape* queryTriangle, struct hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle), m_externallyAllocatedTriangles(true)
    {
    }

    inline ~hknpCollisionQueryContext();

    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    struct hknpTriangleShape* m_queryTriangle;
    struct hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the closest-points query: its members)
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (the dispatcher base: getClosestPoints)
class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryShapeIsBody, hknpCollisionQueryCollector* collector) const;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (getClosestPoints, the timed closest-points helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) // inlined at its call site, as in the game
    {
        hkMonitorStream* timerStream = hkMonitorStream::getInstancePtr();
        if (timerStream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream->getEnd());
            h->m_commandAndMonitor = "TtGetClosestPoints";
            h->m_time0 = (unsigned int)__rdtsc();
            timerStream->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(timerStream);

        hknpShapeQueryInfo queryShapeInfoWithConvexRadius(queryShapeInfo);
        queryShapeInfoWithConvexRadius.m_shapeConvexRadius = query.m_shape->m_convexRadius;

        hknpShapeQueryInfo targetShapeInfoWithConvexRadius(targetShapeInfo);
        targetShapeInfoWithConvexRadius.m_shapeConvexRadius = targetShape.m_convexRadius;

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        hknpShapeQueryInterface_setEOT(maxDist, &collector->m_earlyOutThreshold);

        queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryShapeInfoWithConvexRadius, &targetShape, targetShapeFilterData, targetShapeInfoWithConvexRadius, queryToTarget, false, collector);
    }
};

// src: PDB 1.10.155 (the triangle shape: its size; the rest is a gap named by its offset)
struct hknpTriangleShape : public hkReferencedObject
{
    uint8_t unknown010[0xe0];
};

// src: PDB 1.10.155 (the in-place triangle shape: its buffer and constructor)
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius = 0.0f);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

// src: PDB 1.10.155 (the hybrid tree: its node, leaf data, node manager and members at their offsets)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };

        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }

        AabbTreeBox m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        uint8_t unknown01c[4];
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };

    class NodeManager
    {
    public:
        const Node* getNode(unsigned int idx) const { return &m_nodes[idx]; }
        Node* getNode(unsigned int idx) { return &m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    const Node* getNode(unsigned int idx) const { return m_nodeManager.getNode(idx); }

    template <typename Visitor>
    static void closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    uint8_t unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PDB 1.10.155 (the context destructor)
__forceinline hknpCollisionQueryContext::~hknpCollisionQueryContext()
{
    if (!m_externallyAllocatedTriangles)
    {
        m_queryTriangle->removeReference();
        m_targetTriangle->removeReference();
    }
}

// src: PDB 1.10.155 (the world: the dispatcher and the shape tag codec at their offsets; the rest is a gap named by its offset)
class hknpWorld : public hkReferencedObject
{
public:
    uint8_t unknown010[0x1f0];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    uint8_t unknown208[0x430];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    uint8_t unknown640[0x90];
};

namespace
{
    // src: PC_PDB_2019 `anonymous-namespace'::ClosestPointVisitor (members at their offsets); constructor signature from PC_PDB_2019 0x1417986a0
    struct ClosestPointVisitor
    {
        hkVector4f m_queryStartPoint;
        hkVector4f m_posInWorldSpace;
        hkVector4f m_halfExtentInWorldSpace;
        hkSimdFloat32 m_maxDistSquared;
        hknpInplaceTriangleShape m_queryTriangle;
        hknpInplaceTriangleShape m_targetTriangle;
        hknpCollisionQueryContext m_queryContext;
        const hknpClosestPointsQuery& m_query;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        hknpShapeQueryInfo m_queryShapeInfo;
        const hkIntSpaceUtil& m_intSpaceUtil;

        ClosestPointVisitor(const hknpClosestPointsQuery& query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hknpBody* bodies, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector)
            : m_posInWorldSpace(posInWorldSpace)
            , m_halfExtentInWorldSpace(halfExtentInWorldSpace)
            , m_queryContext(m_queryTriangle.getTriangleShape(), m_targetTriangle.getTriangleShape())
            , m_query(query)
            , m_bodies(bodies)
            , m_collector(collector)
            , m_intSpaceUtil(intSpaceUtil)
        {
        }

        hkSimdFloat32 maxDistSquared() const { return m_maxDistSquared; }

        // Q14: Return the expanded corners together to retain one aligned half-extent load.
        inline hkAabb getExpandedBounds(const hkAabb16& aabb16, const hkVector4f& extent) const
        {
            const hkAabb aabb = m_intSpaceUtil.restoreAabb(aabb16);
            hkVector4f expandedMin;
            expandedMin.setSub(aabb.m_min, extent);
            hkVector4f expandedMax;
            expandedMax.m_quad = _mm_add_ps(
                _mm_load_ps(reinterpret_cast<const float*>(&aabb.m_max)),
                _mm_load_ps(reinterpret_cast<const float*>(&extent)));
            return hkAabb(expandedMin, expandedMax);
        }

        __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData)
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetShapeFilterData;

            const int numAabbs = leafData.m_numAabbs;
            for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
            {
                const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

                hkAabb bounds = getExpandedBounds(aabb16, m_halfExtentInWorldSpace);
                hkVector4f projection;
                projection.setMin(bounds.m_max, m_posInWorldSpace);
                projection.setMax(bounds.m_min, projection);
                projection.sub(m_posInWorldSpace);
                // Q14: Reuse the lower corner for the squared displacement after clamping.
                bounds.m_min.setMul(projection, projection);
                if (bounds.m_min.horizontalAdd<3>().isGreater(m_maxDistSquared))
                {
                    continue;
                }

                unsigned int targetBodyId;
                hkAabb16_getKey(aabb16, targetBodyId);
                const hknpBody* body = &m_bodies[targetBodyId];
                const hknpBody* queryBody = m_query.m_body;

                if (queryBody && (body->m_id == queryBody->m_id))
                {
                    continue;
                }

                if (m_query.m_filter)
                {
                    if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, queryBody->m_id, body->m_id))
                    {
                        continue;
                    }
                    if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query.m_filterData, *body))
                    {
                        continue;
                    }
                }

                const hknpShape* targetShape = body->m_shape;
                targetShapeFilterData.setFromBody(*body);
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, body, targetShape, &targetShapeFilterData);

                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_body = body;
                targetShapeInfo.m_shapeToWorld = &body->m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

                hknpShapeQueryInterface::getClosestPoints(&m_queryContext, m_query, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);

                m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
            }
        }
    };
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.inl (closestPoint)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
template <typename Visitor>
__forceinline void hknpHybridAabbTree<AabbTreeNodeIndex, AabbTreeLeafIndex, AabbTreeBox>::closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor)
{
    if (tree->m_rootNodeIdx == 0x7fffffff)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;
    while (true)
    {
        const Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];
            const Node* node0 = tree->getNode(iIdx0);
            const Node* node1 = tree->getNode(iIdx1);

            hkAabb aabb0 = intSpaceUtil.restoreAabb(node0->m_volume);
            hkAabb aabb1 = intSpaceUtil.restoreAabb(node1->m_volume);

            const hkSimdFloat32 maxDist = visitor.maxDistSquared();
            hkSimdFloat32 squaredDist0 = hkcdAabbAabbDistanceSquared(aabb0, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect0 = squaredDist0.isLessEqual(maxDist);

            hkSimdFloat32 squaredDist1 = hkcdAabbAabbDistanceSquared(aabb1, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect1 = squaredDist1.isLessEqual(maxDist);

            if ((intersect0 & intersect1) != 0)
            {
                if (squaredDist0 < squaredDist1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const unsigned int leafIdx = node->m_leafData.m_leafArrayIdx;
            visitor.visit(tree->m_leafDatas[leafIdx]);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}

class hknpBroadPhaseConfig;

// src: PDB 1.10.155 (the broad phase base)
class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
};

// src: PDB 1.10.155 (the hybrid broad phase: the trees and the layer count at their offsets)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;

    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;
    uint8_t unknown078[0x18];  // m_dirtyBodies (hkBitField)
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    class hknpHybridBroadPhaseTaskContext* m_taskContext;
};

// src: PC_PDB_2019 0x14178d920
void hknpHybridBroadPhase::getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const
{
    hkAabb queryShapeAabb;
    query.m_shape->calcAabb(queryShapeTransform, queryShapeAabb);

    hkVector4f halfExtent;
    hkVector4f center;
    queryShapeAabb.getCenter(center);
    queryShapeAabb.getHalfExtents(halfExtent);

    for (unsigned char i = 0; i < m_numLayers; i++)
    {
        if (query.m_filter && !query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, i))
        {
            continue;
        }

        // Q14: Read the root before constructing the per-layer visitor.
        const Tree* tree = m_trees[i];
        const unsigned int rootNodeIdx = tree->m_rootNodeIdx;
        {
            ClosestPointVisitor visitor(query, center, halfExtent, bodies, intSpaceUtil, collector);
            visitor.m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
            visitor.m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
            visitor.m_queryShapeInfo.m_body = query.m_body;
            visitor.m_queryShapeInfo.m_rootShape = query.m_shape;
            visitor.m_queryShapeInfo.m_shapeToWorld = &queryShapeTransform;
            hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
            maxDist.setMin(maxDist, collector->m_earlyOutThreshold);
            visitor.m_maxDistSquared = maxDist * maxDist;
            Tree::closestPoint(tree, rootNodeIdx, center, halfExtent, intSpaceUtil, visitor);
        }
    }
}
}   // namespace f4m_14178d920
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141791230
// hknpHybridBroadPhaseUtils::update   hknphybridbroadphaseutils.cxx:1338
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141791240 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpThreadContext;

struct hknpBodyIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(hkUint32 v) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(static_cast<int>(v)) {}
    explicit __forceinline hknpBodyId(int v) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(v) {}
};

struct __declspec(align(16)) hkAabb16
{
    void setExtents(const hkAabb16*, int);
    void setExtentsOfCenters(const hkAabb16*, int);

    __forceinline void set(const hkAabb16& other)
    {
        *this = other;
    }

    __forceinline void setEmpty()
    {
        m_min[0] = m_min[1] = m_min[2] = 0xffff;
        m_max[0] = m_max[1] = m_max[2] = 0;
        m_key = 0;
        m_key1 = 0;
    }

    __forceinline void getKey(unsigned int& keyOut) const
    {
        keyOut = (static_cast<unsigned int>(m_key1) << 16) | static_cast<unsigned int>(m_key);
    }

    __forceinline void setKey(unsigned int key)
    {
        m_key = static_cast<unsigned short>(key);
        m_key1 = static_cast<unsigned short>(key >> 16);
    }

    __forceinline void getExtent(unsigned int e[3]) const
    {
        e[0] = m_max[0] - m_min[0];
        e[1] = m_max[1] - m_min[1];
        e[2] = m_max[2] - m_min[2];
    }

    __forceinline void getCenter2(unsigned int c[3]) const
    {
        c[0] = m_max[0] + m_min[0];
        c[1] = m_max[1] + m_min[1];
        c[2] = m_max[2] + m_min[2];
    }

    __forceinline void includeAabb(const hkAabb16& in)
    {
        m_max[0] = hkMath::max2(m_max[0], in.m_max[0]);
        m_max[1] = hkMath::max2(m_max[1], in.m_max[1]);
        m_max[2] = hkMath::max2(m_max[2], in.m_max[2]);
        m_min[0] = hkMath::min2(m_min[0], in.m_min[0]);
        m_min[1] = hkMath::min2(m_min[1], in.m_min[1]);
        m_min[2] = hkMath::min2(m_min[2], in.m_min[2]);
    }

    __forceinline void includePoint(unsigned int c[3])
    {
        m_max[0] = hkMath::max2(m_max[0], static_cast<unsigned short>(c[0]));
        m_max[1] = hkMath::max2(m_max[1], static_cast<unsigned short>(c[1]));
        m_max[2] = hkMath::max2(m_max[2], static_cast<unsigned short>(c[2]));
        m_min[0] = hkMath::min2(m_min[0], static_cast<unsigned short>(c[0]));
        m_min[1] = hkMath::min2(m_min[1], static_cast<unsigned short>(c[1]));
        m_min[2] = hkMath::min2(m_min[2], static_cast<unsigned short>(c[2]));
    }

    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    unsigned char m_remainingBodyState[48];
};

namespace hkRadixSort
{
    struct SortData32
    {
        unsigned int m_key;
        int m_data;
    };
}

class Less
{
public:
    bool operator()(const hkRadixSort::SortData32& a, const hkRadixSort::SortData32& b) const
    {
        return a.m_key < b.m_key;
    }
};

namespace hkAlgorithm
{
    template <class T>
    __forceinline void swap(T& a, T& b)
    {
        T t = a;
        a = b;
        b = t;
    }
    template <class T> void insertionSort(T* data, int size);
    template <class T, class Compare> void quickSortRecursive(T* data, int first, int last, Compare less);

    template <class T, class Compare>
    __forceinline void quickSort(T* data, int size, Compare less)
    {
        if (size > 1)
            quickSortRecursive(data, 0, size - 1, less);
    }
}

template <class Index, class Key, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            Index m_childIdx[2];
        };

        struct NodeLeafType
        {
            Index m_leafArrayIdx;
            Index m_leafFlg;
        };

        __forceinline bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }
        __forceinline Index getChildIdx(int idx) const { return m_nodeData.m_childIdx[idx]; }
        __forceinline void setChild(int idx, Index childIdx) { m_nodeData.m_childIdx[idx] = childIdx; }

        Aabb m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };

    struct LeafData
    {
        __forceinline void incrementAge() { ++m_age; }
        __forceinline void calcLeafAabb(Aabb& aabbOut) const { aabbOut.setExtents(m_aabbs, m_numAabbs); }

        int m_numAabbs;
        unsigned int m_age;
        Aabb m_aabbs[31];
    };

    class NodeManager
    {
    public:
        void reserve(Index count);
        void removeAt(Index index);
        Node* newNode(Index& newNodeIdx);
        __forceinline Node* getNode(Index index) { return &m_nodes[index]; }

        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    };

    __forceinline Node* getNode(Index index) { return m_nodeManager.getNode(index); }
    __forceinline Node* getChild(const Node* node, int childIdx) { return m_nodeManager.getNode(node->m_nodeData.m_childIdx[childIdx]); }
    __forceinline Node* getRootNodeNonZero() { return m_nodeManager.getNode(m_rootNodeIdx); }

    __forceinline void deallocateLeafDataIdx(Index index)
    {
        m_freeLeafDataIdx.pushBack(index);
        --m_numLeaves;
    }

    static void collectNodes(Index root, const hknpHybridAabbTree* tree,
                             hkArray<Index>* internals, hkArray<Index>* leaves);
    int fixupVolume(Node* root);

    NodeManager m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<Index> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> HybridTree;

template <class Index, class Key, class Aabb>
class TraverseHelper
{
public:
    typedef hknpHybridAabbTree<Index, Key, Aabb> Tree;
    typedef typename Tree::Node Node;

    struct LevelData
    {
        int m_startIdx;
        int m_numLeft;
        int m_numRight;
        int m_lIdx;
        int m_rIdx;
    };

    TraverseHelper(int numLeaves, Node* root, const Tree* tree);
    ~TraverseHelper();

    __forceinline int getLeftStartIdx(int idx) const { return m_treeStructure[idx].m_startIdx; }
    __forceinline int getRightStartIdx(int idx) const { return m_treeStructure[idx].m_startIdx + m_treeStructure[idx].m_numLeft; }
    __forceinline int getNumLeft(int idx) const { return m_treeStructure[idx].m_numLeft; }
    __forceinline int getNumRight(int idx) const { return m_treeStructure[idx].m_numRight; }

    hkInplaceArray<LevelData, 32, hkContainerTempAllocator> m_treeStructure;
    hkInplaceArray<const Node*, 128, hkContainerTempAllocator> m_leaves;
    const Tree* m_tree;
};

class UpdateHelper
{
public:
    __forceinline UpdateHelper(int numLeaves, int freeListSize,
                               const hkArrayBase<const HybridTree::Node*>& leaves)
    {
        m_idxMap.setSize(freeListSize);
        m_leafSpace.setSize(numLeaves);
        m_leafOpened.setSize(numLeaves);

        for (int i = 0; i < leaves.getSize(); ++i)
            m_idxMap[leaves[i]->m_leafData.m_leafArrayIdx] = i;
        for (int i = 0; i < numLeaves; ++i)
            m_leafOpened[i] = 0;
    }

    ~UpdateHelper();

    __forceinline hkAabb16& getAabb(unsigned int leafIdx) { return m_leafSpace[m_idxMap[leafIdx]]; }
    __forceinline const hkAabb16& getAabb(unsigned int leafIdx) const { return m_leafSpace[m_idxMap[leafIdx]]; }
    __forceinline char& getLeafOpened(unsigned int leafIdx) { return m_leafOpened[m_idxMap[leafIdx]]; }
    __forceinline char getLeafOpened(unsigned int leafIdx) const { return m_leafOpened[m_idxMap[leafIdx]]; }

    hkInplaceArray<int, 128, hkContainerTempAllocator> m_idxMap;
    hkInplaceArray<char, 1024, hkContainerTempAllocator> m_leafOpened;
    hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator> m_leafSpace;
};

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <class T>
class hkFixedArray
{
public:
    __forceinline hkFixedArray() {}
    __forceinline hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }
    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }

protected:
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = "")
    {
        this->m_data = hkAllocateStack<T>(capacity, what);
        this->m_size = capacity;
    }

    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack(this->m_data.val(), this->m_size.val());
    }
};

struct KeyCenter2
{
    hknpBodyId m_key;
    unsigned int m_center2[3];
};

struct UpdateWorkStruct
{
    unsigned int m_nodeIdx;
    int m_bufferStartIdx;
    int m_numValidEntries;
    int m_bufferSize;
    int m_writeIdxBufferIdx;
    int m_tHelperIdx;
};

struct BuildWorkStruct
{
    unsigned int m_nodeIdx;
    KeyCenter2* m_singleBodyInfos;
    int m_numSingleBodies;
    int m_bufferSize;
};

class hknpHybridBroadPhaseUtils
{
public:
    static void update(hknpThreadContext* threadContext, HybridTree* tree, hknpBody* bodies,
                       hkAabb16* previousAabbsCurrentlyUnused, bool staticBodies, int numLeavesToUpdate);
    static void buildInternal(HybridTree* tree, unsigned int rootIdx, hkAabb16& rootSpace,
                              hknpBody* bodies, hknpBodyId* ids, int numObjects);
    static void buildLeaf(HybridTree* tree, unsigned int node, hknpBody* bodies, hknpBodyId* ids, int size);
};

static_assert(sizeof(hknpBody) == 144 && offsetof(hknpBody, m_aabb) == 0x50, "hknpBody layout");
static_assert(sizeof(HybridTree::Node) == 32 && sizeof(HybridTree::LeafData) == 512, "tree record layout");
static_assert(offsetof(HybridTree, m_rootNodeIdx) == 0x20 && offsetof(HybridTree, m_numObjPerLeaf) == 0x50, "tree layout");
static_assert(offsetof(UpdateHelper, m_leafSpace) == 0x620, "update helper layout");
static_assert(sizeof(hkLocalBuffer<KeyCenter2>) == 16, "hkLocalBuffer size");
static_assert(sizeof(hknpBodyId) == 4, "hknpBodyId size");

static __forceinline void includeCentersToAabb(KeyCenter2* idxStart, int numIdx, hkAabb16& aabbInOut)
{
    for (int i = 0; i < numIdx; ++i)
    {
        unsigned int center[3];
        center[0] = idxStart[i].m_center2[0] >> 1;
        center[1] = idxStart[i].m_center2[1] >> 1;
        center[2] = idxStart[i].m_center2[2] >> 1;
        aabbInOut.includePoint(center);
    }
}

static __forceinline int getMajorAxis(const unsigned int extent[3])
{
    int majorAxis = extent[0] < extent[1] ? 1 : 0;
    if (extent[majorAxis] < extent[2])
        majorAxis = 2;
    return majorAxis;
}

static __forceinline void buildLeafIncremental(HybridTree::Node* node, HybridTree::LeafData& leaf, hknpBody*)
{
    leaf.calcLeafAabb(node->m_volume);
    hkAlgorithm::insertionSort(leaf.m_aabbs, leaf.m_numAabbs);
}

static __forceinline void recomputeLeafCSpaces(HybridTree* tree, const HybridTree::Node* leaf,
                                               UpdateHelper& uHelper, const HybridTree::LeafData* leafDatas)
{
    const unsigned int leafIdx = leaf->m_leafData.m_leafArrayIdx;
    const HybridTree::LeafData& thisLeaf = leafDatas[leafIdx];
    if (thisLeaf.m_numAabbs != 0) {
        hkAabb16& aabb = uHelper.getAabb(leafIdx);
        aabb.setExtentsOfCenters(thisLeaf.m_aabbs, thisLeaf.m_numAabbs);
        aabb.m_key = 0;
    } else {
        char& isOpened = uHelper.getLeafOpened(leafIdx);
        tree->deallocateLeafDataIdx(leafIdx);
        isOpened = 1;
    }
}

static __forceinline void fillKeysWithLeafData(const HybridTree::LeafData& leafData, KeyCenter2* idxStartBufferOut)
{
    for (int i = 0; i < leafData.m_numAabbs; ++i) {
        unsigned int key;
        leafData.m_aabbs[i].getKey(key);
        idxStartBufferOut->m_key = hknpBodyId(key);
        leafData.m_aabbs[i].getCenter2(idxStartBufferOut->m_center2);
        idxStartBufferOut++;
    }
}

// src: PC_PDB_2019 0x141791240
void hknpHybridBroadPhaseUtils::update(hknpThreadContext*, HybridTree* tree, hknpBody* bodies,
                                      hkAabb16*, bool staticBodies, const int numLeavesToUpdate)
{
    if (tree->m_rootNodeIdx == 0x7fffffff || tree->m_numObjects == 0)
        return;

    tree->m_nodeManager.reserve(4 * tree->m_numLeaves);
    TraverseHelper<unsigned int, unsigned int, hkAabb16> tHelper(tree->m_numLeaves, tree->getRootNodeNonZero(), tree);
    const hkInplaceArray<const HybridTree::Node*, 128, hkContainerTempAllocator>& leaves = tHelper.m_leaves;
    unsigned int maxLeafIdx = 0;
    for (int i = 0; i < leaves.getSize(); ++i)
        maxLeafIdx = hkMath::max2(maxLeafIdx, leaves[i]->m_leafData.m_leafArrayIdx);
    const int numLeaves = tree->m_numLeaves;
    UpdateHelper uHelper(numLeaves, maxLeafIdx + 1, leaves);

    if (!staticBodies) {
        for (int i = 0; i < tree->m_numLeaves; ++i) {
            HybridTree::LeafData* __restrict leaf = &tree->m_leafDatas[leaves[i]->m_leafData.m_leafArrayIdx];
            const int numAabbs = leaf->m_numAabbs;
            int j = 0;
            for (; j < (numAabbs & ~1); j += 2) {
                unsigned int idx0, idx1;
                leaf->m_aabbs[j].getKey(idx0);
                leaf->m_aabbs[j + 1].getKey(idx1);
                leaf->m_aabbs[j].set(bodies[idx0].m_aabb);
                leaf->m_aabbs[j + 1].set(bodies[idx1].m_aabb);
                leaf->m_aabbs[j].setKey(idx0);
                leaf->m_aabbs[j + 1].setKey(idx1);
            }
            for (; j < numAabbs; ++j) {
                unsigned int idx;
                leaf->m_aabbs[j].getKey(idx);
                leaf->m_aabbs[j].set(bodies[idx].m_aabb);
                leaf->m_aabbs[j].setKey(idx);
            }
        }
    }

    if (tree->m_numLeaves > numLeavesToUpdate) {
        hkLocalArray<hkRadixSort::SortData32> sortDatas(leaves.getSize());
        sortDatas.setSize(leaves.getSize());
        for (int i = 0; i < leaves.getSize(); ++i) {
            HybridTree::LeafData& leafData = tree->m_leafDatas[leaves[i]->m_leafData.m_leafArrayIdx];
            sortDatas[i].m_key = leafData.m_age;
            sortDatas[i].m_data = i;
            leafData.incrementAge();
        }
        hkAlgorithm::quickSort(sortDatas.begin(), sortDatas.getSize(), Less());
        for (int i = leaves.getSize() - numLeavesToUpdate; i < leaves.getSize(); ++i)
            tree->m_leafDatas[leaves[sortDatas[i].m_data]->m_leafData.m_leafArrayIdx].m_age = 0;
    }

    for (int i = 0; i < leaves.getSize(); ++i) {
        const HybridTree::Node* leaf = leaves[i];
        HybridTree::LeafData& leafData = tree->m_leafDatas[leaf->m_leafData.m_leafArrayIdx];
        recomputeLeafCSpaces(tree, leaf, uHelper, tree->m_leafDatas.begin());
        if (!staticBodies && leafData.m_age != 0)
            buildLeafIncremental(const_cast<HybridTree::Node*>(leaf), leafData, bodies);
    }

    hkArray<BuildWorkStruct, hkContainerTempAllocator> buildWorks;
    buildWorks.reserve(tree->m_numLeaves);
    hkLocalBuffer<KeyCenter2> singleBodyBuffer[2] = {
        hkLocalBuffer<KeyCenter2>(tree->m_numObjects),
        hkLocalBuffer<KeyCenter2>(tree->m_numObjects)
    };
    hkInplaceArray<UpdateWorkStruct, 64, hkContainerTempAllocator> stack;
    {
        UpdateWorkStruct* rootWork = stack.expandByUnchecked(1);
        rootWork->m_nodeIdx = tree->m_rootNodeIdx;
        rootWork->m_bufferStartIdx = 0;
        rootWork->m_numValidEntries = 0;
        rootWork->m_bufferSize = tree->m_numObjects;
        rootWork->m_writeIdxBufferIdx = 0;
        rootWork->m_tHelperIdx = 0;
    }
    hkInplaceArray<unsigned int, 64, hkContainerTempAllocator> toDeleteRootNodes;

    do {
        UpdateWorkStruct thisWork = stack.back();
        stack.popBack();
        const int readBufferIdx = thisWork.m_writeIdxBufferIdx ^ 1;
        HybridTree::Node* const thisWorkNode = tree->getNode(thisWork.m_nodeIdx);
        if (thisWorkNode->isLeaf() || thisWork.m_bufferSize <= tree->m_numObjPerLeaf) {
            BuildWorkStruct& bWork = buildWorks.expandOne();
            bWork.m_nodeIdx = thisWork.m_nodeIdx;
            bWork.m_singleBodyInfos = &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx];
            bWork.m_numSingleBodies = thisWork.m_numValidEntries;
            bWork.m_bufferSize = thisWork.m_bufferSize;
            continue;
        }

        int numObjInChildTrees[2] = { 0, 0 };
        int numOpenedInChild[2] = { 0, 0 };
        const HybridTree::Node* const* childLeaves[2] = {
            &leaves[tHelper.getLeftStartIdx(thisWork.m_tHelperIdx)],
            &leaves[tHelper.getRightStartIdx(thisWork.m_tHelperIdx)]
        };
        const int numLeavesArr[2] = {
            tHelper.getNumLeft(thisWork.m_tHelperIdx),
            tHelper.getNumRight(thisWork.m_tHelperIdx)
        };
        hkAabb16 childCenterSpaces[2];
        childCenterSpaces[0].setEmpty();
        for (int i = 0; i < numLeavesArr[0]; ++i) {
            const unsigned int leafIdx = childLeaves[0][i]->m_leafData.m_leafArrayIdx;
            if (!uHelper.getLeafOpened(leafIdx)) {
                numObjInChildTrees[0] += tree->m_leafDatas[leafIdx].m_numAabbs;
                childCenterSpaces[0].includeAabb(uHelper.getAabb(leafIdx));
            }
        }
        childCenterSpaces[1].setEmpty();
        for (int i = 0; i < numLeavesArr[1]; ++i) {
            const unsigned int leafIdx = childLeaves[1][i]->m_leafData.m_leafArrayIdx;
            if (!uHelper.getLeafOpened(leafIdx)) {
                numObjInChildTrees[1] += tree->m_leafDatas[leafIdx].m_numAabbs;
                childCenterSpaces[1].includeAabb(uHelper.getAabb(leafIdx));
            }
        }

        hkAabb16 centerSpace = childCenterSpaces[0];
        centerSpace.includeAabb(childCenterSpaces[1]);
        includeCentersToAabb(&singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx], thisWork.m_numValidEntries, centerSpace);

        unsigned int extent[3];
        centerSpace.getExtent(extent);
        const int majorAxis = getMajorAxis(extent);
        const unsigned int centerR = (centerSpace.m_max[majorAxis] >> 1) + (centerSpace.m_min[majorAxis] >> 1);
        const unsigned int centerMod = extent[majorAxis] >> 4;
        const unsigned int centerRPlus = centerR + (extent[majorAxis] >> 4);

        if (childCenterSpaces[0].m_max[majorAxis] > centerRPlus) {
            for (int i = 0; i < numLeavesArr[0]; ++i) {
                const unsigned int leafIdx = childLeaves[0][i]->m_leafData.m_leafArrayIdx;
                char& isOpened = uHelper.getLeafOpened(leafIdx);
                if (tree->m_leafDatas[leafIdx].m_age != 0)
                    continue;
                if (isOpened)
                    continue;
                if (uHelper.getAabb(leafIdx).m_max[majorAxis] > centerRPlus) {
                    const HybridTree::LeafData& leafData = tree->m_leafDatas[leafIdx];
                    fillKeysWithLeafData(leafData, &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_numValidEntries]);
                    numOpenedInChild[0] += leafData.m_numAabbs;
                    thisWork.m_numValidEntries += leafData.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                    isOpened = 1;
                }
            }
        }
        if (childCenterSpaces[1].m_min[majorAxis] < centerR - centerMod) {
            for (int i = 0; i < numLeavesArr[1]; ++i) {
                const unsigned int leafIdx = childLeaves[1][i]->m_leafData.m_leafArrayIdx;
                char& isOpened = uHelper.getLeafOpened(leafIdx);
                if (tree->m_leafDatas[leafIdx].m_age != 0)
                    continue;
                if (isOpened)
                    continue;
                if (uHelper.getAabb(leafIdx).m_min[majorAxis] < centerR - centerMod) {
                    const HybridTree::LeafData& leafData = tree->m_leafDatas[leafIdx];
                    fillKeysWithLeafData(leafData, &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_numValidEntries]);
                    numOpenedInChild[1] += leafData.m_numAabbs;
                    thisWork.m_numValidEntries += leafData.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                    isOpened = 1;
                    numObjInChildTrees[1] -= leafData.m_numAabbs;
                }
            }
        }

        KeyCenter2* const starts[2] = {
            &singleBodyBuffer[thisWork.m_writeIdxBufferIdx][thisWork.m_bufferStartIdx],
            &singleBodyBuffer[thisWork.m_writeIdxBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_bufferSize - numObjInChildTrees[1] - 1]
        };
        KeyCenter2* leftEntry = starts[0];
        KeyCenter2* rightEntry = starts[1];
        const unsigned int centerR2 = centerR + centerR;
        for (int i = 0; i < thisWork.m_numValidEntries; ++i) {
            const KeyCenter2 thisData = singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + i];
            if (thisData.m_center2[majorAxis] <= centerR2) {
                *leftEntry = thisData;
                leftEntry++;
            } else {
                *rightEntry = thisData;
                rightEntry--;
            }
        }

        const int rightStartIdx = thisWork.m_bufferStartIdx + static_cast<int>(rightEntry - starts[0]) + 1;
        UpdateWorkStruct childWorks[2];
        childWorks[0].m_bufferStartIdx = thisWork.m_bufferStartIdx;
        childWorks[0].m_numValidEntries = static_cast<int>(leftEntry - starts[0]);
        childWorks[0].m_bufferSize = rightStartIdx - thisWork.m_bufferStartIdx;
        childWorks[0].m_writeIdxBufferIdx = readBufferIdx;
        childWorks[0].m_nodeIdx = thisWorkNode->getChildIdx(0);
        childWorks[0].m_tHelperIdx = tHelper.m_treeStructure[thisWork.m_tHelperIdx].m_lIdx;

        childWorks[1].m_bufferStartIdx = rightStartIdx;
        childWorks[1].m_numValidEntries = static_cast<int>(starts[1] - rightEntry);
        childWorks[1].m_bufferSize = thisWork.m_bufferSize - childWorks[0].m_bufferSize;
        childWorks[1].m_writeIdxBufferIdx = readBufferIdx;
        childWorks[1].m_nodeIdx = thisWorkNode->getChildIdx(1);
        childWorks[1].m_tHelperIdx = tHelper.m_treeStructure[thisWork.m_tHelperIdx].m_rIdx;

        const unsigned int childIdx[2] = {
            thisWorkNode->getChildIdx(0),
            thisWorkNode->getChildIdx(1)
        };
        HybridTree::Node* childNode[2] = {
            tree->getChild(thisWorkNode, 0),
            tree->getChild(thisWorkNode, 1)
        };

        if (childWorks[0].m_bufferSize == 0) {
            *thisWorkNode = *childNode[1];
            childWorks[1].m_nodeIdx = thisWork.m_nodeIdx;
            tree->m_nodeManager.removeAt(childIdx[1]);
            toDeleteRootNodes.pushBack(childIdx[0]);
        }
        if (childWorks[1].m_bufferSize == 0) {
            *thisWorkNode = *childNode[0];
            childWorks[0].m_nodeIdx = thisWork.m_nodeIdx;
            tree->m_nodeManager.removeAt(childIdx[0]);
            toDeleteRootNodes.pushBack(childIdx[1]);
        }
        if (childWorks[0].m_bufferSize != 0)
            stack.pushBack(childWorks[0]);
        if (childWorks[1].m_bufferSize != 0)
            stack.pushBack(childWorks[1]);
    } while (stack.getSize() != 0);

    for (int i = 0; i < toDeleteRootNodes.getSize(); ++i) {
        hkLocalArray<unsigned int> internals(tree->m_numLeaves);
        hkLocalArray<unsigned int> leaves(tree->m_numLeaves);
        HybridTree::collectNodes(toDeleteRootNodes[i], tree, &internals, &leaves);
        for (int il = 0; il < leaves.getSize(); ++il)
            tree->m_nodeManager.removeAt(leaves[il]);
        for (int il = 0; il < internals.getSize(); ++il)
            tree->m_nodeManager.removeAt(internals[il]);
    }

    while (buildWorks.getSize() != 0) {
        BuildWorkStruct buildWork = buildWorks.back();
        buildWorks.popBack();
        HybridTree::Node* const buildWorkNode = tree->getNode(buildWork.m_nodeIdx);
        if (buildWork.m_numSingleBodies == 0 && buildWorkNode->isLeaf()) {
            HybridTree::LeafData& thisLeaf = tree->m_leafDatas[buildWorkNode->m_leafData.m_leafArrayIdx];
            if (!staticBodies && thisLeaf.m_age == 0)
                buildLeafIncremental(buildWorkNode, thisLeaf, bodies);
            continue;
        }

        const bool haveToBuild = buildWork.m_bufferSize > tree->m_numObjPerLeaf;
        hkAabb16 localRootCenterSpace;
        localRootCenterSpace.setEmpty();
        if (haveToBuild)
            includeCentersToAabb(buildWork.m_singleBodyInfos, buildWork.m_numSingleBodies, localRootCenterSpace);

        hkLocalArray<unsigned int> leaves(tree->m_numLeaves + 1);
        hkLocalArray<unsigned int> internals(tree->m_numLeaves);
        if (buildWorkNode->isLeaf())
            leaves.pushBackUnchecked(buildWork.m_nodeIdx);

        hkArray<hknpBodyId, hkContainerTempAllocator> thisIdxBuffer(buildWork.m_numSingleBodies);
        thisIdxBuffer.reserve(buildWork.m_bufferSize);
        for (int i = 0; i < buildWork.m_numSingleBodies; ++i)
            thisIdxBuffer[i] = buildWork.m_singleBodyInfos[i].m_key;

        for (int child = 0; child < 2; ++child) {
            if (!buildWorkNode->isLeaf())
                HybridTree::collectNodes(buildWorkNode->m_nodeData.m_childIdx[child], tree, &internals, &leaves);
            for (int ileaf = 0; ileaf < leaves.getSize(); ++ileaf) {
                const unsigned int leafIdx = tree->getNode(leaves[ileaf])->m_leafData.m_leafArrayIdx;
                if (!uHelper.getLeafOpened(leafIdx)) {
                    if (haveToBuild)
                        localRootCenterSpace.includeAabb(uHelper.getAabb(leafIdx));
                    const HybridTree::LeafData& thisLeaf = tree->m_leafDatas[leafIdx];
                    for (int ie = 0; ie < thisLeaf.m_numAabbs; ++ie) {
                        unsigned int key;
                        thisLeaf.m_aabbs[ie].getKey(key);
                        const hknpBodyId bid(key);
                        thisIdxBuffer.pushBackUnchecked(bid);
                    }
                    buildWork.m_numSingleBodies += thisLeaf.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                }
                if (buildWork.m_nodeIdx != leaves[ileaf])
                    tree->m_nodeManager.removeAt(leaves[ileaf]);
            }
            for (int iInt = 0; iInt < internals.getSize(); ++iInt)
                tree->m_nodeManager.removeAt(internals[iInt]);
            leaves.clear();
            internals.clear();
        }

        if (haveToBuild)
            buildInternal(tree, buildWork.m_nodeIdx, localRootCenterSpace, bodies, thisIdxBuffer.begin(), buildWork.m_numSingleBodies);
        else
            buildLeaf(tree, buildWork.m_nodeIdx, bodies, thisIdxBuffer.begin(), buildWork.m_numSingleBodies);
    }

    tree->fixupVolume(tree->getRootNodeNonZero());
}

struct OptimizeStruct
{
    hkAabb16 m_centerSpace;
    int m_leafStartIdx;
    int m_numLeaves;
    unsigned int m_internalNodeIdx;
    int m_childIdx;
};

static __forceinline void setEmpty(unsigned int max[3], unsigned int min[3])
{
    max[0] = max[1] = max[2] = 0;
    min[0] = min[1] = min[2] = 0xffffffff;
}

static __forceinline void includePoint(unsigned int max[3], unsigned int min[3], unsigned int p[3])
{
    max[0] = hkMath::max2(max[0], p[0]);
    max[1] = hkMath::max2(max[1], p[1]);
    max[2] = hkMath::max2(max[2], p[2]);
    min[0] = hkMath::min2(min[0], p[0]);
    min[1] = hkMath::min2(min[1], p[1]);
    min[2] = hkMath::min2(min[2], p[2]);
}

static __forceinline void setToAabb16(unsigned int max2[3], unsigned int min2[3], hkAabb16& out)
{
    out.m_max[0] = static_cast<unsigned short>(max2[0] >> 1);
    out.m_max[1] = static_cast<unsigned short>(max2[1] >> 1);
    out.m_max[2] = static_cast<unsigned short>(max2[2] >> 1);
    out.m_min[0] = static_cast<unsigned short>(min2[0] >> 1);
    out.m_min[1] = static_cast<unsigned short>(min2[1] >> 1);
    out.m_min[2] = static_cast<unsigned short>(min2[2] >> 1);
}

static __forceinline void splitInto2(HybridTree* tree, const hkAabb16& centerSpace, hknpBody* bodies, hknpBodyId* ids,
                                     int leafStartIdx, int numLeaves, hkAabb16& leftCSpace, hkAabb16& rightCSpace,
                                     int& numChildrenLeft, int& numChildrenRight)
{
    (void)tree;
    unsigned int leftMax[3], leftMin[3];
    unsigned int rightMax[3], rightMin[3];
    setEmpty(leftMax, leftMin);
    setEmpty(rightMax, rightMin);

    unsigned int extentV[3];
    centerSpace.getExtent(extentV);
    const int majorAxis = getMajorAxis(extentV);
    const unsigned int center2 = centerSpace.m_min[majorAxis] + centerSpace.m_max[majorAxis];

    int l;
    if (extentV[majorAxis] > 1)
    {
        l = leafStartIdx;
        int r = leafStartIdx + numLeaves - 1;
        do
        {
            unsigned int centerL[3];
            while (l < r)
            {
                const int bodyIdx = static_cast<int>(ids[l].value());
                bodies[bodyIdx].m_aabb.getCenter2(centerL);
                if (centerL[majorAxis] > center2)
                    break;
                l++;
                includePoint(leftMax, leftMin, centerL);
            }
            unsigned int centerR[3];
            while (r > l)
            {
                const int bodyIdx = static_cast<int>(ids[r].value());
                bodies[bodyIdx].m_aabb.getCenter2(centerR);
                if (centerR[majorAxis] <= center2)
                    break;
                r--;
                includePoint(rightMax, rightMin, centerR);
            }
            if (l < r)
            {
                hkAlgorithm::swap(ids[l], ids[r]);
                includePoint(leftMax, leftMin, centerR);
                includePoint(rightMax, rightMin, centerL);
                l++;
                r--;
            }
            else
            {
                break;
            }
        }
        while (l <= r);
        setToAabb16(leftMax, leftMin, leftCSpace);
        setToAabb16(rightMax, rightMin, rightCSpace);
    }
    else
    {
        leftCSpace = centerSpace;
        rightCSpace = centerSpace;
        l = leafStartIdx + (numLeaves >> 1);
    }

    numChildrenLeft = l - leafStartIdx;
    numChildrenRight = numLeaves - numChildrenLeft;
}

// @f4-second-body 0x141793100
void hknpHybridBroadPhaseUtils::buildInternal(HybridTree* tree, unsigned int rootIdx, hkAabb16& rootSpace,
                                              hknpBody* bodies, hknpBodyId* ids, int numObjects)
{
    hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator> leafStack;
    {
        hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator> stack;
        OptimizeStruct* init = stack.expandByUnchecked(1);
        init->m_leafStartIdx = 0;
        init->m_numLeaves = numObjects;
        init->m_centerSpace = rootSpace;
        init->m_internalNodeIdx = rootIdx;

        while (!stack.isEmpty())
        {
            OptimizeStruct os = stack.back();
            stack.popBack();

            if (os.m_numLeaves < tree->m_numObjPerLeaf)
            {
                leafStack.pushBack(os);
                continue;
            }

            OptimizeStruct childOs[2];
            hkAabb16 childCSpace[2];
            int numChildren[2];
            splitInto2(tree, os.m_centerSpace, bodies, ids, os.m_leafStartIdx, os.m_numLeaves,
                       childCSpace[0], childCSpace[1], numChildren[0], numChildren[1]);

            {
                unsigned int childIdx;
                tree->m_nodeManager.newNode(childIdx);
                childOs[0].m_internalNodeIdx = childIdx;
                childOs[0].m_numLeaves = numChildren[0];
                childOs[0].m_leafStartIdx = os.m_leafStartIdx;
                childOs[0].m_centerSpace = childCSpace[0];
                tree->getNode(os.m_internalNodeIdx)->setChild(0, childIdx);
            }
            {
                unsigned int childIdx;
                tree->m_nodeManager.newNode(childIdx);
                childOs[1].m_internalNodeIdx = childIdx;
                childOs[1].m_leafStartIdx = os.m_leafStartIdx + numChildren[0];
                childOs[1].m_numLeaves = numChildren[1];
                childOs[1].m_centerSpace = childCSpace[1];
                tree->getNode(os.m_internalNodeIdx)->setChild(1, childIdx);
            }

            if (childOs[1].m_numLeaves < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[1]);
            else
                stack.pushBack(childOs[1]);

            if (childOs[0].m_numLeaves < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[0]);
            else
                stack.pushBack(childOs[0]);
        }
    }

    for (int i = 0; i < leafStack.getSize(); ++i)
    {
        const OptimizeStruct& os = leafStack[i];
        buildLeaf(tree, os.m_internalNodeIdx, bodies, ids + os.m_leafStartIdx, os.m_numLeaves);
    }
}
}   // namespace f4m_141791240
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141796350
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::closestPoint<`anonymous namespace'::ClosestPointVisitor>   hknphybridaabbtree.inl:313
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141796360 {
// src: PC_PDB_2019 0x141796360
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (shared layout + getKey helper)
static inline void hkAabb16_getKey(const hkAabb16& a, unsigned int& key) { key = (a.m_key1 << 16) | a.m_key; }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one used member)
class hkIntSpaceUtil
{
public:
    inline hkAabb restoreAabb(const hkAabb16& aabbI) const
    {
        hkAabb aabbOut;
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
        return aabbOut;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl
inline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, const hkVector4f& center, const hkVector4f& halfExtents)
{
    hkAabb aabb;
    aabb.m_min.setSub(a.m_min, halfExtents);
    aabb.m_max.setAdd(a.m_max, halfExtents);

    hkVector4f projection;
    projection.setMin(aabb.m_max, center);
    projection.setMax(aabb.m_min, projection);

    return projection.distanceToSquared(center);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static inline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    inline char* getEnd() { return m_end.val(); }
    inline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    inline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    inline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    inline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    inline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->m_time0 = (unsigned int)__rdtsc();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: the convex radius at its offset; the rest is a gap named by its offset)
class hknpShape
{
public:
    uint8_t unknown000[0x14];
    float m_convexRadius;
    uint8_t unknown018[0x18];
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t unknown040[4];
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint8_t unknown050[0x10];
    hknpBodyId m_id;
    uint8_t unknown064[0xc];
    hknpMaterialId m_materialId;
    uint8_t unknown072[0x16];
    hkPadSpu<unsigned __int64> m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    struct hknpTriangleShape* m_queryTriangle;
    struct hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the closest-points query: its members)
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (the dispatcher base: getClosestPoints)
class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool unknownBool, hknpCollisionQueryCollector* collector) const;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (getClosestPoints, the timed closest-points helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) // inlined at its call site, as in the game
    {
        hkMonitorStream* _timerStreamPtr246 = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr246->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr246->getEnd());
            h->m_commandAndMonitor = "TtGetClosestPoints";
            h->m_time0 = (unsigned int)__rdtsc();
            _timerStreamPtr246->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(_timerStreamPtr246);

        hknpShapeQueryInfo queryShapeInfoWithConvexRadius(queryShapeInfo);
        queryShapeInfoWithConvexRadius.m_shapeConvexRadius = query.m_shape->m_convexRadius;

        hknpShapeQueryInfo targetShapeInfoWithConvexRadius(targetShapeInfo);
        targetShapeInfoWithConvexRadius.m_shapeConvexRadius = targetShape.m_convexRadius;

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        hknpShapeQueryInterface_setEOT(maxDist, &collector->m_earlyOutThreshold);

        queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryShapeInfoWithConvexRadius, &targetShape, targetShapeFilterData, targetShapeInfoWithConvexRadius, queryToTarget, false, collector);
    }
};

// src: PDB 1.10.155 (the triangle shape: its size; the rest is a gap named by its offset)
struct hknpTriangleShape
{
    uint8_t unknown000[0xf0];
};

// src: PDB 1.10.155 (the hybrid tree: its node, leaf data, node manager and members at their offsets)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };

        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }

        AabbTreeBox m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        uint8_t unknown01c[4];
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };

    class NodeManager
    {
    public:
        const Node* getNode(unsigned int idx) const { return &m_nodes[idx]; }
        Node* getNode(unsigned int idx) { return &m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    const Node* getNode(unsigned int idx) const { return m_nodeManager.getNode(idx); }

    template <typename Visitor>
    static void closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    uint8_t unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

namespace
{
    // src: PDB 1.10.155 (the visitor: its members and visit)
    struct ClosestPointVisitor
    {
        hkVector4f m_queryStartPoint;
        hkVector4f m_posInWorldSpace;
        hkVector4f m_halfExtentInWorldSpace;
        hkSimdFloat32 m_maxDistSquared;
        hknpTriangleShape m_queryTriangle;
        hknpTriangleShape m_targetTriangle;
        hknpCollisionQueryContext m_queryContext;
        const hknpClosestPointsQuery& m_query;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        hknpShapeQueryInfo m_queryShapeInfo;
        const hkIntSpaceUtil& m_intSpaceUtil;

        hkSimdFloat32 maxDistSquared() const { return m_maxDistSquared; }

        __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData) // __forceinline: the game inlines this call (measured: a call without it)
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetShapeFilterData;

            const int numAabbs = leafData.m_numAabbs;
            for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
            {
                const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

                hkAabb aabb = m_intSpaceUtil.restoreAabb(aabb16);
                if (hkcdAabbAabbDistanceSquared(aabb, m_posInWorldSpace, m_halfExtentInWorldSpace).isGreater(m_maxDistSquared))
                {
                    continue;
                }

                unsigned int targetBodyId;
                hkAabb16_getKey(aabb16, targetBodyId);
                const hknpBody* body = &m_bodies[targetBodyId];
                const hknpBody* queryBody = m_query.m_body;

                if (queryBody && (body->m_id == queryBody->m_id))
                {
                    continue;
                }

                if (m_query.m_filter)
                {
                    if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, queryBody->m_id, body->m_id))
                    {
                        continue;
                    }
                    if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query.m_filterData, *body))
                    {
                        continue;
                    }
                }

                const hknpShape* targetShape = body->m_shape;
                targetShapeFilterData.setFromBody(*body);
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, body, targetShape, &targetShapeFilterData);

                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_body = body;
                targetShapeInfo.m_shapeToWorld = &body->m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

                hknpShapeQueryInterface::getClosestPoints(&m_queryContext, m_query, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);

                m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
            }
        }
    };
}

// src: PC_PDB_2019 0x141796360
template <>
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::closestPoint<ClosestPointVisitor>(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, unsigned int rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, ClosestPointVisitor& visitor)
{
    if (tree->m_rootNodeIdx == 0x7fffffff)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;
    while (true)
    {
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node0 = tree->getNode(iIdx0);
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node1 = tree->getNode(iIdx1);

            hkAabb aabb0 = intSpaceUtil.restoreAabb(node0->m_volume);
            hkAabb aabb1 = intSpaceUtil.restoreAabb(node1->m_volume);

            const hkSimdFloat32 maxDist = visitor.maxDistSquared();
            hkSimdFloat32 squaredDist0 = hkcdAabbAabbDistanceSquared(aabb0, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect0 = squaredDist0.isLessEqual(maxDist);

            hkSimdFloat32 squaredDist1 = hkcdAabbAabbDistanceSquared(aabb1, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect1 = squaredDist1.isLessEqual(maxDist);

            if ((intersect0 & intersect1) != 0)
            {
                if (squaredDist0 < squaredDist1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const unsigned int leafIdx = node->m_leafData.m_leafArrayIdx;
            visitor.visit(tree->m_leafDatas[leafIdx]);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
}   // namespace f4m_141796360
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141796a90
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::closestPoint<`anonymous namespace'::PointQueryVisitor>   hknphybridaabbtree.inl:313
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141796aa0 {
// src: PC_PDB_2019 0x141796aa0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (shared layout + getKey helper)
static inline void hkAabb16_getKey(const hkAabb16& a, unsigned int& key) { key = (a.m_key1 << 16) | a.m_key; }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one used member)
class hkIntSpaceUtil
{
public:
    inline hkAabb restoreAabb(const hkAabb16& aabbI) const
    {
        hkAabb aabbOut;
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
        return aabbOut;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl
inline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, const hkVector4f& center, const hkVector4f& halfExtents)
{
    hkAabb aabb;
    aabb.m_min.setSub(a.m_min, halfExtents);
    aabb.m_max.setAdd(a.m_max, halfExtents);

    hkVector4f projection;
    projection.setMin(aabb.m_max, center);
    projection.setMax(aabb.m_min, projection);

    return projection.distanceToSquared(center);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static inline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    inline char* getEnd() { return m_end.val(); }
    inline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    inline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    inline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    inline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    inline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->m_time0 = (unsigned int)__rdtsc();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    hknpShapeQueryInfo()
    {
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }
};

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: queryPointImpl at its vtable slot and the convex radius at its offset)
class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void unknown008(); virtual void unknown010(); virtual void unknown018(); virtual void unknown020();
    virtual void unknown028(); virtual void unknown030(); virtual void unknown038(); virtual void unknown040();
    virtual void unknown048(); virtual void unknown050(); virtual void unknown058(); virtual void unknown060();
    virtual void unknown068(); virtual void unknown070(); virtual void unknown078(); virtual void unknown080();
    virtual void unknown088(); virtual void unknown090(); virtual void unknown098(); virtual void unknown0a0();
    virtual void unknown0a8(); virtual void unknown0b0();
    virtual void queryPointImpl(struct hknpCollisionQueryContext* queryContext, const struct hknpPointQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, class hknpCollisionQueryCollector* collector) const;

    uint8_t unknownData008[0xc];
    float m_convexRadius;
    uint8_t unknownData018[0x18];
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t unknown040[4];
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    const hknpShape* m_shape;
    uint8_t unknown050[0x10];
    hknpBodyId m_id;
    uint8_t unknown064[0xc];
    hknpMaterialId m_materialId;
    uint8_t unknown072[0x16];
    hkPadSpu<unsigned __int64> m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    struct hknpTriangleShape* m_queryTriangle;
    struct hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the point query: its members)
struct hknpPointQuery : hknpCollisionQuery
{
    hkVector4f m_position;
    hkPadSpu<float> m_maxDistance;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (queryPoint, the timed point query helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void queryPoint(hknpCollisionQueryContext* queryContext, const hknpPointQuery& query, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) // inlined at its call site, as in the game
    {
        hkMonitorStream* _timerStreamPtr = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr->getEnd());
            h->m_commandAndMonitor = "TtQueryPoint";
            h->m_time0 = (unsigned int)__rdtsc();
            _timerStreamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(_timerStreamPtr);

        hknpShapeQueryInfo targetShapeInfoWithConvexRadius(targetShapeInfo);
        targetShapeInfoWithConvexRadius.m_shapeConvexRadius = targetShape.m_convexRadius;

        hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        hknpShapeQueryInterface_setEOT(maxDist, &collector->m_earlyOutThreshold);

        targetShape.queryPointImpl(queryContext, query, targetShapeFilterData, targetShapeInfoWithConvexRadius, collector);
    }
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistancePointAabb.inl
inline hkSimdFloat32 hkcdPointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
{
    hkVector4f clampedPoint;
    clampedPoint.setMin(aabb.m_max, point);
    clampedPoint.setMax(aabb.m_min, clampedPoint);
    return clampedPoint.distanceToSquared(point);
}

// src: PDB 1.10.155 (the hybrid tree: its node, leaf data, node manager and members at their offsets)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };

        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }

        AabbTreeBox m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        uint8_t unknown01c[4];
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };

    class NodeManager
    {
    public:
        const Node* getNode(unsigned int idx) const { return &m_nodes[idx]; }
        Node* getNode(unsigned int idx) { return &m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    const Node* getNode(unsigned int idx) const { return m_nodeManager.getNode(idx); }

    template <typename Visitor>
    static void closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    uint8_t unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

namespace
{
    // src: PDB 1.10.155 (the visitor: its members and visit)
    struct PointQueryVisitor
    {
        hkSimdFloat32 m_maxDistSquared;
        uint8_t unknown010[0x1e0];
        hknpCollisionQueryContext m_queryContext;
        const hknpPointQuery& m_query;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        const hkIntSpaceUtil& m_intSpaceUtil;

        hkSimdFloat32 maxDistSquared() const { return m_maxDistSquared; }

        __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData) // __forceinline: the game inlines this call
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetShapeFilterData;

            const int numAabbs = leafData.m_numAabbs;
            for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
            {
                const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

                hkAabb aabb = m_intSpaceUtil.restoreAabb(aabb16);
                if (hkcdPointAabbDistanceSquared(m_query.m_position, aabb).isGreater(m_maxDistSquared))
                {
                    continue;
                }

                unsigned int targetBodyId;
                hkAabb16_getKey(aabb16, targetBodyId);
                const hknpBody* body = &m_bodies[targetBodyId];

                if (m_query.m_filter && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::POINT_QUERY, m_query.m_filterData, *body))
                {
                    continue;
                }

                const hknpShape* targetShape = body->m_shape;
                targetShapeFilterData.setFromBody(*body);
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::POINT_QUERY, body, targetShape, &targetShapeFilterData);

                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_body = body;
                targetShapeInfo.m_shapeToWorld = &body->m_transform;

                hknpShapeQueryInterface::queryPoint(&m_queryContext, m_query, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);

                m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
            }
        }
    };
}

// src: PC_PDB_2019 0x141796aa0
template <>
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::closestPoint<PointQueryVisitor>(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree, unsigned int rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, PointQueryVisitor& visitor)
{
    if (tree->m_rootNodeIdx == 0x7fffffff)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;
    while (true)
    {
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node0 = tree->getNode(iIdx0);
            const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node* node1 = tree->getNode(iIdx1);

            hkAabb aabb0 = intSpaceUtil.restoreAabb(node0->m_volume);
            hkAabb aabb1 = intSpaceUtil.restoreAabb(node1->m_volume);

            const hkSimdFloat32 maxDist = visitor.maxDistSquared();
            hkSimdFloat32 squaredDist0 = hkcdAabbAabbDistanceSquared(aabb0, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect0 = squaredDist0.isLessEqual(maxDist);

            hkSimdFloat32 squaredDist1 = hkcdAabbAabbDistanceSquared(aabb1, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect1 = squaredDist1.isLessEqual(maxDist);

            if ((intersect0 & intersect1) != 0)
            {
                if (squaredDist0 < squaredDist1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const unsigned int leafIdx = node->m_leafData.m_leafArrayIdx;
            visitor.visit(tree->m_leafDatas[leafIdx]);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
}   // namespace f4m_141796aa0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
