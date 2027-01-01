#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>
#include <utility>

// @f4 0x1416031a0
// `anonymous namespace'::hknpClosestPointFuncs::convexVsConvex   hknpcollisionquerydispatcher.inl:450
namespace f4m_1416031b0 {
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

namespace anon_1416031b0 {
namespace hknpClosestPointFuncs {

// src: PC_PDB_2019 0x1416031b0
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
} // namespace anon_1416031b0
}   // namespace f4m_1416031b0

// @f4 0x141603c00
// `anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape   hknpcollisionquerydispatcher.inl:588
namespace f4m_141603c10 {
// The masks that keep the leading bits of a key, indexed by the bits in use.
extern unsigned int hknpShapeKeyPath_usedBitsMaskTable[];

// A sub-shape key and the number of bits it uses so far.
struct KeyPath_141603c10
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
struct ChildCollection_141603c10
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
struct Shape_141603c10
{
    char pad00[0x12];
    unsigned char keyBits;                  // 0x12
    char pad13[0x60 - 0x13];
    ChildCollection_141603c10* children;    // 0x60
};

// The shape a child is unpacked into.
struct ChildShape_141603c10
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// The query being run (0x38 bytes).
struct Query_141603c10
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
struct Context_141603c10
{
    Context_141603c10(const Context_141603c10& other)
        : unk00(other.unk00), unk08(other.unk08), unk10(other.unk10), path(other.path), unk20(other.unk20),
          unk34(other.unk34), unk38(other.unk38), unk40(other.unk40), unk50(other.unk50)
    {
        unk28 = 0;
        unk30 = other.unk30;
    }

    void* unk00;                // 0x00
    void* unk08;                // 0x08
    void* unk10;                // 0x10
    KeyPath_141603c10 path;     // 0x18
    void* unk20;                // 0x20
    void* unk28;                // 0x28
    int unk30;                  // 0x30
    int unk34;                  // 0x34
    int unk38;                  // 0x38
    __m128 unk40;               // 0x40
    __m128 unk50;               // 0x50
};

struct Filter_141603c10
{
    char pad00[0x14];
    unsigned int filterInfo;    // 0x14
};

// Told about each child before it is processed.
struct ChildListener_141603c10
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void OnChild(unsigned short childKey, int kind, void* context0, void* context8, Shape_141603c10* shape,
                         unsigned int key, ChildShape_141603c10* child, void** queryData);
};

struct Walker_141603c10
{
    void* dispatcher;                       // 0x00
    ChildListener_141603c10* listener;      // 0x08
    ChildShape_141603c10* childShape;       // 0x10
};

struct ChildData_141603c10
{
    __m128 unk00;
};

// The bounds of a child: lower and upper corner.
struct ChildBounds_141603c10
{
    ChildData_141603c10 lower;
    ChildData_141603c10 upper;
};

void hknpTriangleShape_setVertices(ChildShape_141603c10* child, ChildData_141603c10* data, ChildData_141603c10* out0,
                   ChildData_141603c10* out1);
void hknpCollisionQueryDispatcherBase_getClosestPoints(void* dispatcher, Walker_141603c10* walker, Query_141603c10* query, Context_141603c10* context,
                   const Filter_141603c10* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9);

void hknpClosestPointFuncs_externMeshVsShape(Walker_141603c10* walker, const Query_141603c10* query, const Context_141603c10* context,
                   const Filter_141603c10* filter, void* arg5, void* arg6, void* arg7, bool arg8, void* arg9)
{
    Shape_141603c10* shape = (Shape_141603c10*)query->shape;
    ChildCollection_141603c10* children = shape->children;
    for (int i = 0; i < children->GetCount(); ++i)
    {
        ChildData_141603c10 data;
        children->GetChild(i, &data);
        ChildShape_141603c10* child = walker->childShape;
        ChildBounds_141603c10 bounds;
        hknpTriangleShape_setVertices(child, &data, &bounds.lower, &bounds.upper);
        child->filterInfo = filter->filterInfo;

        Context_141603c10 childContext(*context);
        childContext.path.Append(i, shape->keyBits);

        Query_141603c10 childQuery = *query;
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
}   // namespace f4m_141603c10

// @f4 0x141603e40
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsShape   hknpcollisionquerydispatcher.inl:635
namespace f4m_141603e50 {
// stand-in: hkVector4 (Havok SIMD vector)
struct hkVector4 {
    hkVector4() {}
    hkVector4(const hkVector4& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

// stand-in: hkTransform (rotation columns, then the translation)
struct hkTransform {
    // sets this to the transform from the query space into the instance space (not bound yet)
    void hkTransformf_setMul(const hkTransform& a, const hkTransform& b);

    hkVector4 m_col[4];
};

// aTc = aTb * bTc
inline void SetMul(hkTransform& out, const hkTransform& aTb, const hkTransform& bTc)
{
    const __m128 c0 = aTb.m_col[0].m_quad;
    const __m128 c1 = aTb.m_col[1].m_quad;
    const __m128 c2 = aTb.m_col[2].m_quad;
    for (int i = 3; i >= 0; i--) {
        const hkVector4& b = bTc.m_col[i];
        const __m128 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_col[i].m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0, b0), _mm_mul_ps(c1, b1)), _mm_mul_ps(c2, b2));
    }
    out.m_col[3].m_quad = _mm_add_ps(out.m_col[3].m_quad, aTb.m_col[3].m_quad);
}

extern const hkVector4 DAT_143828480;   // (1, 1, 1, 1)
extern const hkVector4 DAT_143828680;   // the scale tolerance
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
    hkTransform m_transform;            // 00 (w of the first column holds flags)
    hkVector4 m_scale;                  // 40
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
        const uint8_t newSize = m_size + numBits;
        m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) | (m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size]);
        m_size += numBits;
    }

    uint32_t m_key;
    int m_size;
};

// stand-in: hkPadSpu<T> (a plain wrapper on PC)
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T v) : m_storage(v) {}
    operator T() const { return m_storage; }
    T operator->() const { return m_storage; }

private:
    T m_storage;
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
    hkPadSpu<const hkTransform*> m_shapeToWorld;  // 20
    hkPadSpu<const void*> m_shapeAabb;            // 28
    hkPadSpu<float> m_shapeConvexRadius;          // 30
    hkPadSpu<int> m_shapeIsScaled;                // 34
    hkPadSpu<int> m_shapeHasFlippedFaces;         // 38
    hkVector4 m_shapeScale;             // 40
    hkVector4 m_shapeScaleOffset;       // 50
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
        const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget,
        bool swapped, void* collector);
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;     // 00
    hknpShapeTagCodec* m_shapeTagCodec;             // 08
};

// src: reasoned name (Havok hknp: the shape query of a static compound shape, run against every instance in use)
void hknpClosestPointFuncs_compoundVsShape(hknpCollisionQueryContext* context, const QueryTarget& target, const hknpShapeQueryInfo& targetInfo,
    const void* query, const void* queryInfo, const void* queryFilterData, const hkTransform& queryToTarget, bool swapped,
    void* collector)
{
    const hknpStaticCompoundShape* shape = (const hknpStaticCompoundShape*)target.m_shape;
    for (hknpStaticCompoundShape::Iterator it(*shape); it.isValid(); it.next()) {
        const hknpShapeInstance& instance = shape->m_instances[it.getIndex()];

        hkTransform queryToInstance;
        queryToInstance.hkTransformf_setMul(queryToTarget, instance.m_transform);

        hkTransform instanceToWorld;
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
}   // namespace f4m_141603e50

// @f4 0x141604180
// `anonymous namespace'::hknpClosestPointFuncs::compoundVsCompound   hknpcollisionquerydispatcher.inl:694
namespace f4m_141604190 {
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
}   // namespace f4m_141604190

// @f4 0x141604dc0
// hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryBase::processLeaf   hknpexternmeshshapeutil.cpp:23
namespace f4m_141604dd0 {
// src: PC_PDB_2019 0x141604dd0
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS

extern const unsigned hknpShapeKeyPath_usedBitsMaskTable[];
extern const hkVector4f DAT_143828470, DAT_143828480, DAT_143828660, DAT_1438286b0;
extern const float DAT_142c4cfe0;

// Partial layouts from PC_PDB_2019. Virtual function names and enum values inferred.
class hkcdVertex : public hkVector4f {};
template<class T> struct hkRelArray {
    hkUint16 m_size, m_offset;
    __forceinline T* begin() { return reinterpret_cast<T*>(reinterpret_cast<char*>(this) + m_offset); }
    __forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
};

namespace hkcdGsk {
    enum GetClosestPointStatus { LAST_USABLE = 4 };
    struct GetClosestPointInput {
        hkTransformf m_aTb;
        unsigned m_handlePenetration;
        hkSimdFloat32 m_coreCollisionTolerance;
        float m_terminationGrowthRate;
    };
    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;
        hkVector4f m_normalInA, m_pointAinA;
    };
    struct Cache {
        unsigned char m_vertexIds[4], m_dimAb;
    };
    GetClosestPointStatus getClosestPoint(const hkcdVertex*, int, const hkcdVertex*, int,
        const GetClosestPointInput&, Cache* __restrict, GetClosestPointOutput&);
}

struct hknpShape : hkReferencedObject {
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    hkUint64 pad28;
};

struct __declspec(align(16)) hknpConvexShape : hknpShape {
    hkRelArray<hkcdVertex> m_vertices;
    hkUint8 pad34[12];
};

struct hknpConvexPolytopeShape : hknpConvexShape {
    hkRelArray<hkVector4f> m_planes;
    hkUint8 pad44[12];
};

struct hknpTriangleShape : hknpConvexPolytopeShape {
    __forceinline void setVertices(const hkcdVertex* v) {
        hkcdVertex* verts = m_vertices.begin();
        hkVector4f* planes = m_planes.begin();
        hkVector4f ab, ac, plane;
        ab.setSub(v[1], v[0]);
        ac.setSub(v[2], v[0]);
        plane.setCross(ab, ac);
        hkSimdFloat32 zero;
        zero.setZero();
        const hkSimdFloat32 inv = plane.lengthInverse<3>();
        plane.setW(zero - plane.dot<3>(v[0]));
        plane.mul(inv);
        verts[0] = v[0];
        verts[1] = v[1];
        verts[2] = v[2];
        verts[3] = v[0];
        verts[0].setInt24W(0);
        verts[1].setInt24W(1);
        verts[2].setInt24W(2);
        verts[3].setInt24W(0);
        planes[0] = plane;
        planes[1].setNeg<4>(plane);
        planes[2] = plane;
        planes[3] = plane;
    }
};

struct hknpExternMeshShapeGeometry {
    struct Methods {
        void* base[5];
        void (*getTriangle)(const hknpExternMeshShapeGeometry*, int, hkcdVertex*);
        hkUint16 (*getShapeTag)(const hknpExternMeshShapeGeometry*, int);
    }* methods;
    hkUint64 pad08;
};

struct hknpExternMeshShape : hknpShape {
    hkUint8 pad30[48];
    const hknpExternMeshShapeGeometry* m_geometry;
    void* m_boundingVolumeData;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, hknpBodyIdBaseDiscriminant> {
    __forceinline hknpBodyId() : hkHandle(0x7fffffff) {}
};

struct hknpBody {
    hkTransformf m_transform;
    hkUint8 pad40[32];
    hknpBodyId m_id;
    hkUint8 pad64[44];
};

struct hknpShapeKeyPath {
    unsigned int m_key;
    int m_size;

    __forceinline void reset() {
        m_key = 0xffffffff;
        m_size = 0;
    }

    __forceinline hknpShapeKeyPath() { reset(); }

    __forceinline unsigned int makeKey(unsigned int subKey, int numBits) const {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1) << (sizeof(unsigned int) * 8 - (unsigned int)size)) - 1;
        unsigned int maskedOldKey = m_key & hknpShapeKeyPath_usedBitsMaskTable[m_size];
        return maskedOldKey | shiftedSubkey;
    }

    __forceinline void appendSubKey(unsigned int subKey, int numBits) {
        const int size = m_size + numBits;
        m_key = makeKey(subKey, numBits);
        m_size = size;
    }
};

struct hknpShapeKeyMask;
struct hknpShapeQueryInfo {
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

    __forceinline void setFromInfo(const hknpShapeQueryInfo& other) {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = other.m_shapeKeyMask;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) { setFromInfo(*other); }
};

struct hknpQueryFilterData {
    hkUint16 m_materialId;
    unsigned m_collisionFilterInfo;
    hkUint64 m_userData;
    __forceinline hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
};

struct hknpShapeTagCodec {
    struct Methods {
        void* base[5];
        void (*decode)(const hknpShapeTagCodec*, hkUint16, int, const hknpBody*, const hknpShape*,
                       const hknpShape*, unsigned, const hknpShape*, hknpQueryFilterData*);
    }* methods;
    hkUint8 pad08[16];
};

struct hknpCollisionQueryContext {
    void* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
};

enum { CLOSEST_POINTS = 4 };
struct hknpCollisionFilter {
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape *m_rootShape, *m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    struct Methods {
        void* base[5];
        bool (*isCollisionEnabled)(const hknpCollisionFilter*, int, bool, const FilterInput&, const FilterInput&);
    }* methods;
};

struct hknpClosestPointsQuery {
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hkUint16 m_shapeMaterialId;
        unsigned m_shapeKey, m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
        __forceinline BodyInfo() : m_bodyId(), m_shapeMaterialId(0xffff), m_shapeKey(~0u),
                                  m_shapeCollisionFilterInfo(0), m_shapeUserData(0) {}
        __forceinline void set(const hknpShapeQueryInfo& info, const hknpQueryFilterData& filter) {
            m_bodyId = info.m_body ? info.m_body->m_id : hknpBodyId();
            m_shapeKey = info.m_shapeKeyPath.m_key;
            m_shapeMaterialId = filter.m_materialId;
            m_shapeCollisionFilterInfo = filter.m_collisionFilterInfo;
            m_shapeUserData = filter.m_userData;
        }
    };
    hkVector4f m_position, m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo, m_hitBodyInfo;
    unsigned int m_queryType;
    unsigned m_hitResult;
    __forceinline void setHit(const hkTransformf& world, const hkVector4f& position, const hkVector4f& normal) {
        m_position._setTransformedPos(world, position);
        m_normal._setRotatedDir(world.getRotation(), normal);
    }
    __forceinline hknpCollisionResult() : m_queryType(CLOSEST_POINTS), m_hitResult(0) {
        m_position.setZero();
        m_normal.setZero();
    }
};

struct hknpCollisionQueryCollector {
    struct Methods {
        void* base[3];
        void (*addHit)(hknpCollisionQueryCollector*, const hknpCollisionResult&);
    }* methods;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

static_assert(sizeof(hknpShapeQueryInfo) == 96 && sizeof(hknpCollisionFilter::FilterInput) == 56, "query");
static_assert(offsetof(hknpTriangleShape, m_planes) == 64 && offsetof(hknpTriangleShape, m_vertices) == 48, "triangle");
static_assert(sizeof(hknpTriangleShape) == 80 && sizeof(hknpExternMeshShape) == 112 && sizeof(hknpBody) == 144, "shape");
static_assert(sizeof(hkcdGsk::GetClosestPointInput) == 112 && sizeof(hkcdGsk::Cache) == 5, "GSK");
static_assert(sizeof(hknpCollisionResult) == 96 && sizeof(hknpClosestPointsQuery) == 56, "result");

namespace hknpExternMeshShapeInternals {

struct BaseQuery {
    const hknpExternMeshShape* m_targetShape;
};

struct GetClosestPointsToConvexQueryBase : BaseQuery {
    hknpCollisionQueryContext* m_queryContext;
    const hknpClosestPointsQuery* m_query;
    const hknpConvexShape* m_queryShape;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_targetShapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkTransformf m_queryToTarget;
    bool m_queryAndTargetSwapped;
    hknpCollisionQueryCollector* m_collector;
    bool m_isPoint;
    unsigned processLeaf(int leafShapeKey);
};

static_assert(sizeof(GetClosestPointsToConvexQueryBase) == 160, "base");

static __forceinline void scaleVertices(const hkcdVertex*& in, int count, const hknpShapeQueryInfo& info) {
    if (!info.m_shapeIsScaled) return;
    hkcdVertex* scaled = hkAllocateStack<hkcdVertex>(count);
    for (int i = 0; i < count; ++i) {
        const hkcdVertex& v = in[i];
        hkVector4f pos;
        pos.setMul(v, info.m_shapeScale);
        pos.add(info.m_shapeScaleOffset);
        // The original vertex ID is stored in W.
        scaled[i].setXYZ_W(pos, v);
    }
    in = scaled;
}

// Use a single reciprocal estimate, then clear lanes with a zero divisor.
static __forceinline void divideOrZero(hkSimdFloat32& out, const hkSimdFloat32& x, const hkSimdFloat32& y, const __m128& zero) {
    out.m_real = _mm_mul_ps(x.m_real, _mm_rcp_ps(y.m_real));
    const hkVector4fComparison zeroMask = hkVector4fComparison::convert(_mm_cmpeq_ps(y.m_real, zero));
    out.zeroIfTrue(zeroMask);
}

static __forceinline void divideOrZero(hkVector4f& out, const hkVector4f& x, const hkVector4f& y, const __m128& zero) {
    out.m_quad = _mm_mul_ps(x.m_quad, _mm_rcp_ps(y.m_quad));
    const hkVector4fComparison zeroMask = hkVector4fComparison::convert(_mm_cmpeq_ps(y.m_quad, zero));
    out.zeroIfTrue(zeroMask);
}

static __forceinline void closestOnTriangle(const hkVector4f& p, const hkcdVertex* v, hkVector4f& closest) {
    hkVector4f lo, hi;
    lo.setXYZ_W(DAT_143828470, DAT_1438286b0);
    hi.setXYZ_W(DAT_143828480, DAT_143828660);

    hkVector4f e0, e1, e2, d0, d1, d2;
    e0.setSub(v[1], v[0]);
    e1.setSub(v[2], v[1]);
    e2.setSub(v[0], v[2]);
    d0.setSub(p, v[0]);
    d1.setSub(p, v[1]);
    d2.setSub(p, v[2]);

    hkVector4f n, c0, c1, c2, side;
    n.setCross(e0, e1);
    c0.setCross(e0, d0);
    c1.setCross(e1, d1);
    c2.setCross(e2, d2);
    hkVector4fUtil::dot3_1vs3(n, c0, c1, c2, side);
    const __m128 zero = _mm_setzero_ps();
    if (side.greater(lo).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        // Project onto the face when the point lies inside all three edges.
        hkSimdFloat32 t;
        divideOrZero(t, n.dot<3>(d0), n.lengthSquared<3>(), zero);
        closest.setSubMul(p, n, t);
    } else {
        // Otherwise clamp the three edge projections and choose the closest.
        hkVector4f lengths, dots, ts;
        hkVector4fUtil::dot3_3vs3(e0, e0, e1, e1, e2, e2, lengths);
        hkVector4fUtil::dot3_3vs3(d0, e0, d1, e1, d2, e2, dots);
        divideOrZero(ts, dots, lengths, zero);
        ts.setClamped(ts, lo, hi);
        d0.subMul(e0, ts.getComponent<0>());
        d1.subMul(e1, ts.getComponent<1>());
        d2.subMul(e2, ts.getComponent<2>());
        hkVector4f best;
        best.setSelect(d0.lengthSquared<3>().less(d1.lengthSquared<3>()), d0, d1);
        best.setSelect(best.lengthSquared<3>().less(d2.lengthSquared<3>()), best, d2);
        closest.setSub(p, best);
    }
}

template<bool Point>
static __forceinline void getClosestPointsWithScale(
        const hkcdVertex* verts, int nVerts, const hkcdVertex* target, const hkTransformf& transform,
        const hknpShapeQueryInfo& queryInfo, const hknpShapeQueryInfo& targetInfo,
        const hknpQueryFilterData& queryFilter, const hknpQueryFilterData& targetFilter,
        hknpCollisionQueryCollector* collector) {
    const int count = Point ? 1 : nVerts;
    const int numTarget = Point ? 3 : 4;
    const hkcdVertex* query = verts;
    scaleVertices(query, count, queryInfo);
    scaleVertices(target, numTarget, targetInfo);

    // The mesh is shape A in the closest-point calculation.
    const float radA = targetInfo.m_shapeConvexRadius;
    const float radB = queryInfo.m_shapeConvexRadius;
    const hkSimdFloat32 radiusA = hkSimdFloat32::fromFloat(radA);
    const hkSimdFloat32 radiusB = hkSimdFloat32::fromFloat(radB);
    const hkSimdFloat32 radiusSum = radiusB + radiusA;
    hkSimdFloat32 distance = collector->m_earlyOutThreshold;
    hkVector4f position, normal;
    normal.setZero();
    position.setZero();

    bool found;
    if (!Point) {
        hkcdGsk::GetClosestPointInput input;
        input.m_handlePenetration = 1;
        input.m_terminationGrowthRate = DAT_142c4cfe0;
        input.m_coreCollisionTolerance = hkSimdFloat32::convert(DAT_143828660.m_quad);
        input.m_aTb = transform;
        hkcdGsk::Cache cache = {{0, 0, 0, 0}, 0x41};
        hkcdGsk::GetClosestPointOutput output;
        hkcdGsk::GetClosestPointStatus status = hkcdGsk::getClosestPoint(
            target, numTarget, query, count, input, &cache, output);
        hkSimdFloat32 d;
        d.setSub(output.m_distance, radiusSum);
        if (status <= hkcdGsk::LAST_USABLE && d.isLess(distance)) {
            position.setSubMul(output.m_pointAinA, output.m_normalInA, radiusA);
            normal.setNeg<4>(output.m_normalInA);
            found = true;
            distance = d;
        } else {
            found = false;
        }
    } else {
        hkVector4f p, closest, dir;
        p._setTransformedPos(transform, query[0]);
        closestOnTriangle(p, target, closest);
        dir.setSub(p, closest);
        hkSimdFloat32 d = dir.normalizeWithLength<3>() - radiusSum;
        if (d.isLess(distance)) {
            normal = dir;
            position.setAddMul(closest, dir, radiusA);
            distance = d;
            found = true;
        } else {
            found = false;
        }
    }

    if (targetInfo.m_shapeIsScaled != 0) hkDeallocateStack(const_cast<hkcdVertex*>(target), numTarget);
    if (queryInfo.m_shapeIsScaled) hkDeallocateStack(const_cast<hkcdVertex*>(query), count);

    if (found) {
        hknpCollisionResult result;
        result.m_fraction = distance.getReal();
        result.setHit(*targetInfo.m_shapeToWorld, position, normal);
        result.m_queryBodyInfo.set(queryInfo, queryFilter);
        result.m_hitBodyInfo.set(targetInfo, targetFilter);
        collector->methods->addHit(collector, result);
    }
}

unsigned GetClosestPointsToConvexQueryBase::processLeaf(int leafShapeKey) {
    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
    hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
    hknpShapeKeyPath leafPath = targetChildShapeInfo.m_shapeKeyPath;
    leafPath.appendSubKey(leafShapeKey, m_targetShape->m_numShapeKeyBits);
    targetChildShapeInfo.m_shapeKeyPath = leafPath;

    hkcdVertex vertices[4];
    const hknpExternMeshShapeGeometry* geometry = m_targetShape->m_geometry;
    geometry->methods->getTriangle(geometry, leafShapeKey, vertices);
    for (uint32_t i = 0; i < 3; ++i)
        vertices[i].setInt24W(i);
    vertices[3] = vertices[0];  // Pad the GSK input to four vertices.

    if (m_queryContext->m_shapeTagCodec) {
        geometry = m_targetShape->m_geometry;
        hkUint16 targetShapeTag = geometry->methods->getShapeTag(geometry, leafShapeKey);
        hknpTriangleShape* targetTriangleShape = m_queryContext->m_targetTriangle;
        targetTriangleShape->setVertices(vertices);
        targetTriangleShape->m_convexRadius = m_targetShape->m_convexRadius;
        m_targetShapeTagCodec->methods->decode(m_targetShapeTagCodec, targetShapeTag, CLOSEST_POINTS,
            m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, m_targetShape,
            leafPath.m_key, targetTriangleShape, &targetChildShapeFilterData);

        if (m_query->m_filter) {
            hknpCollisionFilter::FilterInput shapeFilterInputA;
            shapeFilterInputA.m_filterData.m_materialId = m_query->m_filterData.m_materialId;
            shapeFilterInputA.m_filterData.m_collisionFilterInfo = m_query->m_filterData.m_collisionFilterInfo;
            shapeFilterInputA.m_filterData.m_userData = m_query->m_filterData.m_userData;
            shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
            shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
            shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
            shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
            shapeFilterInputA.m_shape = m_queryShape;

            hknpCollisionFilter::FilterInput shapeFilterInputB;
            shapeFilterInputB.m_filterData.m_materialId = targetChildShapeFilterData.m_materialId;
            shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetChildShapeFilterData.m_collisionFilterInfo;
            shapeFilterInputB.m_filterData.m_userData = targetChildShapeFilterData.m_userData;
            shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
            shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
            shapeFilterInputB.m_parentShape = m_targetShape;
            shapeFilterInputB.m_shapeKey = leafPath.m_key;
            shapeFilterInputB.m_shape = targetTriangleShape;
            if (!m_query->m_filter->methods->isCollisionEnabled(
                    m_query->m_filter, CLOSEST_POINTS,
                    !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB)) {
                return 1;
            }
        }
    }

    if (m_isPoint) {
        getClosestPointsWithScale<true>(
            m_queryShape->m_vertices.begin(), 1, vertices, m_queryToTarget,
            hknpShapeQueryInfo(m_queryShapeInfo), targetChildShapeInfo,
            m_query->m_filterData, targetChildShapeFilterData, m_collector);
    } else {
        getClosestPointsWithScale<false>(
            m_queryShape->m_vertices.begin(), m_queryShape->m_vertices.m_size, vertices, m_queryToTarget,
            hknpShapeQueryInfo(m_queryShapeInfo), targetChildShapeInfo,
            m_query->m_filterData, targetChildShapeFilterData, m_collector);
    }
    return 1;
}
}  // namespace hknpExternMeshShapeInternals
}   // namespace f4m_141604dd0

// @f4 0x141605d60
// hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processLeaf   hknpexternmeshshapeutil.cpp:97
namespace f4m_141605d70 {
namespace hknpExternMeshShapeInternals
{
    struct hkSimdFloat32
    {
        __m128 m_real;
    };

    struct GetClosestPointsToConvexQueryBase
    {
        virtual ~GetClosestPointsToConvexQueryBase();
        unsigned int processLeaf(int leafData);
    };

    namespace GetClosestPointsToConvexQueryUnscaled
    {
        struct QueryVec
        {
            __m128 f00;
            __m128 v10;
        };

        struct QueryNode
        {
            unsigned char pad00[0x88];
            QueryVec* field88;
        };

        struct Query : GetClosestPointsToConvexQueryBase
        {
            unsigned int processLeaf(int leafData, hkSimdFloat32& distanceSquaredOut);
        };
    }
}

extern "C" __m128 DAT_143828470;

// src: PC_PDB_2019 0x141605d70
unsigned int hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::Query::processLeaf(int leafData, hkSimdFloat32& distanceSquaredOut)
{
    unsigned int result = GetClosestPointsToConvexQueryBase::processLeaf(leafData);
    QueryVec* node = ((QueryNode*)this)->field88;
    __m128 value = _mm_max_ps(DAT_143828470, node->v10);
    distanceSquaredOut.m_real = _mm_mul_ps(value, value);
    return result;
}
}   // namespace f4m_141605d70

// @f4 0x141605ee0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled,hkcdStaticTree::DefaultTreeStorage6>::call<hkcdStaticTree::Tre   hkcdtreequeriesinternals.inl:123
namespace f4m_141605ef0 {
class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

class hkTransformf {
public:
    hkVector4f m_rotation[3];
    hkVector4f m_translation;
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf& arTransform, const hkAabb& arAabbIn, hkAabb& arAabbOut);
}

extern const __m128 DAT_143828470;   // zero
extern const __m128 DAT_143828570;   // 0.5

struct QueryCollector {
    uint64_t unk00;
    uint64_t unk08;
    hkSimdFloat32 m_earlyOutDistance;   // 10
};

namespace hknpExternMeshShapeInternals {
struct GetClosestPointsToConvexQueryScaled {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    QueryCollector* m_collector;   // 88
    uint64_t unk90;
    uint64_t unk98;
    hkTransformf m_targetToWorldWithScale;   // a0
    hkAabb m_queryAabb;                      // e0
    int m_selectResult;                      // 100
};
}
using hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled;

namespace hkcdStaticTree {
struct Codec3Axis6;
struct DefaultTreeStorage6;
struct DynamicStorage6;
template <class Storage>
class Tree {
public:
    struct Slot {
        hkAabb m_aabb;       // 00
        uint64_t unk20;
        uint64_t unk28;
    };
    struct NodeContext : public Slot {
        const Codec3Axis6* m_node;   // 30
        uint64_t unk38;
    };
};
}
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class Stack, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    enum IfProcessChildrenResult { PROCESS_NONE = 0, PROCESS_FIRST = 1, PROCESS_SECOND = 2 };
    template <class Query, class Storage>
    struct IfProcessChildren {
        template <class Context>
        static IfProcessChildrenResult call(Query& q, const Context* c);
    };
};

__forceinline __m128 HorizontalAdd3(__m128 v) {
    return _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(v, v, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(v, v, _MM_SHUFFLE(0, 0, 0, 0))), _mm_shuffle_ps(v, v, _MM_SHUFFLE(2, 2, 2, 2)));
}

__forceinline bool ProcessChild(GetClosestPointsToConvexQueryScaled& q, const NodeContext& c) {
    __m128 maxDistance = _mm_max_ps(DAT_143828470, q.m_collector->m_earlyOutDistance.m_real);
    hkAabb aabb;
    hkAabbUtil::calcAabb(q.m_targetToWorldWithScale, c.m_aabb, aabb);
    __m128 center = _mm_mul_ps(_mm_add_ps(q.m_queryAabb.m_min.m_quad, q.m_queryAabb.m_max.m_quad), DAT_143828570);
    __m128 halfExtents = _mm_mul_ps(_mm_sub_ps(q.m_queryAabb.m_max.m_quad, q.m_queryAabb.m_min.m_quad), DAT_143828570);
    __m128 lo = _mm_sub_ps(aabb.m_min.m_quad, halfExtents);
    __m128 hi = _mm_add_ps(aabb.m_max.m_quad, halfExtents);
    __m128 clamped = _mm_min_ps(hi, _mm_max_ps(lo, center));
    __m128 diff = _mm_sub_ps(center, clamped);
    __m128 distanceSquared = HorizontalAdd3(_mm_mul_ps(diff, diff));
    return _mm_ucomile_ss(distanceSquared, _mm_mul_ps(maxDistance, maxDistance)) != 0;
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> DynamicTreeQueries;

// src: PC_PDB_2019 0x141605ef0
template <>
template <>
template <>
DynamicTreeQueries::IfProcessChildrenResult DynamicTreeQueries::IfProcessChildren<GetClosestPointsToConvexQueryScaled, hkcdStaticTree::DefaultTreeStorage6>::call<NodeContext>(GetClosestPointsToConvexQueryScaled& q, const NodeContext* c) {
    int result = (ProcessChild(q, c[0]) ? 1 : 0) | (ProcessChild(q, c[1]) ? 2 : 0);
    return static_cast<IfProcessChildrenResult>(result);
}
}   // namespace f4m_141605ef0

// @f4 0x1416060c0
// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::IfProcessChildren<hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled,hkcdStaticTree::DefaultTreeStorage6>::Default::call<hkcdStatic   hkcdtreequeriesinternals.inl:132
namespace f4m_1416060d0 {
// src: PC_PDB_2019 0x1416060d0

extern "C" const __m128 DAT_143828470;
extern "C" const __m128 DAT_143828570;

class hkTransformf {
public:
    __m128 m_rot[3];
    __m128 m_translation;
};

class hkAabb {
public:
    __m128 m_min;
    __m128 m_max;
};

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

struct QueryCollector_1416060d0 {
    uint8_t unk00[0x10];
    __m128 m_maxDistance;
};

struct SectionNodeContext_1416060d0 {
    hkAabb m_aabb0;
    uint8_t unk20[0x20];
    hkAabb m_aabb1;
};

struct GetClosestPointsQuery_1416060d0 {
    uint8_t unk00[0x88];
    QueryCollector_1416060d0* m_collector;
    uint8_t unk90[0x10];
    hkTransformf m_transform;
    hkAabb m_queryAabb;

    static __forceinline __m128 aabbDistSqVec(const hkAabb& aabb, const hkAabb& queryAabb) {
        __m128 center = _mm_mul_ps(_mm_add_ps(queryAabb.m_min, queryAabb.m_max), DAT_143828570);
        __m128 halfExt = _mm_mul_ps(_mm_sub_ps(queryAabb.m_max, queryAabb.m_min), DAT_143828570);
        __m128 expMin = _mm_sub_ps(aabb.m_min, halfExt);
        __m128 expMax = _mm_add_ps(aabb.m_max, halfExt);
        __m128 clamped = _mm_min_ps(expMax, _mm_max_ps(expMin, center));
        __m128 diff = _mm_sub_ps(center, clamped);
        return _mm_mul_ps(diff, diff);
    }

    static __forceinline __m128 sum3(__m128 v) {
        __m128 y = _mm_shuffle_ps(v, v, 0x55);
        __m128 x = _mm_shuffle_ps(v, v, 0x00);
        __m128 z = _mm_shuffle_ps(v, v, 0xaa);
        return _mm_add_ps(_mm_add_ps(y, x), z);
    }

    static __forceinline bool testChild(const hkTransformf& tr, const hkAabb& qAabb, const QueryCollector_1416060d0* col, const hkAabb& childAabb) {
        __m128 maxD = _mm_max_ps(DAT_143828470, col->m_maxDistance);
        hkAabb worldAabb;
        hkAabbUtil::calcAabb(tr, childAabb, worldAabb);
        __m128 d = aabbDistSqVec(worldAabb, qAabb);
        return _mm_ucomile_ss(sum3(d), _mm_mul_ps(maxD, maxD)) != 0;
    }

    uint32_t call_1416060d0(const SectionNodeContext_1416060d0* ctx) const;
};
uint32_t GetClosestPointsQuery_1416060d0::call_1416060d0(const SectionNodeContext_1416060d0* ctx) const {
    return (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb0) ? 1U : 0U) | (testChild(m_transform, m_queryAabb, m_collector, ctx->m_aabb1) ? 2U : 0U);
}
}   // namespace f4m_1416060d0

// @f4 0x141606b00
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::compoundVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_141606b10 {
struct hkVector4_141606b10
{
    __m128 m_quad;
};

struct hkTransform_141606b10
{
    hkVector4_141606b10 m_col0;
    hkVector4_141606b10 m_col1;
    hkVector4_141606b10 m_col2;
    hkVector4_141606b10 m_translation;
};

struct QueryFilterData_141606b10
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_141606b10 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_141606b10 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_141606b10 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_141606b10* queryFilterData, void* targetShape, hkTransform_141606b10* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_141606b10* targetFilterData, void* queryInfo, const hkTransform_141606b10* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_141606b10 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_141606b10

// @f4 0x141606e60
// hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled::processNode<hkcdStaticTree::DefaultTreeStorage6,hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>   hknpexternmeshshapeutil.cpp:144
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141606e70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdStaticTree { class DefaultTreeStorage6; }
namespace hkcdStaticTree {
    
    class DynamicStorage6;
    struct Codec3Axis6;
    template<class Storage> class Tree {
    public:
        struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
        struct NodeContext : Slot { const Codec3Axis6* m_node; };
    };
}
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpExternMeshShapeInternals {
    struct GetClosestPointsToConvexQueryBase {
        // The bytes preceding m_collector belong to the base query.
        unsigned char queryFields[136];
        hknpCollisionQueryCollector* m_collector;
        unsigned char remainingBaseFields[16];
    };
    struct GetClosestPointsToConvexQueryScaled : GetClosestPointsToConvexQueryBase {
        template<class Tree, class Node> unsigned int processNode(const Node& node) const;
        hkTransformf m_targetToWorldWithScale;
        hkAabb m_queryAabb;
        int m_selectResult;
    };
};
namespace hkAabbUtil {
    void calcAabb(const hkTransformf& transform, const hkAabb& bounds, hkAabb& result);
}

// Compare the closest possible distance between the two bounds to the collector threshold.
// src: PC_PDB_2019 0x141606e70
template<> unsigned int hknpExternMeshShapeInternals::GetClosestPointsToConvexQueryScaled::processNode<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& node) const
{
    hkSimdFloat32 threshold;
    threshold.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
    hkAabb targetAabbWS;
    hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWS);
    hkVector4f center, halfExtent;
    m_queryAabb.getCenter(center);
    m_queryAabb.getHalfExtents(halfExtent);
    hkVector4f lower, upper;
    lower.setSub(targetAabbWS.m_min, halfExtent);
    upper.setAdd(targetAabbWS.m_max, halfExtent);
    hkVector4f closest;
    closest.setMax(lower, center);
    closest.setMin(upper, closest);
    hkVector4f delta;
    delta.setSub(center, closest);
    const hkSimdFloat32 squaredDistance = delta.lengthSquared<3>();
    return squaredDistance.isLessEqual(threshold * threshold);
}
}   // namespace f4m_141606e70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
