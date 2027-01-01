#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0e660
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_141e0e670 {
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

namespace anon_141e0e670 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x141e0e670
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

            hkVector4f q0; q0.setSubMul(d0, e0, t.getComponent<0>());
            hkVector4f q1; q1.setSubMul(d1, e1, t.getComponent<1>());
            hkVector4f q2; q2.setSubMul(d2, e2, t.getComponent<2>());

            hkSimdFloat32 l1 = q1.dot<3>(q1);
            hkSimdFloat32 l0 = q0.dot<3>(q0);
            hkVector4f q01; q01.setSelect(l0.less(l1), q0, q1);
            hkSimdFloat32 lb = q01.dot<3>(q01);
            hkSimdFloat32 l2 = q2.dot<3>(q2);
            q01.setSelect(lb.less(l2), q01, q2);
            closest.m_quad = _mm_sub_ps((&p.m_quad)[0], q01.m_quad);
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
} // namespace anon_141e0e670
}   // namespace f4m_141e0e670

// @f4 0x141e0f0c0
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_141e0f0d0 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_141e0f0d0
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
struct ChildCollection_141e0f0d0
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
struct Shape_141e0f0d0
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_141e0f0d0* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_141e0f0d0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_141e0f0d0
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
struct Context_141e0f0d0
{
    Context_141e0f0d0(const Context_141e0f0d0& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_141e0f0d0 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_141e0f0d0
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_141e0f0d0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_141e0f0d0* shape,
                         unsigned int key, ChildShape_141e0f0d0* child, void** queryData);
};

struct Walker_141e0f0d0
{
    void* dispatcher;                       // 0x00
    ChildListener_141e0f0d0* listener;      // 0x08
    ChildShape_141e0f0d0* childShape;       // 0x10
};

struct ChildData_141e0f0d0
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_141e0f0d0
{
    ChildData_141e0f0d0 lower;
    ChildData_141e0f0d0 upper;
};

void hknpTriangleShape_setVertices(ChildShape_141e0f0d0* child, ChildData_141e0f0d0* data, ChildData_141e0f0d0* out0,
                   ChildData_141e0f0d0* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_141e0f0d0* walker, Query_141e0f0d0* query, Context_141e0f0d0* context,
                   const Filter_141e0f0d0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_141e0f0d0* walker, const Query_141e0f0d0* query, const Context_141e0f0d0* context,
                   const Filter_141e0f0d0* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_141e0f0d0* shape = (Shape_141e0f0d0*)query->shape;
    ChildCollection_141e0f0d0* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_141e0f0d0 data;
        children->GetChild(i, &data);
        ChildShape_141e0f0d0* child = walker->childShape;
        ChildBounds_141e0f0d0 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_141e0f0d0 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_141e0f0d0 childQuery = *query;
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
}   // namespace f4m_141e0f0d0

// @f4 0x141e0f300
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_141e0f310 {
// sets the first transform to the one from the query space into the instance space (not bound yet)
extern void hkTransformf_setMul(hkTransformf* self, const hkTransformf& a, const hkTransformf& b);

// aTc = aTb * bTc
inline void SetMul(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const __m128 c0 = aTb.getColumn(0).m_quad;
    const __m128 c1 = aTb.getColumn(1).m_quad;
    const __m128 c2 = aTb.getColumn(2).m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4f& b = bTc.getColumn(i);
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.getColumn(i).m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.getColumn(3).m_quad = _mm_add_ps(out.getColumn(3).m_quad, aTb.getColumn(3).m_quad);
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
    hkTransformf m_transform;            // 00 (w of the first column holds flags)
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
    void appendSubKey(uint32_t subKey, int numBits)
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
    hkPadSpu<const hkTransformf*> m_shapeToWorld;  // 20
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
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransformf& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransformf queryToInstance;
        hkTransformf_setMul(&queryToInstance, queryToTarget, instance.m_transform);

        hkTransformf instanceToWorld;
        SetMul(instanceToWorld, *targetInfo.m_shapeToWorld, instance.m_transform);

        const hknpShape* childShape = instance.m_shape;
        hknpShapeQueryInfo instanceInfo = targetInfo;
        instanceInfo.m_shapeKeyPath.appendSubKey(it.getIndex(), shape->m_numShapeKeyBits);
        instanceInfo.m_shapeToWorld = &instanceToWorld;
        instanceInfo.m_shapeAabb = 0;
        instanceInfo.m_shapeConvexRadius = childShape->m_convexRadius;

        __m128 diff = _mm_sub_ps(instance.m_scale.m_quad, DAT_143828480.m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        __m128 scale = instance.m_scale.m_quad;
        if ((_mm_movemask_ps(_mm_cmple_ps(diff, DAT_143828680.m_quad)) & 7) != 7) {
            instanceInfo.m_shapeIsScaled = 1;
            instanceInfo.m_shapeHasFlippedFaces = ~(instance.m_transform.getColumn(0).m_quad.m128_u32[3] >> 5) & 1;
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
}   // namespace f4m_141e0f310

// @f4 0x141e0f640
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_141e0f650 {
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
}   // namespace f4m_141e0f650

// @f4 0x141e102a0
// finishLoadedObjecthknpStaticCompoundShapeInternals   internalhknpstaticcompoundshapeinternalsreflection.cpp:67
namespace f4m_141e102b0 {
extern uint8_t DAT_142e97908[];
extern void hknpStaticCompoundShape_ctor(void);

void finishLoadedObjecthknpStaticCompoundShapeInternals_f(uint64_t *argument1)
{
  if (argument1 != (uint64_t *)0x0) {
    hknpStaticCompoundShape_ctor();
    *argument1 = reinterpret_cast<uint64_t>(DAT_142e97908);
  }
  return;
}
}   // namespace f4m_141e102b0

// @f4 0x141e102d0
// cleanupLoadedObjecthknpStaticCompoundShapeInternals   internalhknpstaticcompoundshapeinternalsreflection.cpp:73
namespace f4m_141e102e0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpStaticCompoundShapeInternals_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e102e0

// @f4 0x141e102e0
// getVtablehknpStaticCompoundShapeInternals   internalhknpstaticcompoundshapeinternalsreflection.cpp:77
namespace f4m_141e102f0 {
// src: PC_PDB_2019 0x141e102f0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

// The class constructor is reached by its address.
void hknpStaticCompoundShape_ctor(void* object, hkFinishLoadedObjectFlag flag);

// The vtable this helper hands out.
extern char DAT_142e97908;

void* getVtablehknpStaticCompoundShapeInternals()
{
    unsigned char storage[0xd0];
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpStaticCompoundShape_ctor(storage, flag);
    return &DAT_142e97908;
}
}   // namespace f4m_141e102f0

// @f4 0x141e10310
// finishLoadedObjecthknpStaticCompoundShapeKeyMask   internalhknpstaticcompoundshapeinternalsreflection.cpp:132
namespace f4m_141e10320 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dbdb58;

void finishLoadedObjecthknpStaticCompoundShapeKeyMask_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dbdb58;
    }
}
}   // namespace f4m_141e10320

// @f4 0x141e10330
// cleanupLoadedObjecthknpStaticCompoundShapeKeyMask   internalhknpstaticcompoundshapeinternalsreflection.cpp:138
namespace f4m_141e10340 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpStaticCompoundShapeKeyMask_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e10340

// @f4 0x141e10340
// getVtablehknpStaticCompoundShapeKeyMask   internalhknpstaticcompoundshapeinternalsreflection.cpp:142
namespace f4m_141e10350 {
extern unsigned char DAT_142dbdb58[];

void* getVtablehknpStaticCompoundShapeKeyMask_f()
{
    return DAT_142dbdb58;
}
}   // namespace f4m_141e10350

// @f4 0x141e10350
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_141e10360 {
// src: PC_PDB_2019 0x141e10360

class hkVector4f_141e10360 {
public:
    __m128 m_quad;
    hkVector4f_141e10360() {}
    hkVector4f_141e10360(const hkVector4f_141e10360& o) : m_quad(o.m_quad) {}
    hkVector4f_141e10360& operator=(const hkVector4f_141e10360& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_141e10360 {
public:
    __m128 m_real;
    hkSimdFloat32_141e10360() {}
    hkSimdFloat32_141e10360(const hkSimdFloat32_141e10360& o) : m_real(o.m_real) {}
    hkSimdFloat32_141e10360& operator=(const hkSimdFloat32_141e10360& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_141e10360 {
public:
    hkVector4f_141e10360 m_col0;
    hkVector4f_141e10360 m_col1;
    hkVector4f_141e10360 m_col2;
};

class hkTransformf_141e10360 {
public:
    hkMatrix3f_141e10360 m_rotation;
    hkVector4f_141e10360 m_translation;

    void setInverse(const hkTransformf_141e10360& t) {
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

struct hknpQueryFilterData_141e10360 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_141e10360 {
    void* m_filter;
    hknpQueryFilterData_141e10360 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_141e10360;
class hknpBody_141e10360;
class hknpTriangleShape_141e10360;

struct hknpClosestPointsQuery_141e10360 : public hknpCollisionQuery_141e10360 {
    const hknpShape_141e10360* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_141e10360* m_body;
};

struct hknpShapeQueryInfo_141e10360 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_141e10360 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_141e10360* m_queryTriangle;
    hknpTriangleShape_141e10360* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_141e10360 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_141e10360 m_earlyOutThreshold;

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
    hknpCollisionQueryContext_141e10360* queryContext,
    const hknpClosestPointsQuery_141e10360& query,
    const hknpShapeQueryInfo_141e10360& queryShapeInfo,
    const hknpShape_141e10360* targetShape,
    const hknpQueryFilterData_141e10360& targetShapeFilterData,
    const hknpShapeQueryInfo_141e10360& targetShapeInfo,
    const hkTransformf_141e10360& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_141e10360(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void hknpClosestPointFuncs_getClosestPointsFlipped(
    hknpCollisionQueryContext_141e10360* queryContext,
    const hknpClosestPointsQuery_141e10360& query,
    const hknpShapeQueryInfo_141e10360& queryShapeInfo,
    const hknpShape_141e10360* targetShape,
    const hknpQueryFilterData_141e10360& targetShapeFilterData,
    const hknpShapeQueryInfo_141e10360& targetShapeInfo,
    const hkTransformf_141e10360& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_141e10360 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_141e10360 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_141e10360* tmp = queryContext->m_queryTriangle;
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

    hkSwap_141e10360(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_141e10360

// @f4 0x141e104d0
// hknpStaticCompoundShapeInternals::hknpStaticCompoundShapeInternals   hknpstaticcompoundshapeinternals.h:33
namespace f4m_141e104e0 {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hknpStaticCompoundShape_ctor(ConstructedObject* object);

extern const char DAT_142e97908;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hknpStaticCompoundShapeInternals_ctor(ConstructedObject* object)
{
    hknpStaticCompoundShape_ctor(object);
    object->vtable = &DAT_142e97908;
    return object;
}
}   // namespace f4m_141e104e0

// @f4 0x141e10540
// hknpStaticCompoundShapeInternals::operator delete   hknpstaticcompoundshapeinternals.h:22
namespace f4m_141e10550 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpStaticCompoundShapeInternals_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141e10550

// @f4 0x141e10590
// hknpStaticCompoundShapeInternals::`scalar deleting destructor'
namespace f4m_141e105a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpStaticCompoundShape_dtor(void* self);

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

hkObj* target_141e105a0(hkObj* self, uint32_t flags) {
    hknpStaticCompoundShape_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xd0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141e105a0

// @f4 0x141e105f0
// hknpStaticCompoundShape::getType   hknpstaticcompoundshape.h:69
namespace f4m_141e10600 {
// hknpStaticCompoundShape_getType: 6 bytes, hknpStaticCompoundShape::getType() const (virtual slot 4).
// Real name (PC_PDB_2019): hknpStaticCompoundShape::getType
// Decorated: ?getType@hknpStaticCompoundShape@@UEBA?AW4Enum@hknpShapeType@@XZ
// Original source file: Havok/Physics/Internal/Classes/Reflections/InternalhknpStaticCompoundShapeInternalsReflection.cpp
// src: PC_PDB_2019 0x141e10600

enum hknpShapeTypeEnum {
    HKNP_SHAPE_TYPE_STATIC_COMPOUND = 7
};

hknpShapeTypeEnum hknpStaticCompoundShape_getType()
{
    return HKNP_SHAPE_TYPE_STATIC_COMPOUND;
}
}   // namespace f4m_141e10600

// @f4 0x142b13770
// `dynamic initializer for 'hknpStaticCompoundShapeInternalsClass''   internalhknpstaticcompoundshapeinternalsreflection.cpp:57
namespace f4m_142b13780 {
extern unsigned char hknpStaticCompoundShapeClass[];
extern unsigned char hknpStaticCompoundShapeInternalsClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpStaticCompoundShapeInternalsClass()
{
    hkClass_ctor(hknpStaticCompoundShapeInternalsClass_f, "hknpStaticCompoundShapeInternals", hknpStaticCompoundShapeClass, 208, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b13780

// @f4 0x142b137d0
// `dynamic initializer for 'hknpStaticCompoundShapeInternalsTypeInfo''   internalhknpstaticcompoundshapeinternalsreflection.cpp:99
namespace f4m_142b137e0 {
extern const void* hknpStaticCompoundShapeInternalsTypeInfo_f;
extern const void* DAT_146576898;
extern void (*DAT_1465768a0)();
extern void (*DAT_1465768a8)();
extern void* DAT_1465768b0;
extern unsigned __int64 DAT_1465768b8;
extern char DAT_142e97a08[];
extern char DAT_142e97a30[];
void* getVtablehknpStaticCompoundShapeInternals_f();
void finishLoadedObjecthknpStaticCompoundShapeInternals_f();
void cleanupLoadedObjecthknpStaticCompoundShapeInternals_f();

void init_hknpStaticCompoundShapeInternalsTypeInfo()
{
	void* pResult = getVtablehknpStaticCompoundShapeInternals_f();
	hknpStaticCompoundShapeInternalsTypeInfo_f = DAT_142e97a08;
	DAT_146576898 = DAT_142e97a30;
	DAT_1465768a0 = finishLoadedObjecthknpStaticCompoundShapeInternals_f;
	DAT_1465768a8 = cleanupLoadedObjecthknpStaticCompoundShapeInternals_f;
	DAT_1465768b0 = pResult;
	DAT_1465768b8 = 0xd0;
}
}   // namespace f4m_142b137e0

// @f4 0x142b13830
// `dynamic initializer for 'hknpStaticCompoundShapeKeyMaskClass''   internalhknpstaticcompoundshapeinternalsreflection.cpp:122
namespace f4m_142b13840 {
extern unsigned char hknpStaticCompoundShapeKeyMaskClass_f[];
extern unsigned char hknpCompoundShapeInternalsKeyMaskClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpStaticCompoundShapeKeyMaskClass()
{
    hkClass_ctor(hknpStaticCompoundShapeKeyMaskClass_f, "hknpStaticCompoundShapeKeyMask", hknpCompoundShapeInternalsKeyMaskClass, 48, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b13840

// @f4 0x142b13890
// `dynamic initializer for 'hknpStaticCompoundShapeKeyMaskTypeInfo''   internalhknpstaticcompoundshapeinternalsreflection.cpp:164
namespace f4m_142b138a0 {
extern const char* hknpStaticCompoundShapeKeyMaskTypeInfo_f;
extern const char* DAT_146576918;
extern void* DAT_146576920;
extern void* DAT_146576928;
extern void* DAT_146576930;
extern unsigned __int64 DAT_146576938;
void* getVtablehknpStaticCompoundShapeKeyMask_f();
void finishLoadedObjecthknpStaticCompoundShapeKeyMask_f(void* apObject);
void cleanupLoadedObjecthknpStaticCompoundShapeKeyMask_f(void* apObject);

void init_hknpStaticCompoundShapeKeyMaskTypeInfo()
{
	void* pType = getVtablehknpStaticCompoundShapeKeyMask_f();
	hknpStaticCompoundShapeKeyMaskTypeInfo_f = "hknpStaticCompoundShapeKeyMask";
	DAT_146576918 = "!hknpStaticCompoundShapeKeyMask";
	DAT_146576920 = finishLoadedObjecthknpStaticCompoundShapeKeyMask_f;
	DAT_146576928 = cleanupLoadedObjecthknpStaticCompoundShapeKeyMask_f;
	DAT_146576930 = pType;
	DAT_146576938 = 0x30;
}
}   // namespace f4m_142b138a0
