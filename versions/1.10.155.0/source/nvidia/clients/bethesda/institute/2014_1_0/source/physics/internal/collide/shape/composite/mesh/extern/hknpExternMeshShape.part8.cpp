
#include "hkcdRay.h"
#include "hkPlanarPrelude.h"

// @f4 0x141683e60
// hkcdSimdTree::rayCast<hknpExternMeshShapeInternals::RayCastQuery>   hkcdsimdtree.inl:1072
namespace f4m_141683e70 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: hknpExternMeshShape.cpp (Physics/Collide/Shape/Composite/Mesh/Extern) queries.

// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hkcdVertex : public hkVector4f
{
};

template <typename T>
struct hkRelArray
{
    __forceinline T* begin() const { return (T*)(hkUlong(this) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_reserved[3];
};

class hknpConvexPolytopeShape : public hknpConvexShape
{
public:
    struct Face
    {
        hkUint16 m_firstIndex;
        hkUint8 m_numIndices;
        hkUint8 m_minHalfAngle;
    };

    __forceinline hkVector4f* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4f> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
};

namespace hkcdTriangleUtil
{
__forceinline void calcNonUnitNormal(hkVector4fParameter vA, hkVector4fParameter vB, hkVector4fParameter vC,
    hkVector4f& normalOut)
{
    hkVector4f vAB;
    vAB.setSub(vB, vA);
    hkVector4f vAC;
    vAC.setSub(vC, vA);
    normalOut.setCross(vAB, vAC);
}
}

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    __forceinline void _setVertices(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4f* planes = getPlanes();
        hkVector4f plane;
        calcPlane(a, b, c, plane);
        vertices[0] = (const hkcdVertex&)a;
        vertices[1] = (const hkcdVertex&)b;
        vertices[2] = (const hkcdVertex&)c;
        vertices[3] = (const hkcdVertex&)a;
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }

    static __forceinline void calcPlane(hkVector4fParameter a, hkVector4fParameter b, hkVector4fParameter c,
        hkVector4f& planeOut)
    {
        hkVector4f ab;
        ab.setSub(b, a);
        hkVector4f ac;
        ac.setSub(c, a);
        // normal.setCross(ab, ac), written out: the original's scheduling here takes the second product first
        hkVector4f normal;
        const __m128 cross1 = _mm_mul_ps(ac.m_quad, _mm_shuffle_ps(ab.m_quad, ab.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 cross0 = _mm_mul_ps(ab.m_quad, _mm_shuffle_ps(ac.m_quad, ac.m_quad, _MM_SHUFFLE(3, 0, 2, 1)));
        const __m128 diff = _mm_sub_ps(cross0, cross1);
        normal.m_quad = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
        const hkSimdFloat32 invLength = normal.lengthInverse<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
        normal.setW(-normal.dot<3>(a));
        normal.mul(invLength);
        planeOut = normal;
    }
};

class hknpShapeKeyMask;

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId
{
	hkUint16 m_value;
	__forceinline hknpMaterialId() {}
	__forceinline hknpMaterialId& operator=(const hknpMaterialId& o) { m_value = o.m_value; return *this; }
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData()
    {
        m_materialId.m_value = 0xffff;
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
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
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED,
        RAY_CAST,
        SHAPE_CAST,
        GET_CLOSEST_POINTS
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_aabb[0x10];
    hknpBodyId m_id;
};


class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};


struct hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0
    };
};

struct hkcdRayCastResult
{
    __forceinline hkcdRayCastResult() {}
    __forceinline hkBool32 isHit() const { return m_value; }

    int m_value;
};

namespace hkcdRayCastTriangle
{
hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB,
    const hkVector4f& vC, hkFlags<hkcdRayQueryFlags::Enum, hkUint32> flags, hkSimdFloat32& fractionInOut,
    hkVector4f& nonUnitNormalOut);
}

struct hknpRayCastQuery : hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
        m_position.setZero();
        m_normal.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkReal m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;

    __forceinline const hkSimdFloat32& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_pad34;
    hkUint8 m_pad38[0x28];
};

class hknpExternMeshShape : public hknpCompositeShape
{
public:
    class Mesh : public hkReferencedObject
    {
    public:
        virtual int getNumTriangles() const = 0;
        virtual void getTriangleVertices(int index, hkVector4f* verticesOut) const = 0;
        virtual hkUint16 getTriangleShapeTag(int index) const = 0;
    };

    hkRefPtr<const Mesh> m_mesh;
};
namespace hknpExternMeshShapeInternals
{
struct BaseQuery
{
    const hknpExternMeshShape* m_shape;
};

struct RayCastQuery : public BaseQuery
{
    __forceinline void processLeaf(int leafShapeKey, const hkcdRay& ray)
    {
        const int triangleIndex = leafShapeKey;
        const hkUint32 shapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(triangleIndex, m_shape->m_numShapeKeyBits);

        hkVector4f vertices[3];
        m_shape->m_mesh->getTriangleVertices(triangleIndex, vertices);

        hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;

        if (m_queryContext->m_shapeTagCodec)
        {
            hknpTriangleShape* triangleShape = m_queryContext->m_targetTriangle;
            triangleShape->_setVertices(vertices[0], vertices[1], vertices[2]);
            triangleShape->m_convexRadius = m_shape->m_convexRadius;

            const hkUint16 shapeTag = m_shape->m_mesh->getTriangleShapeTag(triangleIndex);
            m_shapeTagCodec->decode(shapeTag, hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_shape, shapeKey, triangleShape, &targetShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = 0;
                shapeFilterInputA.m_rootShape = 0;
                shapeFilterInputA.m_parentShape = 0;
                shapeFilterInputA.m_shapeKey = 0xffffffff;
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_shape;
                shapeFilterInputB.m_shapeKey = shapeKey;
                shapeFilterInputB.m_shape = triangleShape;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, shapeFilterInputA,
                        shapeFilterInputB))
                {
                    return;
                }
            }
        }

        hkSimdFloat32 fraction = m_collector->getEarlyOutHitFraction();
        hkVector4f normal;
        const hkcdRayCastResult rayResult = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, vertices[0],
            vertices[1], vertices[2], m_query->m_flags, fraction, normal);
        if (rayResult.isHit())
        {
            normal.normalize<3, HK_ACC_23_BIT, HK_SQRT_IGNORE>();

            hknpCollisionResult result;
            result.m_queryType = hknpCollisionQueryType::RAY_CAST;
            result.m_queryBodyInfo.m_shapeMaterialId = m_query->m_filterData.m_materialId;
            result.m_queryBodyInfo.m_shapeCollisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
            result.m_queryBodyInfo.m_shapeUserData = m_query->m_filterData.m_userData;

            result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
            result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
            result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
            result.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(m_targetShapeInfo->m_body);

            hkVector4f position;
            position.setAddMul(m_query->m_ray.m_origin, m_query->m_ray.m_direction, fraction);
            result.m_normal.setRotatedDir(m_targetShapeInfo->m_shapeToWorld->getRotation(), normal);
            result.m_position.setTransformedPos(*m_targetShapeInfo->m_shapeToWorld, position);
            result.m_hitResult = rayResult.m_value;
            result.m_fraction = fraction.getReal();
            result.m_hitBodyInfo.m_shapeKey = shapeKey;

            m_collector->addHit(result);
        }
    }

    __forceinline bool processSimdTreeLeaf(unsigned int leafData, const hkcdRay& ray)
    {
        processLeaf(leafData, ray);
        return m_collector->hasHit();
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpRayCastQuery* m_query;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hknpCollisionQueryCollector* m_collector;
};
}




extern "C" const hkInt8 hkcdSimdTreeUtils_Tables_g_orderingTable[64][4];

struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree : public hkBaseObject
{
    struct TransposedPoint
    {
        __forceinline TransposedPoint(hkVector4fParameter p)
        {
            m_x.setBroadcast<0>(p);
            m_y.setBroadcast<1>(p);
            m_z.setBroadcast<2>(p);
        }

        hkVector4f m_x;
        hkVector4f m_y;
        hkVector4f m_z;
    };

    struct Node : public hkcdFourAabb
    {
        hkUint32 m_data[4];
    };

    template <int A, int B>
    static __forceinline hkUint32 sortPush(const Node& node, const hkVector4f& hitFractions, hkUint32*& stack)
    {
        if (hitFractions(A) < hitFractions(B))
        {
            *stack++ = node.m_data[B];
            return node.m_data[A];
        }
        *stack++ = node.m_data[A];
        return node.m_data[B];
    }

    template <typename QUERY>
    void rayCast(const hkcdRay& ray, QUERY& query, bool stopAtFirstHit, unsigned int root) const;

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdSimdTreeUtils
{
__forceinline hkVector4fComparison rayCastFourAabbs(const hkcdRay& ray, const hkcdSimdTree::TransposedPoint& orgT,
    const hkcdSimdTree::TransposedPoint& invDirT, const hkVector4f& maxFraction, const hkcdFourAabb* aabbs,
    hkVector4f* __restrict fractionsOut)
{
    hkVector4f tx0; tx0.setSub(aabbs->m_lx, orgT.m_x); tx0.mul(invDirT.m_x);
    hkVector4f tx1; tx1.setSub(aabbs->m_hx, orgT.m_x); tx1.mul(invDirT.m_x);
    hkVector4f ty0; ty0.setSub(aabbs->m_ly, orgT.m_y); ty0.mul(invDirT.m_y);
    hkVector4f ty1; ty1.setSub(aabbs->m_hy, orgT.m_y); ty1.mul(invDirT.m_y);
    hkVector4f tz0; tz0.setSub(aabbs->m_lz, orgT.m_z); tz0.mul(invDirT.m_z);
    hkVector4f tz1; tz1.setSub(aabbs->m_hz, orgT.m_z); tz1.mul(invDirT.m_z);

    hkVector4f tMinX; tMinX.setMin(tx0, tx1);
    hkVector4f tMaxX; tMaxX.setMax(tx0, tx1);
    hkVector4f tMinY; tMinY.setMin(ty0, ty1);
    hkVector4f tMaxY; tMaxY.setMax(ty0, ty1);
    hkVector4f tMinZ; tMinZ.setMin(tz0, tz1);
    hkVector4f tMaxZ; tMaxZ.setMax(tz0, tz1);

    hkVector4f tMin; tMin.setMax(tMinX, tMinY); tMin.setMax(tMin, tMinZ);
    hkVector4f tMax; tMax.setMin(tMaxX, tMaxY); tMax.setMin(tMax, tMaxZ);
    tMin.setMax(tMin, hkVector4f::getZero());
    tMax.setMin(tMax, maxFraction);
    hkVector4fComparison valid = aabbs->m_lx.lessEqual(aabbs->m_hx);
    hkVector4fComparison hit; hit.setAnd(tMin.lessEqual(tMax), valid);
    *fractionsOut = tMin;
    return hit;
}
}

// src: PC_PDB_2019 0x141683e70
template <typename QUERY>
void hkcdSimdTree::rayCast(const hkcdRay& ray, QUERY& query, bool stopAtFirstHit, unsigned int root) const
{
    hkUint32 buffer[256];
    buffer[255] = 0xcf213844;
    hkUint32* stack = buffer;
    *stack++ = root << 1;

    const hkVector4f invalids = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    const TransposedPoint orgT(ray.m_origin);
    const TransposedPoint invDirT(ray.m_invDirection);
    hkVector4f maxFractions; maxFractions.setAll(query.m_collector->getEarlyOutHitFraction());

    do
    {
        hkUint32 nodeData = *--stack;
        for (;;)
        {
            if (0 != (nodeData & 1))
            {
                query.processSimdTreeLeaf(nodeData >> 1, ray);
                hkVector4f newFractions; newFractions.setAll(query.m_collector->getEarlyOutHitFraction());
                if (stopAtFirstHit && newFractions.less(maxFractions).anyIsSet())
                {
                    return;
                }
                maxFractions = newFractions;
                break;
            }

            const Node& node = m_nodes[nodeData >> 1];
            hkVector4f hitFractions;
            const hkVector4fComparison hits = hkcdSimdTreeUtils::rayCastFourAabbs(ray, orgT, invDirT, maxFractions, &node, &hitFractions);
            const int mask = hits.getMask();
            if (!mask)
            {
                break;
            }
            hitFractions.setSelect(hits, hitFractions, invalids);
            switch (mask)
            {
                case 1: nodeData = node.m_data[0]; break;
                case 2: nodeData = node.m_data[1]; break;
                case 3: nodeData = sortPush<0, 1>(node, hitFractions, stack); break;
                case 4: nodeData = node.m_data[2]; break;
                case 5: nodeData = sortPush<0, 2>(node, hitFractions, stack); break;
                case 6: nodeData = sortPush<1, 2>(node, hitFractions, stack); break;
                case 7:
                case 11:
                case 13:
                case 14:
                {
                    hkVector4f v;
                    v.setPermutation<hkVectorPermutation::WXYZ>(hitFractions);
                    int code = (hitFractions.less(v).getMask() & 1) << 2;
                    v.setPermutation<hkVectorPermutation::ZWXY>(hitFractions);
                    code |= hitFractions.less(v).getMask() & 3;
                    code <<= 3;
                    v.setPermutation<hkVectorPermutation::YZWX>(hitFractions);
                    code |= hitFractions.less(v).getMask() & 7;
                    const hkInt8* order = hkcdSimdTreeUtils_Tables_g_orderingTable[code];
                    *stack++ = node.m_data[order[2]];
                    *stack++ = node.m_data[order[1]];
                    nodeData = node.m_data[order[0]];
                }
                break;
                case 8: nodeData = node.m_data[3]; break;
                case 9: nodeData = sortPush<0, 3>(node, hitFractions, stack); break;
                case 10: nodeData = sortPush<1, 3>(node, hitFractions, stack); break;
                case 12: nodeData = sortPush<2, 3>(node, hitFractions, stack); break;
                default:
                {
                    hkVector4f v;
                    v.setPermutation<hkVectorPermutation::WXYZ>(hitFractions);
                    int code = (hitFractions.less(v).getMask() & 1) << 2;
                    v.setPermutation<hkVectorPermutation::ZWXY>(hitFractions);
                    code |= hitFractions.less(v).getMask() & 3;
                    code <<= 3;
                    v.setPermutation<hkVectorPermutation::YZWX>(hitFractions);
                    code |= hitFractions.less(v).getMask() & 7;
                    const hkInt8* order = hkcdSimdTreeUtils_Tables_g_orderingTable[code];
                    *stack++ = node.m_data[order[3]];
                    *stack++ = node.m_data[order[2]];
                    *stack++ = node.m_data[order[1]];
                    nodeData = node.m_data[order[0]];
                }
                break;
            }
        }
    } while (stack != buffer);

    if (buffer[255] != 0xcf213844)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Stack overflow";
        if (hkError::messageError(0xca3f6c0f, assertBuf, "P:\\P4\\Other\\DevRel\\Clients\\Bethesda\\Institute\\2014_1_0\\Source\\Geometry/Internal/DataStructures/SimdTree/hkcdSimdTree.inl", 0x459))
        {
            __debugbreak();
        }
    }
}

template void hkcdSimdTree::rayCast<hknpExternMeshShapeInternals::RayCastQuery>(const hkcdRay& ray,
    hknpExternMeshShapeInternals::RayCastQuery& query, bool stopAtFirstHit, unsigned int root) const;
}   // namespace f4m_141683e70

// @f4 0x1416945c0
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::rebuildBranchSAH   hkcddynamictree.inl:355
namespace f4m_1416945d0 {
// The game's Havok build has no math constructors (hkAabb's included), and its hkSimdFloat32 compares through members.
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_AABB_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

// The function's table of grandchild indices, one row per arrangement: { 2, 1, 3 }, { 3, 1, 2 }.
extern const int DAT_142dbff10[2][3];

// src: PDB 1.10.155
// hkArray<unsigned int>::swap, which has no name in the shared map. Its body stands here because the compiler must
// see that it keeps no pointer to the arrays; declared only, the function is 9030 B (9106 B exact) with 7735 bytes differing.
void hkArray_swap(hkArray<hkUint32>* self, hkArray<hkUint32>& other)
{
	self->swap(other);
}

namespace hkAlgorithm
{
	// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
	template <typename ElementT, typename LessT>
	void explicitStackQuickSort(ElementT* pArr, int iSize, LessT cmpLess);
}

namespace hkVector4UtilInternal
{
	// src: PDB 1.10.155
	inline hkSimdFloat32 surfaceArea(const hkAabb& aabb)
	{
		hkVector4f l;
		l.setSub(aabb.m_max, aabb.m_min);
		hkVector4f u;
		u.setPermutation<hkVectorPermutation::YZXW>(l);
		return l.dot<3>(u);
	}
}

namespace hkcdDynamicTree
{
	// src: PDB 1.10.155 (class and members)
	template <typename IndexT>
	struct CodecRaw
	{
		typedef IndexT Index;

		void getAabb(hkAabb& aabb) const { aabb = m_aabb; }
		void setAabb(const hkAabb& aabb) { m_aabb = aabb; }
		Index getChild(int index) const { return m_children[index]; }
		void setChild(int index, Index value) { m_children[index] = value; }
		Index getParent() const { return m_parent; }
		void setParent(Index value) { m_parent = value; }
		hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		void merge(const hkAabb& x, const hkAabb& y) { m_aabb.setUnion(x, y); }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	// src: PDB 1.10.155 (class and members)
	struct CodecRawUint : public CodecRaw<hkUint32> {};

	// src: PDB 1.10.155 (class and members)
	struct AnisotropicMetric {};

	// src: PDB 1.10.155 (class and members)
	template <int StorageKind, typename MetricT, typename CodecT>
	struct DynamicStorage : public MetricT
	{
		typedef CodecT Node;
		typedef typename CodecT::Index Index;

		Node* getNodesBuffer() { return m_nodes.begin(); }
		const Node* getNodesBuffer() const { return m_nodes.begin(); }

		hkResult reserveNodes(int count);

		// Q14: forced inline, kept for the bytes; 9106 B with it (exact), 8989 B with plain inline with 7728 bytes differing.
		__forceinline Index tryAllocateNode(hkResult& res)
		{
			if (m_firstFree == 0)
			{
				res = reserveNodes(1);
				if (res != HK_SUCCESS)
					return 0;
			}
			else
			{
				res = HK_SUCCESS;
			}
			Index newNode = m_firstFree;
			m_firstFree = reinterpret_cast<const Index&>(m_nodes[(int)m_firstFree]);
			return newNode;
		}

		void releaseNode(Index node)
		{
			reinterpret_cast<Index&>(m_nodes[(int)node]) = m_firstFree;
			m_firstFree = node;
		}

		hkArray<Node> m_nodes;
		Index m_firstFree;
	};

	// src: PDB 1.10.155 (class and members)
	template <typename CodecT>
	struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, CodecT> {};

	// src: PDB 1.10.155 (class and members)
	struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint> {};

	// src: PDB 1.10.155 (class and members)
	template <typename StorageT>
	struct Tree : public StorageT
	{
		typedef typename StorageT::Node Node;
		typedef typename StorageT::Index Index;

		// src: PDB 1.10.155 (class and members)
		struct SAHTask
		{
			static void operator delete(void* p, hk_size_t nbytes)
			{
				if (p)
				{
					hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(SAHTask));
				}
			}

			SAHTask(Index parent = 0, int side = -1) : m_parent(parent), m_side(side) {}
			void init(Index parent, int side)
			{
				m_parent = parent;
				m_side = side;
			}

			hkArray<Index> m_nodes;
			Index m_parent;
			int m_side;
		};

		// src: PDB 1.10.155 (class and members)
		struct SAHBin
		{
			static void operator delete(void* p, hk_size_t nbytes)
			{
				if (p)
				{
					hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(SAHBin));
				}
			}

			// src: PDB 1.10.155 (class and members)
			struct Sorter
			{
				Sorter(int axis, const Tree& tree) : m_axis(axis), m_tree(tree) {}

				int m_axis;
				const Tree& m_tree;
			};

			void reset() { m_nodes.clear(); m_aabb.setEmpty(); m_cost = 0; }

			hkArray<Index> m_nodes;
			hkAabb m_aabb;
			hkReal m_cost;
		};

		hkResult rebuildBranchSAH(Index branch, hkBool minimize, int numBins, int bottomUpThreshold);

		const Node* getNode(Index node, bool useCache = true) const { return this->getNodesBuffer() + node; }
		Node* getNode(Index node) { return this->getNodesBuffer() + node; }
		Index getIndex(const Node* node) const { return (Index)(node - this->getNodesBuffer()); }

		int internalIndex(Index node, Index child) const
		{
			return getNode(node, false)->getChild(1) == child ? 1 : 0;
		}

		// Q14: forced inline, kept for the bytes; 9106 B with it (exact), 8951 B with plain inline with 6437 bytes differing.
		__forceinline Index nextLeftNode(Index node, Index root) const
		{
			if (node)
			{
				if (getNode(node, false)->isInternal())
				{
					return getNode(node, false)->getChild(0);
				}
				else
				{
					return nextRightNode(node, root);
				}
			}
			return 0;
		}

		Index nextRightNode(Index node, Index root) const
		{
			if (node)
			{
				Index parent = getNode(node, false)->getParent();
				while (parent != root && internalIndex(parent, node))
				{
					node = parent;
					parent = getNode(node, false)->getParent();
				}
				const Index rightNode = parent ? getNode(parent, false)->getChild(1) : node;
				if (parent != root || rightNode != node)
				{
					return rightNode;
				}
			}
			return 0;
		}

	protected:

		void updateAabbFromChildren(Index node)
		{
			Node* n = getNode(node);
			Index c[2] = { n->getChild(0), n->getChild(1) };
			hkAabb b[2];
			getNode(c[0])->getAabb(b[0]);
			getNode(c[1])->getAabb(b[1]);
			n->merge(b[0], b[1]);
		}

	public:

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	// src: PC_PDB_2019 0x1416945d0
	template <>
	hkResult Tree<DynamicStorage32>::rebuildBranchSAH(Index branch, hkBool minimize, int numBins, int bottomUpThreshold)
	{
		if (branch && m_numLeaves > 2 && getNode(branch)->isInternal())
		{
			// Each task holds the leaves of one subtree and the parent and side it will hang from.
			hkArray<SAHTask> tasks;

			{
				hkResult taskRes = tasks.reserve(16);
				if (taskRes != HK_SUCCESS) return HK_FAILURE;
			}

			SAHTask rootTask;
			*tasks.expandByUnchecked(1) = rootTask;
			hkAabb emptyAabb; emptyAabb.setEmpty();

			Index oldParent = getNode(branch)->getParent();
			const int branchSide = oldParent ? internalIndex(oldParent, branch) : 0;
			Index newBranchRoot = 0;

			{
				// Collect the leaves of the branch in the first task and release its inner nodes.
				hkInplaceArray<Index, 64> stack;
				for (;;)
				{
					const Node* node = getNode(branch);
					if (node->isInternal())
					{
						hkResult reserveRes = stack.reserve(stack.getSize() + 1);
						if (reserveRes != HK_SUCCESS) return HK_FAILURE;

						stack.pushBack(node->getChild(1));
						branch = node->getChild(0);
						releaseNode(getIndex(node));
						continue;
					}
					else
					{
						hkResult reserveRes = tasks[0].m_nodes.reserve(tasks[0].m_nodes.getSize() + 1);
						if (reserveRes != HK_SUCCESS) return HK_FAILURE;

						tasks[0].m_nodes.pushBack(branch);
						if (stack.getSize())
						{
							branch = stack.back();
							stack.popBack();
						}
						else break;
					}
				}
			}

			hkVector4 numBinsSimd; numBinsSimd.setAll((hkReal)numBins);
			hkVector4 numBinsM1Simd; numBinsM1Simd.setAll((hkReal)(numBins - 1));
			hkArray<SAHBin> bins[3];
			hkResult sizeRes;
			sizeRes = bins[0].trySetSize(numBins);
			if (sizeRes != HK_SUCCESS) return HK_FAILURE;
			sizeRes = bins[1].trySetSize(numBins);
			if (sizeRes != HK_SUCCESS) return HK_FAILURE;
			sizeRes = bins[2].trySetSize(numBins);
			if (sizeRes != HK_SUCCESS) return HK_FAILURE;

			do
			{
				SAHTask task;

				hkArray_swap(&task.m_nodes, tasks.back().m_nodes);
				task.m_parent = tasks.back().m_parent;
				task.m_side = tasks.back().m_side;
				tasks.popBack();

				// Large tasks, and always the root one, are split at the cheapest bin border; small ones are paired bottom up.
				if (task.m_nodes.getSize() > bottomUpThreshold || task.m_side == -1)
				{
					hkAabb taskAabb; taskAabb.setEmpty();
					for (int i = 0; i < task.m_nodes.getSize(); ++i)
					{
						hkAabb aabb; getNode(task.m_nodes[i])->getAabb(aabb);
						taskAabb.includeAabb(aabb);
					}
					// Scale that takes a position inside the box to a bin index, zero on a flat axis.
					hkVector4 taskMin = taskAabb.m_min;
					hkVector4 taskExtent; taskExtent.setSub(taskAabb.m_max, taskAabb.m_min);
					hkVector4 taskInvExtent; taskInvExtent.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(taskExtent);
					taskInvExtent.zeroComponent<3>();
					hkVector4 taskInvExtentScaled; taskInvExtentScaled.setMul(taskInvExtent, numBinsSimd);

					hkResult allocateRes = HK_FAILURE;
					Index internalNode = tryAllocateNode(allocateRes);
					if (allocateRes != HK_SUCCESS) return HK_FAILURE;

					getNode(internalNode)->setAabb(taskAabb);
					getNode(internalNode)->setParent(task.m_parent);
					switch (task.m_side)
					{
						case -1: newBranchRoot = internalNode; break;
						default: getNode(task.m_parent)->setChild(task.m_side, internalNode); break;
					}

					{
						hkResult taskExpandRes = tasks.reserve(tasks.getSize() + 2);
						if (taskExpandRes != HK_SUCCESS) return HK_FAILURE;
					}

					SAHTask* childTasks = tasks.expandByUnchecked(2);
					childTasks[0].init(internalNode, 0);
					childTasks[1].init(internalNode, 1);
					hkResult childReserveRes;
					childReserveRes = childTasks[0].m_nodes.reserve(task.m_nodes.getSize());
					if (childReserveRes != HK_SUCCESS) return HK_FAILURE;
					childReserveRes = childTasks[1].m_nodes.reserve(task.m_nodes.getSize());
					if (childReserveRes != HK_SUCCESS) return HK_FAILURE;

					{
						for (int i = 0; i < numBins; ++i)
						{
							bins[0][i].reset();
							bins[1][i].reset();
							bins[2][i].reset();
						}

						// Put every leaf into one bin per axis, by the centre of its box.
						hkVector4 validBinsMaxs; validBinsMaxs.setZero();
						hkVector4 validBinsMins = numBinsSimd;
						for (int i = 0; i < task.m_nodes.getSize(); ++i)
						{
							hkAabb aabb; getNode(task.m_nodes[i])->getAabb(aabb);
							hkVector4 centroid; aabb.getCenter(centroid);
							centroid.sub(taskMin);
							centroid.mul(taskInvExtentScaled);
							centroid.setAdd(centroid, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
							centroid.setMax(centroid, hkVector4::getZero());
							centroid.setMin(centroid, numBinsM1Simd);

							validBinsMaxs.setMax(centroid, validBinsMaxs);
							validBinsMins.setMin(centroid, validBinsMins);

							hkIntVector binIndices; binIndices.setConvertF32toS32(centroid);
							for (int dim = 0; dim < 3; ++dim)
							{
								SAHBin& bin = bins[dim][binIndices.getU32(dim)];
								bin.m_aabb.includeAabb(aabb);
								hkResult binRes2 = bin.m_nodes.reserve(bin.m_nodes.getSize() + 1);
								if (binRes2 != HK_SUCCESS) return HK_FAILURE;
								bin.m_nodes.pushBackUnchecked(task.m_nodes[i]);
							}
						}

						// Sweep the bins from both ends: a border costs the leaves on each side times the area of their box.
						int minAxis = 0, minBin = -1;
						hkReal minCost = 3.40282e+38f;
						for (int axis = 0; axis < 3; ++axis)
						{
							SAHBin* axeBins = bins[axis].begin();
							const int validBins[2] = { (int)validBinsMins(axis), (int)validBinsMaxs(axis) };
							hkAabb prevAabbs[2] = { emptyAabb, emptyAabb };
							int prevCounts[2] = { 0, 0 };

							for (int i = validBins[0], j = validBins[1]; i <= validBins[1]; ++i, --j)
							{
								prevAabbs[0].includeAabb(axeBins[i].m_aabb);
								prevAabbs[1].includeAabb(axeBins[j].m_aabb);
								prevCounts[0] += axeBins[i].m_nodes.getSize();
								prevCounts[1] += axeBins[j].m_nodes.getSize();
								axeBins[i].m_cost += prevCounts[0] * hkVector4UtilInternal::surfaceArea(prevAabbs[0]).getReal();
								axeBins[j].m_cost += prevCounts[1] * hkVector4UtilInternal::surfaceArea(prevAabbs[1]).getReal();
							}

							for (int i = validBins[0]; i <= validBins[1]; ++i)
							{
								if (axeBins[i].m_nodes.getSize() && axeBins[i].m_cost < minCost)
								{
									minAxis = axis;
									minCost = axeBins[i].m_cost;
									minBin = i;
								}
							}
						}

						{
							// Hand the bins below and above the cheapest one to the two children, and halve that bin between them,
							// unless one child is still empty: then it takes the whole bin.
							hkArray<SAHBin>& axeBins = bins[minAxis];

							for (int i = 0; i < minBin; ++i)
							{
								childTasks[0].m_nodes.append(axeBins[i].m_nodes.begin(), axeBins[i].m_nodes.getSize());
							}

							for (int i = minBin + 1; i < numBins; ++i)
							{
								childTasks[1].m_nodes.append(axeBins[i].m_nodes.begin(), axeBins[i].m_nodes.getSize());
							}

							const int nc0 = childTasks[0].m_nodes.getSize();
							const int nc1 = childTasks[1].m_nodes.getSize();
							if ((nc0 && nc1) || (nc0 | nc1) == 0)
							{
								const Index* splitNodes = axeBins[minBin].m_nodes.begin();
								const int splitNodesCount = axeBins[minBin].m_nodes.getSize();
								const int splitNodesHalf = splitNodesCount >> 1;
								hkAlgorithm::explicitStackQuickSort(axeBins[minBin].m_nodes.begin(), axeBins[minBin].m_nodes.getSize(), SAHBin::Sorter(minAxis, *this));
								childTasks[0].m_nodes.append(splitNodes, splitNodesHalf);
								childTasks[1].m_nodes.append(splitNodes + splitNodesHalf, splitNodesCount - splitNodesHalf);
							}
							else
							{
								childTasks[nc1 ? 0 : 1].m_nodes.append(axeBins[minBin].m_nodes.begin(), axeBins[minBin].m_nodes.getSize());
							}
						}
					}
				}
				else
				{
					// Join the pair with the smallest common box until one node is left.
					while (task.m_nodes.getSize() > 1)
					{
						hkSimdReal minSA = hkSimdReal::getConstant(HK_QUADREAL_MAX);
						hkAabb pairAabb; pairAabb.setEmpty();
						int pairIndices[2] = { -1, -1 };
						for (int i = 0, n = task.m_nodes.getSize(); i < n; ++i)
						{
							hkAabb aabbI; getNode(task.m_nodes[i])->getAabb(aabbI);
							for (int j = i + 1; j < n; ++j)
							{
								hkAabb otherAabb; getNode(task.m_nodes[j])->getAabb(otherAabb);
								hkAabb aabbC = otherAabb; aabbC.includeAabb(aabbI);
								hkSimdReal sa = hkVector4UtilInternal::surfaceArea(aabbC);
								if (sa < minSA)
								{
									minSA = sa;
									pairAabb = aabbC;
									pairIndices[0] = i;
									pairIndices[1] = j;
								}
							}
						}

						const Index children[2] = { task.m_nodes[pairIndices[0]], task.m_nodes[pairIndices[1]] };
						hkResult allocateRes = HK_FAILURE;
						Index parent = tryAllocateNode(allocateRes);
						if (allocateRes != HK_SUCCESS) return HK_FAILURE;

						getNode(parent)->setAabb(pairAabb);
						getNode(parent)->setChild(0, children[0]);
						getNode(parent)->setChild(1, children[1]);
						getNode(children[0])->setParent(parent);
						getNode(children[1])->setParent(parent);
						task.m_nodes.removeAt(pairIndices[1]);
						task.m_nodes[pairIndices[0]] = parent;
					}

					Index leaf = task.m_nodes[0];
					getNode(leaf)->setParent(task.m_parent);
					getNode(task.m_parent)->setChild(task.m_side, leaf);
				}
			}
			while (tasks.getSize());

			if (minimize)
			{
				// Exchange grandchildren between two sibling inner nodes while that makes their boxes smaller.
				for (bool rescan = true; rescan; )
				{
					rescan = false;
					for (Index node = getNode(newBranchRoot)->getChild(0); node; node = nextLeftNode(node, newBranchRoot))
					{
						Node* current = getNode(node);
						if (current->isInternal())
						{
							Node* l = getNode(current->getChild(0));
							Node* r = getNode(current->getChild(1));
							hkAabb leftAabb; l->getAabb(leftAabb);
							hkAabb rightAabb; r->getAabb(rightAabb);
							hkSimdReal sahBase = hkVector4UtilInternal::surfaceArea(leftAabb) + hkVector4UtilInternal::surfaceArea(rightAabb);
							if (l->isInternal() && r->isInternal())
							{
								Node* nodes[4];
								hkAabb aabbs[4];
								for (int i = 0; i < 2; ++i)
								{
									nodes[i] = getNode(l->getChild(i));
									nodes[i + 2] = getNode(r->getChild(i));
									nodes[i]->getAabb(aabbs[i]);
									nodes[i + 2]->getAabb(aabbs[i + 2]);
								}

								hkAabb compounds[4];
								compounds[0] = aabbs[0];
								compounds[0].includeAabb(aabbs[2]);
								compounds[1] = aabbs[1];
								compounds[1].includeAabb(aabbs[3]);
								compounds[2] = aabbs[0];
								compounds[2].includeAabb(aabbs[3]);
								compounds[3] = aabbs[1];
								compounds[3].includeAabb(aabbs[2]);
								hkSimdReal newSahs[2] = {
									hkVector4UtilInternal::surfaceArea(compounds[0]) + hkVector4UtilInternal::surfaceArea(compounds[1]),
									hkVector4UtilInternal::surfaceArea(compounds[2]) + hkVector4UtilInternal::surfaceArea(compounds[3])
								};
								const int minIndex = newSahs[0] < newSahs[1] ? 0 : 1;
								if (newSahs[minIndex] < sahBase)
								{
									const int* order = DAT_142dbff10[minIndex];
									l->setChild(1, getIndex(nodes[order[0]]));
									r->setChild(0, getIndex(nodes[order[1]]));
									r->setChild(1, getIndex(nodes[order[2]]));
									nodes[order[0]]->setParent(getIndex(l));
									nodes[order[1]]->setParent(getIndex(r));
									nodes[order[2]]->setParent(getIndex(r));
									l->setAabb(compounds[minIndex * 2]);
									r->setAabb(compounds[minIndex * 2 + 1]);
									rescan = true;
								}
							}
						}
					}
				}

				// Put the child with the larger box first.
				for (Index n = getNode(newBranchRoot)->getChild(0); n; n = nextLeftNode(n, newBranchRoot))
				{
					Node* inner = getNode(n);
					if (inner->isInternal())
					{
						Index c[2] = { inner->getChild(0), inner->getChild(1) };
						Node* childNodes[2] = { getNode(c[0]), getNode(c[1]) };
						hkAabb aabbs[2]; childNodes[0]->getAabb(aabbs[0]); childNodes[1]->getAabb(aabbs[1]);
						hkSimdReal sas[2] = { hkVector4UtilInternal::surfaceArea(aabbs[0]), hkVector4UtilInternal::surfaceArea(aabbs[1]) };
						if (sas[1] > sas[0])
						{
							inner->setChild(0, c[1]);
							inner->setChild(1, c[0]);
						}
					}
				}
			}

			// Hang the new branch where the old one was and refit the boxes above it.
			getNode(newBranchRoot)->setParent(oldParent);
			if (oldParent)
			{
				getNode(oldParent)->setChild(branchSide, newBranchRoot);
				Index parent = oldParent;
				do
				{
					updateAabbFromChildren(parent);
					parent = getNode(parent)->getParent();
				}
				while (parent);
			}
			else
			{
				m_root = newBranchRoot;
			}
		}

		return HK_SUCCESS;
	}
}
}   // namespace f4m_1416945d0
