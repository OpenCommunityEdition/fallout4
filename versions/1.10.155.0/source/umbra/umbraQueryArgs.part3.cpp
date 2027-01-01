#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1428fe4c0
// ??0DepthBuffer@Umbra@@QEAA@PEAVQueryContext@1@@Z
namespace f4m_1428fe4d0 {
// src: reasoned names (neither class is named by RTTI or strings). WriteBackListOwner1428fe4d0 is the
// constructor counterpart to WriteBackListOwner1428fea30 (destructor at 0x1428fea30) in the Umbra region:
// it initializes the owner pointer, count, load factor, and two 0x18-byte write-back entries at +0x18
// (element constructor 0x1428fe4b0, element destructor 0x1428fea10), then clears the first entry's link.

namespace DepthBuffer_CachedBlockRow_ctor {
struct Base
{
    void* unk00;          // +0x00
    void* entry;          // +0x08: target record whose dword at +0x04 is restored on destruction
    uint32_t savedValue;  // +0x10
    uint32_t unk14;       // +0x14
    Base();
};
} // namespace DepthBuffer_CachedBlockRow_ctor

namespace DepthBuffer_CachedBlockRow_dtor {
struct Entry : public DepthBuffer_CachedBlockRow_ctor::Base
{
    using DepthBuffer_CachedBlockRow_ctor::Base::Base;
    ~Entry();
};
} // namespace DepthBuffer_CachedBlockRow_dtor

typedef DepthBuffer_CachedBlockRow_dtor::Entry WriteBackEntry1428fe4d0;
typedef void (*WriteBackEntryOp1428fe4d0)(WriteBackEntry1428fe4d0*);
extern void DepthBuffer_CachedBlockRow_ctor_2(WriteBackEntry1428fe4d0*);
extern void DepthBuffer_CachedBlockRow_dtor_2(WriteBackEntry1428fe4d0*);
extern void eh_vector_constructor_iterator(WriteBackEntry1428fe4d0*, size_t, int, WriteBackEntryOp1428fe4d0, WriteBackEntryOp1428fe4d0);

struct WriteBackListOwner1428fe4d0
{
    void* owner;                        // +0x00
    uint64_t count;                     // +0x08
    float loadFactor;                   // +0x10
    WriteBackEntry1428fe4d0 entries[2];  // +0x18

    WriteBackListOwner1428fe4d0(void* initialOwner);
    inline void ClearPendingEntry(WriteBackEntry1428fe4d0* entry);
};

// Q14: ClearPendingEntry is defined inline below the constructor so the front-end lays out the exception
// frame and unwind state for `entries` before the optimizer inlines and folds away the null branch,
// matching the original's EH state store, post-call nop, and omitted `this` home store.
WriteBackListOwner1428fe4d0::WriteBackListOwner1428fe4d0(void* initialOwner)
    : owner(initialOwner)
    , count(0)
    , loadFactor(1.0f)
{
    entries[0].unk00 = 0;
    ClearPendingEntry(0);
}

inline void WriteBackListOwner1428fe4d0::ClearPendingEntry(WriteBackEntry1428fe4d0* entry)
{
    if (entry)
        DepthBuffer_CachedBlockRow_dtor_2(entry);
}
}   // namespace f4m_1428fe4d0

// @f4 0x1428fea20
// ??1DepthBuffer@Umbra@@QEAA@XZ
namespace f4m_1428fea30 {
// src: reasoned names: neither class is named by RTTI or by a string, so both are stand-ins. The owner holds a
// two-entry array (0x18 bytes each) whose element destructor at 0x1428fea10 undoes a registered write-back. That
// destructor has no name of its own, so its stand-in type carries the function's placeholder name: the eh vector
// destructor iterator is handed the element's destructor and so binds to that address.
struct WriteBack_FUN_1428fea10
{
    void* unk00;                 // +0x00
    void* entry;                 // +0x08: the record whose value at +0x04 is restored
    uint32_t savedValue;         // +0x10
    uint32_t unk14;
    ~WriteBack_FUN_1428fea10();  // 0x1428fea10: if (entry) entry->[0x04] = savedValue
};

// A list entry taken out and held for the scope: destroyed when the scope ends, if one was taken.
struct HeldEntry1428fea30
{
    WriteBack_FUN_1428fea10* entry;
    inline ~HeldEntry1428fea30();
};

// Owner of the two-entry write-back list.
struct WriteBackListOwner1428fea30
{
    void* unk00;
    void* unk08;
    void* unk10;
    WriteBack_FUN_1428fea10 entries[2];   // +0x18
    ~WriteBackListOwner1428fea30();
};

// Destroys the list through the eh vector destructor iterator (two elements of 0x18 bytes).
// Q14: the scope object is what leaves the compiled destructor its exception frame (the state variable and an
// unwind entry for the list) while no other code remains: the scope object's destructor is defined below, so the
// frame is laid out first and its call then folds away, as in the original.
WriteBackListOwner1428fea30::~WriteBackListOwner1428fea30()
{
    HeldEntry1428fea30 held;
    held.entry = 0;
}

HeldEntry1428fea30::~HeldEntry1428fea30()
{
    if (entry)
        entry->~WriteBack_FUN_1428fea10();
}
}   // namespace f4m_1428fea30

// @f4 0x1428fea50
// ??1VisibilityResult@Umbra@@QEAA@XZ
namespace f4m_1428fea60 {
// src: Umbra stack buffer reset; reconstructed from disassembly.

namespace Umbra {
class StackAlloc {
public:
    void deallocate(void* ptr);
};
}

struct UmbraAlloc {
    char pad0[8];
    Umbra::StackAlloc m_stack;
    char pad1[0x28];
    int m_flags;
};

struct UmbraBuffer {
    char pad0[8];
    int m_size;
    int m_capacity;
};

struct VisibilityState {
    UmbraAlloc* m_alloc;
    UmbraBuffer* m_earlier0;
    UmbraBuffer* m_earlier1;
    void* m_buf0;
    void* m_pad20;
    void* m_buf1;
    void* m_buf2;
    char pad38[0x30];
    void* m_scratch;
};

void Umbra_VisibilityResult_dtor(VisibilityState* state)
{
    if (state->m_scratch) {
        memcpy(state->m_scratch, state->m_buf2, 0x5a0);
        if (state->m_buf2) {
            state->m_alloc->m_stack.deallocate(state->m_buf2);
        }
    }
    if (state->m_buf1) {
        state->m_alloc->m_stack.deallocate((char*)state->m_buf1 - 0x10);
    }
    if (state->m_buf0) {
        state->m_alloc->m_stack.deallocate((char*)state->m_buf0 - 0x10);
    }
    if (state->m_earlier0 && state->m_earlier0->m_capacity > state->m_earlier0->m_size) {
        state->m_alloc->m_flags = 2;
    }
    if (state->m_earlier1 && state->m_earlier1->m_capacity > state->m_earlier1->m_size) {
        state->m_alloc->m_flags = 2;
    }
}
}   // namespace f4m_1428fea60

// @f4 0x1428fec40
// ?bitmaskTestAll16@?$BlockSpan@$00@DepthBuffer@Umbra@@QEBA?AT__m128@@T4@T__m128i@@@Z
namespace f4m_1428fec50 {
// The lane bit of each of the four lanes of a block row.
extern const __m128i DAT_1430a0e50;

// A four-lane vector.
struct Vector4
{
    __m128 m_kValue;
    Vector4() {}
    Vector4(__m128 v) : m_kValue(v) {}
};

// A four-lane integer vector.
struct Vector4i
{
    __m128i m_kValue;
    Vector4i() {}
    Vector4i(__m128i v) : m_kValue(v) {}
};

// One span of four row vectors of the depth buffer.
struct BlockSpanRows
{
    const Vector4* m_pRows;  // 0x00

    Vector4 DepthBuffer_BlockSpan_bitmaskTestAll16(const Vector4& arThreshold, const Vector4i& arMask) const;
};

// The lanes of the four rows that lie below the threshold and whose lane bit the mask holds:
// for each row r, the lanes where ((laneBits << 4r) & mask) == 0 keep (rows[r] < threshold), the others are 0.
Vector4 BlockSpanRows::DepthBuffer_BlockSpan_bitmaskTestAll16(const Vector4& arThreshold, const Vector4i& arMask) const
{
    const __m128i kMask = arMask.m_kValue;
    const Vector4 kThr = arThreshold;
    const __m128i kLaneBits = DAT_1430a0e50;
    const __m128i kZero = _mm_setzero_si128();
    Vector4 kResult;

    kResult.m_kValue = _mm_or_ps(
        _mm_or_ps(
            _mm_or_ps(
                _mm_andnot_ps(
                    _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 4), kMask), kZero)),
                    _mm_cmplt_ps(m_pRows[1].m_kValue, kThr.m_kValue)),
                _mm_andnot_ps(
                    _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 0), kMask), kZero)),
                    _mm_cmplt_ps(m_pRows[0].m_kValue, kThr.m_kValue))),
            _mm_andnot_ps(
                _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 8), kMask), kZero)),
                _mm_cmplt_ps(m_pRows[2].m_kValue, kThr.m_kValue))),
        _mm_andnot_ps(
            _mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(kLaneBits, 12), kMask), kZero)),
            _mm_cmplt_ps(m_pRows[3].m_kValue, kThr.m_kValue)));

    return kResult;
}
}   // namespace f4m_1428fec50

// @f4 0x1428fecf0
// ?bitmaskTestAny16@?$BlockSpan@$00@DepthBuffer@Umbra@@QEBA?AT__m128@@T4@T__m128i@@@Z
namespace f4m_1428fed00 {
struct UmbraBool4
{
    __m128 m_mask;
};

struct UmbraBlockSpan
{
    const float *m_depth;              // +0x00
    UmbraBool4 DepthBuffer_BlockSpan_bitmaskTestAny16(const __m128& depth, const __m128i& masks) const;
};

extern const __m128i DAT_1430a0e50;

// src: PC_PDB_2019 0x1428fed00
UmbraBool4 UmbraBlockSpan::DepthBuffer_BlockSpan_bitmaskTestAny16(const __m128& depth, const __m128i& masks) const
{
    const __m128i m = masks;
    const __m128 d = depth;
    const __m128i bitmask = _mm_load_si128(&DAT_1430a0e50);
    const __m128i z = _mm_setzero_si128();
    __m128 r1 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x4));
    r1 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 4), m), z)), r1);
    __m128 r0 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x0));
    r0 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 0), m), z)), r0);
    r0 = _mm_or_ps(r0, r1);
    __m128 r3 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0xC));
    __m128 r2 = _mm_cmple_ps(d, _mm_load_ps(m_depth + 0x8));
    r2 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 8), m), z)), r2);
    r3 = _mm_andnot_ps(_mm_castsi128_ps(_mm_cmpeq_epi32(_mm_and_si128(_mm_slli_epi32(bitmask, 12), m), z)), r3);
    r0 = _mm_or_ps(r0, r2);
    r0 = _mm_or_ps(r0, r3);
    UmbraBool4 result;
    result.m_mask = r0;
    return result;
}
}   // namespace f4m_1428fed00

// @f4 0x1428ffb00
// ?dumpFloat@ImpOcclusionBuffer@Umbra@@AEBA?AW4ErrorCode@OcclusionBuffer@2@PEAMAEBUBufferDesc@42@@Z
namespace f4m_1428ffb10 {
namespace Umbra {
class OcclusionBuffer {
  public:
    enum ErrorCode { Success = 0, DepthUnavailable = 4 };
    enum Format : int;
    struct BufferDesc {
        int width, height, stride;
        Format format;
    };
};
class ImpOcclusionBuffer {
    char frustumState[0x4b0];
    int depthRange;
    char queryState[0xdc];
    const __m128 *depthBuffer;
    OcclusionBuffer::ErrorCode dumpFloat(float *output, const OcclusionBuffer::BufferDesc &layout) const;
};

extern const __m128 DAT_142c5b760, DAT_142cbef80, DAT_142c66b00;

template <bool Aligned> static __forceinline void storeDepth(float *pixel, __m128 value) {
    if (Aligned)
        _mm_store_ps(pixel, value);
    else
        _mm_storeu_ps(pixel, value);
}
template <bool Aligned>
static __forceinline void copyTiles(const __m128 *&source, float *dest, __m128 scale, __m128 bias) {
    size_t remaining = 4;
    do {
        __m128 depth0 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth1 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth2 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        __m128 depth3 = _mm_add_ps(_mm_mul_ps(*source, scale), bias);
        source += 4;
        float *next = dest + 16;
        storeDepth<Aligned>(next - 16, depth0);
        storeDepth<Aligned>(next - 12, depth1);
        storeDepth<Aligned>(next - 8, depth2);
        storeDepth<Aligned>(next - 4, depth3);
        dest = next;

    } while (--remaining);
}

// src: PC_PDB_2019 0x1428ffb10
OcclusionBuffer::ErrorCode ImpOcclusionBuffer::dumpFloat(float *output,
                                                         const OcclusionBuffer::BufferDesc &layout) const {
    const __m128 *band = depthBuffer;
    if (!band)
        return OcclusionBuffer::DepthUnavailable;
    __m128 scale = DAT_142c5b760;
    __m128 bias = _mm_setzero_ps();
    if (depthRange == 1) {
        scale = DAT_142cbef80;
        bias = DAT_142c66b00;
    }
    for (int group = 0; group < 16; ++group) {
        const __m128 *row = band;
        for (int y = 0; y < 4; ++y) {
            const __m128 *source = row;
            float *dest = output;
            if ((reinterpret_cast<size_t>(dest) & 15) == 0)
                copyTiles<true>(source, dest, scale, bias);
            else
                copyTiles<false>(source, dest, scale, bias);
            ++row;
            output = reinterpret_cast<float *>(reinterpret_cast<char *>(output) + layout.stride);
        }
        band += 64;
    }
    return OcclusionBuffer::Success;
}
} // namespace Umbra
}   // namespace f4m_1428ffb10

// @f4 0x1428ffe80
// ?getMinDeviceZ@Transformer@Umbra@@QEBAMT__m128@@0@Z
namespace f4m_1428ffe90 {
struct Transformer_1428ffe90
{
    __m128 row0;
    __m128 row1;
    __m128 zPlane;
    __m128 wPlane;
    __m128 frustumState[48];
    __m128 selectionMask;
};

__declspec(align(16)) struct ProjectedZW_1428ffe90
{
    float z;
    float w;
};

float Umbra_Transformer_getMinDeviceZ(const Transformer_1428ffe90* transformer, const __m128* minPoint, const __m128* maxPoint)
{
    __m128 mask = transformer->selectionMask;
    __m128 minVal = *minPoint;
    __m128 zRow = transformer->zPlane;
    __m128 wRow = transformer->wPlane;
    ProjectedZW_1428ffe90 projected = { 0.0f, 0.0f };

    __m128 corner = _mm_or_ps(_mm_and_ps(minVal, mask), _mm_andnot_ps(mask, *maxPoint));
    __m128 zProd = _mm_mul_ps(zRow, corner);
    __m128 wProd = _mm_mul_ps(wRow, corner);

    __m128 zSum = _mm_shuffle_ps(zProd, zProd, 0x55);
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0x00));
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0xaa));
    zSum = _mm_add_ps(zSum, _mm_shuffle_ps(zProd, zProd, 0xff));

    __m128 wSum = _mm_shuffle_ps(wProd, wProd, 0x55);
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0x00));
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0xaa));
    wSum = _mm_add_ps(wSum, _mm_shuffle_ps(wProd, wProd, 0xff));

    __m128 packed = _mm_unpacklo_ps(zSum, wSum);
    _mm_store_ps(reinterpret_cast<float*>(&projected), packed);

    if (projected.z <= 0.0f)
    {
        return 0.0f;
    }
    return projected.z / projected.w;
}
}   // namespace f4m_1428ffe90

// @f4 0x1428fff80
// ?init@ImpOcclusionBuffer@Umbra@@QEAAXAEBVTransformer@2@PEAX@Z
namespace f4m_1428fff90 {
struct Owner {
    void Umbra_Transformer_op_assign(void* source);
    void Umbra_ImpOcclusionBuffer_init(void* source, void* attachment);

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
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t unk580;
    uint64_t unk588;
    void* attachment;
    bool attached;
    uint32_t counter;
};

// Sets the flag at 0x598, runs the base set-up on the source, then stores the second argument and clears the
// counter at 0x59C.
void Owner::Umbra_ImpOcclusionBuffer_init(void* source, void* attachment)
{
    attached = true;
    Umbra_Transformer_op_assign(source);
    this->attachment = attachment;
    counter = 0;
}
}   // namespace f4m_1428fff90

// @f4 0x142900c30
// ?isAARectFullyVisible@ImpOcclusionBuffer@Umbra@@QEBA_NAEBVVector2@2@0M@Z
namespace f4m_142900c40 {
// Umbra_ImpOcclusionBuffer_isAARectFullyVisible: without the object at +0x590 the answer is true. Otherwise the amount is first mapped from -1..1 to
// 0..1 when the mode at +0x4b0 is 1; the two inputs are converted (Umbra_Transformer_transformClipXYToRaster, the third one with its flag set)
// and Umbra_ImpOcclusionBuffer_isPixelAARectVisible compares them with the amount and gives the answer. The owner and the converted value are
// private stand-ins in own words.

// A converted value, returned by value.
class ConvertedValue
{
public:
    ConvertedValue() {}

    uint8_t unknown000[0x8];
};

class Owner
{
public:
    bool Umbra_ImpOcclusionBuffer_isAARectFullyVisible(const void* first, const void* second, float amount);
    ConvertedValue Umbra_Transformer_transformClipXYToRaster(const void* input, bool flag);
    bool Umbra_ImpOcclusionBuffer_isPixelAARectVisible(const ConvertedValue& first, const ConvertedValue& second, float amount);

    uint8_t unknown000[0x4b0];
    uint32_t unknown4b0;
    uint8_t unknown4b4[0xdc];
    void* unknown590;
};

bool Owner::Umbra_ImpOcclusionBuffer_isAARectFullyVisible(const void* first, const void* second, float amount)
{
    if (!unknown590)
        return true;
    if (unknown4b0 == 1)
        amount = amount * 0.5f + 0.5f;
    return Umbra_ImpOcclusionBuffer_isPixelAARectVisible(Umbra_Transformer_transformClipXYToRaster(first, false), Umbra_Transformer_transformClipXYToRaster(second, true), amount);
}
}   // namespace f4m_142900c40

// @f4 0x142900cd0
// ?isAARectVisible@ImpOcclusionBuffer@Umbra@@QEBA_NAEBVVector2@2@0M@Z
namespace f4m_142900ce0 {
// Handle to a navigation location; non-trivial, so it is returned through memory.
struct LocationHandle
{
    void* location;

    LocationHandle() {}
    LocationHandle(const LocationHandle& other) : location(other.location) {}
};

struct PositionInput;

// Path query with an owner at 0x590 and a mode at 0x4b0.
struct PathQuery
{
    uint8_t header[0x4b0];
    int mode;       // 0x4b0
    uint8_t pad4b4[0xdc];
    void* owner;    // 0x590

    LocationHandle Umbra_Transformer_transformClipXYToRaster(const PositionInput* position, bool isGoal);
    bool Umbra_ImpOcclusionBuffer_isPixelAARectVisible_2(const LocationHandle& start, const LocationHandle& goal, float weight);
    bool Umbra_ImpOcclusionBuffer_isAARectVisible(const PositionInput* start, const PositionInput* goal, float weight);
};

// Resolves both ends and runs the query; in mode 1 the weight is remapped from [-1, 1] to [0, 1].
bool PathQuery::Umbra_ImpOcclusionBuffer_isAARectVisible(const PositionInput* start, const PositionInput* goal, float weight)
{
    if (!owner)
        return true;
    if (mode == 1)
        weight = weight * 0.5f + 0.5f;
    return Umbra_ImpOcclusionBuffer_isPixelAARectVisible_2(Umbra_Transformer_transformClipXYToRaster(start, false), Umbra_Transformer_transformClipXYToRaster(goal, true), weight);
}
}   // namespace f4m_142900ce0
