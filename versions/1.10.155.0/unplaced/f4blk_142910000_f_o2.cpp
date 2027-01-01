#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <algorithm>


// 1.10.163: 0x14291f520
namespace f4m_14291f520 {
// Target: FUN_14291f520 (235 bytes)
// Signed volume (scalar triple product) of points a,b,c relative to d.
struct V { float x, y, z;
  V operator-(const V& o) const { V r; r.x = x - o.x; r.y = y - o.y; r.z = z - o.z; return r; }
};
float FUN_14291f520(const V& a, const V& b, const V& c, const V& d)
{
    V A = a - d, B = b - d, C = c - d;
    return A.x * (B.y * C.z - B.z * C.y) + B.x * (C.y * A.z - C.z * A.y) + C.x * (A.y * B.z - A.z * B.y);
}
}   // namespace f4m_14291f520

// 1.10.163: 0x14291f610
namespace f4m_14291f610 {
// Reasoned layouts: three floats; a box as its min and max corners.
struct Vec3 {
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    float x, y, z;
};

struct Box {
    Vec3 kMin;  // 00
    Vec3 kMax;  // 0C
};

// The box corners nearest to and farthest along a direction.
struct BoxExtremes {
    BoxExtremes(const Vec3& arNear, const Vec3& arFar) : kNear(arNear), kFar(arFar) {}

    Vec3 kNear;  // 00
    Vec3 kFar;   // 0C
};

// src: PC_PDB_2019 0x14291f610 (no symbol): for each axis, the corner component the direction points away from
// (near) and towards (far); a negative direction component is detected from its sign bit.
BoxExtremes FUN_14291f610(const Box& arBox, const Vec3& arDir)
{
    Vec3 kNear;
    Vec3 kFar;
    for (int i = 0; i < 3; ++i) {
        float fComponent = arDir[i];
        if ((*reinterpret_cast<unsigned int*>(&fComponent) & 0x80000000) == 0) {
            kNear[i] = arBox.kMin[i];
            kFar[i] = arBox.kMax[i];
        } else {
            kFar[i] = arBox.kMin[i];
            kNear[i] = arBox.kMax[i];
        }
    }
    return BoxExtremes(kNear, kFar);
}
}   // namespace f4m_14291f610

// 1.10.163: 0x14291f7f0
namespace f4m_14291f7f0 {
extern const __m128 DAT_146733820; // the listing's per-sample offset vector, bound by address

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d) {
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

// src: unnamed (no pdb.json); the 4x4 tile edge-sample block of the rasterizer family (submitted/0x142921bb0 inlines
// the same block): four edges, four rows, one 16-bit coverage mask
unsigned FUN_14291f7f0(const __m128 &position, const __m128 &slopeX, const __m128 &slopeY) {
    const __m128 aBase = _mm_shuffle_ps(position, position, 0x00);
    const __m128 aX = _mm_shuffle_ps(slopeX, slopeX, 0x00);
    const __m128 aY = _mm_shuffle_ps(slopeY, slopeY, 0x00);
    const __m128 a = _mm_add_ps(_mm_mul_ps(aX, DAT_146733820), aBase);
    const __m128 a1 = _mm_add_ps(a, aY);
    const __m128 a2 = _mm_add_ps(a1, aY);
    const __m128 a3 = _mm_add_ps(a2, aY);
    const __m128 bBase = _mm_shuffle_ps(position, position, 0x55);
    const __m128 bX = _mm_shuffle_ps(slopeX, slopeX, 0x55);
    const __m128 bY = _mm_shuffle_ps(slopeY, slopeY, 0x55);
    const __m128 b = _mm_add_ps(_mm_mul_ps(bX, DAT_146733820), bBase);
    const __m128 b1 = _mm_add_ps(b, bY);
    const __m128 b2 = _mm_add_ps(b1, bY);
    const __m128 b3 = _mm_add_ps(b2, bY);
    const __m128 cBase = _mm_shuffle_ps(position, position, 0xaa);
    const __m128 cX = _mm_shuffle_ps(slopeX, slopeX, 0xaa);
    const __m128 cY = _mm_shuffle_ps(slopeY, slopeY, 0xaa);
    const __m128 c = _mm_add_ps(_mm_mul_ps(cX, DAT_146733820), cBase);
    const __m128 c1 = _mm_add_ps(c, cY);
    const __m128 c2 = _mm_add_ps(c1, cY);
    const __m128 c3 = _mm_add_ps(c2, cY);
    const __m128 dBase = _mm_shuffle_ps(position, position, 0xff);
    const __m128 dX = _mm_shuffle_ps(slopeX, slopeX, 0xff);
    const __m128 dY = _mm_shuffle_ps(slopeY, slopeY, 0xff);
    const __m128 d = _mm_add_ps(_mm_mul_ps(dX, DAT_146733820), dBase);
    const __m128 d1 = _mm_add_ps(d, dY);
    const __m128 d2 = _mm_add_ps(d1, dY);
    const __m128 d3 = _mm_add_ps(d2, dY);
    const unsigned row0 = coveredRow(a, b, c, d);
    const unsigned row1 = coveredRow(a1, b1, c1, d1);
    const unsigned row2 = coveredRow(a2, b2, c2, d2);
    const unsigned row3 = coveredRow(a3, b3, c3, d3);
    return ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
}
}   // namespace f4m_14291f7f0

// 1.10.163: 0x14291fdb0
namespace f4m_14291fdb0 {
int FUN_1429209b0(void* object, int size);

namespace Umbra
{
    // Private stand-in until include/ has the type; fields are named by their offsets, the bitmap by its use.
    class BufferAllocator
    {
    public:
        // src: PDB 1.10.155 (function name)
        void* allocate(int size, bool allocFromTop);

    private:
        int bitmap[33];
        int unknown084;
        int unknown088;
        int unknown08C;
        uint8_t unknown090[32];
    };

    void* BufferAllocator::allocate(int size, bool allocFromTop)
    {
        int start;
        int end;

        int freeCount = unknown088 - unknown084;
        if (freeCount < size)
        {
            while (freeCount < size && unknown084 > 0)
            {
                int pos = unknown084 - 1;
                if ((bitmap[pos >> 5] & (1u << (pos & 31))) != 0)
                    break;
                --unknown084;
                ++freeCount;
            }
        }

        if (allocFromTop && freeCount >= size)
        {
            start = (unknown088 -= size);
        }
        else
        {
            if (freeCount >= size)
            {
                start = unknown084;
                end = start + size;
                unknown084 = end;
            }
            else
            {
                start = FUN_1429209b0(this, size);
                if (start == -1)
                    return NULL;
                end = start + size;
                unknown084 = std::max(unknown084, end);
            }

            unsigned int firstMask = ~((1u << (start & 31)) - 1u);
            int remaining = end - start;
            int* wordPtr = &bitmap[start >> 5];

            if (firstMask != 0xFFFFFFFFu && (start >> 5) != (end >> 5))
            {
                *wordPtr |= static_cast<int>(firstMask);
                ++wordPtr;
                remaining += (start & 31) - 32;
                firstMask = 0xFFFFFFFFu;
            }

            unsigned int wordCount = static_cast<unsigned int>(remaining >> 5);
            memset(wordPtr, 0xFF, wordCount * 4);

            if ((remaining & 31) != 0)
            {
                unsigned int lastMask = ((1u << (end & 31)) - 1u) & firstMask;
                wordPtr[wordCount] |= static_cast<int>(lastMask);
            }
        }

        return &unknown090[start << 5];
    }
}
}   // namespace f4m_14291fdb0
