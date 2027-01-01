#include "f4_common.h"
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x1414f1c50
// hknpHeightFieldShape_getClosestPointsToHeightfield<1>   hknpheightfieldshapequeries.cxx:579
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414f1c60 {
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f
#define HKMASKALIGN_SPECIAL_MEMBERS

typedef hkUint16 hknpShapeTag;
typedef hkUint32 hknpShapeKey;

extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];   // high-bit masks of a shape key path, by path size

namespace hkAabbUtil
{
    void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

class hknpBody;

class hknpShape
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void calcAabb(const hkTransform& transform, hkAabb& aabbOut) const;
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_unk0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkUint64 m_unk20;
    hkUint64 m_unk28;
};

class hkcdVertex : public hkVector4
{
};

template <typename T>
class hkRelArray
{
public:
    __forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpConvexShape : public hknpShape
{
public:
    __forceinline hkcdVertex* getVertices() const { return m_vertices.begin(); }

    hkRelArray<hkcdVertex> m_vertices;
    hkUint32 m_unk34[3];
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

    __forceinline hkVector4* getPlanes() const { return m_planes.begin(); }

    hkRelArray<hkVector4> m_planes;
    hkRelArray<Face> m_faces;
    hkRelArray<hkUint8> m_indices;
    hkUint32 m_unk4c;
};

class hknpTriangleShape : public hknpConvexPolytopeShape
{
public:
    // Sets the three triangle vertices (d == a) and the face planes.
    __forceinline void _setVertices(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c)
    {
        hkcdVertex* vertices = getVertices();
        hkVector4* planes = getPlanes();
        hkVector4 plane;
        hkVector4Util::setNormalOfTriangle(plane, a, b, c);
        const hkSimdReal invLength = plane.lengthInverse<3>();
        plane.setXYZ_W(plane, -plane.dot<3>(a));
        plane.mul(invLength);
        vertices[0] = static_cast<const hkcdVertex&>(a);
        vertices[1] = static_cast<const hkcdVertex&>(b);
        vertices[2] = static_cast<const hkcdVertex&>(c);
        vertices[3] = static_cast<const hkcdVertex&>(a);
        vertices[0].setInt24W(0);
        vertices[1].setInt24W(1);
        vertices[2].setInt24W(2);
        vertices[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }
};

class hknpHeightFieldShape : public hknpShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4* heightOut, hknpShapeTag* shapeTagOut, hkBool32* triangleFlipOut) const;
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4* minOut, hkVector4* maxOut) const;

    inline hknpShapeKey shapeKeyFromCoordinates(int x, int z, int triangleIndex) const
    {
        return (z << (m_numBitsX + 1)) + (x << 1) + triangleIndex;
    }

    hkUint64 m_unk30;
    hkUint64 m_unk38;
    hkUint64 m_unk40;
    hkUint64 m_unk48;
    hkUint64 m_unk50;
    hkUint64 m_unk58;
    hkVector4 m_aabbMin;
    hkVector4 m_aabbMax;
    hkVector4 m_floatToIntScale;
    hkVector4 m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hkUint64 m_minMaxTree[6];
    int m_minMaxTreeCoarseness;
};

struct hknpShapeKeyPath
{
    inline void appendSubKey(hknpShapeKey subKey, hkUint8 subKeySize)
    {
        const hk_size_t shift = sizeof(hknpShapeKey) * 8 - (m_size + subKeySize);
        m_key = (((subKey + 1) << shift) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    __forceinline void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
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
    hkPadSpu<const hkTransform*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4 m_shapeScale;
    hkVector4 m_shapeScaleOffset;
};

struct hknpQueryFilterData
{
    inline void operator=(const hknpQueryFilterData& other)
    {
        m_materialId = other.m_materialId;
        m_collisionFilterInfo = other.m_collisionFilterInfo;
        m_userData = other.m_userData;
    }

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeTagCodec
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void decode(hknpShapeTag shapeTag, int queryType, const hknpBody* body, const hknpShape* rootShape,
        const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape, hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
    void* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
};

struct hknpCollisionQuery
{
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<hkReal> m_maxDistance;
    hkPadSpu<const void*> m_body;
};

class hknpCollisionQueryCollector
{
public:
    void* m_vtable;
    hkUint64 m_unk08;
    hkSimdReal m_earlyOutDistance;
};

extern "C" void hknpHeightFieldShape_getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hkVector4& queryCenter, const hkVector4& queryHalfExtents,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransform& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
extern "C" void hknpHeightFieldShape_getClosestPoints_2(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hkVector4& queryCenter, const hkVector4& queryHalfExtents,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransform& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

namespace hknpHeightFieldShapeUtils
{
    struct QuadTreeWalkerStackElement
    {
        hkAabb m_aabb;
        int m_level;
        int m_x;
        int m_z;
        hkReal m_minDistSq;
    };

    // Puts the vector with the larger x component first.
    __forceinline void sortPair(hkVector4& a, hkVector4& b)
    {
        const hkVector4 tmp = a;
        hkVector4Comparison mask;
        mask = a.getComponent<0>().less(b.getComponent<0>());
        a.setSelect(mask, b, a);
        b.setSelect(mask, tmp, b);
    }

    template <int N>
    __forceinline void descendQuadTreeWithClosestPoint(
        QuadTreeWalkerStackElement* stack, int& stackSize, const hkAabb& parent,
        hkVector4Parameter minY, hkVector4Parameter maxY, int level, int x, int z,
        hkSimdRealParameter maxDistSq, hkVector4Parameter center, hkVector4Parameter halfExtents,
        hkVector4Parameter intToFloatScale, const hkTransform& shapeToWorld)
    {
        hkVector4Comparison mask[4];
        mask[0].set(hkVector4ComparisonMask::MASK_NONE);
        mask[1].set(hkVector4ComparisonMask::MASK_X);
        mask[2].set(hkVector4ComparisonMask::MASK_XZ);
        mask[3].set(hkVector4ComparisonMask::MASK_Z);

        hkVector4 mid; mid.setAdd(parent.m_max, parent.m_min);
        mid.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());

        hkAabb children[4];
        hkVector4 distances[4];
        for (int i = 0; i < 4; i++)
        {
            const hkVector4Comparison& select = mask[i];
            children[i].m_min.setSelect(select, mid, parent.m_min);
            children[i].m_max.setSelect(select, parent.m_max, mid);
            children[i].m_min.setComponent<1>(minY.getComponent(i));
            children[i].m_max.setComponent<1>(maxY.getComponent(i));

            hkAabb scaled;
            scaled.m_min.setMul(children[i].m_min, intToFloatScale);
            scaled.m_max.setMul(children[i].m_max, intToFloatScale);
            hkAabb transformed;
            hkAabbUtil::calcAabb(shapeToWorld, scaled, transformed);

            transformed.m_max.add(halfExtents);
            transformed.m_min.sub(halfExtents);
            transformed.m_max.setMin(transformed.m_max, center);
            transformed.m_min.setMax(transformed.m_min, transformed.m_max);
            transformed.m_min.sub(center);

            distances[i].setAll(transformed.m_min.lengthSquared<3>());
            distances[i].setInt24W(i);
        }

        // Farthest child first, so that the nearest one is on top of the stack.
        sortPair(distances[0], distances[2]);
        sortPair(distances[1], distances[3]);
        sortPair(distances[0], distances[1]);
        sortPair(distances[2], distances[3]);
        sortPair(distances[1], distances[2]);

        for (int i = 0; i < 4; i++)
        {
            const hkSimdReal d = distances[i].getComponent<0>();
            if (d <= maxDistSq)
            {
                const int index = distances[i].getInt16W();
                QuadTreeWalkerStackElement& e = stack[stackSize++];
                d.store<1, HK_IO_NATIVE_ALIGNED>(&e.m_minDistSq);
                e.m_level = level;
                e.m_x = x * 2 + (((index + 1) >> 1) & 1);
                e.m_z = z * 2 + ((index >> 1) & 1);
                e.m_aabb = children[index];
            }
        }
    }
}

namespace
{
    struct QuadEvaluator
    {
        void getQuadInfoAt(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_quadHeights, &m_quadShapeTag, &m_quadTriangleFlip);
        }

        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
    };

    template <int A, int B>
    class QuadTreeWalker
    {
    public:
        typedef hknpHeightFieldShapeUtils::QuadTreeWalkerStackElement Element;

        QuadTreeWalker(const hknpHeightFieldShape* __restrict shape, const hkVector4& aabbMin, const hkVector4& aabbMax);

        __forceinline const Element* getNextLeafClosestPoint(const hkTransform& shapeToWorld, hkVector4Parameter intToFloatScale,
            const hkVector4& center, const hkVector4& halfExtents, const hknpCollisionQueryCollector* collector)
        {
            while (m_stackSize)
            {
                const int topLevel = top().m_level;
                if (topLevel == 0)
                {
                    if (top().m_x < m_shape->m_intSizeX && top().m_z < m_shape->m_intSizeZ)
                    {
                        m_evaluator.getQuadInfoAt(top().m_x, top().m_z);
                        m_quadHeights = m_evaluator.m_quadHeights;
                        m_quadShapeTag = m_evaluator.m_quadShapeTag;
                        m_quadTriangleFlip = m_evaluator.m_quadTriangleFlip;
                        m_stackSize--;
                        return m_stack + m_stackSize;
                    }
                    m_stackSize--;
                    continue;
                }

                hkSimdReal maxDist; maxDist.setMax(hkSimdReal::getConstant<HK_QUADREAL_0>(), collector->m_earlyOutDistance);
                const hkSimdReal maxDistSq = maxDist * maxDist;
                hkSimdReal minDistSq; minDistSq.load<1>(&m_stack[m_stackSize - 1].m_minDistSq);
                if (minDistSq > maxDistSq)
                {
                    m_stackSize--;
                    continue;
                }

                hkVector4 minY; minY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_min);
                hkVector4 maxY; maxY.setBroadcast<1>(m_stack[m_stackSize - 1].m_aabb.m_max);
                calcNextMinMax(topLevel - 1, top().m_x, top().m_z, minY, maxY);

                const int level = top().m_level - 1;
                const int z = top().m_z;
                const int x = top().m_x;
                const hkAabb& parent = m_stack[m_stackSize - 1].m_aabb;
                m_stackSize--;
                hknpHeightFieldShapeUtils::descendQuadTreeWithClosestPoint<1>(
                    m_stack, m_stackSize, parent, minY, maxY, level, x, z,
                    maxDistSq, center, halfExtents, intToFloatScale, shapeToWorld);
            }
            return nullptr;
        }

        Element& top() { return *(m_stack + m_stackSize - 1); }

        void calcNextMinMax(int level, int x, int z, hkVector4& minY, hkVector4& maxY)
        {
            if (level >= m_shape->m_minMaxTreeCoarseness)
            {
                m_shape->getCoarseMinMax(level, x, z, &minY, &maxY);
            }
        }

        Element m_stack[48];
        int m_stackSize;
        const hknpHeightFieldShape* m_shape;
        hkVector4 m_quadHeights;
        hknpShapeTag m_quadShapeTag;
        hkBool32 m_quadTriangleFlip;
        QuadEvaluator m_evaluator;
    };
}

template <int N>
void hknpHeightFieldShape_getClosestPointsToHeightfield(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& targetShapeInfo, const hkVector4& targetCenterInQuerySpace, const hkVector4& targetHalfExtentsInQuerySpace,
    const hknpHeightFieldShape* queryShape, const hknpQueryFilterData& queryShapeFilterData, const hknpShapeQueryInfo& queryShapeInfo,
    const hkTransform& targetToQuery, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1414f1c60
template <>
void hknpHeightFieldShape_getClosestPointsToHeightfield<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& targetShapeInfo, const hkVector4& targetCenterInQuerySpace, const hkVector4& targetHalfExtentsInQuerySpace,
    const hknpHeightFieldShape* queryShape, const hknpQueryFilterData& queryShapeFilterData, const hknpShapeQueryInfo& queryShapeInfo,
    const hkTransform& targetToQuery, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    typedef QuadTreeWalker<1, 0>::Element Element;

    const hknpHeightFieldShape* targetHeightfieldShape = queryShape;
    const hknpShape* targetShape = query.m_shape;

    QuadTreeWalker<1, 0> quadTreeWalker(targetHeightfieldShape, hkVector4::getZero(),
        hkVector4(hkReal(targetHeightfieldShape->m_intSizeX), 0.0f, hkReal(targetHeightfieldShape->m_intSizeZ), 0.0f));

    hkVector4 intToFloatScale = targetHeightfieldShape->m_intToFloatScale;
    if (queryShapeInfo.m_shapeIsScaled)
    {
        intToFloatScale.mul(queryShapeInfo.m_shapeScale);
    }

    hkVector4Comparison mask[4];
    mask[0].set(hkVector4ComparisonMask::MASK_NONE);
    mask[1].set(hkVector4ComparisonMask::MASK_X);
    mask[2].set(hkVector4ComparisonMask::MASK_Z);
    mask[3].set(hkVector4ComparisonMask::MASK_XZ);

    hkTransform queryToTarget;
    queryToTarget._setInverse(targetToQuery);

    while (const Element* leaf = quadTreeWalker.getNextLeafClosestPoint(*queryShapeInfo.m_shapeToWorld, intToFloatScale,
        targetCenterInQuerySpace, targetHalfExtentsInQuerySpace, collector))
    {
        hkVector4 vertices[4];
        for (int i = 0; i < 4; i++)
        {
            hkVector4 v;
            v.setSelect(mask[i], leaf->m_aabb.m_max, leaf->m_aabb.m_min);
            v.setComponent<1>(quadTreeWalker.m_quadHeights.getComponent(i));
            v.mul(intToFloatScale);
            vertices[i] = v;
        }

        const hknpShapeTag queryShapeTag = quadTreeWalker.m_quadShapeTag;

        hknpShapeQueryInfo queryChildShapeInfo(queryShapeInfo);
        queryChildShapeInfo.m_shapeScale.setAll(1.0f);
        queryChildShapeInfo.m_shapeScaleOffset.setZero();

        {
            queryChildShapeInfo.m_shapeKeyPath.appendSubKey(
                targetHeightfieldShape->shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, 0), targetHeightfieldShape->m_numShapeKeyBits);
            queryChildShapeInfo.m_parentShape = targetHeightfieldShape;
            queryChildShapeInfo.m_shapeIsScaled = 0;

            hknpTriangleShape* queryTriangleShape = queryContext->m_queryTriangle;
            hkVector4 flipVert = quadTreeWalker.m_quadTriangleFlip ? vertices[3] : vertices[2];
            queryTriangleShape->_setVertices(vertices[0], flipVert, vertices[1]);
            queryTriangleShape->m_convexRadius = targetHeightfieldShape->m_convexRadius;

            hknpQueryFilterData queryChildShapeFilterData = queryShapeFilterData;
            if (queryContext->m_shapeTagCodec)
            {
                queryContext->m_shapeTagCodec->decode(queryShapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape,
                    targetHeightfieldShape, queryChildShapeInfo.m_shapeKeyPath.m_key, queryTriangleShape, &queryChildShapeFilterData);
            }

            hknpClosestPointsQuery subQuery = query;
            subQuery.m_shape = queryTriangleShape;
            subQuery.m_filterData = queryChildShapeFilterData;

            if (targetShapeInfo.m_shapeIsScaled)
            {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(*queryShapeInfo.m_shapeToWorld, queryAabb);
                hkVector4 queryHalfExtents; queryAabb.getHalfExtents(queryHalfExtents);
                hkVector4 queryCenter; queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                    targetShape, query.m_filterData, targetShapeInfo, queryToTarget, !queryAndTargetSwapped, collector);
            }
            else
            {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(queryToTarget, queryAabb);
                hkVector4 queryHalfExtents; queryAabb.getHalfExtents(queryHalfExtents);
                hkVector4 queryCenter; queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_2(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                    targetShape, query.m_filterData, targetShapeInfo, queryToTarget, !queryAndTargetSwapped, collector);
            }
        }

        {
            queryChildShapeInfo.m_shapeKeyPath = queryShapeInfo.m_shapeKeyPath;
            queryChildShapeInfo.m_shapeKeyPath.appendSubKey(
                targetHeightfieldShape->shapeKeyFromCoordinates(leaf->m_x, leaf->m_z, 1), targetHeightfieldShape->m_numShapeKeyBits);

            hknpTriangleShape* queryTriangleShape = queryContext->m_queryTriangle;
            hkVector4 flipVert = quadTreeWalker.m_quadTriangleFlip ? vertices[0] : vertices[1];
            queryTriangleShape->_setVertices(flipVert, vertices[2], vertices[3]);
            queryTriangleShape->m_convexRadius = targetHeightfieldShape->m_convexRadius;

            hknpQueryFilterData queryChildShapeFilterData = queryShapeFilterData;
            if (queryContext->m_shapeTagCodec)
            {
                queryContext->m_shapeTagCodec->decode(queryShapeTag, 4, queryShapeInfo.m_body, queryShapeInfo.m_rootShape,
                    targetHeightfieldShape, queryChildShapeInfo.m_shapeKeyPath.m_key, queryTriangleShape, &queryChildShapeFilterData);
            }

            hknpClosestPointsQuery subQuery = query;
            subQuery.m_shape = queryTriangleShape;
            subQuery.m_filterData = queryChildShapeFilterData;

            if (targetShapeInfo.m_shapeIsScaled)
            {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(*queryShapeInfo.m_shapeToWorld, queryAabb);
                hkVector4 queryHalfExtents; queryAabb.getHalfExtents(queryHalfExtents);
                hkVector4 queryCenter; queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                    targetShape, query.m_filterData, targetShapeInfo, queryToTarget, !queryAndTargetSwapped, collector);
            }
            else
            {
                hkAabb queryAabb;
                queryTriangleShape->calcAabb(queryToTarget, queryAabb);
                hkVector4 queryHalfExtents; queryAabb.getHalfExtents(queryHalfExtents);
                hkVector4 queryCenter; queryAabb.getCenter(queryCenter);
                hknpHeightFieldShape_getClosestPoints_2(queryContext, subQuery, queryChildShapeInfo, queryCenter, queryHalfExtents,
                    targetShape, query.m_filterData, targetShapeInfo, queryToTarget, !queryAndTargetSwapped, collector);
            }
        }
    }
}
}   // namespace f4m_1414f1c60
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414f2b70
// hknpHeightFieldShape_queryAabb<hkArray<unsigned int,hkContainerHeapAllocator>,1>   hknpheightfieldshapequeries.cxx:862
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414f2b80 {
#define g_vectorfConstants g_vectorfConstants_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

struct hknpQueryAabbNmpUtil
{
    static unsigned checkOverlapWithNmp(const hkAabb& query, const hkAabb& child, hkAabb* nmp);
    template <int Mode>
    static __forceinline unsigned overlaps(const hkAabb& query, const hkAabb& child, hkAabb* nmp)
    {
        if (Mode)
            return checkOverlapWithNmp(query, child, nmp);
        return child.overlaps(query);
    }
};
namespace hknpHeightFieldShapeUtils
{
struct QuadTreeWalkerStackElement
{
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};

template <int Mode>
static __forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement* stack, int& stackSize,
                                                  const hkAabb& aabb, const hkVector4f& minY,
                                                  const hkVector4f& maxY, int x, int z, int nextlevel,
                                                  const hkAabb& intAabb, hkAabb* nmpInOut)
{
    --stackSize;
    hkVector4fComparison mask0, mask1, mask2, mask3;
    hkAabb aabb0, aabb1, aabb2, aabb3;
    mask0.set(hkVector4ComparisonMask::MASK_NONE);
    hkVector4f center;
    aabb.getCenter(center);
    mask3.set(hkVector4ComparisonMask::MASK_Z);
    mask2.set(hkVector4ComparisonMask::MASK_XZ);
    mask1.set(hkVector4ComparisonMask::MASK_X);
    const hkVector4f upper = aabb.m_max;
    aabb0.m_min.setSelect(mask0, center, aabb.m_min);
    aabb0.m_max.setSelect(mask0, upper, center);
    aabb0.m_min.setComponent<1>(minY.getComponent<0>());
    aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
    aabb1.m_min.setSelect(mask1, center, aabb.m_min);
    aabb1.m_max.setSelect(mask1, upper, center);
    aabb1.m_min.setComponent<1>(minY.getComponent<1>());
    aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
    aabb2.m_min.setSelect(mask2, center, aabb.m_min);
    aabb2.m_max.setSelect(mask2, upper, center);
    aabb2.m_min.setComponent<1>(minY.getComponent<2>());
    aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
    aabb3.m_min.setSelect<hkVector4ComparisonMask::MASK_Z>(center, aabb.m_min);
    aabb3.m_max.setSelect(mask3, upper, center);
    aabb3.m_min.setComponent<1>(minY.getComponent<3>());
    aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut))
    {
        QuadTreeWalkerStackElement& newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb0;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut))
    {
        QuadTreeWalkerStackElement& newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb1;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut))
    {
        QuadTreeWalkerStackElement& newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb2;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut))
    {
        QuadTreeWalkerStackElement& newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb3;
    }
}

}
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType
{
enum Enum
{
    AABB = 5
};
}
class hknpBody;
struct hknpShape;
class hknpWorld;
struct hknpBodyIdPair;
struct hknpShapeKeyMask;
struct hknpMaterialId
{
    unsigned short m_value;
    hknpMaterialId() : m_value(0xffff) {}
    explicit hknpMaterialId(unsigned short v) : m_value(v) {}
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    struct ShapeKeyPath
    {
        unsigned m_key;
        int m_size;
        unsigned getKey(unsigned subKey, int bits) const
        {
            const int size = m_size + bits;
            return (((subKey + 1) << (sizeof(unsigned) * 8 - size)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        }
    } m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
};
struct hknpCollisionFilter : hkReferencedObject
{
    struct FilterInput
    {
        FilterInput()
        {
            m_filterData.m_materialId = hknpMaterialId(0xffff);
            m_filterData.m_collisionFilterInfo = 0;
            m_filterData.m_userData = 0;
        }
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld& world, hknpBodyIdPair* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type, bool swapped, const FilterInput& a,
                                    const FilterInput& b) const;
};
struct hknpShapeTagCodec : hkReferencedObject
{
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*,
                                           hknpQueryFilterData*) const;
    virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type, const hknpBody* body,
                        const hknpShape* root, const hknpShape* parent, unsigned key, const hknpShape* child,
                        hknpQueryFilterData* data) const;
};
struct hknpCollisionQueryContext
{
    const void* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};
struct hknpAabbQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
};
struct hknpShapeCollector;
namespace hknpShapeType
{
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk
{
    struct Cache;
};
template <class T> class hkBlockStream
{
  public:
    class Writer;
};
struct hknpShape : hkReferencedObject
{
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(hkVector4f const&, hkVector4f const&, hkcdGsk::Cache const*, bool,
                                  unsigned int, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const&, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual struct hknpShapeKeyMask* createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, struct hknpShapeCollector*) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(hknpCollisionQueryContext*, const class hknpRayCastQuery&,
                             const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                             class hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*, const class hknpPointQuery&,
                                const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<unsigned>*,
                               hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                               hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, class hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, class hkGeometry*) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape
{
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape
{
  public:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkBool32* flip) const;
    virtual void getMinMax4(int level, int x, int z, hkVector4f* minY, hkVector4f* maxY) const;
};

using namespace hknpHeightFieldShapeUtils;
struct QuadInfo
{
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
};
struct QuadTreeWalker
{
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    QuadInfo m_quad;
    const hknpHeightFieldShape* m_heightField;
    QuadInfo m_scratch;
    const QuadTreeWalkerStackElement& top() const { return m_stack[m_stackSize - 1]; }
    __forceinline const QuadTreeWalkerStackElement* next(const hkAabb& query, hkAabb* nmp)
    {
        while (m_stackSize)
        {
            if (top().m_level == 0)
            {
                if (top().m_x >= m_shape->m_intSizeX || top().m_z >= m_shape->m_intSizeZ)
                {
                    --m_stackSize;
                    continue;
                }
                m_heightField->getQuadInfoAt(top().m_x, top().m_z, &m_scratch.m_heights,
                                             &m_scratch.m_shapeTag, &m_scratch.m_flip);
                m_quad = m_scratch;
                return &m_stack[--m_stackSize];
            }
            else
            {
                hkVector4f maxY, minY;
                minY.setBroadcast<1>(top().m_aabb.m_min);
                maxY.setBroadcast<1>(top().m_aabb.m_max);
                int level = top().m_level - 1;
                if (level >= m_shape->m_minMaxTreeCoarseness)
                    m_shape->getMinMax4(level, top().m_x, top().m_z, &minY, &maxY);
                descendQuadTreeWithAabb<1>(m_stack, m_stackSize, top().m_aabb, minY, maxY, top().m_x,
                                           top().m_z, top().m_level - 1, query, nmp);
            }
        }
        return 0;
    }
};
extern void QuadTreeWalker_ctor(QuadTreeWalker*, const hknpHeightFieldShape*, const hkVector4f&, const hkVector4f&);

// Append both triangle keys only when the filter accepts the entire quad.
void hknpHeightFieldShape_queryAabb_f(hknpCollisionQueryContext* context, const hknpAabbQuery& query,
                   const hknpShapeQueryInfo& queryInfo, const hkAabb& intAabb,
                   const hknpHeightFieldShape* shape, const hknpShapeQueryInfo& target,
                   const hknpQueryFilterData& targetData, hkArray<unsigned>* hits, hkAabb* nmp)
{
    QuadTreeWalker walker;
    QuadTreeWalker_ctor(&walker, shape, intAabb.m_min, intAabb.m_max);
    const hkAabb& root = walker.m_stack[hkLong(walker.m_stackSize) - 1].m_aabb;
    nmp->m_max.setMin(nmp->m_max, root.m_max);
    nmp->m_min.setMax(nmp->m_min, root.m_min);
    while (const QuadTreeWalkerStackElement* quad = walker.next(intAabb, nmp))
    {
        unsigned subKey = (quad->m_z << (shape->m_numBitsX + 1)) + 2 * quad->m_x;
        unsigned first = target.m_shapeKeyPath.getKey(subKey, shape->m_numShapeKeyBits);
        unsigned second = target.m_shapeKeyPath.getKey(subKey + 1, shape->m_numShapeKeyBits);
        if (context->m_shapeTagCodec)
        {
            const hknpShapeTagCodec* codec = context->m_shapeTagCodec;
            hknpQueryFilterData dataA = targetData;
            hknpQueryFilterData dataB = targetData;
            codec->decode(walker.m_quad.m_shapeTag, hknpCollisionQueryType::AABB, target.m_body,
                          target.m_rootShape, shape, first, 0, &dataA);
            codec->decode(walker.m_quad.m_shapeTag, hknpCollisionQueryType::AABB, target.m_body,
                          target.m_rootShape, shape, second, 0, &dataB);
            if (query.m_filter)
            {
                hknpCollisionFilter::FilterInput a;
                a.m_filterData.m_materialId = query.m_filterData.m_materialId;
                a.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
                a.m_filterData.m_userData = query.m_filterData.m_userData;
                a.m_body = queryInfo.m_body;
                a.m_rootShape = queryInfo.m_rootShape;
                a.m_parentShape = queryInfo.m_parentShape;
                a.m_shapeKey = queryInfo.m_shapeKeyPath.m_key;
                a.m_shape = 0;
                hknpCollisionFilter::FilterInput b;
                b.m_body = target.m_body;
                b.m_rootShape = target.m_rootShape;
                b.m_parentShape = shape;
                b.m_shape = 0;
                b.m_filterData.m_materialId = dataA.m_materialId;
                b.m_filterData.m_collisionFilterInfo = dataA.m_collisionFilterInfo;
                b.m_filterData.m_userData = dataA.m_userData;
                b.m_shapeKey = first;
                if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB, true, a, b))
                    continue;
                b.m_filterData.m_materialId = dataB.m_materialId;
                b.m_filterData.m_collisionFilterInfo = dataB.m_collisionFilterInfo;
                b.m_filterData.m_userData = dataB.m_userData;
                b.m_shapeKey = second;
                if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB, true, a, b))
                    continue;
            }
        }
        hits->pushBack(first);
        hits->pushBack(second);
    }
}
}   // namespace f4m_1414f2b80
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414f3bf0
// hknpHeightFieldShape_queryAabb<hknpCollisionQueryCollector,1>   hknpheightfieldshapequeries.cxx:862
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414f3c00 {
#define g_vectorfConstants g_vectorfConstants_f
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_f

struct hknpQueryAabbNmpUtil
{
    static unsigned checkOverlapWithNmp(const hkAabb &query, const hkAabb &child, hkAabb *nmp);
    template <int Mode>
    static __forceinline unsigned overlaps(const hkAabb &query, const hkAabb &child, hkAabb *nmp)
    {
        if (Mode)
            return checkOverlapWithNmp(query, child, nmp);
        return child.overlaps(query);
    }
};
namespace hknpHeightFieldShapeUtils
{
struct QuadTreeWalkerStackElement
{
    hkAabb m_aabb;
    int m_level, m_x, m_z;
    float m_minSquaredDist;
};

template <int Mode>
static __forceinline void descendQuadTreeWithAabb(QuadTreeWalkerStackElement *stack, int &stackSize,
                                                  const hkAabb &aabb, const hkVector4f &minY,
                                                  const hkVector4f &maxY, int x, int z, int nextlevel,
                                                  const hkAabb &intAabb, hkAabb *nmpInOut)
{
    --stackSize;
    hkVector4fComparison mask0, mask1, mask2, mask3;
    hkAabb aabb0, aabb1, aabb2, aabb3;
    hkVector4f center;
    aabb.getCenter(center);
    mask0.set(hkVector4ComparisonMask::MASK_NONE);
    mask1.set(hkVector4ComparisonMask::MASK_X);
    mask2.set(hkVector4ComparisonMask::MASK_XZ);
    mask3.set(hkVector4ComparisonMask::MASK_Z);
    const hkVector4f lower = aabb.m_min;
    const hkVector4f upper = aabb.m_max;
    aabb0.m_min.m_quad =
        _mm_or_ps(_mm_andnot_ps(mask0.m_mask, lower.m_quad), _mm_and_ps(mask0.m_mask, center.m_quad));
    aabb0.m_max.setSelect(mask0, upper, center);
    aabb0.m_min.setComponent<1>(minY.getComponent<0>());
    aabb0.m_max.setComponent<1>(maxY.getComponent<0>());
    aabb1.m_min.m_quad =
        _mm_or_ps(_mm_andnot_ps(mask1.m_mask, lower.m_quad), _mm_and_ps(mask1.m_mask, center.m_quad));
    aabb1.m_max.setSelect(mask1, upper, center);
    aabb1.m_min.setComponent<1>(minY.getComponent<1>());
    aabb1.m_max.setComponent<1>(maxY.getComponent<1>());
    aabb2.m_min.m_quad =
        _mm_or_ps(_mm_andnot_ps(mask2.m_mask, lower.m_quad), _mm_and_ps(mask2.m_mask, center.m_quad));
    aabb2.m_max.setSelect(mask2, upper, center);
    aabb2.m_min.setComponent<1>(minY.getComponent<2>());
    aabb2.m_max.setComponent<1>(maxY.getComponent<2>());
    aabb3.m_min.m_quad =
        _mm_or_ps(_mm_andnot_ps(mask3.m_mask, lower.m_quad), _mm_and_ps(mask3.m_mask, center.m_quad));
    aabb3.m_max.setSelect(mask3, upper, center);
    aabb3.m_min.setComponent<1>(minY.getComponent<3>());
    aabb3.m_max.setComponent<1>(maxY.getComponent<3>());
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb0, nmpInOut))
    {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb0;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb1, nmpInOut))
    {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z;
        newElement.m_aabb = aabb1;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb2, nmpInOut))
    {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x + 1;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb2;
    }
    if (hknpQueryAabbNmpUtil::overlaps<Mode>(intAabb, aabb3, nmpInOut))
    {
        QuadTreeWalkerStackElement &newElement = stack[stackSize++];
        newElement.m_level = nextlevel;
        newElement.m_x = 2 * x;
        newElement.m_z = 2 * z + 1;
        newElement.m_aabb = aabb3;
    }
}

} // namespace hknpHeightFieldShapeUtils
extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
namespace hknpCollisionQueryType
{
enum Enum
{
    AABB = 5
};
}
struct hknpShape;
class hknpWorld;
struct hknpBodyIdPair;
struct hknpShapeKeyMask;
struct hknpMaterialId
{
    hkUint16 m_value;
    hknpMaterialId() : m_value(0xffff) {}
    explicit hknpMaterialId(hkUint16 v) : m_value(v) {}
};
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant>
{
    hknpBodyId() : hkHandle(0x7fffffff) {}
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        void reset()
        {
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    hkPadSpu<unsigned> m_hitResult;
    hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_queryType = 0;
        m_hitResult = 0;
    }
};
class hknpCollisionQueryCollector : public hkBaseObject
{
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpBody
{
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const void *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};
struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    struct ShapeKeyPath
    {
        unsigned m_key;
        int m_size;
        unsigned getKey(unsigned subKey, int bits) const
        {
            const int size = m_size + bits;
            return (((subKey + 1) << (sizeof(unsigned) * 8 - size)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        }
    } m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
};
struct hknpCollisionFilter : hkReferencedObject
{
    struct FilterInput
    {
        FilterInput()
        {
            m_filterData.m_materialId = hknpMaterialId(0xffff);
            m_filterData.m_collisionFilterInfo = 0;
            m_filterData.m_userData = 0;
        }
        hknpQueryFilterData m_filterData;
        const hknpBody *m_body;
        const hknpShape *m_rootShape;
        const hknpShape *m_parentShape;
        unsigned m_shapeKey;
        const hknpShape *m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type, bool swapped, const FilterInput &a,
                                    const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject
{
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                           hknpQueryFilterData *) const;
    virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type, const hknpBody *body,
                        const hknpShape *root, const hknpShape *parent, unsigned key, const hknpShape *child,
                        hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext
{
    const void *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
};
struct hknpAabbQuery
{
    const hknpCollisionFilter *m_filter;
    hknpQueryFilterData m_filterData;
};
struct hknpShapeCollector;
namespace hknpShapeType
{
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk
{
    struct Cache;
};
template <class T> class hkBlockStream
{
  public:
    class Writer;
};
struct hknpShape : hkReferencedObject
{
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void *m_properties;
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    virtual hknpShapeType::Enum getType(void) const;
    virtual int calcSize(void) const;
    virtual void calcAabb(hkTransformf const &, hkAabb &) const;
    virtual hknpShapeSignals *getMutationSignals(void);
    virtual int getNumberOfSupportVertices(void) const;
    virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
    virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
    virtual void convertVertexIdsToVertices(unsigned char const *, int, hkcdVertex *) const;
    virtual int getNumberOfFaces(void) const;
    virtual void getFaceInfo(int, hkVector4f &, int &) const;
    virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
    virtual int getSupportingFace(hkVector4f const &, hkVector4f const &, hkcdGsk::Cache const *, bool,
                                  unsigned int, hkVector4f &, int &) const;
    virtual float calcMinAngleBetweenFaces(void) const;
    virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
    virtual int getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                                          hkBlockStream<SdfContactPoint>::Writer &) const;
    virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
    virtual int getShapeKeys(unsigned int *, int, unsigned int, GetShapeKeysConfig const &) const;
    virtual int getLeafShapes(unsigned int const *, int, struct hknpShapeCollector *) const;

    struct MassConfig;
    struct BuildSurfaceGeometryConfig;
    virtual void castRayImpl(hknpCollisionQueryContext *, const class hknpRayCastQuery &,
                             const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                             class hknpCollisionQueryCollector *) const;
    virtual void queryPointImpl(hknpCollisionQueryContext *, const class hknpPointQuery &,
                                const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                                hknpCollisionQueryCollector *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &, hkArray<unsigned> *,
                               hkAabb *) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &, const hknpShapeQueryInfo &,
                               const hknpQueryFilterData &, const hknpShapeQueryInfo &,
                               hknpCollisionQueryCollector *, hkAabb *) const;
    virtual int selectLevelOfDetail(const class hknpSolverInfo &, const hknpCdBody &, int) const;
    virtual void buildMassProperties(const MassConfig &, class hkDiagonalizedMassProperties &) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig &, class hkGeometry *) const;
    virtual void checkConsistency() const;
};
class hknpCompositeShape : public hknpShape
{
    char m_edgeWeldingMap[40];
    unsigned m_shapeTagCodecInfo;
};
class hknpHeightFieldShape : public hknpCompositeShape
{
  public:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale, m_intToFloatScale;
    int m_intSizeX, m_intSizeZ;
    int m_numBitsX, m_numBitsZ;
    char m_minMaxTree[48];
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
    virtual void getQuadInfoAt(int x, int z, hkVector4f *heights, hkUint16 *shapeTag, hkBool32 *flip) const;
    virtual void getMinMax4(int level, int x, int z, hkVector4f *minY, hkVector4f *maxY) const;
};

using namespace hknpHeightFieldShapeUtils;
struct QuadInfo
{
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkBool32 m_flip;
};
struct QuadTreeWalker
{
    QuadTreeWalkerStackElement m_stack[48];
    int m_stackSize;
    const hknpHeightFieldShape *m_shape;
    QuadInfo m_quad;
    const hknpHeightFieldShape *m_heightField;
    QuadInfo m_scratch;
    const QuadTreeWalkerStackElement &top() const { return m_stack[m_stackSize - 1]; }
    __forceinline const QuadTreeWalkerStackElement *getNextLeafAabb(const hkAabb &query, hkAabb *nmp)
    {
        while (m_stackSize)
        {
            if (top().m_level == 0)
            {
                if (top().m_x >= m_shape->m_intSizeX || top().m_z >= m_shape->m_intSizeZ)
                {
                    --m_stackSize;
                    continue;
                }
                m_heightField->getQuadInfoAt(top().m_x, top().m_z, &m_scratch.m_heights,
                                             &m_scratch.m_shapeTag, &m_scratch.m_flip);
                m_quad = m_scratch;
                return &m_stack[--m_stackSize];
            }
            else
            {
                hkVector4f maxY, minY;
                minY.setBroadcast<1>(top().m_aabb.m_min);
                maxY.setBroadcast<1>(top().m_aabb.m_max);
                int level = top().m_level - 1;
                if (level >= m_shape->m_minMaxTreeCoarseness)
                    m_shape->getMinMax4(level, top().m_x, top().m_z, &minY, &maxY);
                descendQuadTreeWithAabb<1>(m_stack, m_stackSize, top().m_aabb, minY, maxY, top().m_x,
                                           top().m_z, top().m_level - 1, query, nmp);
            }
        }
        return 0;
    }
};
extern void QuadTreeWalker_ctor(QuadTreeWalker *, const hknpHeightFieldShape *, const hkVector4f &,
                          const hkVector4f &);

class hknpAabbQueryUtil
{
  public:
    static __forceinline void addHit(const hknpBody *__restrict queryBody,
                                     const hknpQueryFilterData &queryShapeFilterData,
                                     const hknpBody *__restrict targetBody, unsigned targetShapeKey,
                                     const hknpQueryFilterData &targetShapeFilterData,
                                     hknpCollisionQueryCollector *collector)
    {
        hknpCollisionResult result;
        result.m_queryType = hknpCollisionQueryType::AABB;
        result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId();
        result.m_queryBodyInfo.m_shapeMaterialId = queryShapeFilterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryShapeFilterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = queryShapeFilterData.m_userData;
        result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId();
        result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
        collector->addHit(result);
    }
    static __forceinline void addHit(const hknpBody *queryBody, const hknpBody *targetBody,
                                     unsigned targetShapeKey, hknpCollisionQueryCollector *collector)
    {
        hknpCollisionResult result;
        result.m_queryType = hknpCollisionQueryType::AABB;
        result.m_queryBodyInfo.m_bodyId = queryBody ? queryBody->m_id : hknpBodyId();
        result.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId();
        result.m_hitBodyInfo.m_shapeKey = targetShapeKey;
        collector->addHit(result);
    }
};

// Report both triangles only when the filter accepts the entire quad.
template <class Collector, int Mode>
void hknpHeightFieldShape_queryAabb(hknpCollisionQueryContext *, const hknpAabbQuery &,
                                    const hknpShapeQueryInfo &, const hkAabb &, const hknpHeightFieldShape *,
                                    const hknpShapeQueryInfo &, const hknpQueryFilterData &, Collector *,
                                    hkAabb *);

// src: PC_PDB_2019 0x1414f3c00
template <>
void hknpHeightFieldShape_queryAabb<hknpCollisionQueryCollector, 1>(
    hknpCollisionQueryContext *queryContext, const hknpAabbQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hkAabb &intAabb, const hknpHeightFieldShape *targetShape,
    const hknpShapeQueryInfo &targetShapeInfo, const hknpQueryFilterData &targetShapeFilterData,
    hknpCollisionQueryCollector *collector, hkAabb *nmp)
{
    QuadTreeWalker quadTreeWalker;
    QuadTreeWalker_ctor(&quadTreeWalker, targetShape, intAabb.m_min, intAabb.m_max);
    const hkAabb &root = quadTreeWalker.m_stack[hkLong(quadTreeWalker.m_stackSize) - 1].m_aabb;
    nmp->m_max.setMin(nmp->m_max, root.m_max);
    nmp->m_min.setMax(nmp->m_min, root.m_min);
    while (const QuadTreeWalkerStackElement *leaf = quadTreeWalker.getNextLeafAabb(intAabb, nmp))
    {
        unsigned primitiveKey0 = (leaf->m_z << (targetShape->m_numBitsX + 1)) + 2 * leaf->m_x;
        unsigned targetShapeKey0 =
            targetShapeInfo.m_shapeKeyPath.getKey(primitiveKey0, targetShape->m_numShapeKeyBits);
        unsigned targetShapeKey1 =
            targetShapeInfo.m_shapeKeyPath.getKey(primitiveKey0 + 1, targetShape->m_numShapeKeyBits);
        if (queryContext->m_shapeTagCodec)
        {
            const hknpShapeTagCodec *shapeTagCodec = queryContext->m_shapeTagCodec;
            hknpQueryFilterData targetChildShapeFilterData0 = targetShapeFilterData;
            hknpQueryFilterData targetChildShapeFilterData1 = targetShapeFilterData;
            shapeTagCodec->decode(quadTreeWalker.m_quad.m_shapeTag, hknpCollisionQueryType::AABB,
                                  targetShapeInfo.m_body, targetShapeInfo.m_rootShape, targetShape,
                                  targetShapeKey0, 0, &targetChildShapeFilterData0);
            shapeTagCodec->decode(quadTreeWalker.m_quad.m_shapeTag, hknpCollisionQueryType::AABB,
                                  targetShapeInfo.m_body, targetShapeInfo.m_rootShape, targetShape,
                                  targetShapeKey1, 0, &targetChildShapeFilterData1);
            if (query.m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData.m_materialId = query.m_filterData.m_materialId;
                shapeFilterInputA.m_filterData.m_collisionFilterInfo =
                    query.m_filterData.m_collisionFilterInfo;
                shapeFilterInputA.m_filterData.m_userData = query.m_filterData.m_userData;
                shapeFilterInputA.m_body = queryShapeInfo.m_body;
                shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
                shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
                shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
                shapeFilterInputA.m_shape = 0;
                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_body = targetShapeInfo.m_body;
                shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
                shapeFilterInputB.m_parentShape = targetShape;
                shapeFilterInputB.m_shape = 0;
                shapeFilterInputB.m_filterData.m_materialId = targetChildShapeFilterData0.m_materialId;
                shapeFilterInputB.m_filterData.m_collisionFilterInfo =
                    targetChildShapeFilterData0.m_collisionFilterInfo;
                shapeFilterInputB.m_filterData.m_userData = targetChildShapeFilterData0.m_userData;
                shapeFilterInputB.m_shapeKey = targetShapeKey0;
                if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB, true, shapeFilterInputA,
                                                        shapeFilterInputB))
                    continue;
                shapeFilterInputB.m_filterData.m_materialId = targetChildShapeFilterData1.m_materialId;
                shapeFilterInputB.m_filterData.m_collisionFilterInfo =
                    targetChildShapeFilterData1.m_collisionFilterInfo;
                shapeFilterInputB.m_filterData.m_userData = targetChildShapeFilterData1.m_userData;
                shapeFilterInputB.m_shapeKey = targetShapeKey1;
                if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::AABB, true, shapeFilterInputA,
                                                        shapeFilterInputB))
                    continue;
            }
            hknpAabbQueryUtil::addHit(queryShapeInfo.m_body, query.m_filterData, targetShapeInfo.m_body,
                                      targetShapeKey0, targetChildShapeFilterData0, collector);
            hknpAabbQueryUtil::addHit(queryShapeInfo.m_body, query.m_filterData, targetShapeInfo.m_body,
                                      targetShapeKey1, targetChildShapeFilterData1, collector);
        }
        else
        {
            hknpAabbQueryUtil::addHit(queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey0,
                                      collector);
            hknpAabbQueryUtil::addHit(queryShapeInfo.m_body, targetShapeInfo.m_body, targetShapeKey1,
                                      collector);
        }
    }
}
}   // namespace f4m_1414f3c00
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
