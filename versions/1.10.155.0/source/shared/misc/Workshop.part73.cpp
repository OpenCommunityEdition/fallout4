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

// @f4 0x14022f690
// hkAllocateStack<hknpShapeInstance>   hkmemoryrouter.h:372
namespace f4m_14022f6a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadBlockAllocator
{
    void* owner;
    void* backingAllocator;
    int smallAllocationLimit;
    unsigned int flags;
    char* top;
    char* end;
};

extern void* hkLifoAllocator_allocateFromNewSlab(ThreadBlockAllocator* allocator, int bytes);

// src: reasoned name; allocates 128-byte blocks from thread-local scratch storage.
void* AllocateThreadScratchBlocks(int blockCount)
{
    ThreadBlockAllocator* allocator = static_cast<ThreadBlockAllocator*>(
        TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int bytes = (blockCount * 128 + 127) & ~127;
    char* memory = allocator->top;
    char* next = memory + bytes;
    if (bytes <= allocator->smallAllocationLimit && next <= allocator->end) {
        allocator->top = next;
        return memory;
    }
    return hkLifoAllocator_allocateFromNewSlab(allocator, bytes);
}
}   // namespace f4m_14022f6a0

// @f4 0x14022f6e0
// hkAllocateStack<hkAabb>   hkmemoryrouter.h:372
namespace f4m_14022f6f0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem32 {
    uint64_t d[4];
};

Elem32* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem32)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem32*)cur;
    }
    return (Elem32*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_14022f6f0

// @f4 0x14022f730
// hkDeallocateStack<hknpShapeInstance>   hkmemoryrouter.h:385
namespace f4m_14022f740 {
struct hkLifoAllocator_14022f740
{
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned int dwTlsIndex);

void hkLifoAllocator_slowBlockFree(hkLifoAllocator_14022f740* allocator, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int count)
{
    int numBytes = count * 128;
    int rounded = (numBytes + 127) & ~127;
    hkLifoAllocator_14022f740* alloc = (hkLifoAllocator_14022f740*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int size = (rounded + 15) & 0xfffffff0;
    if (rounded > alloc->m_slabSize || (char*)ptr + size != (char*)alloc->m_cur || alloc->m_firstNonLifoEnd == ptr)
        hkLifoAllocator_slowBlockFree(alloc, ptr, size);
    else
        alloc->m_cur = ptr;
}
}   // namespace f4m_14022f740

// @f4 0x14022f7a0
// hkDeallocateStack<hkAabb>   hkmemoryrouter.h:385
namespace f4m_14022f7b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// class key unknown (no RTTI)
class hkAabb {
    uint8_t data[32];  // src: reasoned (the size the code uses)
};

// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<hkAabb>(hkAabb* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(hkAabb)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace f4m_14022f7b0
