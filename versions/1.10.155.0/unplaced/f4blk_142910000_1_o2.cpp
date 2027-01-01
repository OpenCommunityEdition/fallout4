#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <emmintrin.h>


// 1.10.163: 0x142911b00
namespace f4m_142911b00 {
// Umbra float vector and axis-aligned box.
struct UmbraVec3
{
    float x, y, z;
};

struct UmbraAABB
{
    UmbraVec3 mn, mx;
};

// A shape to test: data points at a box (type 0), four points (type 1) or one point (type 2).
struct UmbraShape
{
    const float* data;
    int type;
};

static inline bool PointInBox(const UmbraAABB& box, const UmbraVec3& p)
{
    return box.mn.x <= p.x && p.x <= box.mx.x && box.mn.y <= p.y && p.y <= box.mx.y &&
           box.mn.z <= p.z && p.z <= box.mx.z;
}

static inline int BoxInBoxI(const UmbraAABB& box, const UmbraAABB& inner)
{
    if (box.mn.x <= inner.mn.x && inner.mx.x <= box.mx.x && box.mn.y <= inner.mn.y &&
        inner.mx.y <= box.mx.y && box.mn.z <= inner.mn.z && inner.mx.z <= box.mx.z)
        return 1;
    return 0;
}

static inline int PointInBoxI(const UmbraAABB& box, const UmbraVec3& p)
{
    if (box.mn.x <= p.x && p.x <= box.mx.x && box.mn.y <= p.y && p.y <= box.mx.y &&
        box.mn.z <= p.z && p.z <= box.mx.z)
        return 1;
    return 0;
}

static inline bool QuadInBox(const UmbraAABB& box, const UmbraVec3* points)
{
    for (int i = 0; i < 4; i++)
        if (!PointInBox(box, points[i]))
            return false;
    return true;
}

// src: reasoned name (Umbra visibility library): is the shape entirely inside the box.
unsigned char UmbraShapeInsideAABB(const UmbraShape* shape, const UmbraAABB* box)
{
    switch (shape->type)
    {
    case 0:
        return BoxInBoxI(*box, *(const UmbraAABB*)shape->data);
    case 1:
        return QuadInBox(*box, (const UmbraVec3*)shape->data);
    case 2:
        return PointInBoxI(*box, *(const UmbraVec3*)shape->data);
    }
    return true;
}
}   // namespace f4m_142911b00

// 1.10.163: 0x142911c20
namespace f4m_142911c20 {
struct TileRect {
    int minX;
    int minY;
    int maxX;
    int maxY;
};

// FUN_142911c20: 44 bytes. Shifts the minimum edges right by 3 (x) and 2 (y), and the maximum edges up to a multiple of 8 (x) or 4 (y) before shifting.
TileRect FUN_142911c20(TileRect source)
{
    TileRect result;
    result.minX = source.minX >> 3;
    result.minY = source.minY >> 2;
    result.maxX = (source.maxX + 7) >> 3;
    result.maxY = (source.maxY + 3) >> 2;
    return result;
}
}   // namespace f4m_142911c20

// 1.10.163: 0x142911c50
namespace f4m_142911c50 {
// Does nothing (an empty override or callback).
void FUN_142911c50()
{
}
}   // namespace f4m_142911c50

// 1.10.163: 0x142911c60
namespace f4m_142911c60 {
// Pair of 16-bit counters.
struct CounterPair
{
    uint16_t first;
    uint16_t second;  // 0x02
};

struct CounterOwner
{
    void* unk00;
    CounterPair* counters;  // 0x08

    void FUN_142911c60();
};

// Resets both counters.
void CounterOwner::FUN_142911c60()
{
    counters->second = 0;
    counters->first = 0;
}
}   // namespace f4m_142911c60

// 1.10.163: 0x142911c80
namespace f4m_142911c80 {
// An object with a pointer to a 16-bit value at +0x8.
struct ShortPointer_142911c80
{
	void* unk00;              // 00
	unsigned short* m_value;  // 08

	void FUN_142911c80();
};

// Clears the 16-bit value the pointer at +0x8 points to.
void ShortPointer_142911c80::FUN_142911c80()
{
	*m_value = 0;
}
}   // namespace f4m_142911c80

// 1.10.163: 0x142911c90
namespace f4m_142911c90 {
struct S142911c90 { unsigned short v00; };
void FUN_142911c90(S142911c90* self) { self->v00 = 0; }
}   // namespace f4m_142911c90

// 1.10.163: 0x142911ca0
namespace f4m_142911ca0 {
void FUN_142911ca0(uint32_t* bits, int index)
{
    bits[index >> 5] &= ~(1u << (index & 31));
}
}   // namespace f4m_142911ca0

// 1.10.163: 0x142911cc0
namespace f4m_142911cc0 {
// The maximum of the x and y components of two vectors, in the low lane.
__m128 FUN_142911cc0(const __m128* a, const __m128* b)
{
    __m128 v = _mm_max_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_max_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace f4m_142911cc0

// 1.10.163: 0x142911ce0
namespace f4m_142911ce0 {
// Lowers each component of the first quadruple block to the matching component
// of the second block.  // src: reasoned name from the componentwise float min
void FUN_142911ce0(__m128** destOwner, __m128** sourceOwner)
{
    __m128* dest = *destOwner;
    __m128* source = *sourceOwner;

    dest[0] = _mm_min_ps(dest[0], source[0]);
    dest[1] = _mm_min_ps(dest[1], source[1]);
    dest[2] = _mm_min_ps(dest[2], source[2]);
    dest[3] = _mm_min_ps(dest[3], source[3]);
    dest[4] = _mm_min_ps(dest[4], source[4]);
    dest[5] = _mm_min_ps(dest[5], source[5]);
    dest[6] = _mm_min_ps(dest[6], source[6]);
    dest[7] = _mm_min_ps(dest[7], source[7]);
}
}   // namespace f4m_142911ce0

// 1.10.163: 0x142911d60
namespace f4m_142911d60 {
// The minimum of the x and y components of two vectors, in the low lane.
__m128 FUN_142911d60(const __m128* a, const __m128* b)
{
    __m128 v = _mm_min_ps(_mm_unpacklo_ps(*a, *b), _mm_unpackhi_ps(*a, *b));
    return _mm_min_ps(v, _mm_movehl_ps(v, v));
}
}   // namespace f4m_142911d60

// 1.10.163: 0x142911d80
namespace f4m_142911d80 {
// Reduces four 16-byte vectors to one value per input pair: the smallest and the
// largest lane of (a, b) and of (c, d). The result is packed as
// (min a,b - min c,d - max a,b - max c,d).
__m128 CalcPairMinMax(const __m128* a, const __m128* b, const __m128* c, const __m128* d)  // src: reasoned
{
    __m128 minCD = _mm_min_ps(c[0], d[0]);
    __m128 minAB = _mm_min_ps(a[0], b[0]);
    __m128 limits = _mm_min_ps(_mm_unpacklo_ps(minAB, minCD), _mm_unpackhi_ps(minAB, minCD));
    limits = _mm_min_ps(limits, _mm_movehl_ps(limits, limits));

    __m128 maxAB = _mm_max_ps(a[0], b[0]);
    __m128 maxCD = _mm_max_ps(c[0], d[0]);
    __m128 extents = _mm_max_ps(_mm_unpacklo_ps(maxAB, maxCD), _mm_unpackhi_ps(maxAB, maxCD));
    extents = _mm_max_ps(extents, _mm_movehl_ps(extents, extents));

    return _mm_movelh_ps(limits, extents);
}
}   // namespace f4m_142911d80
