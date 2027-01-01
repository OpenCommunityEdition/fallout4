#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <xmmintrin.h>
#include <string.h>
#include <stdint.h>
#include "TESForm.h"

// @f4 0x140060f10
// HeightField::QHighResEdgeSize   heightfieldcaster.cpp:539
namespace f4m_140060f10 {
class HeightField {
public:
    unsigned int QHighResEdgeSize();
};

unsigned int HeightField::QHighResEdgeSize() // src: PC_PDB_2019 0x140060f10
{
    return 0x21;
}
}   // namespace f4m_140060f10

// @f4 0x140060f20
// `anonymous namespace'::notImplementedClosestPoints   hknpcollisionquerydispatcher.inl:151
namespace f4m_140060f20 {
// src: PC_PDB_2019 0x140060f20
extern "C" void notImplementedClosestPoints_f()
{
}
}   // namespace f4m_140060f20

// @f4 0x140060f30
// `anonymous namespace'::nopClosestPoints   hknpcollisionquerydispatcher.inl:162
namespace f4m_140060f30 {
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopClosestPoints_f(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
}
}   // namespace f4m_140060f30

// @f4 0x140060f40
// `anonymous namespace'::notImplementedShapeCast   hknpcollisionquerydispatcher.inl:173
namespace f4m_140060f40 {
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void notImplementedShapeCast_f(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}
}   // namespace f4m_140060f40

// @f4 0x140060f50
// `anonymous namespace'::nopShapeCast   hknpcollisionquerydispatcher.inl:184
namespace f4m_140060f50 {
struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
class hknpShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

void nopShapeCast_f(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
}
}   // namespace f4m_140060f50

// @f4 0x140060f60
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_140060f60 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

class hkcdVertex : public hkVector4f {};

struct hkRelArrayVertices {
    uint16_t m_size;
    uint16_t m_offset;

    __forceinline const hkcdVertex* begin() const
    {
        return reinterpret_cast<const hkcdVertex*>(reinterpret_cast<const uint8_t*>(this) + m_offset);
    }
};

class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;

    __forceinline const class hknpConvexShape* asConvexShape() const
    {
        return (m_flags & 1) ? reinterpret_cast<const class hknpConvexShape*>(this) : 0;
    }
};

class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArrayVertices m_vertices;
};

struct hknpBodyId {
    uint32_t m_serialAndIndex;

    static __forceinline hknpBodyId invalid()
    {
        hknpBodyId id;
        id.m_serialAndIndex = 0x7fffffff;
        return id;
    }
};

struct hkAabb16 {
    uint16_t m_min[4];
    uint16_t m_max[4];
};

class hknpBody {
public:
    hkTransformf m_transform;
    uint32_t m_flags;
    uint32_t m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
};

struct hknpQueryFilterData {
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery {
    hkPadSpu<void*> m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        uint16_t m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;

        __forceinline BodyInfo()
        {
            m_bodyId.m_serialAndIndex = 0x7fffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeKey = 0xffffffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint64_t m_queryType;

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 4;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk {
    enum GetClosestPointStatus { STATUS_OK = 0 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        hkPadSpu<uint32_t> m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        hkPadSpu<float> m_terminationGrowthRate;

        __forceinline GetClosestPointInput()
        {
            m_handlePenetration = 0;
            m_coreCollisionTolerance = hkSimdFloat32::fromFloat(3.40282e+38f);
            m_terminationGrowthRate = 1.4f;
        }
    };
    struct Cache {
        uint8_t m_vertexIds[4];
        uint8_t m_dimAb;

        __forceinline void initEmpty()
        {
            *reinterpret_cast<uint32_t*>(m_vertexIds) = 0;
            m_dimAb = 0x41;
        }
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA;
        hkVector4f m_pointAinA;
    };
    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA, int numVertsA,
        const hkcdVertex* vertsB, int numVertsB,
        const GetClosestPointInput& input, Cache* __restrict cache, GetClosestPointOutput& output);
}

class hkLifoAccess : public hkLifoAllocator {
public:
    __forceinline void* alloc128(int numBytes)
    {
        void* next = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && hkUlong(next) <= hkUlong(m_end)) {
            void* ret = m_cur;
            m_cur = next;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }
};

static __forceinline const hkcdVertex* AllocScaledVerts(const hknpShapeQueryInfo& info, const hkcdVertex* verts, int numVerts)
{
    hkLifoAccess* lifo = static_cast<hkLifoAccess*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* scaled = static_cast<hkcdVertex*>(lifo->alloc128(numBytes));
    for (int i = 0; i < numVerts; i++) {
        const hkcdVertex& src = verts[i];
        hkcdVertex& dst = scaled[i];
        hkVector4f v;
        v.setAddMul(info.m_shapeScaleOffset, info.m_shapeScale, src);
        dst.setXYZ_W(v, src);
    }
    return scaled;
}

static __forceinline void FreeScaledVerts(const hkcdVertex* verts, int numVerts)
{
    int numBytes = (numVerts * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    lifo->fastBlockFree(const_cast<hkcdVertex*>(verts), numBytes);
}

extern "C" const hkVector4f DAT_143828470;
extern "C" const hkVector4f DAT_1438286b0;
extern "C" const hkVector4f DAT_143828480;
extern "C" const hkVector4f DAT_143828660;
extern "C" const float DAT_142c4cfe0;

extern "C" const __m128 hkMath_hkSse_floatThree;
extern "C" const __m128 hkMath_hkSse_floatHalf;

static __forceinline void Dot3_3vs3(const hkVector4f& a0, const hkVector4f& b0, const hkVector4f& a1, const hkVector4f& b1,
                                    const hkVector4f& a2, const hkVector4f& b2, hkVector4f& dotsOut)
{
    hkVector4f c0; c0.setMul(a0, b0);
    hkVector4f c1; c1.setMul(a1, b1);
    hkVector4f c2; c2.setMul(a2, b2);
    {
        const __m128 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const __m128 tmp2 = _mm_unpackhi_ps(c0.m_quad, c1.m_quad);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
        c2.m_quad = _mm_shuffle_ps(tmp2, c2.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
    }
    hkVector4f s; s.setAdd(c0, c1);
    dotsOut.setAdd(s, c2);
}


struct hknpCollisionQueryContext;

namespace anon_140060f60 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x140060f60
void convexVsConvex(hknpCollisionQueryContext* queryContext,
                    const hknpClosestPointsQuery& query,
                    const hknpShapeQueryInfo& queryShapeInfo,
                    const hknpShape* targetShape,
                    const hknpQueryFilterData& targetShapeFilterData,
                    const hknpShapeQueryInfo& targetShapeInfo,
                    const hkTransformf& queryToTarget,
                    bool queryAndTargetSwapped,
                    hknpCollisionQueryCollector* collector)
{
    const hknpConvexShape* convexA = query.m_shape->asConvexShape();
    const hknpConvexShape* convexB = targetShape->asConvexShape();
    const hkcdVertex* vertsA = convexA->m_vertices.begin();
    const hkcdVertex* vertsB = convexB->m_vertices.begin();
    int numA = convexA->m_vertices.m_size;
    int numB = convexB->m_vertices.m_size;

    if (queryShapeInfo.m_shapeIsScaled) {
        vertsA = AllocScaledVerts(queryShapeInfo, vertsA, numA);
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        vertsB = AllocScaledVerts(targetShapeInfo, vertsB, numB);
    }

    const float radiusB = targetShapeInfo.m_shapeConvexRadius;
    const float radiusA = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 maxDistance = collector->m_earlyOutThreshold;
    hkSimdFloat32 rB; rB.setFromFloat(radiusB);
    hkSimdFloat32 rA; rA.setFromFloat(radiusA);
    hkSimdFloat32 radiusSum; radiusSum.setAdd(rA, rB);

    hkVector4f hitNormal; hitNormal.setZero();
    hkVector4f hitPoint; hitPoint.setZero();
    bool hit;

    if (numA == 1 && numB == 3) {
        hkVector4f p; p._setTransformedPos(queryToTarget, vertsA[0]);
        hkVector4f lo; lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
        hkVector4f hi; hi.setXYZ_W(DAT_143828480, DAT_143828660);
        hkVector4f e0; e0.setSub(vertsB[1], vertsB[0]);
        hkVector4f e1; e1.setSub(vertsB[2], vertsB[1]);
        hkVector4f e2; e2.setSub(vertsB[0], vertsB[2]);
        hkVector4f d0; d0.setSub(p, vertsB[0]);
        hkVector4f d1; d1.setSub(p, vertsB[1]);
        hkVector4f d2; d2.setSub(p, vertsB[2]);
        hkVector4f n; n.setCross(e0, e1);
        hkVector4f c0; c0.setCross(e0, d0);
        hkVector4f c1; c1.setCross(e1, d1);
        hkVector4f c2; c2.setCross(e2, d2);

        hkVector4f dots;
        Dot3_3vs3(c0, n, c1, n, c2, n, dots);

        hkVector4f closest;
        if (lo.less(dots).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
            hkSimdFloat32 nn = n.dot<3>(n);
            hkSimdFloat32 nd = n.dot<3>(d0);
            hkSimdFloat32 t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(nd, nn);
            closest.setSubMul(p, n, t);
        } else {
            hkVector4f lens; Dot3_3vs3(e0, e0, e1, e1, e2, e2, lens);
            hkVector4f proj; Dot3_3vs3(d0, e0, d1, e1, d2, e2, proj);
            hkVector4f t; t.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(proj, lens);
            t.setClamped(t, lo, hi);

            hkVector4f ty; ty.setBroadcast<1>(t);
            hkVector4f q1; q1.setSubMul(d1, ty, e1);
            hkVector4f tz; tz.setBroadcast<2>(t);
            hkVector4f tx; tx.setBroadcast<0>(t);
            hkVector4f q2; q2.setSubMul(d2, tz, e2);
            hkVector4f q0; q0.setSubMul(d0, tx, e0);

            q0.setSelect(q1.dot<3>(q1).greater(q0.dot<3>(q0)), q0, q1);
            q0.setSelect(q0.dot<3>(q0).less(q2.dot<3>(q2)), q0, q2);
            closest.setSub(p, q0);
        }

        p.sub(closest);
        hkSimdFloat32 lenSq = p.dot<3>(p);
        hkSimdFloat32 invLen;
        {
            const __m128 equalsZero = _mm_cmple_ps(lenSq.m_real, _mm_setzero_ps());
            hkSimdFloat32 selfNonZero = lenSq;
            hkSimdReal_AdvancedInterface::avoidDivideByZeroInDebug<HK_ACC_23_BIT>(equalsZero, selfNonZero.m_real);
            const __m128 e = _mm_rsqrt_ps(selfNonZero.m_real);
            const __m128 he = _mm_mul_ps(hkMath_hkSse_floatHalf, e);
            const __m128 ree = _mm_mul_ps(_mm_mul_ps(selfNonZero.m_real, e), e);
            invLen.m_real = _mm_andnot_ps(equalsZero, _mm_mul_ps(he, _mm_sub_ps(hkMath_hkSse_floatThree, ree)));
        }
        p.mul(invLen);
        hkSimdFloat32 distance;
        distance.m_real = _mm_sub_ps(_mm_mul_ps(invLen.m_real, lenSq.m_real), radiusSum.m_real);
        if (distance.isLess(maxDistance)) {
            hitPoint.setAddMul(closest, p, rB);
            hitNormal = p;
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance.m_real = DAT_143828660.m_quad;
        input.m_handlePenetration = 1;
        hkcdGsk::Cache cache;
        cache.initEmpty();
        input.m_aTb = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        int status = hkcdGsk::getClosestPoint(vertsB, numB, vertsA, numA, input, &cache, output);
        hkSimdFloat32 distance; distance.setSub(output.m_distance, radiusSum);
        if (status <= 4 && distance.isLess(maxDistance)) {
            hitPoint.setSubMul(output.m_pointAinA, output.m_normalInA, rB);
            hitNormal.setNeg<4>(output.m_normalInA);
            maxDistance = distance;
            hit = true;
        } else {
            hit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsB, numB);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        FreeScaledVerts(vertsA, numA);
    }

    if (hit) {
        hknpCollisionResult result;
        result.m_fraction = maxDistance.getReal();
        result.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld.val(), hitPoint);
        result.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), hitNormal);

        const hknpBody* bodyA = queryShapeInfo.m_body;
        result.m_queryBodyInfo.m_bodyId = bodyA ? bodyA->m_id : hknpBodyId::invalid();
        result.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        result.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
        result.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        result.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;

        const hknpBody* bodyB = targetShapeInfo.m_body;
        result.m_hitBodyInfo.m_bodyId = bodyB ? bodyB->m_id : hknpBodyId::invalid();
        result.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        result.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
        result.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        result.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

        collector->addHit(result);
    }
}

} // namespace hknpClosestPointFuncs
} // namespace anon_140060f60
}   // namespace f4m_140060f60

// @f4 0x1400619c0
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_1400619c0 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_1400619c0
{
    // Appends a child index in the next numBits bits; the unused low bits stay set.
    void Append(int index, int numBits)
    {
        int newSize = size + numBits;
        key = (key & hknpShapeKeyPath_usedBitsMaskTable[size]) | (((index + 1) << (sizeof(key) * 8 - newSize)) - 1);
        size += numBits;
    }

    unsigned int key;           // 0x00
    int size;                   // 0x04
};

// A collection of child shapes.
struct ChildCollection_1400619c0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual int GetCount();
    virtual void GetChild(int index, void* child);
    virtual unsigned short GetChildKey(int index);
};

// A shape whose children are walked.
struct Shape_1400619c0
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_1400619c0* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_1400619c0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_1400619c0
{
    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    void* unk18;                // 0x18
    void* shape;                // 0x20
    void* unk28;                // 0x28
    void* unk30;                // 0x30
};

// The per-shape context of the query (0x60 bytes).
struct Context_1400619c0
{
    Context_1400619c0(const Context_1400619c0& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_1400619c0 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_1400619c0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_1400619c0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_1400619c0* shape,
                         unsigned int key, ChildShape_1400619c0* child, void** queryData);
};

struct Walker_1400619c0
{
    void* dispatcher;                       // 0x00
    ChildListener_1400619c0* listener;      // 0x08
    ChildShape_1400619c0* childShape;       // 0x10
};

struct ChildData_1400619c0
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_1400619c0
{
    ChildData_1400619c0 lower;
    ChildData_1400619c0 upper;
};

void hknpTriangleShape_setVertices(ChildShape_1400619c0* child, ChildData_1400619c0* data, ChildData_1400619c0* out0,
                   ChildData_1400619c0* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_1400619c0* walker, Query_1400619c0* query, Context_1400619c0* context,
                   const Filter_1400619c0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_1400619c0* walker, const Query_1400619c0* query, const Context_1400619c0* context,
                   const Filter_1400619c0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_1400619c0* shape = (Shape_1400619c0*)query->shape;
    ChildCollection_1400619c0* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_1400619c0 data;
        children->GetChild(i, &data);
        ChildShape_1400619c0* child = walker->childShape;
        ChildBounds_1400619c0 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_1400619c0 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_1400619c0 childQuery = *query;
        childQuery.shape = child;

        if (walker->listener)
        {
            unsigned short childKey = children->GetChildKey(i);
            walker->listener->OnChild(childKey, 4, context->unk00, context->unk08, shape, childContext.path.key, child,
                                      &childQuery.unk08);
        }
        hknpCollisionQueryDispatcherBase_getClosestPoints(walker->dispatcher, walker, &childQuery, &childContext, filter, arg5, arg6, arg7, arg8, arg9);
    }
}
}   // namespace f4m_1400619c0

// @f4 0x140061c00
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_140061c00 {
// stand-in: QueryTransform (rotation columns, then the translation)
struct QueryTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const QueryTransform& a, const QueryTransform& b);

    hkVector4f m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(QueryTransform& out, const QueryTransform& aTb, const QueryTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4f DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4f DAT_143828680;   // the scale tolerance
extern const uint32_t hknpShapeKeyPath_usedBitsMaskTable[];  // key masks by the number of bits used

// stand-in: hknpShape
struct hknpShape {
    uint8_t pad00[0x12];
    uint8_t m_numShapeKeyBits;          // 12
    uint8_t pad13;
    float m_convexRadius;               // 14
};

// stand-in: hknpShapeInstance (0x80 bytes)
struct hknpShapeInstance {
    QueryTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4f m_scale;                  // 40
    const hknpShape* m_shape;           // 50
    uint16_t m_shapeTag;                // 58
    uint8_t pad5a[0x60 - 0x5a];
    uint8_t m_isFree;                   // 60
    uint8_t pad61[0x80 - 0x61];
};

// stand-in: hknpStaticCompoundShape
struct hknpStaticCompoundShape : hknpShape {
    uint8_t pad18[0x60 - 0x18];
    // walks the instances in use (free slots are skipped)
    struct Iterator {
        Iterator(const hknpStaticCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
        void next()
        {
            while (++m_index < m_shape.m_instanceCount) {
                if (!m_shape.m_instances[(int16_t)m_index].m_isFree)
                    return;
            }
            m_index = -1;
        }
        bool isValid() const { return m_index != -1; }
        int16_t getIndex() const { return (int16_t)m_index; }

        const hknpStaticCompoundShape& m_shape;
        int m_index;
    };

    hknpShapeInstance* m_instances;     // 60
    int m_instanceCount;                // 68
};

// stand-in: the shape key path of a query
struct hknpShapeKeyPath {
    // appends the key of a child to the path
    void appendSubKey(uint32_t subKey, uint8_t numBits)
    {
        const int newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hknpShapeQueryInfo
struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeAabb = other.m_shapeAabb;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeHasFlippedFaces = other.m_shapeHasFlippedFaces;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    hkPadSpu<const void*> m_body;                 // 00
    hkPadSpu<const hknpShape*> m_rootShape;       // 08
    hkPadSpu<const hknpShape*> m_parentShape;     // 10
    hknpShapeKeyPath m_shapeKeyPath;    // 18
    hkPadSpu<const QueryTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4f m_shapeScale;             // 40
    hkVector4f m_shapeScaleOffset;       // 50
};

// stand-in: the target of the query and its filter data
struct hknpQueryFilterData {
    uint64_t q0;
    uint64_t q1;
};

struct QueryTarget {
    uint64_t q00;                       // 00
    hknpQueryFilterData m_filterData;   // 08
    uint64_t q18;                       // 18
    const hknpShape* m_shape;           // 20
    uint64_t q28;                       // 28
    uint64_t q30;                       // 30
};

// stand-in: hknpShapeTagCodec
struct hknpShapeTagCodec {
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void decode(uint16_t shapeTag, int context, const void* body, const hknpShape* rootShape,
        const hknpShape* parentShape, uint32_t shapeKey, const hknpShape* shape, hknpQueryFilterData* filterData);
};

struct hknpCollisionQueryContext;

// stand-in: the dispatcher of shape queries
struct hknpCollisionQueryDispatcher {
    // runs the query against a shape (not bound yet)
    void hknpCollisionQueryDispatcherBase_getClosestPoints(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
        const void* query, const void* queryInfo, const void* queryFilterData, const QueryTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const QueryTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        QueryTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        QueryTransform instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 scale = instance.m_scale.m_quad;
        __m128 diff = _mm_sub_ps(scale, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.m_col[0].m_quad.m128_u32[3] >> 5) & 1;
            instanceInfo.m_shapeScale.m_quad = scale;
            instanceInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
        }

        QueryTarget instanceTarget = target;
        instanceTarget.m_shape = childShape;
        if (context->m_shapeTagCodec)
            context->m_shapeTagCodec->decode(instance.m_shapeTag, 4, targetInfo.m_body, targetInfo.m_rootShape, shape,
                instanceInfo.m_shapeKeyPath.m_key, childShape, &instanceTarget.m_filterData);

        context->m_dispatcher->hknpCollisionQueryDispatcherBase_getClosestPoints(context, instanceTarget, instanceInfo, query, queryInfo, queryFilterData,
            queryToInstance, swapped, collector);
    }
}
}   // namespace f4m_140061c00

// @f4 0x140061f40
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_140061f40 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void hknpClosestPointFuncs_getClosestPointsFlipped(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void hknpClosestPointFuncs_compoundVsShape(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void hknpClosestPointFuncs_compoundVsCompound(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        hknpClosestPointFuncs_getClosestPointsFlipped(object, source, count, context, value, index, flags, mode, data);
    else
        hknpClosestPointFuncs_compoundVsShape(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_140061f40

// @f4 0x140062f70
// `anonymous namespace'::InitHiResData   heightfieldcaster.cpp:377
namespace f4m_140062f70 {
class TESObjectCELL;
struct BSTSetKeyValuePolicy;

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, Value, Policy>, set form: the key is the value)
template <class Key, class Value, class Policy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08 null: the slot is free
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key, Value, Policy, HashPolicy, Allocator, N>)
template <class Key, class Value, class Policy, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Policy> entry_type;
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>, reduced)
template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    // Drops every entry; the table keeps its storage.
    void Clear()
    {
        if (pTable) {
            entry_type* pEntry = pTable;
            unsigned int uiCount = uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    NoOpFunctor(pEntry->key, pEntry->key);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
        } else {
            uiSize = 0;
        }
        uiFree = uiSize;
        uiLastFree = uiSize;
    }

    char unk00[0xc];          // 00
    unsigned int uiSize;      // 0c capacity, a power of two
    unsigned int uiFree;      // 10
    unsigned int uiLastFree;  // 14
    entry_type* pTerminator;  // 18
    char unk20[8];            // 20
    entry_type* pTable;       // 28
};

typedef BSTScatterTableKernel<BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
                                                    BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*,
                                                                                                     const TESObjectCELL*,
                                                                                                     BSTSetKeyValuePolicy> >,
                                                    8> >
    CellSetKernel;

// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    // src: PC_PDB_2019 (TESWorldSpace::CellDims): cell-coordinate bounds
    struct CellDims
    {
        short sMinX;  // 00
        short sMinY;  // 02
        short sMaxX;  // 04
        short sMaxY;  // 06
    };
};

extern CellSetKernel DAT_1436ceb38;                // the high-resolution cell set
extern TESWorldSpace::CellDims DAT_1458cf1a0;      // CellDims

// src: PC_PDB_2019 0x140062f70 (Shared/Havok/HeightFieldCaster.cpp, an anonymous-namespace function there):
// empties the high-resolution cell set and resets the bounds to an empty (inverted) box.
void InitHiResData()
{
    DAT_1436ceb38.Clear();
    DAT_1458cf1a0.sMinX = 0x7fff;
    DAT_1458cf1a0.sMinY = 0x7fff;
    DAT_1458cf1a0.sMaxX = -0x8000;
    DAT_1458cf1a0.sMaxY = -0x8000;
}
}   // namespace f4m_140062f70

// @f4 0x140063010
// `anonymous namespace'::IsSetMember   heightfieldcaster.cpp:390
namespace f4m_140063010 {
// src: PC_PDB_2019 0x140063010
// Shared/Havok/HeightFieldCaster.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(kKey);
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

template <class Key>
struct BSTSetTraits
{
    typedef Key key_type;
    typedef Key value_type;
    typedef BSTSetEntry<Key> entry_type;
    typedef BSTScatterTableDefaultHashPolicy<Key> hash_policy;
};

template <class Key, class Table>
class BSTSet : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
               public BSTScatterTableBase<BSTSetTraits<Key> >
{
};

class TESObjectCELL;

template <>
struct BSTScatterTableDefaultHashPolicy<TESObjectCELL*>
{
    unsigned int operator()(TESObjectCELL* const& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

// the cells the height-field caster works on
extern BSTSet<TESObjectCELL*, BSTDefaultScatterTable> DAT_1436ceb38;


namespace
{
    bool IsSetMember(TESObjectCELL& arCell)
    {
        TESObjectCELL* pCell = &arCell;
        return DAT_1436ceb38.QContainsKey(pCell);
    }
}
}   // namespace f4m_140063010

// @f4 0x1400630a0
// `anonymous namespace'::CollectCellsMarkedHiRes   heightfieldcaster.cpp:399
namespace f4m_1400630a0 {
struct TESObjectCELL;
struct TESObjectLAND;
namespace BSContainer { enum ForEachResult { kContinue = 1, kStop = 0 }; }

extern "C" {
extern unsigned char DAT_1436ceb40[];
extern unsigned __int64 DAT_1436ceb60;
extern short DAT_1458cf1a0;
extern short DAT_1458cf1a2;
extern short DAT_1458cf1a4;
extern short DAT_1458cf1a6;

TESObjectLAND* TESObjectCELL_GetLand(TESObjectCELL* cell);
bool TESObjectLAND_IsLandMarkedHiRes(TESObjectLAND* land);
void BSCRC32_GenerateCRC(unsigned int* crc, unsigned __int64 value, int start);
bool BSTScatterTableKernel_SetAt(void* table, void* pTable, unsigned int hash,
                   TESObjectCELL* const* key, TESObjectCELL* const* value,
                   void* previousValueHandler);
void BSTScatterTableBase_Rehash(void* table);
void TESObjectCELL_GetDataXandY(TESObjectCELL* cell, int* x, int* y);
}

namespace {

// Adds a cell with high-resolution land to the tracked set and expands the
// cell bounds to include it. // src: PC_PDB_2019 0x1400630a0
BSContainer::ForEachResult CollectCellsMarkedHiRes(TESObjectCELL* apCell)
{
    TESObjectCELL* cell = apCell;
    if (apCell != nullptr)
    {
        TESObjectLAND* land = TESObjectCELL_GetLand(cell);
        if (land != nullptr && TESObjectLAND_IsLandMarkedHiRes(land))
        {
            unsigned int crc;
            BSCRC32_GenerateCRC(&crc, (unsigned __int64)cell, 0);
            unsigned int hash = crc;

            char previousValueHandler;
            while (!BSTScatterTableKernel_SetAt(DAT_1436ceb40, (void*)DAT_1436ceb60, hash,
                                  &apCell, &apCell, &previousValueHandler))
                BSTScatterTableBase_Rehash(DAT_1436ceb40);

            int x;
            int y;
            TESObjectCELL_GetDataXandY(cell, &x, &y);

            if (DAT_1458cf1a2 >= y)
                DAT_1458cf1a2 = (short)y;
            if (DAT_1458cf1a0 >= x)
                DAT_1458cf1a0 = (short)x;
            if (DAT_1458cf1a6 <= y)
                DAT_1458cf1a6 = (short)y;
            if (DAT_1458cf1a4 <= x)
                DAT_1458cf1a4 = (short)x;
        }
    }
    return BSContainer::kContinue;
}

} // namespace
}   // namespace f4m_1400630a0

// @f4 0x140063200
// <lambda_ac4f495cb6337a32b6c2639c75ab92d9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140063200 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_ac4f495c_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140063200

// @f4 0x140063280
// <lambda_f505e3606b021daa746af9ca727f2abb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140063280 {
// src: PC_PDB_2019 0x140063280 -- <lambda_f505e3606b021daa746af9ca727f2abb>::operator()
// (Shared/Havok/HeightFieldCaster.cpp): reschedules the stream entry a handle still holds.

// Streamer entry reschedule: takes the streamer, the entry and the id to move it to.
extern "C" void BSResource_Streamer_RescheduleEntry_2(void* aStreamer, void* aEntry, unsigned int aId);
extern "C" void* DAT_1438ccfd8;

// A stream handle: its first member is the entry it currently holds.
struct HFC_Handle
{
    void* entry;
};

// The lambda's capture: the id the entry is rescheduled to.
struct HFC_Reschedule
{
    unsigned int m_id;

    bool lambda_f505e360_op_call(HFC_Handle& aHandle) const;
};

bool HFC_Reschedule::lambda_f505e360_op_call(HFC_Handle& aHandle) const
{
    if (aHandle.entry)
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, aHandle.entry, m_id);
    return false;
}
}   // namespace f4m_140063280

// @f4 0x140063350
// <lambda_dae7bd69e6018c7e4b3bbf607f62ffec>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140063350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_dae7bd69_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140063350

// @f4 0x1400633a0
// <lambda_dae7bd69e6018c7e4b3bbf607f62ffec>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1400633a0 {
// src: PC_PDB_2019 0x1400633a0

// One entry in the Havok animation database's entry table. The state word is
// published by the database thread, so it is read back after a load request.
struct Entry
{
    int unk00;                      // +0x00
    int unk04;                      // +0x04
    int unk08;                      // +0x08
    volatile unsigned int m_flags;  // +0x0C
};

extern "C" void BSResource_EntryDBBase_ForceLoadEntry(void *self, Entry *entry);

// Pointer to the database singleton; its entry-table base object sits at +0x100.
extern "C" char *DAT_1438ccfd0;

bool lambda_dae7bd69(Entry **aHandle)
{
    char *db = DAT_1438ccfd0;
    Entry *entry = *aHandle;
    unsigned int state = entry->m_flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(db + 0x100, entry);
        (void)entry->m_flags;
    }
    return true;
}
}   // namespace f4m_1400633a0

// @f4 0x140063420
// <lambda_9a0403343f086a9dd896ce4a6556c90a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140063420 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool lambda_9a040334_op_call(void* context, void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140063420

// @f4 0x140063440
// <lambda_9a0403343f086a9dd896ce4a6556c90a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140063440 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_9a040334(void* item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140063440

// @f4 0x140063470
// BSCRC32::CRC<int>   bscrc32.h:107
namespace f4m_140063470 {
namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x140063470
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue);

}
}   // namespace f4m_140063470

// @f4 0x140063490
// BSCRC32::CRC<int>   bscrc32.h:88
namespace f4m_140063490 {
template <unsigned int N>
struct BSIntToType
{
    enum
    {
        value = N
    };
};

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned int data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>);

// src: PC_PDB_2019 0x140063490
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue, BSIntToType<sizeof(T)>)
{
    unsigned int result;
    GenerateCRC(result, aData, aInitialValue);
    return result;
}

template unsigned int CRC<int>(const int& aData, unsigned int aInitialValue, BSIntToType<4>);

}
}   // namespace f4m_140063490

// @f4 0x1400634b0
// BSCRC32::CRC<TESObjectREFR *>   bscrc32.h:107
namespace f4m_1400634b0 {
class TESObjectREFR;

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x1400634b0
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, (unsigned __int64)aData, aInitialValue);
    return result;
}

template unsigned int CRC<TESObjectREFR*>(TESObjectREFR* const& aData, unsigned int aInitialValue);

}
}   // namespace f4m_1400634b0

// @f4 0x1400634d0
// BSCRC32::CRC<TESObjectREFR *>   bscrc32.h:96
namespace f4m_1400634d0 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1400634d0

// @f4 0x1400634f0
// BSCRC32::CRC<TESObjectCELL const *>   bscrc32.h:107
namespace f4m_1400634f0 {
class TESObjectCELL;

namespace BSCRC32
{

void GenerateCRC(unsigned int& result, unsigned __int64 data, unsigned int initialValue);

template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue);

// src: PC_PDB_2019 0x1400634f0
template <typename T>
unsigned int CRC(const T& aData, unsigned int aInitialValue)
{
    unsigned int result;
    GenerateCRC(result, (unsigned __int64)aData, aInitialValue);
    return result;
}

template unsigned int CRC<TESObjectCELL const*>(TESObjectCELL const* const& aData, unsigned int aInitialValue);

}
}   // namespace f4m_1400634f0

// @f4 0x140063510
// BSCRC32::CRC<TESObjectCELL const *>   bscrc32.h:96
namespace f4m_140063510 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_140063510

// @f4 0x140063530
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearEachImpl<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectRE   bstbtree.h:359
namespace f4m_140063530 {
// addr: 0x140063530
// src: public symbol PC_PDB_2019 0x140063530
// BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::ClearEachImpl<NoOpFunctor>

struct Node140063530 {
    char pad[0x30];
    Node140063530* next;
};

struct Policy140063530 {
    void* arena;
    unsigned int size;
    unsigned int pad0C;
    Node140063530* root;
    Node140063530* nodes;
};

// ClearNode<NoOpFunctor>(apNode, arFunctor, abFreeMemory)
extern "C" void BSTBTreePolicy_ClearNode(Policy140063530* self, Node140063530** node, void* functor, bool freeMemory);
// BSTObjectArenaScrapAlloc::Deallocate
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Policy140063530* self, void* p);

void BSTBTreePolicy_ClearEachImpl(Policy140063530* self, void* functor, bool freeMemory)
{
    BSTBTreePolicy_ClearNode(self, &self->root, functor, freeMemory);
    if (freeMemory) {
        Node140063530* node = self->nodes;
        while (node) {
            Node140063530* current = node;
            node = node->next;
            BSTObjectArenaScrapAlloc_Deallocate(self, current);
        }
    }
    self->size = 0;
}
}   // namespace f4m_140063530

// @f4 0x140063590
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearNode<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *   bstbtree.h:1145
namespace f4m_140063590 {
class TESObjectREFR;

struct BSTObjectArenaScrapAlloc
{
    uint32_t uiPageSize;
    uint32_t uiElementSize;
    uint32_t uiNumPages;
    uint32_t uiAllocatedCount;
    void* pFirstPage;
    void* pFreeList;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(const BSTObjectArenaScrapAlloc* allocator, void* memory);

struct BSTBTreePolicy : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        TESObjectREFR* entries[6];
        Node* pChildren[7];
        uint32_t uiEntryCount;
    };

    struct NoOpFunctor
    {
    };

    void BSTBTreePolicy_ClearNode(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x140063590
void BSTBTreePolicy::BSTBTreePolicy_ClearNode(Node** appNode, NoOpFunctor& arFunctor, bool abFreeMemory)
{
    Node* pNode = *appNode;
    if (pNode)
    {
        uint32_t uiCount = pNode->uiEntryCount;
        if (uiCount)
        {
            Node** ppChild = pNode->pChildren;
            do
            {
                BSTBTreePolicy_ClearNode(ppChild, arFunctor, abFreeMemory);
                ++ppChild;
                --uiCount;
            } while (uiCount);
            BSTBTreePolicy_ClearNode(ppChild, arFunctor, abFreeMemory);
        }
        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, pNode);
            uiAllocatedCount -= 6;
        }
        else
        {
            pNode->pChildren[0] = static_cast<Node*>(pFreeList);
            pNode->uiEntryCount = 0;
            pFreeList = pNode;
        }
    }
    *appNode = 0;
}
}   // namespace f4m_140063590

// @f4 0x140063670
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:342
namespace f4m_140063670 {
class TESObjectCELL;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;                              // 0x00
    V value;                            // 0x08
    BSTScatterTableEntry* pNext;        // 0x10
};

struct ScatterKernelBase
{
    uint32_t pad00;
    uint32_t uiCapacity;                // 0x04
    uint32_t uiFreeCount;               // 0x08
    uint32_t pad0c;
    void* pSentinel;                    // 0x10
};

typedef BSTScatterTableEntry<int, TESObjectCELL*> CellEntry;

// src: PC_PDB_2019 0x140063670
bool BSTScatterTableKernel_GetAt(const ScatterKernelBase* table, const CellEntry* apTable, uint32_t auiHashValue, const int& aKey, TESObjectCELL*& aValue)
{
    const CellEntry* result = 0;
    if (apTable)
    {
        const CellEntry* entry = &apTable[auiHashValue & (table->uiCapacity - 1)];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pSentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_140063670

// @f4 0x140063740
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR   bstbtree.h:531
namespace f4m_140063740 {
struct BTreeNode_140063740 {
    void* entries[6];
    BTreeNode_140063740* children[7];
    uint32_t count;
};

struct EntryAccum_140063740 {
    void* entry;
    BTreeNode_140063740* rightChild;
};

struct PrevValDetect_140063740 {
    uint64_t unk00;
    uint32_t notFound;
};

struct BTree_140063740 {
    bool InsertEntry(BTreeNode_140063740* node, uint32_t& splitFlag, EntryAccum_140063740& outAccum,
                     void* const& key, void* const& val,
                     PrevValDetect_140063740& prevVal, bool failIfPresent);
};

extern "C" {
void BSTBTreePolicy_ShiftRight(BTreeNode_140063740* node, uint32_t idx, uint32_t count);
BTreeNode_140063740* BSTBTreePolicy_NewNode(BTree_140063740* self);
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(EntryAccum_140063740* accum, BTreeNode_140063740* node, uint32_t idx);
void BSTBTreePolicy_MoveToNode(BTreeNode_140063740* dst, uint32_t dstIdx, BTreeNode_140063740* src, uint32_t srcIdx, uint32_t count);
}

// src: PC_PDB_2019 0x140063740
bool BTree_140063740::InsertEntry(BTreeNode_140063740* node, uint32_t& splitFlag, EntryAccum_140063740& outAccum,
                                  void* const& key, void* const& val,
                                  PrevValDetect_140063740& prevVal, bool failIfPresent) {
    uint32_t count = node->count;
    uint32_t lo = 0;
    uint32_t hi = count;
    if (count != 0) {
        void* k = key;
        do {
            uint32_t mid = (lo + hi) >> 1;
            if (k <= node->entries[mid]) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        if (hi < count && node->entries[hi] == k) {
            if (!failIfPresent) {
                prevVal.notFound = 0;
                return true;
            }
            prevVal.notFound = 0;
            return false;
        }
    }

    EntryAccum_140063740 childAccum;
    childAccum.rightChild = 0;
    BTreeNode_140063740* child = node->children[hi];
    if (child) {
        bool ret = InsertEntry(child, splitFlag, childAccum, key, val, prevVal, failIfPresent);
        if (splitFlag == 0) {
            return ret;
        }
    } else {
        childAccum.entry = key;
        splitFlag = 1;
    }

    if (count < 6) {
        BSTBTreePolicy_ShiftRight(node, hi, count);
        new (&node->entries[hi]) void*(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        node->count = count + 1;
        splitFlag = 0;
        return true;
    }

    BTreeNode_140063740* newNode = BSTBTreePolicy_NewNode(this);
    if (hi < 3) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&outAccum, node, 2);
        uint32_t moveCount = 2 - hi;
        if (moveCount != 0) {
            void** ep = &node->entries[hi];
            memmove_s(ep + 1, moveCount * sizeof(void*),
                      ep, moveCount * sizeof(void*));
            memmove_s((node->children + 2) + hi, moveCount * sizeof(BTreeNode_140063740*),
                      (node->children + 1) + hi, moveCount * sizeof(BTreeNode_140063740*));
        }
        new (&node->entries[hi]) void*(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        memcpy_s(&newNode->entries[0], 3 * sizeof(void*),
                 &node->entries[3], 3 * sizeof(void*));
        memcpy_s(&newNode->children[1], 3 * sizeof(BTreeNode_140063740*),
                 &node->children[4], 3 * sizeof(BTreeNode_140063740*));
    } else {
        uint32_t rIdx = hi - 3;
        uint32_t copyStart = 0;
        if (rIdx != 0) {
            BSTBTreePolicy_EntryAccum_AdoptNodeEntry(&outAccum, node, 3);
            uint32_t insIdx = rIdx - 1;
            BSTBTreePolicy_MoveToNode(newNode, 0, node, 4, insIdx);
            new (&newNode->entries[insIdx]) void*(childAccum.entry);
            newNode->children[insIdx + 1] = childAccum.rightChild;
            copyStart = rIdx;
        } else {
            outAccum.entry = childAccum.entry;
            outAccum.rightChild = childAccum.rightChild;
        }
        if (copyStart < 3) {
            BSTBTreePolicy_MoveToNode(newNode, copyStart, node, copyStart + 3, 3 - copyStart);
        }
    }
    node->count = 3;
    newNode->count = 3;
    newNode->children[0] = outAccum.rightChild;
    outAccum.rightChild = newNode;
    return true;
}
}   // namespace f4m_140063740

// @f4 0x140063a20
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntry<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR   bstbtree.h:461
namespace f4m_140063a20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    uint8_t pad10[0x8];
    Object3* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x30];
    void* m30; // +0x30
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x28];
    void* m30; // +0x30
    void* m38; // +0x38
    uint8_t pad40[0x28];
    int m68; // +0x68
};

struct StackObj50
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct StackObj70
{
    int m0; // +0x0
};

struct StackObj40
{
    void* m0; // +0x0
    void* m8; // +0x8
};

unsigned char BSTBTreePolicy_InsertEntry(void*, void*, void*, void*, void*, void*, void*, unsigned char);
void* BSTObjectArenaScrapAlloc_Allocate(void*, int);

int BSTBTreePolicy_InsertEntry_2(Object2* arpNode, Object* arKey, void* arValue, void* arPreviousValue, void* abRequireUnique, unsigned char apArg6)
{
    StackObj40 tmp;
    StackObj70 tmp2;
    StackObj50 tmp3;
    void* value = arKey->m0;
    tmp.m8 = 0;
    tmp2.m0 = 0;
    tmp3.m0 = abRequireUnique;
    tmp3.m8 = 1;
    unsigned char result = BSTBTreePolicy_InsertEntry(arpNode, value, &tmp2, &tmp, arValue, arPreviousValue, &tmp3, apArg6);
    if (tmp2.m0 != 0)
    {
        Object4* value5;
        if (arpNode->m18 != 0)
        {
            void* value3 = arpNode->m18;
            arpNode->m18 = (Object3*)arpNode->m18->m30;
            value5 = (Object4*)value3;
        }
        else
        {
            void* result2 = BSTObjectArenaScrapAlloc_Allocate(arpNode, 0x80);
            arpNode->mc += 6;
            value5 = (Object4*)result2;
        }
        value5->m68 = 1;
        value5->m30 = value;
        value5->m0 = tmp.m0;
        value5->m38 = tmp.m8;
        arKey->m0 = value5;
    }
    arpNode->m8 += tmp3.m8;
    return result;
}
}   // namespace f4m_140063a20

// @f4 0x140063b00
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::InsertEntryAtRoot<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObje   bstbtree.h:507
namespace f4m_140063b00 {
class TESObjectREFR;

template <class T>
class BSTScrapSet {
public:
	struct Entry {
		T Key;
	};
};

struct BSTObjectArenaScrapAlloc {
	void* Allocate(unsigned int auiSize) const;
	void* pArena;
};

template <class Key, class Value, class EntryT, class Alloc, int Size, int Unk>
class BSTBTreePolicy : public Alloc {
public:
	struct Node {
		EntryT Entries[6];
		Node* pNodes[7];
		unsigned int uiUsedEntries;
	};

	struct NoOpFunctor {};

private:
	template <class F>
	bool InsertEntry(Node*& arpNode, const Key& arKey, const Value& arValue, F& arPreviousValue, bool abRequireUnique);

	template <class F>
	bool InsertEntryAtRoot(const Key& arKey, const Value& arValue, F& arPreviousValue, bool abRequireUnique);

public:
	unsigned int uiActiveEntry;
	unsigned int uiAllocatedSize;
	Node* pRoot;
	Node* pAvailNodes;
};

typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;

// src: PC_PDB_2019 0x140063b00
template <>
template <>
bool ScrapSetPolicy::InsertEntryAtRoot<ScrapSetPolicy::NoOpFunctor>(TESObjectREFR* const& arKey, TESObjectREFR* const& arValue, NoOpFunctor& arPreviousValue, bool abRequireUnique)
{
	if (!pRoot) {
		Node* pNode;
		if (pAvailNodes) {
			pNode = pAvailNodes;
			pAvailNodes = pNode->pNodes[0];
		} else {
			pNode = (Node*)Allocate(128);
			uiAllocatedSize += 6;
		}
		pNode->uiUsedEntries = 0;
		pRoot = pNode;
		pNode->pNodes[0] = 0;
	}
	return InsertEntry(pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace f4m_140063b00

// @f4 0x140063ba0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:962
namespace f4m_140063ba0 {
// src: PC_PDB_2019 0x140063ba0
// Shared/Havok/HeightFieldCaster.cpp

class TESObjectCELL;

struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;                            // +0x00
    BSTScatterTableEntry* next;         // +0x08
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
};

extern "C"
{
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    void MemoryManager_Deallocate(char* cbuffer, void* ptr, bool unk);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class Fun>
    void KillTable(Fun& aFunctor, bool abFreeMemory)
    {
        typedef typename Traits::EntryType Entry;

        Entry* pEntry = m_pTable;
        if (pEntry)
        {
            unsigned int i = m_uiCapacity;
            while (i-- != 0)
            {
                if (pEntry->next)
                {
                    aFunctor(pEntry->key, pEntry->key);
                    pEntry->next = 0;
                }
                ++pEntry;
            }

            if (abFreeMemory)
            {
                Entry* pTable = m_pTable;
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(DAT_1438cc980, pTable, false);
                m_uiCapacity = 0;
                m_pTable = 0;
            }
        }
        else
        {
            m_uiCapacity = 0;
        }

        m_uiFreeCount = m_uiCapacity;
        m_uiFreeTail = m_uiCapacity;
    }

    unsigned int m_uiUnk00;            // +0x00
    unsigned int m_uiCapacity;         // +0x04
    unsigned int m_uiFreeCount;        // +0x08
    unsigned int m_uiFreeTail;         // +0x0C
    typename Traits::EntryType* m_pSentinel; // +0x10
    unsigned long long m_unk18;        // +0x18
    typename Traits::EntryType* m_pTable;    // +0x20
};

typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
                              BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> >,
                              8>
    CellTraits;

typedef BSTScatterTableBase<CellTraits> CellTable;

typedef void CellFunctor(const TESObjectCELL* const&, const TESObjectCELL* const&);

template void CellTable::KillTable<CellFunctor>(CellFunctor& aFunctor, bool abFreeMemory);
}   // namespace f4m_140063ba0

// @f4 0x140063c60
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::Search<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::   bstbtree.h:966
namespace f4m_140063c60 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool BSTBTreePolicy_Search(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_140063c60

// @f4 0x140063ce0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,NiPointer<TESObjectREFR>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_140063ce0 {
struct BaseForm_140063ce0 {
    virtual ~BaseForm_140063ce0();
    uint64_t unk08[3];
};

struct BSHandleRefObj_140063ce0 {
    virtual ~BSHandleRefObj_140063ce0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct TESRefr_140063ce0 : public BaseForm_140063ce0, public BSHandleRefObj_140063ce0 {};

struct NiPtr_140063ce0 {
    TESRefr_140063ce0* ptr;

    __forceinline NiPtr_140063ce0& operator=(const NiPtr_140063ce0& other) {
        TESRefr_140063ce0* old = ptr;
        TESRefr_140063ce0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                BSHandleRefObj_140063ce0* refObj = static_cast<BSHandleRefObj_140063ce0*>(old);
                if (((_InterlockedExchangeAdd(&refObj->refCount, -1) - 1) & 0x3FF) == 0) {
                    refObj->DeleteThis();
                }
            }
        }
        return *this;
    }

    NiPtr_140063ce0(const NiPtr_140063ce0& other) : ptr(other.ptr) {
        TESRefr_140063ce0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140063ce0 {
    uint64_t key;
    NiPtr_140063ce0 value;
    ScatterEntry_140063ce0* next;

    ScatterEntry_140063ce0(const uint64_t& newKey, const NiPtr_140063ce0& newValue, ScatterEntry_140063ce0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140063ce0;
extern ScatterEntry_140063ce0* BSTScatterTableKernel_GetNewEntry(ScatterTable_140063ce0* table, ScatterEntry_140063ce0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140063ce0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140063ce0* sentinel;

    bool SetAt(ScatterEntry_140063ce0* entries, uint32_t hash, const uint64_t* key, const NiPtr_140063ce0* value);
};

// src: PC_PDB_2019 0x140063ce0
bool ScatterTable_140063ce0::SetAt(ScatterEntry_140063ce0* entries, uint32_t hash, const uint64_t* key, const NiPtr_140063ce0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140063ce0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140063ce0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140063ce0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140063ce0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140063ce0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140063ce0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140063ce0), entry, sizeof(ScatterEntry_140063ce0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140063ce0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140063ce0

// @f4 0x140063eb0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:438
namespace f4m_140063eb0 {
struct ScatterEntry_140063eb0 {
    uint64_t key;
    ScatterEntry_140063eb0* next;

    ScatterEntry_140063eb0(const uint64_t& newKey, ScatterEntry_140063eb0* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140063eb0;
extern ScatterEntry_140063eb0* BSTScatterTableKernel_GetNewEntry_2(ScatterTable_140063eb0* table, ScatterEntry_140063eb0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140063eb0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140063eb0* sentinel;

    bool SetAt(ScatterEntry_140063eb0* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x140063eb0
bool ScatterTable_140063eb0::SetAt(ScatterEntry_140063eb0* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_140063eb0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140063eb0(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140063eb0* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140063eb0* freeEntry = BSTScatterTableKernel_GetNewEntry_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterEntry_140063eb0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140063eb0(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140063eb0), entry, sizeof(ScatterEntry_140063eb0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140063eb0(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140063eb0

// @f4 0x140063fe0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl<BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *   bstbtree.h:251
namespace f4m_140063fe0 {
class BSObjectRef;

bool BSTBTreePolicy_InsertEntryAtRoot(void* apThis, BSObjectRef* const& arKey, BSObjectRef* const& arValue, void* apFunctor, bool abValue);

// src: PC_PDB_2019 0x140063fe0
bool BSTBTreePolicy_SetAtImpl(void* apThis, BSObjectRef* const& arKey, BSObjectRef* const& arValue, void* apFunctor)
{
    return BSTBTreePolicy_InsertEntryAtRoot(apThis, arKey, arValue, apFunctor, false);
}
}   // namespace f4m_140063fe0

// @f4 0x140064000
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,NiPointer<TESObjectREFR>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_140064000 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt_2(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash_2();  // grows the table
    void BSTScatterTableBase_SetAtImpl(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt_2(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_2();
}
}   // namespace f4m_140064000

// @f4 0x140064090
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1058
namespace f4m_140064090 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool BSTScatterTableKernel_SetAt(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void BSTScatterTableBase_Rehash();  // grows the table
    void BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_2(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash();
}
}   // namespace f4m_140064090

// @f4 0x140064210
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_140064210 {
// src: PC_PDB_2019 0x140064210

class hkVector4f_140064210 {
public:
    __m128 m_quad;
    hkVector4f_140064210() {}
    hkVector4f_140064210(const hkVector4f_140064210& o) : m_quad(o.m_quad) {}
    hkVector4f_140064210& operator=(const hkVector4f_140064210& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_140064210 {
public:
    __m128 m_real;
    hkSimdFloat32_140064210() {}
    hkSimdFloat32_140064210(const hkSimdFloat32_140064210& o) : m_real(o.m_real) {}
    hkSimdFloat32_140064210& operator=(const hkSimdFloat32_140064210& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_140064210 {
public:
    hkVector4f_140064210 m_col0;
    hkVector4f_140064210 m_col1;
    hkVector4f_140064210 m_col2;
};

class hkTransformf_140064210 {
public:
    hkMatrix3f_140064210 m_rotation;
    hkVector4f_140064210 m_translation;

    void setInverse(const hkTransformf_140064210& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData_140064210 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_140064210 {
    void* m_filter;
    hknpQueryFilterData_140064210 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_140064210;
class hknpBody_140064210;
class hknpTriangleShape_140064210;

struct hknpClosestPointsQuery_140064210 : public hknpCollisionQuery_140064210 {
    const hknpShape_140064210* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_140064210* m_body;
};

struct hknpShapeQueryInfo_140064210 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_140064210 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_140064210* m_queryTriangle;
    hknpTriangleShape_140064210* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_140064210 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_140064210 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = DAT_143828670;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void hknpClosestPointFuncs_compoundVsShape(
    hknpCollisionQueryContext_140064210* queryContext,
    const hknpClosestPointsQuery_140064210& query,
    const hknpShapeQueryInfo_140064210& queryShapeInfo,
    const hknpShape_140064210* targetShape,
    const hknpQueryFilterData_140064210& targetShapeFilterData,
    const hknpShapeQueryInfo_140064210& targetShapeInfo,
    const hkTransformf_140064210& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_140064210(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped(
    hknpCollisionQueryContext_140064210* queryContext,
    const hknpClosestPointsQuery_140064210& query,
    const hknpShapeQueryInfo_140064210& queryShapeInfo,
    const hknpShape_140064210* targetShape,
    const hknpQueryFilterData_140064210& targetShapeFilterData,
    const hknpShapeQueryInfo_140064210& targetShapeInfo,
    const hkTransformf_140064210& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_140064210 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_140064210 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_140064210* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    hknpClosestPointFuncs_compoundVsShape(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_140064210(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_140064210

// @f4 0x140064450
// hkAllocateStack<hkcdVertex>   hkmemoryrouter.h:372
namespace f4m_140064450 {
// src: PC_PDB_2019 0x140064450

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
T* hkAllocateStack(int n, const char* what);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_cur;                     // 0x18
	char* m_end;                     // 0x20

protected:
	void* allocateFromNewSlab(int numBytes);

	friend hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int hkMemoryRouter_s_memoryRouter;

template <typename T>
T* hkAllocateStack(int n, const char* what)
{
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	int size = (n * sizeof(T) + 127) & ~127;
	char* p = allocator->m_cur;
	char* end = p + size;
	if (size <= allocator->m_slabSize && end <= allocator->m_end)
	{
		allocator->m_cur = end;
		return (T*)p;
	}
	return (T*)allocator->allocateFromNewSlab(size);
}

template hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
}   // namespace f4m_140064450

// @f4 0x1400644a0
// hkDeallocateStack<hkcdVertex>   hkmemoryrouter.h:385
namespace f4m_1400644a0 {
// src: PC_PDB_2019 0x1400644a0

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
void hkDeallocateStack(T* ptr, int n);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_top;                     // 0x18
	char* m_end;                     // 0x20
	char* m_first;                   // 0x28

protected:
	void slowBlockFree(void* p, int numBytes);

	friend void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int hkMemoryRouter_s_memoryRouter;

template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
	int size = (n * sizeof(T) + 127) & ~127;
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	int alignedSize = (size + 15) & ~15;
	if (size <= allocator->m_slabSize)
	{
		if ((char*)ptr + alignedSize == allocator->m_top && allocator->m_first != (char*)ptr)
		{
			allocator->m_top = (char*)ptr;
			return;
		}
	}
	allocator->slowBlockFree(ptr, alignedSize);
}

template void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
}   // namespace f4m_1400644a0

// @f4 0x140064760
// BSTBTree<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTree<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectAren   bstbtree.h:1212
namespace f4m_140064760 {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTBTree_ctor(int64_t argument1)
{
  int64_t value1;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace f4m_140064760

// @f4 0x1400647b0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,B   bstbtree.h:212
namespace f4m_1400647b0 {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTBTreePolicy_ctor(int64_t argument1)
{
  int64_t value1;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace f4m_1400647b0

// @f4 0x140064800
// BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *,TESObjectREFR *,BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::BSTHashMapBase<B   bsthashmap.h:151
namespace f4m_140064800 {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTHashMapBase_ctor(int64_t argument1)
{
  int64_t value1;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace f4m_140064800

// @f4 0x140064940
// BSTScrapSet<TESObjectREFR *>::BSTScrapSet<TESObjectREFR *>   bstscrapset.h:48
namespace f4m_140064940 {
extern void BSTObjectArenaScrapAllocBase_ctor(void);
extern uint64_t BSTObjectArenaScrapAlloc_Allocate(uint64_t, uint64_t);

int64_t BSTScrapSet_ctor(int64_t argument1)
{
  int64_t value1;

  BSTObjectArenaScrapAllocBase_ctor();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = BSTObjectArenaScrapAlloc_Allocate((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace f4m_140064940

// @f4 0x140064d40
// bhkAutoWorldMark::bhkAutoWorldMark   bhkautoworldmark.h:45
namespace f4m_140064d40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpBSWorld_markForWrite(void*, Object2*, int);
void hknpBSWorld_markForRead(void*, Object2*, int);

Object* bhkAutoWorldMark_ctor(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg1->m8 = apArg3;
    if (bhkAutoWorldMark_UseEmptyMarks == 0)
    {
        void* value;
        if (apArg2 != 0)
        {
            value = apArg2->m60;
        }
        else
        {
            value = 0;
        }
        apArg1->m0 = value;
        if (value == 0)
        {
            return apArg1;
        }
        if (apArg3 == 0)
        {
            hknpBSWorld_markForRead(value, apArg2, apArg3);
            return apArg1;
        }
        hknpBSWorld_markForWrite(value, apArg2, apArg3);
        return apArg1;
    }
    apArg1->m8 = 2;
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_140064d40

// @f4 0x140065150
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::~BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,   bstbtree.h:237
namespace f4m_140065150 {
// addr: 0x140065150
// src: public symbol PC_PDB_2019 0x140065150

struct Node140065150 {
    char pad[0x30];
    Node140065150* next;
};

struct Block140065150 {
    char pad[0x30];
    Node140065150* slots[8];
    char pad2[0x68 - 0x70 + 0x40];
    unsigned int count;
};

struct Policy140065150 {
    void* arena;
    unsigned int size;
    int used;
    Block140065150* root;
    Node140065150* nodes;
};

struct NoOp140065150 {
};

extern "C" void BSTBTreePolicy_ClearNode(Policy140065150* self, Node140065150** node, NoOp140065150& functor, bool freeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const Policy140065150* self, void* p);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Policy140065150* self);

void BSTBTreePolicy_dtor(Policy140065150* self)
{
    Block140065150* block = self->root;
    if (block) {
        NoOp140065150 functor;
        unsigned int n = *(unsigned int*)((char*)block + 0x68);
        if (n) {
            Node140065150** p = (Node140065150**)((char*)block + 0x30);
            do {
                BSTBTreePolicy_ClearNode(self, p, functor, true);
                ++p;
                --n;
            } while (n);
            BSTBTreePolicy_ClearNode(self, p, functor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(self, block);
        self->used += -6;
    }
    Node140065150** pp = (Node140065150**)&self->root;
    *pp = 0;
    Node140065150* node = self->nodes;
    while (node) {
        Node140065150* cur = node;
        node = node->next;
        BSTObjectArenaScrapAlloc_Deallocate(self, cur);
    }
    self->size = 0;
    BSTObjectArenaScrapAllocBase_dtor(self);
}
}   // namespace f4m_140065150

// @f4 0x140065230
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1024
namespace f4m_140065230 {
class TESObjectCELL;

class MemoryManager;
MemoryManager& GetMemoryManager();
class MemoryManager {
public:
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
    friend MemoryManager& GetMemoryManager();
public:
    void Deallocate(void* apMemory, bool abAligned);
};
extern char DAT_1438cc980[];       // MemoryManager singleton buffer
extern uint32_t DAT_1438cce00;     // MemoryManager init fence
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2)
        MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

struct CellSetEntry {
    const TESObjectCELL* value;   // 00
    CellSetEntry* next;           // 08
};

class CellSetKernel {   // BSTScatterTableKernel<...TESObjectCELL const*...>
public:
    static void BSTScatterTableKernel_NoOpFunctor(const TESObjectCELL* const& arKey, const TESObjectCELL* const& arValue);   // BSTScatterTableKernel<...>::NoOpFunctor
};

// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const*, TESObjectCELL const*, BSTSetKeyValuePolicy, ...>>
class CellSetBase {
public:
    ~CellSetBase();
    uint32_t pad00;
    uint32_t uiCapacity;    // 04
    uint32_t uiFree;        // 08
    uint32_t uiFreeIndex;   // 0c
    const void* pSentinel;  // 10
    uint64_t pad18;
    CellSetEntry* pEntries; // 20
};

CellSetBase::~CellSetBase() {
    if (pEntries) {
        CellSetEntry* pEntry = pEntries;
        uint32_t uiRemaining = uiCapacity;
        while (uiRemaining) {
            --uiRemaining;
            if (pEntry->next) {
                CellSetKernel::BSTScatterTableKernel_NoOpFunctor(pEntry->value, pEntry->value);
                pEntry->next = 0;
            }
            ++pEntry;
        }
        void* pMemory = pEntries;
        GetMemoryManager().Deallocate(pMemory, false);
        uiCapacity = 0;
        uiFree = 0;
        pEntries = 0;
        uiFreeIndex = 0;
    } else {
        uiCapacity = 0;
        uiFree = 0;
        uiFreeIndex = 0;
    }
}
}   // namespace f4m_140065230

// @f4 0x1400653a0
// hkArray<hknpCollisionResult,hkContainerHeapAllocator>::~hkArray<hknpCollisionResult,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1400653a0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1400653a0)

struct hkMemoryAllocator_1400653a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1400653a0 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_1400653a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_1400653a0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1400653a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1400653a0<Elem_1400653a0>;
}   // namespace f4m_1400653a0

// @f4 0x140065410
// hkInplaceArray<hknpCollisionResult,10,hkContainerHeapAllocator>::~hkInplaceArray<hknpCollisionResult,10,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_140065410 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x140065410)

struct hkMemoryAllocator_140065410 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_140065410 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_140065410 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_140065410() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_140065410*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_140065410<Elem_140065410>;
}   // namespace f4m_140065410

// @f4 0x140065470
// hkRefPtr<hknpSphereShape>::~hkRefPtr<hknpSphereShape>   hkrefptr.inl:61
namespace f4m_140065470 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_140065470 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_140065470();
};

hkRefPtr_140065470::~hkRefPtr_140065470() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_140065470

// @f4 0x140065550
// hknpAllHitsCollector::~hknpAllHitsCollector   hknpallhitscollector.inl:16
namespace f4m_140065550 {
// addr: 0x140065550
// src: PC_PDB_2019 0x140065550
// src: RTTI hknpAllHitsCollector::~hknpAllHitsCollector


extern "C" const __m128 DAT_143828670;   // hkSimdReal max constant
extern void* DAT_142c4cec8[];             // hknpAllHitsCollector vftable
extern void* DAT_142c4a7c0[];             // hkBaseObject vftable

struct hkMemoryAllocator_140065550;

struct hkMemoryAllocatorVtbl_140065550
{
    void* slots[4];
    void (*BufFree)(hkMemoryAllocator_140065550* self, void* memory, int bytes);   // 0x20
};

struct hkMemoryAllocator_140065550
{
    hkMemoryAllocatorVtbl_140065550* vtbl;
    void BufFree(void* memory, int bytes) { vtbl->BufFree(this, memory, bytes); }
};

extern hkMemoryAllocator_140065550 hkContainerHeapAllocator_s_alloc;

struct hkBaseObject_140065550
{
    void* vftable;

    ~hkBaseObject_140065550()
    {
        vftable = DAT_142c4a7c0;
    }
};

struct hknpCollisionQueryCollector_140065550 : hkBaseObject_140065550
{
    uint32_t earlyOutThreshold;     // 0x08
    uint32_t pad0c;
    __m128 earlyOutDistance;        // 0x10
};

struct hkHitArray_140065550
{
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void* data;                 // 0x20
    int size;                   // 0x28
    int capacityAndFlags;       // 0x2c

    void clear() { size = 0; }
    int getCapacity() const { return capacityAndFlags & CAPACITY_MASK; }

    ~hkHitArray_140065550()
    {
        if ((capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            hkContainerHeapAllocator_s_alloc.BufFree(data, getCapacity() * 96);
        data = 0;
        capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }
};

// hknpAllHitsCollector
struct hknpAllHitsCollector_140065550 : hknpCollisionQueryCollector_140065550
{
    hkHitArray_140065550 hits;  // 0x20

    void hknpAllHitsCollector_dtor();
};

void hknpAllHitsCollector_140065550::hknpAllHitsCollector_dtor()
{
    vftable = DAT_142c4cec8;
    _mm_store_ps((float*)&earlyOutDistance, DAT_143828670);
    hits.clear();
    hits.~hkHitArray_140065550();
    hkBaseObject_140065550::~hkBaseObject_140065550();
}
}   // namespace f4m_140065550

// @f4 0x1400655f0
// hknpAllHitsCollector::operator delete   hknpallhitscollector.h:21
namespace f4m_1400655f0 {
extern DWORD hkMemoryRouter_s_memoryRouter;

struct ThreadPoolState_1400655f0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct PoolInterface_1400655f0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpAllHitsCollector_op_delete(void* object)
{
    if (object == 0)
        return;
    ThreadPoolState_1400655f0* state = (ThreadPoolState_1400655f0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    PoolInterface_1400655f0* pool = (PoolInterface_1400655f0*)state->unk58;
    pool->unk10(object, 0x3f0);
}
}   // namespace f4m_1400655f0

// @f4 0x140065630
// hknpBSCustomCollisionFilter::operator delete   bhkcollisionfilter.h:323
namespace f4m_140065630 {
// The heap a thread frees its objects to.
class Heap_140065630 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter_140065630 {
    uint8_t unk00[0x58];
    Heap_140065630* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject_140065630 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void hknpBSCustomCollisionFilter_op_delete(void* block, uint64_t bytes)
{
    SizedObject_140065630* object = static_cast<SizedObject_140065630*>(block);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? bytes : object->memSize);
    MemoryRouter_140065630* router = static_cast<MemoryRouter_140065630*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->unk10(block, size);
}
}   // namespace f4m_140065630

// @f4 0x140065680
// hknpCollisionFilter::operator delete   hknpcollisionfilter.h:60
namespace f4m_140065680 {
// The heap a thread frees its objects to.
class Heap_140065680 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* block, int32_t bytes);
};

// The per-thread set of heaps; only the general heap is used here.
struct MemoryRouter_140065680 {
    uint8_t unk00[0x58];
    Heap_140065680* heap;
};

// The start of every object that records its own allocation size.
struct SizedObject_140065680 {
    void* vtable;
    uint16_t unk08;
    uint16_t memSize;
};

// The thread-local slot that holds the current thread's memory router.
extern DWORD hkMemoryRouter_s_memoryRouter;

// Returns an object's block to the current thread's heap, using the size the object
// recorded when it has one and the caller's size otherwise.
void hknpCollisionFilter_op_delete(void* block, uint64_t bytes)
{
    SizedObject_140065680* object = static_cast<SizedObject_140065680*>(block);
    int32_t size = static_cast<int32_t>((object->memSize == 0xffff) ? bytes : object->memSize);
    MemoryRouter_140065680* router = static_cast<MemoryRouter_140065680*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    router->heap->unk10(block, size);
}
}   // namespace f4m_140065680

// @f4 0x1400656d0
// hknpFlippedGetClosestPointsQueryCollector::operator delete   hknpflippedgetclosestpointsquerycollector.h:22
namespace f4m_1400656d0 {
// addr: 0x1400656d0
// src: reasoned

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int index);

struct ThreadData_1400656d0
{
    uint8_t unk00[0x58];
    void* unk58;
};

struct Allocator_1400656d0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* object, uint32_t size);
};

void hknpFlippedGetClosestPointsQueryCollector_op_delete(void* object)
{
    if (object != nullptr)
    {
        void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        ThreadData_1400656d0* threadData = (ThreadData_1400656d0*)tls;
        Allocator_1400656d0* allocator = (Allocator_1400656d0*)threadData->unk58;
        allocator->unk10(object, 0x30);
    }
}
}   // namespace f4m_1400656d0

// @f4 0x1400661b0
// BSTScatterTableEntry<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy>::`scalar deleting destructor'
namespace f4m_1400661b0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1400661b0

// @f4 0x140066200
// BSTScrapSet<TESObjectREFR *>::Entry::`scalar deleting destructor'
namespace f4m_140066200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_destructor(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140066200

// @f4 0x140066250
// hknpAllHitsCollector::`scalar deleting destructor'
namespace f4m_140066250 {
// addr: 0x140066250
// src: RTTI, PC_PDB_2019 0x140066250


// hknpAllHitsCollector scalar deleting destructor: resets the early out fraction, releases the hit array,
// restores the base vtable, then optionally frees the object from the thread's Havok heap.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index
extern void* DAT_142c4cec8[];      // hknpAllHitsCollector vftable
extern void* DAT_142c4a7c0[];      // hkBaseObject vftable
extern __m128 DAT_143828670;       // early out fraction reset value

struct hkMemoryAllocator_140066250
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void blockFree(void* p, int numBytes);
    virtual void Unk03();
    virtual void bufFree(void* p, int numBytes);
};

struct hkMemoryRouter_140066250
{
    uint8_t unk00[0x58];
    hkMemoryAllocator_140066250* heap;
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator allocator

struct hknpCollisionResult_140066250
{
    uint8_t unk00[0x60];
};

struct hkArray_140066250
{
    hknpCollisionResult_140066250* data;
    int32_t size;
    int32_t capacityAndFlags;

    void clear()
    {
        for (int i = size - 1; i >= 0; --i)
            data[i].~hknpCollisionResult_140066250();
        size = 0;
    }

    void releaseMemory()
    {
        if (capacityAndFlags >= 0)
            ((hkMemoryAllocator_140066250*)hkContainerHeapAllocator_s_alloc)->bufFree(data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(hknpCollisionResult_140066250));
    }
};

struct hknpAllHitsCollector_140066250
{
    void* vftable;
    uint8_t unk08[0x10 - 0x08];
    __m128 earlyOutHitFraction;
    hkArray_140066250 hits;
    uint8_t unk30[0x3f0 - 0x30];

    void reset()
    {
        earlyOutHitFraction = DAT_143828670;
        hits.clear();
    }

    hknpAllHitsCollector_140066250* hknpAllHitsCollector_scalar_deleting_destructor(uint32_t flags);
};

hknpAllHitsCollector_140066250* hknpAllHitsCollector_140066250::hknpAllHitsCollector_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142c4cec8;
    reset();
    hits.releaseMemory();
    hits.data = 0;
    hits.capacityAndFlags = (int32_t)0x80000000;
    vftable = DAT_142c4a7c0;

    if (flags & 1)
    {
        hkMemoryRouter_140066250* router = (hkMemoryRouter_140066250*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->blockFree(this, 0x3f0);
    }

    return this;
}
}   // namespace f4m_140066250

// @f4 0x1400662f0
// hknpBSCustomCollisionFilter::`scalar deleting destructor'
namespace f4m_1400662f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

// src: PC_PDB_2019 0x1400662f0
hkObj* target_1400662f0(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x28 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1400662f0

// @f4 0x140066350
// hknpCollisionFilter::`scalar deleting destructor'
namespace f4m_140066350 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_140066350(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_140066350

// @f4 0x1400663b0
// hknpFlippedGetClosestPointsQueryCollector::`scalar deleting destructor'
namespace f4m_1400663b0 {
// addr: 0x1400663b0
// src: RTTI


extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* DAT_142c4a7c0[];

struct MemoryAllocator_1400663b0
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void BlockFree(void* p, int numBytes);
};

struct MemoryRouter_1400663b0
{
    uint8_t unk00[0x58];
    MemoryAllocator_1400663b0* heap;
};

struct BaseObject_1400663b0
{
    void* vftable;
};

BaseObject_1400663b0* hknpFlippedGetClosestPointsQueryCollector_scalar_deleting_destructor(BaseObject_1400663b0* object, uint32_t flags)
{
    object->vftable = DAT_142c4a7c0;

    if (flags & 1)
    {
        MemoryRouter_1400663b0* router = (MemoryRouter_1400663b0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        router->heap->BlockFree(object, 0x30);
    }

    return object;
}
}   // namespace f4m_1400663b0

// @f4 0x140066410
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::EntryAccum::AdoptNodeEntry   bstbtree.h:151
namespace f4m_140066410 {
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  memcpy_s((void *)(argument1), (size_t)(8), (const void *)(argument2 + (uint64_t)argument3 * 8), (size_t)(8));
  *(uint64_t *)(argument1 + 8) = *(uint64_t *)(argument2 + 0x30 + (uint64_t)(argument3 + 1) * 8);
  return;
}
}   // namespace f4m_140066410

// @f4 0x140066460
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *,NiPointer<TESObjectREFR>,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140066460 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Allocate((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_140066460

// @f4 0x1400664b0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy> >::Allocate   bstscattertable.h:1665
namespace f4m_1400664b0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_2(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Allocate((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 << 4), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_1400664b0

// @f4 0x140066540
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ClearImpl   bstbtree.h:401
namespace f4m_140066540 {
// addr: 0x140066540
// src: reasoned; PC_PDB_2019 0x140066540 (BSTBTreePolicy ClearImpl, param abFreeMemory, local functor)

struct Node_140066540
{
    char pad[0x30];
    Node_140066540* pNext;               // +0x30
};

struct NoOpFunctor_140066540
{
};

struct Policy_140066540
{
    void* pad0;                // +0x00
    unsigned int uiSize;       // +0x08
    Node_140066540* pRoot;               // +0x10
    Node_140066540* pFreeList;           // +0x18
};

extern "C" void BSTBTreePolicy_ClearNode(Policy_140066540* self, Node_140066540** appNode, NoOpFunctor_140066540& arFunctor, bool abFreeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const Policy_140066540* self, void* apMem);

void BSTBTreePolicy_ClearImpl(Policy_140066540* self, bool abFreeMemory)
{
    NoOpFunctor_140066540 functor;
    BSTBTreePolicy_ClearNode(self, &self->pRoot, functor, abFreeMemory);
    if (abFreeMemory) {
        Node_140066540* pNode = self->pFreeList;
        while (pNode) {
            Node_140066540* pDead = pNode;
            pNode = pNode->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(self, pDead);
        }
    }
    self->uiSize = 0;
}
}   // namespace f4m_140066540

// @f4 0x140066600
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectREFR *,NiPointer<TESObjectREFR>,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140066600 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140066600

// @f4 0x140066640
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy> >::Deallocate   bstscattertable.h:1666
namespace f4m_140066640 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_2(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_140066640

// @f4 0x140066680
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::DeleteNode   bstbtree.h:1122
namespace f4m_140066680 {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void*, void*);
void BSTBTreePolicy_DeleteNode(void* self, void* other, bool freeMem) {

    if (freeMem) {
        BSTObjectArenaScrapAlloc_Deallocate(self, other);
        *(int*)((char*)self + 0xc) -= 6;
        return;
    }
    void* n = *(void**)((char*)self + 0x18);
    *(unsigned int*)((char*)other + 0x68) = 0;
    *(void**)((char*)other + 0x30) = n;
    *(void**)((char*)self + 0x18) = other;
}
}   // namespace f4m_140066680

// @f4 0x140066750
// BSTScatterTableKernel<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCEL   bstscattertable.h:301
namespace f4m_140066750 {
// src: PC_PDB_2019 0x140066750
// Shared/Havok/HeightFieldCaster.cpp
// Bucket-chain lookup in the scatter-table kernel.

class TESObjectCELL;

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                     // +0x00
    Value value;                 // +0x08
    BSTScatterTableEntry* next;  // +0x10
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int Size>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, Key const& aKey) const;

    unsigned int m_unk00;      // +0x00
    unsigned int m_uiMask;     // +0x04
    unsigned int m_unk08;      // +0x08
    unsigned int m_unk0C;      // +0x0C
    const Entry* m_pSentinel;  // +0x10
};

typedef BSTScatterTableEntry<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage> HeightFieldEntry;

typedef BSTScatterTableTraits<int, TESObjectCELL*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<int>,
                              BSTScatterTableHeapAllocator<HeightFieldEntry>, 8>
    HeightFieldTraits;

typedef BSTScatterTableKernel<HeightFieldTraits> HeightFieldKernel;

template <>
const HeightFieldKernel::Entry* HeightFieldKernel::GetAt(
    const Entry* apTable, unsigned int aHashValue, int const& aKey) const
{
    const Entry* pResult = nullptr;
    const Entry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
    if (pEntry && pEntry->next)
    {
        do
        {
            if (pEntry->key == aKey)
            {
                pResult = pEntry;
                break;
            }
            pEntry = pEntry->next;
        } while (pEntry && pEntry != m_pSentinel);
    }
    return pResult;
}
}   // namespace f4m_140066750

// @f4 0x140066800
// BSTScatterTableBase<BSTScatterTableTraits<int,TESObjectCELL *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<int,TESObjectCELL    bstscattertable.h:1133
namespace f4m_140066800 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_140066800

// @f4 0x140066890
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1133
namespace f4m_140066890 {
// src: PC_PDB_2019 0x140066890

class TESObjectCELL;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

struct BSTScatterTableEntry
{
    const TESObjectCELL* key;   // +0x00
    BSTScatterTableEntry* next; // +0x08
};

class BSTScatterTableBase
{
public:
    bool GetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL*& aValue) const;

    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue, const TESObjectCELL* const& aKey) const
    {
        const BSTScatterTableEntry* pResult = nullptr;
        const BSTScatterTableEntry* pEntry = apTable ? &apTable[aHashValue & (size_t)(m_uiMask - 1)] : nullptr;
        if (pEntry && pEntry->next)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != m_pSentinel);
        }
        return pResult;
    }

private:
    uint32_t m_unk00;                        // +0x00
    uint32_t m_uiMask;                       // +0x04
    uint32_t m_unk08;                        // +0x08
    uint32_t m_unk0C;                        // +0x0C
    const BSTScatterTableEntry* m_pSentinel; // +0x10
    uint64_t m_unk18;                        // +0x18
    const BSTScatterTableEntry* m_pTable;    // +0x20
};

bool BSTScatterTableBase::GetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL*& aValue) const
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey, 0);

    const BSTScatterTableEntry* pEntry = GetAt(m_pTable, hash, aKey);
    bool result = pEntry != nullptr;
    if (result)
        aValue = pEntry->key;
    return result;
}
}   // namespace f4m_140066890

// @f4 0x140066950
// TESWorldSpace::GetCellFromKey   tesworldspace.h:359
namespace f4m_140066950 {
// addr: 0x140066950
// src: PC_PDB_2019 0x140066950
// src: public symbol name, PC_PDB_2019 0x140066950

// TESWorldSpace::GetCellFromKey

// per-thread flag at .tls + 0x6f9
extern __declspec(thread) unsigned char TESDataHandler_bSaveLoad;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiHash, unsigned int auiKey, unsigned int auiSeed);
}

// TESObjectCELL
struct TESObjectCELL_140066950
{
    unsigned char pad00[0x10];
    unsigned int iFormFlags;  // +0x10
};

struct CellMapEntry_140066950
{
    int iKey;                               // +0x00
    unsigned char pad04[4];                 // +0x04
    TESObjectCELL_140066950* pValue;        // +0x08
    CellMapEntry_140066950* pNext;          // +0x10
};

struct CellMap_140066950
{
    unsigned char pad00[0x0c];
    unsigned int uiCapacity;                // +0x0c
    unsigned char pad10[0x08];
    CellMapEntry_140066950* pSentinel;      // +0x18
    unsigned char pad20[0x08];
    CellMapEntry_140066950* pEntries;       // +0x28
};

struct CellMapIterator_140066950
{
    CellMapEntry_140066950* pEntry;
};

// TESWorldSpace
struct TESWorldSpace_140066950
{
    unsigned char pad00[0x40];
    CellMap_140066950 kCellMap;  // +0x40

    TESObjectCELL_140066950* TESWorldSpace_GetCellFromKey(unsigned int auiKey) const;
};

inline bool TestBit_140066950(unsigned int auiFlags, unsigned int auiBit)
{
    return ((auiFlags >> auiBit) & 1) != 0;
}

inline CellMapIterator_140066950 MakeIterator_140066950(CellMapEntry_140066950* apEntry)
{
    CellMapIterator_140066950 kIt = { apEntry };
    return kIt;
}

inline CellMapIterator_140066950 Find_140066950(const CellMap_140066950& arMap, const unsigned int& auiKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    CellMapEntry_140066950* pEntry = arMap.pEntries;
    if (pEntry == nullptr)
        return MakeIterator_140066950(nullptr);
    pEntry = &pEntry[uiHash & (arMap.uiCapacity - 1)];
    if (pEntry == nullptr || pEntry->pNext == nullptr)
        return MakeIterator_140066950(nullptr);
    do
    {
        if (pEntry->iKey == static_cast<int>(auiKey))
            return MakeIterator_140066950(pEntry);
        pEntry = pEntry->pNext;
    } while (pEntry != nullptr && pEntry != arMap.pSentinel);
    return MakeIterator_140066950(nullptr);
}

inline bool GetAt_140066950(const CellMap_140066950& arMap, unsigned int auiKey, TESObjectCELL_140066950*& arpValue)
{
    CellMapIterator_140066950 kIt = Find_140066950(arMap, auiKey);
    if (kIt.pEntry == nullptr)
        return false;
    arpValue = kIt.pEntry->pValue;
    return true;
}

TESObjectCELL_140066950* TESWorldSpace_140066950::TESWorldSpace_GetCellFromKey(unsigned int auiKey) const
{
    TESObjectCELL_140066950* pCell = nullptr;
    GetAt_140066950(kCellMap, auiKey, pCell);
    if (pCell != nullptr && !TestBit_140066950(pCell->iFormFlags, 3) && TESDataHandler_bSaveLoad == 0)
        pCell = nullptr;
    return pCell;
}
}   // namespace f4m_140066950

// @f4 0x140066a30
// BSTSetBase<BSTSetTraits<TESObjectCELL const *,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator> >::GetIsElement   bstset.h:68
namespace f4m_140066a30 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140076fb0 { uint64_t key; ScatterEntry_140076fb0* next; };

struct ScatterTable_140076fb0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140076fb0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140076fb0* entries;

    __forceinline ScatterEntry_140076fb0* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_140076fb0* result = 0;
        if (entries) {
            ScatterEntry_140076fb0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140076fb0 {
    uint8_t pad0[0x8];
    ScatterTable_140076fb0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140076fb0_140066a30(Owner_140076fb0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140066a30

// @f4 0x140066ae0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,NiPointer<TESObjectREFR>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_140066ae0 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140066ae0

// @f4 0x140066b40
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:236
namespace f4m_140066b40 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_2(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_2(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140066b40

// @f4 0x140066b90
// NiAVObject::GetParent   niavobject.inl:18
namespace f4m_140066b90 {
// An object whose 8-byte field at offset 0x28 is read and returned.
struct Word28Holder
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
    uint64_t unk10; // 010
    uint64_t unk18; // 018
    uint64_t unk20; // 020
    uint64_t unk28; // 028
};

uint64_t NiAVObject_GetParent(Word28Holder* object)
{
    return object->unk28;
}
}   // namespace f4m_140066b90

// @f4 0x140066ba0
// BSTScatterTableDefaultHashPolicy<int>::Hash   bstscattertable.h:1634
namespace f4m_140066ba0 {
// src: PC_PDB_2019 0x140066ba0

// The CRC helper the hash policies use is not part of the shared headers.
namespace BSCRC32
{

// Folds one value into a running CRC.
void GenerateCRC(unsigned int& auiResult, unsigned int auiData, unsigned int auiSeed);

}  // namespace BSCRC32

// The default hash policy of the scatter table: it hashes a key with the game's CRC.
template <class T>
class BSTScatterTableDefaultHashPolicy
{
public:
    unsigned int Hash(const T& aKey) const;
};

template <class T>
unsigned int BSTScatterTableDefaultHashPolicy<T>::Hash(const T& aKey) const
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    return uiHash;
}

template class BSTScatterTableDefaultHashPolicy<int>;
}   // namespace f4m_140066ba0

// @f4 0x140066bc0
// BSTScatterTableDefaultHashPolicy<TESObjectREFR *>::Hash   bstscattertable.h:1634
namespace f4m_140066bc0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140066bc0

// @f4 0x140066be0
// BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>::Hash   bstscattertable.h:1634
namespace f4m_140066be0 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140066be0

// @f4 0x140066cf0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::MoveToNode   bstbtree.h:952
namespace f4m_140066cf0 {
void BSTBTreePolicy_MoveToNode(int64_t argument1,uint32_t argument2,int64_t argument3,uint64_t argument4,uint32_t argument5)
{
  int64_t value1;

  if (argument5 != 0) {
    value1 = (uint64_t)argument5 << 3;
    memcpy_s((void *)(argument1 + (uint64_t)argument2 * 8), (size_t)(value1), (const void *)(argument3 + (argument4 & 0xffffffff) * 8), (size_t)(value1));
    memcpy_s((void *)(argument1 + ((uint64_t)argument2 + 7) * 8), (size_t)(value1), (const void *)(argument3 + ((argument4 & 0xffffffff) + 7) * 8), (size_t)(value1));
  }
  return;
}
}   // namespace f4m_140066cf0

// @f4 0x140066d70
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::NewNode   bstbtree.h:1100
namespace f4m_140066d70 {
struct BSTObjectArenaScrapAlloc {
    void* Allocate(uint32_t auiSize) const;
    uint64_t unk00;
};
class TESObjectREFR;
template <class T> class BSTScrapSet { public: struct Entry { T key; }; };
template <class K, class V, class E, class A, int N, int M>
class BSTBTreePolicy : public A {
public:
    struct Node {
        uint64_t keys[6];
        Node* pChildren[7];   // 30
        uint32_t uiCount;     // 68
        uint32_t pad6c;
        uint64_t unk70, unk78;
    };
private:
    Node* NewNode();
public:
    uint32_t unk08;
    uint32_t uiAllocatedQwords;   // 0c
    uint64_t unk10;
    Node* pFreeNodes;             // 18
};
typedef BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> RefTreePolicy;

// src: PC_PDB_2019 0x140066d70
template <>
RefTreePolicy::Node* RefTreePolicy::NewNode() {
    Node* pNode = pFreeNodes;
    if (pNode) {
        pFreeNodes = pNode->pChildren[0];
    } else {
        pNode = static_cast<Node*>(Allocate(sizeof(Node)));
        uiAllocatedQwords += 6;
    }
    pNode->pChildren[0] = 0;
    pNode->uiCount = 0;
    return pNode;
}
}   // namespace f4m_140066d70

// @f4 0x140066dc0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:148
namespace f4m_140066dc0 {
class TESObjectCELL;

struct CellSetKernel
{
    static void BSTScatterTableKernel_NoOpFunctor(const TESObjectCELL* const& __formal, const TESObjectCELL* const& __formal2);
};

void CellSetKernel::BSTScatterTableKernel_NoOpFunctor(const TESObjectCELL* const&, const TESObjectCELL* const&)
{
}
}   // namespace f4m_140066dc0

// @f4 0x140066dd0
// HeightFieldCaster::QCastLen   heightfieldcaster.cpp:89
namespace f4m_140066dd0 {
struct Obj_140066dd0
{
    char pad[64];
    float f;
    float HeightFieldCaster_QCastLen();
};

float Obj_140066dd0::HeightFieldCaster_QCastLen()
{
    return f;
}
}   // namespace f4m_140066dd0

// @f4 0x140066de0
// BSTHashMapBase<BSTHashMapTraits<TESObjectREFR *,TESObjectREFR *,BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0> > >::QContainsKey   bsthashmap.h:216
namespace f4m_140066de0 {
extern "C" void BSTBTreePolicy_QContainsKeyImpl(void* self);
// src: PC_PDB_2019 0x140066de0
void BSTHashMapBase_QContainsKey(void* self) { BSTBTreePolicy_QContainsKeyImpl(self); }
}   // namespace f4m_140066de0

// @f4 0x140066df0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::QContainsKeyImpl   bstbtree.h:347
namespace f4m_140066df0 {
// addr: 0x140066df0
// src: reasoned PC_PDB_2019 0x140066df0
bool BSTBTreePolicy_QContainsKeyImpl(const uint8_t* self, const uint64_t* key)
{
    const uint8_t* node = *(const uint8_t* const*)(self + 0x10);
    bool result = false;
    if (node) {
        bool found = false;
        do {
        uint32_t n = *(const uint32_t*)(node + 0x68);
        uint32_t lo = 0, hi = n;
        while (lo < hi) {
            uint32_t mid = (lo + hi) >> 1;
            if (*key <= ((const uint64_t*)node)[mid]) hi = mid;
            else lo = mid + 1;
        }
        if (hi < n && ((const uint64_t*)node)[hi] == *key) { found = true; break; }
        node = *(const uint8_t* const*)(node + 0x30 + (uint64_t)hi * 8);
        } while (node);
        result = found;
    }
    return result;
}
}   // namespace f4m_140066df0

// @f4 0x140066fa0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,NiPointer<TESObjectREFR>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_140066fa0 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class TESObjectREFR;

// src: PC_PDB_2019
template <class T>
class NiPointer {
public:
    T* object;
};

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<TESObjectREFR*, NiPointer<TESObjectREFR>, BSTScatterTableDefaultKVStorage> RefrEntry;
typedef BSTScatterTableTraits<TESObjectREFR*, NiPointer<TESObjectREFR>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESObjectREFR*>, BSTScatterTableHeapAllocator<RefrEntry>, 8> RefrTraits;

// src: PC_PDB_2019 0x140066fa0
template void BSTScatterTableBase<RefrTraits>::Rehash();
}   // namespace f4m_140066fa0

// @f4 0x1400670b0
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:916
namespace f4m_1400670b0 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class TESObjectCELL;

// Stores only the key; a set entry has no separate value.  src: PC_PDB_2019
struct BSTSetKeyValuePolicy {
};



// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// A set entry keeps the key only.  src: PC_PDB_2019
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy> {
    Key key;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> TableEntry;
typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x1400670b0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace f4m_1400670b0

// @f4 0x1400671f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectREFR *,NiPointer<TESObjectREFR>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_1400671f0 {
struct ScatterEntry_1400671f0 {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry_1400671f0* next;
};

struct ScatterTable_1400671f0;
extern ScatterEntry_1400671f0* BSTScatterTableKernel_GetNewEntry(ScatterTable_1400671f0* table, ScatterEntry_1400671f0* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1400671f0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1400671f0* sentinel;

    bool SetAt(ScatterEntry_1400671f0* entries, uint32_t hash, ScatterEntry_1400671f0* srcEntry);
};

// src: PC_PDB_2019 0x1400671f0
bool ScatterTable_1400671f0::SetAt(ScatterEntry_1400671f0* entries, uint32_t hash, ScatterEntry_1400671f0* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_1400671f0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_1400671f0), srcEntry, sizeof(ScatterEntry_1400671f0));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1400671f0* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
            ScatterEntry_1400671f0* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_1400671f0), srcEntry, sizeof(ScatterEntry_1400671f0));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_1400671f0), entry, sizeof(ScatterEntry_1400671f0));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_1400671f0), srcEntry, sizeof(ScatterEntry_1400671f0));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_1400671f0

// @f4 0x140067340
// BSTScatterTableKernel<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:370
namespace f4m_140067340 {
struct ScatterEntry_140067340 {
    uint64_t key;
    ScatterEntry_140067340* next;
};

struct ScatterTable_140067340;

extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140067340 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140067340* sentinel;

    __forceinline ScatterEntry_140067340* GetNewEntry(ScatterEntry_140067340* entries) {
        ScatterEntry_140067340* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_140067340* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_140067340* entries, uint32_t hash, ScatterEntry_140067340* srcEntry);
};

// src: PC_PDB_2019 0x140067340
bool ScatterTable_140067340::SetAt(ScatterEntry_140067340* entries, uint32_t hash, ScatterEntry_140067340* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140067340* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_140067340), srcEntry, sizeof(ScatterEntry_140067340));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140067340* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
            ScatterEntry_140067340* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_140067340), srcEntry, sizeof(ScatterEntry_140067340));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_140067340), entry, sizeof(ScatterEntry_140067340));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_140067340), srcEntry, sizeof(ScatterEntry_140067340));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140067340

// @f4 0x1400674e0
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl   bstbtree.h:259
namespace f4m_1400674e0 {
struct TESObjectREFR;

// B-tree node: entry elements at 0x00, child links at 0x30, used count at 0x68.
struct Node {
    TESObjectREFR* Entries[6];
    Node* pNodes[7];
    unsigned int uiUsedEntries;
};

// Batched set of entries accumulated during insertion.
struct EntryAccum {
    TESObjectREFR* EntryElem;
    Node* pNode;
};

struct NoOpFunctor {};

// Tracks whether the previous-value functor was actually invoked.
struct PreviousValueInvokedDetect {
    NoOpFunctor* rHandler;
    unsigned int uiUniqueKey;
};

struct BSTBTreePolicy {
    char pad0[8];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

extern "C" bool BSTBTreePolicy_InsertEntry(BSTBTreePolicy*, Node*, unsigned int*, EntryAccum*,
                              TESObjectREFR* const&, TESObjectREFR* const&,
                              PreviousValueInvokedDetect*, bool);
extern "C" Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy*, unsigned int);

// src: PC_PDB_2019 0x1400674e0
bool BSTBTreePolicy_SetAtImpl_2(BSTBTreePolicy* thisPtr, TESObjectREFR* const& arKey,
                   TESObjectREFR* const& arValue)
{
    Node* pAvailNodes;
    if (thisPtr->pRoot == nullptr)
    {
        pAvailNodes = thisPtr->pAvailNodes;
        if (pAvailNodes != nullptr)
        {
            thisPtr->pAvailNodes = pAvailNodes->pNodes[0];
        }
        else
        {
            pAvailNodes = BSTObjectArenaScrapAlloc_Allocate(thisPtr, 0x80);
            thisPtr->uiAllocatedSize += 6;
        }
        pAvailNodes->uiUsedEntries = 0;
        thisPtr->pRoot = pAvailNodes;
        pAvailNodes->pNodes[0] = nullptr;
    }
    Node* pRoot = thisPtr->pRoot;

    EntryAccum arAccum;
    PreviousValueInvokedDetect arPreviousValue;
    NoOpFunctor functor;
    unsigned int aruiHeightModified;

    arPreviousValue.rHandler = &functor;
    arAccum.pNode = nullptr;
    aruiHeightModified = 0;
    arPreviousValue.uiUniqueKey = 1;

    bool inserted = BSTBTreePolicy_InsertEntry(thisPtr, pRoot, &aruiHeightModified, &arAccum,
                                  arKey, arValue, &arPreviousValue, false);
    if (aruiHeightModified != 0)
    {
        Node* v10 = thisPtr->pAvailNodes;
        if (v10 != nullptr)
        {
            thisPtr->pAvailNodes = v10->pNodes[0];
        }
        else
        {
            v10 = BSTObjectArenaScrapAlloc_Allocate(thisPtr, 0x80);
            thisPtr->uiAllocatedSize += 6;
        }
        v10->uiUsedEntries = 1;
        v10->pNodes[0] = pRoot;
        v10->Entries[0] = arAccum.EntryElem;
        v10->pNodes[1] = arAccum.pNode;
        thisPtr->pRoot = v10;
    }
    thisPtr->uiActiveEntry += arPreviousValue.uiUniqueKey;
    return inserted;
}
}   // namespace f4m_1400674e0

// @f4 0x140067600
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectREFR *,NiPointer<TESObjectREFR>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESObjectREFR *>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_140067600 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_2(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_2();  // grows the table
    void BSTScatterTableBase_SetAtImpl_3(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_3(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_2(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_2();
}
}   // namespace f4m_140067600

// @f4 0x140067690
// BSTScatterTableBase<BSTScatterTableTraits<TESObjectCELL const *,TESObjectCELL const *,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<TESObjectCELL const *>,BSTScatterTableHeapAllocator<BSTScatt   bstscattertable.h:1077
namespace f4m_140067690 {
class TESObjectCELL;
struct BSTSetKeyValuePolicy;

namespace BSCRC32 { void GenerateCRC(unsigned int& aResult, unsigned __int64 aData, unsigned int aSeed); }

template <class T> struct BSTScatterTableDefaultHashPolicy {
	unsigned int operator()(const T& aKey) const {
		unsigned int hash;
		BSCRC32::GenerateCRC(hash, (unsigned __int64)aKey, 0);
		return hash;
	}
};
template <class K, class V, class P> struct BSTScatterTableEntry { V value; BSTScatterTableEntry* next; };
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class P, class H, class A, unsigned int N> struct BSTScatterTableTraits {};

template <class Traits> class BSTScatterTableKernel;
template <class K, class V, class P, class H, class A, unsigned int N>
class BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > {
public:
	typedef BSTScatterTableEntry<K, V, P> Entry;
	struct NoOpPreviousValueFunctor {};
	template <class F> bool SetAt(Entry* apEntries, unsigned int aHash, const K& aKey, const V& aValue, F& aFunctor);
	uint64_t unk00;
	uint32_t unk08;
	uint32_t uiCapacity;
	uint32_t uiFree;
	uint32_t uiLastFree;
	Entry* pSentinel;
	Entry* pEntries;
};

template <class Traits> class BSTScatterTableBase;
template <class K, class V, class P, class H, class A, unsigned int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, P, H, A, N> > : public BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > {
	typedef BSTScatterTableKernel<BSTScatterTableTraits<K, V, P, H, A, N> > Kernel;
	void Rehash();
protected:
	bool SetAtImpl(const K& aKey, const V& aValue);
};

typedef BSTScatterTableTraits<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy,
	BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<const TESObjectCELL*, const TESObjectCELL*, BSTSetKeyValuePolicy> >, 8> CellTraits;

// src: PC_PDB_2019 0x140067690
template <>
bool BSTScatterTableBase<CellTraits>::SetAtImpl(const TESObjectCELL* const& aKey, const TESObjectCELL* const& aValue)
{
	Kernel::NoOpPreviousValueFunctor functor;
	unsigned int hash = BSTScatterTableDefaultHashPolicy<const TESObjectCELL*>()(aKey);
	bool result;
	while (!(result = this->SetAt(this->pEntries, hash, aKey, aValue, functor))) {
		Rehash();
	}
	return result;
}
}   // namespace f4m_140067690

// @f4 0x140067850
// BSTBTreePolicy<TESObjectREFR *,TESObjectREFR *,BSTScrapSet<TESObjectREFR *>::Entry,BSTObjectArenaScrapAlloc,128,0>::ShiftRight   bstbtree.h:883
namespace f4m_140067850 {
// src: PC_PDB_2019 0x140067850

class TESObjectREFR;

template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        T m_key;
    };
};

struct BSTObjectArenaScrapAlloc
{
};

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
class BSTBTreePolicy
{
public:
    struct Node
    {
        Entry m_entries[7];
        Node* m_children[8];
    };

private:
    static void ShiftRight(Node* apNode, unsigned int auiStart, unsigned int auiEnd);
};

template <class Key, class Value, class Entry, class Allocator, int MaxEntries, int Flags>
void BSTBTreePolicy<Key, Value, Entry, Allocator, MaxEntries, Flags>::ShiftRight(Node* apNode, unsigned int auiStart, unsigned int auiEnd)
{
    unsigned int count = auiEnd - auiStart;
    if (count == 0)
        return;

    memmove_s(apNode->m_entries + auiStart + 1, count * sizeof(Entry),
              apNode->m_entries + auiStart, count * sizeof(Entry));
    memmove_s(apNode->m_children + auiStart + 1, count * sizeof(Node*),
              apNode->m_children + auiStart, count * sizeof(Node*));
}

template class BSTBTreePolicy<TESObjectREFR*, TESObjectREFR*, BSTScrapSet<TESObjectREFR*>::Entry, BSTObjectArenaScrapAlloc, 128, 0>;
}   // namespace f4m_140067850

// @f4 0x1400678f0
// hkArrayBase<hknpCollisionResult>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1400678f0 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x1400678f0 (void hkArrayBase<struct hknpCollisionResult>::_clearAndDeallocate(class hkMemoryAllocator &))

struct hknpCollisionResult
{
    uint8_t unknown000[0x60];
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    // src: PC_PDB_2019 0x14174c9b0 (hkMemoryAllocator::bufFree)
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<hknpCollisionResult>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace f4m_1400678f0

// @f4 0x140067af0
// hknpFlippedGetClosestPointsQueryCollector::addHit   hknpflippedgetclosestpointsquerycollector.inl:38
namespace f4m_140067af0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?addHit@hknpFlippedGetClosestPointsQueryCollector@@UEAAXAEBUhknpCollisionResult@@@Z
// unit:   -Zi -Wall -WX -O2 -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -YuAppPCH.h -Gd -TP
// source: Shared/Havok/HeightFieldCaster.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryType;
struct hknpCollisionResult;
class hknpFlippedGetClosestPointsQueryCollector;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	virtual void reset() = 0;   // slot 2: real name, read from hknpClosestHitCollector's vtable in the exe (PDB names the overrides)
	virtual void addHit(hknpCollisionResult const & hit) = 0;
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
	virtual void addHit(hknpCollisionResult const & flippedHit);
	hknpCollisionQueryCollector* m_childCollector;
};
struct hknpBodyId : public hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>
{
	hknpBodyId() {}
	explicit hknpBodyId(int value) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(value) {}
	hknpBodyId(const hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>& handle) : hkHandle<unsigned int,2147483647,hknpBodyIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionQueryType
{
	enum Enum {};
};
struct hknpMaterialId : public hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>
{
	hknpMaterialId() {}
	explicit hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}
	hknpMaterialId(const hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(handle) {}
};
struct hknpCollisionResult
{
	struct BodyInfo;
	struct BodyInfo
	{
		hknpBodyId m_bodyId;
		hknpMaterialId m_shapeMaterialId;
		hkPadSpu<unsigned int> m_shapeKey;
		hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
		hkPadSpu<unsigned __int64> m_shapeUserData;
	};
	hkVector4f m_position;
	hkVector4f m_normal;
	hkPadSpu<float> m_fraction;
	hknpCollisionResult::BodyInfo m_queryBodyInfo;
	hknpCollisionResult::BodyInfo m_hitBodyInfo;
	hknpCollisionQueryType::Enum m_queryType;
	hkPadSpu<unsigned int> m_hitResult;
};
struct hknpBodyIdBaseDiscriminant
{
};
struct hknpMaterialIdBaseDiscriminant
{
};
void hknpFlippedGetClosestPointsQueryCollector::addHit(hknpCollisionResult const & flippedHit)
{
	hkSimdFloat32 f = hkSimdFloat32::fromFloat(flippedHit.m_fraction);
	hknpCollisionResult hit = flippedHit;
	hit.m_position.setAddMul(flippedHit.m_position, flippedHit.m_normal, f);
	hit.m_normal.setNeg<3>(flippedHit.m_normal);
	hit.m_queryBodyInfo = flippedHit.m_hitBodyInfo;
	hit.m_hitBodyInfo = flippedHit.m_queryBodyInfo;
	m_childCollector->addHit(hit);
	m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
}
}   // namespace f4m_140067af0

// @f4 0x140067da0
// hkArray<hknpCollisionResult,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_140067da0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x140067da0)

struct hkMemoryAllocator_140067da0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_140067da0 {
    uint64_t f[12];
};

template <typename T>
struct hkArray_140067da0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_140067da0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_140067da0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_140067da0<Elem_140067da0>;
}   // namespace f4m_140067da0

// @f4 0x140067ee0
// hknpWorld::getBody   hknpworld.inl:107
namespace f4m_140067ee0 {
// addr: 0x14005b500
// src: PC_PDB_2019 0x14005b500
// src: public symbol name, PC_PDB_2019 0x14005b500
// hknpWorld::getBodyUnchecked(bodyId): read-locked body lookup by body id

struct hknpBody_14005b500 {
    char pad[0x90];
};

struct hknpBodyId_14005b500 {
    int32_t value;
};

struct hknpThreadSafetyCheck_14005b500 {
    char pad[1];
};

extern "C" {
// acquireReadAccess
void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck_14005b500* check) throw();
// releaseReadAccess
void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck_14005b500* check) throw();
}

struct ReadAccessGuard_14005b500 {
    hknpThreadSafetyCheck_14005b500& check;

    ReadAccessGuard_14005b500(hknpThreadSafetyCheck_14005b500& c) : check(c)
    {
        hknpThreadSafetyCheck_acquireReadAccess(&check);
    }

    ~ReadAccessGuard_14005b500()
    {
        hknpThreadSafetyCheck_releaseReadAccess(&check);
    }

private:
    ReadAccessGuard_14005b500& operator=(const ReadAccessGuard_14005b500&);
};

struct hknpWorld_14005b500 {
    char pad000[0x20];
    hknpBody_14005b500* bodies;
    char pad028[0x690 - 0x28];
    mutable hknpThreadSafetyCheck_14005b500 safetyCheck;

    const hknpBody_14005b500& hknpWorld_getBody(hknpBodyId_14005b500 bodyId) const;
};

const hknpBody_14005b500& hknpWorld_14005b500::hknpWorld_getBody(hknpBodyId_14005b500 bodyId) const
{
    ReadAccessGuard_14005b500 guard(safetyCheck);
    return bodies[bodyId.value];
}
}   // namespace f4m_140067ee0

// @f4 0x140068530
// hknpConvexShapeUtil::getClosestPointsWithScale   hknpconvexshapeutil.inl:328
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_140068530 {
#define g_vectorfConstants g_vectorfConstants_f
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkcdVertex : public hkVector4f {};
class hknpShape;
class hknpShapeKeyMask;

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> hknpBodyId;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;
typedef hkUint32 hknpShapeKey;

class hknpBody
{
public:
    const hknpBodyId& getId() const { return m_id; }

private:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkUint8 m_shapeState[0x10];
    hknpBodyId m_id;
};

struct hknpShapeKeyPath
{
    hknpShapeKey getKey() const { return m_key; }

    hknpShapeKey m_key;
    int m_numBits;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkBool32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

namespace hknpCollisionQueryType
{
enum Enum { UNDEFINED = 0, CLOSEST_POINTS = 4 };
}

struct hknpCollisionResult
{
    struct BodyInfo
    {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = ~hknpShapeKey(0);
            m_collisionFilterInfo = 0;
            m_userData = 0;
            m_materialId = hknpMaterialId::invalid();
        }

        __forceinline void set(const hknpShapeQueryInfo& shapeInfo, const hknpQueryFilterData& filterData)
        {
            const hknpBody* body = shapeInfo.m_body;
            const hknpBodyId& bodyId = body ? body->getId() : hknpBodyId::invalid();
            m_bodyId = bodyId;
            m_shapeKey = shapeInfo.m_shapeKeyPath.getKey();
            m_materialId = filterData.m_materialId;
            m_collisionFilterInfo = filterData.m_collisionFilterInfo;
            m_userData = filterData.m_userData;
        }

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hknpShapeKey m_shapeKey;
        hkPadSpu<hkUint32> m_collisionFilterInfo;
        hkPadSpu<hkUlong> m_userData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdGsk
{
enum GetClosestPointStatus { LAST_HIT_STATUS = 4 };

struct GetClosestPointInput
{
    hkTransformf m_bToA;
    hkBool32 m_computePenetration;
    hkSimdFloat32 m_maxDistance;
    hkReal m_toleranceScale;
};

struct Cache
{
    hkUint8 m_vertexIds[4];
    hkUint8 m_dimAndStatus;
};

struct GetClosestPointOutput
{
    hkSimdFloat32 m_distance;
    hkVector4f m_normalInA;
    hkVector4f m_pointInA;
};

GetClosestPointStatus getClosestPoint(const hkcdVertex* verticesA, int numVerticesA, const hkcdVertex* verticesB,
                                     int numVerticesB, const GetClosestPointInput& input, Cache* __restrict cache,
                                     GetClosestPointOutput& output);
}

struct hknpConvexShapeUtil
{
    static bool getClosestPointsWithScale(const hkcdVertex* queryVertices, int numQueryVertices,
                                          const hknpQueryFilterData& queryFilterData,
                                          const hknpShapeQueryInfo& queryShapeInfo,
                                          const hkcdVertex* targetVertices, int numTargetVertices,
                                          const hknpQueryFilterData& targetFilterData,
                                          const hknpShapeQueryInfo& targetShapeInfo,
                                          const hkTransformf& queryToTarget,
                                          hknpCollisionQueryCollector* __restrict collector);
};

extern const hkReal DAT_142c4cfe0;

namespace
{
template <class Index>
__forceinline void scaleVertices(hkcdVertex* scaledVertices, const hkcdVertex* vertices,
                                 int numVertices, const hknpShapeQueryInfo& shapeInfo)
{
    for (Index i = 0; i < numVertices; ++i) {
        hkcdVertex& output = scaledVertices[i];
        const hkcdVertex& vertex = vertices[i];
        hkVector4f scaled;
        scaled.setAddMul(shapeInfo.m_shapeScaleOffset, shapeInfo.m_shapeScale, vertex);
        // The fourth component encodes the vertex ID, not a position component.
        output.setXYZ_W(scaled, vertex);
    }
}

__forceinline void closestPointOnTriangle(const hkVector4f& point, const hkcdVertex* triangle,
                                          hkVector4f& closestPoint)
{
    hkVector4f minFraction, maxFraction;
    minFraction.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_0>(), hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>());
    maxFraction.setXYZ_W(hkVector4f::getConstant<HK_QUADREAL_1>(), hkVector4f::getConstant<HK_QUADREAL_MAX>());
    hkVector4f edge0, edge1, edge2;
    edge0.setSub(triangle[1], triangle[0]);
    edge1.setSub(triangle[2], triangle[1]);
    edge2.setSub(triangle[0], triangle[2]);
    hkVector4f offset0, offset1, offset2;
    offset0.setSub(point, triangle[0]);
    offset1.setSub(point, triangle[1]);
    offset2.setSub(point, triangle[2]);

    hkVector4f normal, cross0, cross1, cross2;
    normal.setCross(edge0, edge1);
    cross0.setCross(edge0, offset0);
    cross1.setCross(edge1, offset1);
    cross2.setCross(edge2, offset2);

    hkVector4f side;
    hkVector4fUtil::dot3_3vs3(cross0, normal, cross1, normal, cross2, normal, side);
    if (side.greater(minFraction).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        hkSimdFloat32 fraction;
        fraction.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(normal.dot<3>(offset0), normal.lengthSquared<3>());
        closestPoint.setSubMul(point, normal, fraction);
    } else {
        // Project onto each segment, then choose the closest of the three edge points.
        hkVector4f lengthSquared, offsetDot, fractions;
        hkVector4fUtil::dot3_3vs3(edge0, edge0, edge1, edge1, edge2, edge2, lengthSquared);
        hkVector4fUtil::dot3_3vs3(offset0, edge0, offset1, edge1, offset2, edge2, offsetDot);
        fractions.setDiv<HK_ACC_12_BIT, HK_DIV_SET_ZERO>(offsetDot, lengthSquared);
        fractions.setClamped(fractions, minFraction, maxFraction);
        offset1.subMul(edge1, fractions.getComponent<1>());
        offset2.subMul(edge2, fractions.getComponent<2>());
        offset0.subMul(edge0, fractions.getComponent<0>());
        hkVector4f closest;
        closest = offset0;
        closest.setSelect(closest.lengthSquared<3>().less(offset1.lengthSquared<3>()), closest, offset1);
        closest.setSelect(closest.lengthSquared<3>().less(offset2.lengthSquared<3>()), closest, offset2);
        closestPoint.setSub(point, closest);
    }
}
}

// src: PC_PDB_2019 0x140068530
bool hknpConvexShapeUtil::getClosestPointsWithScale(const hkcdVertex* queryVertices, int numQueryVertices,
                                                   const hknpQueryFilterData& queryFilterData,
                                                   const hknpShapeQueryInfo& queryShapeInfo,
                                                   const hkcdVertex* targetVertices, int numTargetVertices,
                                                   const hknpQueryFilterData& targetFilterData,
                                                   const hknpShapeQueryInfo& targetShapeInfo,
                                                   const hkTransformf& queryToTarget,
                                                   hknpCollisionQueryCollector* __restrict collector)
{
    if (queryShapeInfo.m_shapeIsScaled) {
        hkcdVertex* scaledVertices = hkAllocateStack<hkcdVertex>(numQueryVertices);
        scaleVertices<hkLong>(scaledVertices, queryVertices, numQueryVertices, queryShapeInfo);
        queryVertices = scaledVertices;
    }
    if (targetShapeInfo.m_shapeIsScaled) {
        hkcdVertex* scaledVertices = hkAllocateStack<hkcdVertex>(numTargetVertices);
        scaleVertices<int>(scaledVertices, targetVertices, numTargetVertices, targetShapeInfo);
        targetVertices = scaledVertices;
    }

    hkReal queryRadiusValue, targetRadiusValue;
    targetRadiusValue = targetShapeInfo.m_shapeConvexRadius;
    queryRadiusValue = queryShapeInfo.m_shapeConvexRadius;
    hkSimdFloat32 distance = collector->m_earlyOutThreshold;
    hkVector4f position, normal;
    normal.setZero();
    position.setZero();
    const hkSimdFloat32 targetRadius = hkSimdFloat32::fromFloat(targetRadiusValue);
    const hkSimdFloat32 radiusSum = hkSimdFloat32::fromFloat(queryRadiusValue) + targetRadius;
    bool hasHit;

    if (numQueryVertices == 1 && numTargetVertices == 3) {
        hkVector4f point, pointOnTriangle, direction;
        point._setTransformedPos(queryToTarget, queryVertices[0]);
        closestPointOnTriangle(point, targetVertices, pointOnTriangle);
        direction.setSub(point, pointOnTriangle);
        const hkSimdFloat32 separation = direction.normalizeWithLength<3>() - radiusSum;
        if (separation.isLess(distance)) {
            normal = direction;
            distance = separation;
            hasHit = true;
            position.setAddMul(pointOnTriangle, direction, targetRadius);
        } else {
            hasHit = false;
        }
    } else {
        hkcdGsk::GetClosestPointInput input;
        input.m_toleranceScale = DAT_142c4cfe0;
        input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        input.m_computePenetration = 1;
        hkcdGsk::Cache cache = {{0, 0, 0, 0}, 0x41};
        input.m_bToA = queryToTarget;
        hkcdGsk::GetClosestPointOutput output;
        const hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
            targetVertices, numTargetVertices, queryVertices, numQueryVertices, input, &cache, output);
        hkSimdFloat32 separation;
        separation.setSub(output.m_distance, radiusSum);
        if (status <= hkcdGsk::LAST_HIT_STATUS && separation.isLess(distance)) {
            const hkVector4f& normalInA = output.m_normalInA;
            position = output.m_pointInA;
            hasHit = true;
            position.subMul(normalInA, targetRadius);
            distance = separation;
            normal.setNeg<4>(normalInA);
        } else {
            hasHit = false;
        }
    }

    if (targetShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex*>(targetVertices), numTargetVertices);
    }
    if (queryShapeInfo.m_shapeIsScaled) {
        hkDeallocateStack(const_cast<hkcdVertex*>(queryVertices), numQueryVertices);
    }

    if (hasHit) {
        hknpCollisionResult hit;
        hit.m_fraction = distance.getReal();
        hit.m_queryType = hknpCollisionQueryType::CLOSEST_POINTS;
        hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, position);
        hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normal);
        hit.m_queryBodyInfo.set(queryShapeInfo, queryFilterData);
        hit.m_hitBodyInfo.set(targetShapeInfo, targetFilterData);
        collector->addHit(hit);
        return true;
    }
    return false;
}
}   // namespace f4m_140068530
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x140068f20
// hknpAllHitsCollector::getHits   hknpallhitscollector.inl:37
namespace f4m_140068f20 {
// Stand-in for the object whose layout is not yet in the shared headers:
// the only known member is a pointer at offset 0x20.
class Object20
{
public:
    char unk00;
    char unk01;
    char unk02;
    char unk03;
    char unk04;
    char unk05;
    char unk06;
    char unk07;
    char unk08;
    char unk09;
    char unk0A;
    char unk0B;
    char unk0C;
    char unk0D;
    char unk0E;
    char unk0F;
    char unk10;
    char unk11;
    char unk12;
    char unk13;
    char unk14;
    char unk15;
    char unk16;
    char unk17;
    char unk18;
    char unk19;
    char unk1A;
    char unk1B;
    char unk1C;
    char unk1D;
    char unk1E;
    char unk1F;
    void * unk20;

    void * hknpAllHitsCollector_getHits();
};

// hknpAllHitsCollector_getHits: returns the pointer stored at offset 0x20 of the object.
void * Object20::hknpAllHitsCollector_getHits()
{
    return this->unk20;
}
}   // namespace f4m_140068f20

// @f4 0x140068f30
// hknpFlippedGetClosestPointsQueryCollector::getHits   hknpflippedgetclosestpointsquerycollector.inl:33
namespace f4m_140068f30 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
};


void hknpFlippedGetClosestPointsQueryCollector_getHits(Object* apArg1)
{
    apArg1->m20->vf6();
}
}   // namespace f4m_140068f30

// @f4 0x140068f40
// hkRotationf::getIdentity   hkrotationf.inl:11
namespace f4m_140068f40 {
extern unsigned char DAT_143828620[];

void* hkRotationf_getIdentity()
{
    return DAT_143828620;
}
}   // namespace f4m_140068f40

// @f4 0x140068f50
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::Iterator::getIndex   hkfreelistarray.inl:297
namespace f4m_140068f50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned short m8; // +0x8
};

struct Object2
{
    unsigned short m0; // +0x0
};


Object2* hkFreeListArray_Iterator_getIndex(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = apArg1->m8;
    return apArg2;
}
}   // namespace f4m_140068f50

// @f4 0x140068f60
// hkVector4f::getInt24W   hkvector4f.inl:765
namespace f4m_140068f60 {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkVector4f_getInt24W(Object* apArg1)
{
    return apArg1->mc & 0xc0ffffff;
}
}   // namespace f4m_140068f60

// @f4 0x140068f70
// hknpShapeKeyPath::getKey   hknptypes.inl:48
namespace f4m_140068f70 {
struct hknpShapeKeyPath
{
    unsigned int getKey() const;

    unsigned int m_key;
    int m_size;
};

// src: PC_PDB_2019 0x140068f70
unsigned int hknpShapeKeyPath::getKey() const
{
    return m_key;
}
}   // namespace f4m_140068f70

// @f4 0x140068f80
// hknpAllHitsCollector::getNumHits   hknpallhitscollector.inl:32
namespace f4m_140068f80 {
// src: PC_PDB_2019 0x140068f80  hknpAllHitsCollector::getNumHits
struct hknpAllHitsCollector
{
    void** vtbl;              // 0x00
    uint8_t pad0[0x18];      // 0x08
    int numHits;              // 0x20
    virtual int getNumHits() const;
};

int hknpAllHitsCollector::getNumHits() const
{
    return numHits;
}
}   // namespace f4m_140068f80

// @f4 0x140068f90
// hknpFlippedGetClosestPointsQueryCollector::getNumHits   hknpflippedgetclosestpointsquerycollector.inl:28
namespace f4m_140068f90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
};


void hknpFlippedGetClosestPointsQueryCollector_getNumHits(Object* apArg1)
{
    apArg1->m20->vf5();
}
}   // namespace f4m_140068f90

// @f4 0x140068fa0
// hknpShape::getNumShapeKeyBits   hknpshape.inl:190
namespace f4m_140068fa0 {
// src: PC_PDB_2019 0x140068fa0
class hknpShape {
public:
    unsigned char getNumShapeKeyBits() const;
};

unsigned char hknpShape::getNumShapeKeyBits() const
{
    return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this) + 0x12);
}
}   // namespace f4m_140068fa0

// @f4 0x140068fb0
// hkTransformf::getRotation   hktransformf.inl:37
namespace f4m_140068fb0 {
// src: PC_PDB_2019 0x140068fb0  hkTransformf::getRotation
struct hkRotationf;

struct hkTransformf
{
    void** vtbl;              // 0x00
    virtual hkRotationf& getRotation();
};

hkRotationf& hkTransformf::getRotation()
{
    return *(hkRotationf*)this;
}
}   // namespace f4m_140068fb0

// @f4 0x140068fc0
// hkTransformf::getRotation   hktransformf.inl:42
namespace f4m_140068fc0 {
// src: PC_PDB_2019 0x140068fc0  hkTransformf::getRotation const
struct hkRotationf;

struct hkTransformf
{
    void** vtbl;              // 0x00
    virtual const hkRotationf& getRotation() const;
};

const hkRotationf& hkTransformf::getRotation() const
{
    return *(const hkRotationf*)this;
}
}   // namespace f4m_140068fc0

// @f4 0x140068fd0
// hknpShapeInstance::getScale   hknpshapeinstance.inl:94
namespace f4m_140068fd0 {
// src: PC_PDB_2019 0x140068fd0
class hkVector4f;
class hknpShapeInstance {
public:
    class hkVector4f const & getScale() const;
};

class hkVector4f const & hknpShapeInstance::getScale() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x40);
}
}   // namespace f4m_140068fd0

// @f4 0x140068fe0
// hknpShapeInstance::getScaleMode   hknpshapeinstance.inl:99
namespace f4m_140068fe0 {
// src: PC_PDB_2019 0x140068fe0
//
// hknpShapeInstance::getScaleMode: one bit of the instance's flag word chooses
// the scale mode, and the mode is the inverse of that bit.

class hknpShape
{
public:
	enum ScaleMode
	{
		kScaleMode_Uniform = 0
	};
};

struct hknpShapeInstance
{
	hknpShape::ScaleMode getScaleMode() const;
};

hknpShape::ScaleMode hknpShapeInstance::getScaleMode() const
{
	unsigned int uiFlags = *(unsigned int*)((char*)this + 0xc);
	return (hknpShape::ScaleMode)((~(uiFlags >> 5)) & 1);
}
}   // namespace f4m_140068fe0

// @f4 0x140068ff0
// hknpShapeInstance::getShape   hknpshapeinstance.inl:84
namespace f4m_140068ff0 {
struct Obj_140068ff0
{
    char pad[80];
    void* f;
    void* hknpShapeInstance_getShape();
};

void* Obj_140068ff0::hknpShapeInstance_getShape()
{
    return f;
}
}   // namespace f4m_140068ff0

// @f4 0x140069000
// hknpCompoundShape::getShapeInstanceIterator   hknpcompoundshape.inl:59
namespace f4m_140069000 {
// addr: 0x140069000
// src: PC_PDB_2019 0x140069000
// src: public symbol name, PC_PDB_2019 0x140069000

// hknpShapeInstance
struct hknpShapeInstance_140069000
{
    char pad00[0x60];
    uint8_t m_empty;
    char pad61[0x1F];
};

// hkFreeListArray of shape instances
struct hkFreeListArray_140069000
{
    hknpShapeInstance_140069000* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_firstFree;

    bool isEmpty(short index) const { return m_data[index].m_empty != 0; }
};

// hkFreeListArray iterator
struct Iterator_140069000
{
    const hkFreeListArray_140069000* m_array;
    int m_index;
    void init(const hkFreeListArray_140069000& array)
    {
        int n = array.m_size;
        int* p = &m_index;
        *p = 0;
        m_array = &array;
        for (int i = 0; i < n; *p = i)
        {
            if (!m_array->isEmpty((short)*p))
            {
                return;
            }
            i = *p + 1;
        }
        *p = -1;
    }
};

// hknpCompoundShape
struct hknpCompoundShape_140069000
{
    char pad00[0x60];
    hkFreeListArray_140069000 m_instances;

    // getShapeInstanceIterator
    Iterator_140069000& hknpCompoundShape_getShapeInstanceIterator(Iterator_140069000& it) const;
};

Iterator_140069000& hknpCompoundShape_140069000::hknpCompoundShape_getShapeInstanceIterator(Iterator_140069000& it) const
{
    it.init(m_instances);
    return it;
}
}   // namespace f4m_140069000

// @f4 0x140069050
// hknpShapeInstance::getShapeTag   hknpshapeinstance.inl:104
namespace f4m_140069050 {
// NiMultiTargetTransformController is named by the game's RTTI. The shared
// headers do not define it yet, so only the layout this function reads is
// declared here, with the fields named by their offsets.
class NiMultiTargetTransformController {
public:
    void* vtable;          // 0x00
    unsigned int unk08;    // 0x08
    unsigned int unk0C;    // 0x0C
    void* unk10;           // 0x10
    void* unk18;           // 0x18
    void* unk20;           // 0x20
    void* unk28;           // 0x28
    void* unk30;           // 0x30
    void* unk38;           // 0x38
    void* unk40;           // 0x40
    void* unk48;           // 0x48
    void* unk50;           // 0x50
    unsigned short unk58;  // 0x58

    unsigned short hknpShapeInstance_getShapeTag();
};

static_assert(offsetof(NiMultiTargetTransformController, unk58) == 0x58, "");

// Returns the 16-bit field at 0x58 (virtual slot 50).
unsigned short NiMultiTargetTransformController::hknpShapeInstance_getShapeTag()
{
    return unk58;
}
}   // namespace f4m_140069050

// @f4 0x140069060
// hkArrayBase<hkFreeListArrayElement<hknpShapeInstance> >::getSize   hkarray.inl:41
namespace f4m_140069060 {
// src: PC_PDB_2019 0x140069060  hkArrayBase::getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace f4m_140069060

// @f4 0x140069070
// hkArrayBase<hknpCollisionResult>::getSize   hkarray.inl:41
namespace f4m_140069070 {
// src: PC_PDB_2019 0x140069070  hkArrayBase::hkArrayBase_getSize
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int hkArrayBase_getSize() const;
};

int hkArrayBase::hkArrayBase_getSize() const
{
    return size;
}
}   // namespace f4m_140069070

// @f4 0x140069080
// hkRelArray<hkcdVertex>::getSize   hkrelarray.inl:42
namespace f4m_140069080 {
// src: PC_PDB_2019 0x140069080  hkRelArray::getSize
struct hkRelArray
{
    unsigned short size;      // 0x00
    unsigned short getSize() const;
};

unsigned short hkRelArray::getSize() const
{
    return size;
}
}   // namespace f4m_140069080

// @f4 0x140069090
// hknpShapeInstance::getTransform   hknpshapeinstance.inl:89
namespace f4m_140069090 {
// src: PC_PDB_2019 0x140069090  hknpShapeInstance::getTransform
struct hkTransformf;

struct hknpShapeInstance
{
    virtual const hkTransformf& getTransform() const;
};

const hkTransformf& hknpShapeInstance::getTransform() const
{
    return *(const hkTransformf*)this;
}
}   // namespace f4m_140069090

// @f4 0x1400690a0
// hkTransformf::getTranslation   hktransformf.inl:131
namespace f4m_1400690a0 {
// src: PC_PDB_2019 0x1400690a0
class hkVector4f;
class hkTransformf {
public:
    class hkVector4f & getTranslation();
};

class hkVector4f & hkTransformf::getTranslation()
{
    return *reinterpret_cast<class hkVector4f*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x30);
}
}   // namespace f4m_1400690a0

// @f4 0x1400690b0
// hkTransformf::getTranslation   hktransformf.inl:136
namespace f4m_1400690b0 {
// src: PC_PDB_2019 0x1400690b0
class hkVector4f;
class hkTransformf {
public:
    class hkVector4f const & getTranslation() const;
};

class hkVector4f const & hkTransformf::getTranslation() const
{
    return *reinterpret_cast<class hkVector4f const*>(reinterpret_cast<const char*>(this) + 0x30);
}
}   // namespace f4m_1400690b0

// @f4 0x1400690c0
// hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>::Iterator::getValue   hkfreelistarray.inl:303
namespace f4m_1400690c0 {
struct Container_1400690c0
{
    void** data;      
    int16_t index;    
};

void* hkFreeListArray_Iterator_getValue(Container_1400690c0* container)
{
    int64_t index = container->index;
    void** data = container->data;
    return (uint8_t*)*data + (index << 7);
}
}   // namespace f4m_1400690c0

// @f4 0x1400690d0
// hknpConvexShape::getVertices   hknpconvexshape.h:154
namespace f4m_1400690d0 {
// A record whose payload begins after the leading descriptor fields.
struct RecordData {
    uint8_t descriptor[0x30];
    uint32_t payload;
};

// Return the address of the payload held in the record.
uint32_t* hknpConvexShape_getVertices(RecordData* self) {
    return &self->payload;
}
}   // namespace f4m_1400690d0

// @f4 0x1400690e0
// hkVector4f::greater   hkssevector4.inl:205
namespace f4m_1400690e0 {
class hkVector4fComparison {
public:
    __m128 m_mask;
};
class hkVector4f {
public:
    const hkVector4fComparison greater(const hkVector4f& a) const;
    __m128 m_quad;
};

// src: PC_PDB_2019 0x1400690e0
const hkVector4fComparison hkVector4f::greater(const hkVector4f& a) const {
    hkVector4fComparison ret;
    ret.m_mask = _mm_cmplt_ps(a.m_quad, m_quad);
    return ret;
}
}   // namespace f4m_1400690e0

// @f4 0x1400690f0
// hknpAllHitsCollector::hasHit   hknpallhitscollector.inl:27
namespace f4m_1400690f0 {
// src: PC_PDB_2019 0x1400690f0
// Shared/Havok/HeightFieldCaster.cpp

struct hknpCollisionResult;

// Collects every hit of a query into an in-place array.
class hknpAllHitsCollector {
public:
    virtual ~hknpAllHitsCollector();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual void unusedSlot03();
    virtual bool hasHit() const;

    uint8_t pad08[0x18];
    hknpCollisionResult* m_hitsData;   // m_hits (hkInplaceArray) data
    int m_hitsSize;                    // m_hits size
};

// Whether the query found anything.
bool hknpAllHitsCollector::hasHit() const
{
    return m_hitsSize ? true : false;
}
}   // namespace f4m_1400690f0

// @f4 0x140069100
// hknpFlippedGetClosestPointsQueryCollector::hasHit   hknpflippedgetclosestpointsquerycollector.inl:23
namespace f4m_140069100 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
};


void hknpFlippedGetClosestPointsQueryCollector_hasHit(Object* apArg1)
{
    apArg1->m20->vf4();
}
}   // namespace f4m_140069100

// @f4 0x140069110
// hkcdPointTriangleProject   hkcddistancepointtriangle.inl:120
#pragma push_macro("HK_ASSERT")
#pragma push_macro("HK_ASSERT2")
#pragma push_macro("HK_ASSERT3")
#pragma push_macro("HK_COMPILE_TIME_ASSERT")
#pragma push_macro("HK_MATH_ASSERT")
#pragma push_macro("HK_ON_DEBUG")
#pragma push_macro("HK_WARN")
#pragma push_macro("HK_WARN_ONCE")
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_140069110 {
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_f
#ifndef HK_ASSERT
#define HK_ASSERT(id, a)
#define HK_ASSERT2(id, a, t)
#define HK_ASSERT3(id, a, t)
#define HK_WARN(id, t)
#define HK_WARN_ONCE(id, t)
#define HK_ON_DEBUG(x)
#define HK_MATH_ASSERT(id, a, t)
#define HK_COMPILE_TIME_ASSERT(x)
#endif

// src: PC_PDB_2019 0x140069110
hkBool32  hkcdPointTriangleProject(	hkVector4Parameter x,
														hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c,
														hkVector4* __restrict projectionOut, hkVector4* __restrict triangleNormalOut)
{
	hkVector4	loBounds; loBounds.setXYZ_W(hkVector4::getConstant<HK_QUADREAL_0>(), hkSimdReal::getConstant<HK_QUADREAL_MINUS_MAX>());
	hkVector4	hiBounds; hiBounds.setXYZ_W(hkVector4::getConstant<HK_QUADREAL_1>(), hkSimdReal::getConstant<HK_QUADREAL_MAX>());
		
	hkVector4	ab; ab.setSub(b,a);
	hkVector4	bc; bc.setSub(c,b);
	hkVector4	ca; ca.setSub(a,c);
		
	hkVector4	ax; ax.setSub(x,a);
	hkVector4	bx; bx.setSub(x,b);
	hkVector4	cx; cx.setSub(x,c);

	hkVector4	n; n.setCross(ab,bc);
	
	hkVector4	cab; cab.setCross(ab, ax);
	hkVector4	cbc; cbc.setCross(bc, bx);
	hkVector4	cca; cca.setCross(ca, cx);
	
	hkVector4	signs; hkVector4Util::dot3_3vs3(n, cab, n, cbc, n, cca, signs);
	
	hkBool32 isInside;
	if(signs.greater(loBounds).allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
	{
		hkSimdReal	sol; sol.setDiv<HK_ACC_12_BIT,HK_DIV_SET_ZERO>(n.dot<3>(ax), n.lengthSquared<3>());
		projectionOut->setSubMul(x, n, sol);
		isInside = true;
	}
	else
	{
		isInside = false;
		hkVector4	dens; hkVector4Util::dot3_3vs3(ab, ab, bc, bc, ca, ca, dens);
		hkVector4	nums; hkVector4Util::dot3_3vs3(ab, ax, bc, bx, ca, cx, nums);
		
		hkVector4	sols; sols.setDiv<HK_ACC_12_BIT,HK_DIV_SET_ZERO>(nums, dens);
		sols.setClamped(sols, loBounds, hiBounds);
		
		hkVector4	prj0, prj1, prj2;
		prj0.setSubMul(ax, ab, sols.getComponent<0>());
		prj1.setSubMul(bx, bc, sols.getComponent<1>());
		prj2.setSubMul(cx, ca, sols.getComponent<2>());

			
		hkVector4 minProj = prj0;
		{
			hkVector4Comparison minProj_lt_prj1 = minProj.lengthSquared<3>().less(prj1.lengthSquared<3>() );
			minProj.setSelect( minProj_lt_prj1, minProj, prj1 );
		}
		{
			hkVector4Comparison minProj_lt_prj2 = minProj.lengthSquared<3>().less(prj2.lengthSquared<3>() );
			minProj.setSelect( minProj_lt_prj2, minProj, prj2 );
		}

		projectionOut->setSub(x, minProj);

	}

	if(triangleNormalOut)
	{
		*triangleNormalOut = n;
	}

	return isInside;
}
}   // namespace f4m_140069110
#pragma pop_macro("HK_ASSERT")
#pragma pop_macro("HK_ASSERT2")
#pragma pop_macro("HK_ASSERT3")
#pragma pop_macro("HK_COMPILE_TIME_ASSERT")
#pragma pop_macro("HK_MATH_ASSERT")
#pragma pop_macro("HK_ON_DEBUG")
#pragma pop_macro("HK_WARN")
#pragma pop_macro("HK_WARN_ONCE")
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x140069620
// hknpAllHitsCollector::reset   hknpallhitscollector.inl:21
namespace f4m_140069620 {
extern const __m128 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset();

    __m128 m_earlyOut;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    virtual void reset();

    void* m_hitsData;
    int m_hitsSize;
    int m_hitsCapacityAndFlags;
};

// src: PC_PDB_2019 0x140069620
void hknpAllHitsCollector::reset() {
    _mm_store_ps(reinterpret_cast<float*>(&m_earlyOut), DAT_143828670);
    m_hitsSize = 0;
}
}   // namespace f4m_140069620

// @f4 0x140069640
// hknpFlippedGetClosestPointsQueryCollector::reset   hknpflippedgetclosestpointsquerycollector.inl:18
namespace f4m_140069640 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
};


void hknpFlippedGetClosestPointsQueryCollector_reset(Object* apArg1)
{
    apArg1->m20->vf2();
}
}   // namespace f4m_140069640

// @f4 0x140069650
// hknpShapeKeyPath::reset   hknptypes.inl:13
namespace f4m_140069650 {
struct IndexedResult {
    int32_t index;
    uint32_t value;
};

// src: reasoned name; restores an invalid index and an empty associated value.
void ResetIndexedResult(IndexedResult* result)
{
    result->index = -1;
    result->value = 0;
}
}   // namespace f4m_140069650

// @f4 0x140069660
// hkVector4UtilImpl<float>::rotatePoints   hkvector4util.inl:869
namespace f4m_140069660 {
// src: PC_PDB_2019 0x140069660

static auto s_fn = &hkVector4UtilImpl<float>::rotatePoints;
extern "C" void* g_ref = &s_fn;
}   // namespace f4m_140069660

// @f4 0x1400696c0
// hkSimdFloat32::setAdd   hksimdfloat32.inl:55
namespace f4m_1400696c0 {
// src: Havok hkVector4
struct hkVector4_1400696c0
{
    void hkSimdFloat32_setAdd(const hkVector4_1400696c0& a, const hkVector4_1400696c0& b); // setAdd
    __m128 quad;
};

void hkVector4_1400696c0::hkSimdFloat32_setAdd(const hkVector4_1400696c0& a, const hkVector4_1400696c0& b)
{
    quad = _mm_add_ps(a.quad, b.quad);
}
}   // namespace f4m_1400696c0

// @f4 0x1400696d0
// hkVector4f::setAdd   hkssevector4.inl:126
namespace f4m_1400696d0 {
// A four-lane float vector.
struct Vector4 {
    void hkVector4f_setAdd(const Vector4& first, const Vector4& second);

    __m128 quad;
};

// Sets the vector to the lane-wise sum of the two given vectors.
void Vector4::hkVector4f_setAdd(const Vector4& first, const Vector4& second)
{
    quad = _mm_add_ps(first.quad, second.quad);
}
}   // namespace f4m_1400696d0

// @f4 0x1400696e0
// hkVector4f::setAddMul   hkssevector4.inl:161
namespace f4m_1400696e0 {
// src: reasoned — component-wise multiplication followed by vector addition.
void AddVectorProductSIMD(__m128* result, const __m128* base,
                          const __m128* left, const __m128* right)
{
    *result = _mm_add_ps(_mm_mul_ps(*left, *right), *base);
}
}   // namespace f4m_1400696e0

// @f4 0x1400696f0
// hkVector4f::setAll   hkssevector4.inl:55
namespace f4m_1400696f0 {
void hkVector4f_setAll(__m128* destination, const __m128* source)
{
    *destination = *source;
}
}   // namespace f4m_1400696f0

// @f4 0x140069700
// hkRefPtr<hknpSphereShape>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_140069700 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_140069700

// @f4 0x1429a2e80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429a2e90 {
void destroy_MaxKeyValue();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue()
{
    return atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429a2e90

// @f4 0x1429a2e90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_1429a2ea0 {
void destroy_MaxKeyValue_2();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_2()
{
    return atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429a2ea0

// @f4 0x1429a2ea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429a2eb0 {
void destroy_MaxKeyValue_3();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_3()
{
    return atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429a2eb0

// @f4 0x1429a2eb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_1429a2ec0 {
void destroy_MaxKeyValue_4();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_MaxKeyValue_4()
{
    return atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429a2ec0

// @f4 0x1429a2ec0
// `anonymous namespace'::`dynamic initializer for 'CellsWithHiRes''   heightfieldcaster.cpp:371
namespace f4m_1429a2ed0 {
void destroy_CellsWithHiRes();
int atexit_f(void (*fn)());

// Registers an exit-time cleanup routine.
int init_CellsWithHiRes()
{
    return atexit_f(destroy_CellsWithHiRes);
}
}   // namespace f4m_1429a2ed0

// @f4 0x1429a2ed0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429a2ee0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429a2ee0

// @f4 0x1429a2ee0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429a2ef0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429a2ef0

// @f4 0x1429a2f00
// `dynamic initializer for 'fsphereRadC''   heightfieldcaster.cpp:52
namespace f4m_1429a2f10 {
extern float fstepC;
extern float fsphereRadC_f;

// Derives one global setting from another at startup.
void init_fsphereRadC()
{
    fsphereRadC_f = fstepC * 0.5f;
}
}   // namespace f4m_1429a2f10

// @f4 0x1429a2f20
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429a2f30 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458cf1c4;
extern "C" float DAT_1458cf1c8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458cf1c4 = v;
    DAT_1458cf1c8 = v;
}
}   // namespace f4m_1429a2f30

// @f4 0x1429a2f50
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429a2f60 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458cf1b4;
extern "C" float DAT_1458cf1b8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458cf1b4 = v;
    DAT_1458cf1b8 = v;
}
}   // namespace f4m_1429a2f60

// @f4 0x142b52a00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b52a10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b52a10

// @f4 0x142b52a10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142b52a20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b52a20

// @f4 0x142b52a20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b52a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b52a30

// @f4 0x142b52a30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142b52a40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b52a40

// @f4 0x142b52a40
// `anonymous namespace'::`dynamic atexit destructor for 'CellsWithHiRes''
namespace f4m_142b52a50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1436ceb40;
void BSTScatterTableBase_dtor(void *object);

void destroy_CellsWithHiRes_2() { BSTScatterTableBase_dtor(&DAT_1436ceb40); }
}   // namespace f4m_142b52a50
