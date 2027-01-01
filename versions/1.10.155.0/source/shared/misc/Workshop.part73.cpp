#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x14022f080
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::convexVsStaticCompound>   hknpcollisionquerydispatcher.inl:426
namespace f4m_14022f090 {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}

struct hkVector4f // src: RTTI
{
    __m128 m_quad;
};

struct hkSimdFloat32 // src: RTTI
{
    __m128 m_real;

    void operator=( const hkSimdFloat32& other )
    {
        m_real = other.m_real;
    }
};

struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 DAT_143828670;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo // src: reasoned
{
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=( const hknpShapeKeyInfo& rhs )
    {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo // src: reasoned
{
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = DAT_143828670;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpStaticCompoundShape_getClosestPointsImpl(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf bTa;
    bTa.setInverse( *aTb );

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    hknpStaticCompoundShape_getClosestPointsImpl(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace f4m_14022f090

// @f4 0x14022f200
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::externMeshVsShape>   hknpcollisionquerydispatcher.inl:426
namespace f4m_14022f210 {
namespace hkAlgorithm {
template <typename T>
inline void swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
}

// Havok math and collision query types (hkTransformf, hknpCollisionQueryCollector,
// hknpFlippedGetClosestPointsQueryCollector)  // src: RTTI
struct hkVector4f {
    __m128 m_quad;
};

struct hkSimdFloat32 {
    __m128 m_real;

    void operator=(const hkSimdFloat32& other) {
        m_real = other.m_real;
    }
};

struct hkRotationf {
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse(const hkTransformf& t) {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps(col0, col1);
        __m128 hi = _mm_unpackhi_ps(col0, col1);

        __m128 invCol2 = _mm_shuffle_ps(hi, col2, _MM_SHUFFLE(3, 2, 1, 0));
        __m128 invCol0 = _mm_movelh_ps(lo, col2);
        __m128 invCol1 = _mm_shuffle_ps(_mm_movehl_ps(invCol0, lo), col2, _MM_SHUFFLE(3, 1, 1, 0));

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
        __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, _MM_SHUFFLE(0, 0, 0, 0)));
        __m128 negT = _mm_xor_ps(t.m_translation.m_quad, signMask);

        __m128 xxxx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 yyyy = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 zzzz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));

        __m128 rx = _mm_mul_ps(invCol0, xxxx);
        __m128 ry = _mm_mul_ps(invCol1, yyyy);
        __m128 rz = _mm_mul_ps(invCol2, zzzz);
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(rx, ry), rz);
    }
};

extern "C" hkSimdFloat32 DAT_143828670;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo {
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=(const hknpShapeKeyInfo& rhs) {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo {
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector {
public:
    hknpCollisionQueryCollector() {
        m_numHits = 0;
        m_earlyOut = DAT_143828670;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    explicit hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child) {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpClosestPointFuncs_externMeshVsShape(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector);

// hknpCollisionQueryContext::getClosestPointsFlipped  // src: reasoned
struct hknpCollisionQueryContext {
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_2(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector);
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_2(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector) {
    hkTransformf bTa;
    bTa.setInverse(*aTb);

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hkAlgorithm::swap(targetDataA, targetDataB);

    hknpClosestPointFuncs_externMeshVsShape(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector);

    hkAlgorithm::swap(targetDataA, targetDataB);
}
}   // namespace f4m_14022f210

// @f4 0x14022f380
// `anonymous namespace'::hknpClosestPointFuncs::getClosestPointsFlipped<&`anonymous namespace'::hknpClosestPointFuncs::heightFieldVsCompressedMesh>   hknpcollisionquerydispatcher.inl:426
namespace f4m_14022f390 {
namespace hkAlgorithm
{
template <typename T>
inline void swap( T& a, T& b )
{
    T tmp = a;
    a = b;
    b = tmp;
}
}

struct hkVector4f // src: RTTI
{
    __m128 m_quad;
};

struct hkSimdFloat32 // src: RTTI
{
    __m128 m_real;

    void operator=( const hkSimdFloat32& other )
    {
        m_real = other.m_real;
    }
};

struct hkRotationf // src: RTTI
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

struct hkTransformf // src: RTTI
{
    hkRotationf m_rotation;
    hkVector4f m_translation;

    void setInverse( const hkTransformf& t )
    {
        __m128 col0 = t.m_rotation.m_col0.m_quad;
        __m128 col1 = t.m_rotation.m_col1.m_quad;
        __m128 col2 = t.m_rotation.m_col2.m_quad;

        __m128 lo = _mm_unpacklo_ps( col0, col1 );
        __m128 hi = _mm_unpackhi_ps( col0, col1 );

        __m128 invCol2 = _mm_shuffle_ps( hi, col2, _MM_SHUFFLE( 3, 2, 1, 0 ) );
        __m128 invCol0 = _mm_movelh_ps( lo, col2 );
        __m128 invCol1 = _mm_shuffle_ps( _mm_movehl_ps( invCol0, lo ), col2, _MM_SHUFFLE( 3, 1, 1, 0 ) );

        m_rotation.m_col2.m_quad = invCol2;
        m_rotation.m_col0.m_quad = invCol0;
        m_rotation.m_col1.m_quad = invCol1;

        __m128i signBit = _mm_insert_epi16( _mm_setzero_si128(), 0x8000, 1 );
        __m128 signMask = _mm_castsi128_ps( _mm_shuffle_epi32( signBit, _MM_SHUFFLE( 0, 0, 0, 0 ) ) );
        __m128 negT = _mm_xor_ps( t.m_translation.m_quad, signMask );

        __m128 xxxx = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 0, 0, 0, 0 ) );
        __m128 yyyy = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 1, 1, 1, 1 ) );
        __m128 zzzz = _mm_shuffle_ps( negT, negT, _MM_SHUFFLE( 2, 2, 2, 2 ) );

        __m128 rx = _mm_mul_ps( invCol0, xxxx );
        __m128 ry = _mm_mul_ps( invCol1, yyyy );
        __m128 rz = _mm_mul_ps( invCol2, zzzz );
        m_translation.m_quad = _mm_add_ps( _mm_add_ps( rx, ry ), rz );
    }
};

extern "C" hkSimdFloat32 DAT_143828670;

struct hknpShape;
struct hknpShapeQueryInfo;
struct hknpCollisionQueryContext;

struct hknpShapeKeyInfo // src: reasoned
{
    uint16_t shapeKeyMask;
    uint32_t shapeKey;
    uint64_t filterData;

    hknpShapeKeyInfo& operator=( const hknpShapeKeyInfo& rhs )
    {
        shapeKeyMask = rhs.shapeKeyMask;
        shapeKey = rhs.shapeKey;
        filterData = rhs.filterData;
        return *this;
    }
};

struct hknpQueryTargetInfo // src: reasoned
{
    uint64_t bodyOrFilter;
    hknpShapeKeyInfo keyInfo;
    uint64_t userData;
    const hknpShape* shape;
    uint64_t transformPtr;
    uint64_t extraData;
};

class hknpCollisionQueryCollector // src: RTTI
{
public:
    hknpCollisionQueryCollector()
    {
        m_numHits = 0;
        m_earlyOut = DAT_143828670;
    }

    virtual void addHit() {}

    int32_t m_numHits;
    hkSimdFloat32 m_earlyOut;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector // src: RTTI
{
public:
    explicit hknpFlippedGetClosestPointsQueryCollector( hknpCollisionQueryCollector* child )
        : m_childCollector( child )
    {
        m_numHits = m_childCollector->m_numHits;
        m_earlyOut = m_childCollector->m_earlyOut;
    }

    hknpCollisionQueryCollector* m_childCollector;
};

extern "C" void hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(
    hknpCollisionQueryContext* context,
    const hknpQueryTargetInfo* targetInfo,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector );

struct hknpCollisionQueryContext // src: reasoned
{
    uint64_t headerWord00;
    uint64_t headerWord08;
    void* targetDataA;
    void* targetDataB;

    void hknpClosestPointFuncs_getClosestPointsFlipped_3(
        const hknpQueryTargetInfo* targetInfoA,
        const hknpShapeQueryInfo* queryInfoA,
        const hknpShape* shapeB,
        const hknpShapeKeyInfo* keyInfoB,
        const hknpShapeQueryInfo* queryInfoB,
        const hkTransformf* aTb,
        bool flipped,
        hknpCollisionQueryCollector* collector );
};

void hknpCollisionQueryContext::hknpClosestPointFuncs_getClosestPointsFlipped_3(
    const hknpQueryTargetInfo* targetInfoA,
    const hknpShapeQueryInfo* queryInfoA,
    const hknpShape* shapeB,
    const hknpShapeKeyInfo* keyInfoB,
    const hknpShapeQueryInfo* queryInfoB,
    const hkTransformf* aTb,
    bool flipped,
    hknpCollisionQueryCollector* collector )
{
    hkTransformf bTa;
    bTa.setInverse( *aTb );

    hknpQueryTargetInfo targetInfoB = *targetInfoA;
    targetInfoB.shape = shapeB;
    targetInfoB.keyInfo = *keyInfoB;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector( collector );

    hkAlgorithm::swap( targetDataA, targetDataB );

    hknpCompressedMeshShapeUtil_getClosestPointsToHeightfield(
        this,
        &targetInfoB,
        queryInfoB,
        targetInfoA->shape,
        &targetInfoA->keyInfo,
        queryInfoA,
        &bTa,
        !flipped,
        &flippedCollector );

    hkAlgorithm::swap( targetDataA, targetDataB );
}
}   // namespace f4m_14022f390
