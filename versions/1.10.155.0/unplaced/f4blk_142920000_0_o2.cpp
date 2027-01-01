#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>


// 1.10.163: 0x1429202a0
namespace f4m_1429202a0 {
// Clears the bits in [first, last) of a packed bit array.
void FUN_1429202a0(uint32_t* bits, int first, int last)
{
    int remaining = last - first;
    uint32_t* word = bits + (first >> 5);
    int shift = first & 0x1f;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xffffffffu && ((first ^ last) & 0xffffffe0) != 0)
    {
        *word++ &= ~mask;
        remaining += shift - 0x20;
        mask = 0xffffffffu;
    }
    if (remaining >= 0x20)
    {
        uint64_t count = (uint32_t)remaining >> 5;
        __stosd((unsigned long*)word, 0, count);
        word += count;
        remaining -= (int)count * 0x20;
    }
    if (remaining != 0)
        *word &= ~(((1u << (last & 0x1f)) - 1) & mask);
}
}   // namespace f4m_1429202a0

// 1.10.163: 0x1429206f0
namespace f4m_1429206f0 {
// src: reasoned (pool of 16-byte slots; freeSlots is bound in the symbol map)
struct UmbraPoolSlot
{
    __m128 bits;
};

struct UmbraSlotRect
{
    uint8_t bounds[4];  // min x, min y, max x, max y
    UmbraPoolSlot* slots;
    ~UmbraSlotRect() {}
};

struct UmbraSlotPool
{
    void freeSlots(UmbraPoolSlot* slots, int count);
    uint8_t storage[0x8090];
    UmbraPoolSlot* emptySlots;  // 0x8090
};

// src: reasoned (reference-returning min/max as in the Umbra runtime)
template <class T> inline const T& min2(const T& a, const T& b) { return a > b ? b : a; }
template <class T> inline const T& max2(const T& a, const T& b) { return a < b ? b : a; }

extern "C" bool FUN_14291ff20(UmbraSlotPool* pool, UmbraSlotRect* rect, const int* bounds, bool flag);
UmbraPoolSlot* FUN_14291fdb0(UmbraSlotPool* pool, int count, bool flag) throw();
void FUN_142920550(UmbraSlotRect* rect, const UmbraSlotRect* old);

// src: reasoned (grows a slot rectangle to cover the given bounds)
bool FUN_1429206f0(UmbraSlotPool* pool, UmbraSlotRect* rect, const int* bounds, bool flag)
{
    if (rect->slots == NULL)
    {
        bool ok = FUN_14291ff20(pool, rect, bounds, flag);
        if ((ok & ok))
        {
            float* slot = (float*)rect->slots;
            int count = ((rect->bounds[3] - rect->bounds[1]) * (rect->bounds[2] - rect->bounds[0]) + 3) >> 2;
            __m128 zero = _mm_setzero_ps();
            while (count--)
            {
                _mm_store_ps(slot, zero);
                slot += 4;
            }
        }
        return ok;
    }

    int oldBounds[4];
    oldBounds[3] = rect->bounds[3];
    oldBounds[2] = rect->bounds[2];
    oldBounds[0] = rect->bounds[0];
    oldBounds[1] = rect->bounds[1];
    const int& b3 = bounds[3];
    const int& b2 = bounds[2];
    const int& b1 = bounds[1];
    const int& b0 = bounds[0];
    int newBounds[4];
    newBounds[0] = min2(oldBounds[0], b0);
    newBounds[1] = min2(oldBounds[1], b1);
    newBounds[2] = max2(oldBounds[2], b2);
    newBounds[3] = max2(oldBounds[3], b3);

    if (newBounds[0] == oldBounds[0] && newBounds[1] == oldBounds[1] &&
        newBounds[2] == oldBounds[2] && newBounds[3] == oldBounds[3])
        return true;

    UmbraSlotRect old = *rect;
    UmbraPoolSlot* oldSlots = old.slots;
    for (int i = 0; i < 4; i++)
        rect->bounds[i] = (uint8_t)newBounds[i];

    if (rect->slots != pool->emptySlots)
    {
        int oldCount = (int)(((oldBounds[3] - oldBounds[1]) * (oldBounds[2] - oldBounds[0]) * sizeof(uint32_t) + 31) / 32);
        int newCount = (int)(((newBounds[3] - newBounds[1]) * (newBounds[2] - newBounds[0]) * sizeof(uint32_t) + 31) / 32);
        if (newCount > oldCount)
        {
            rect->slots = FUN_14291fdb0(pool, newCount, flag);
            if (rect->slots == NULL)
            {
                rect->slots = pool->emptySlots;
                pool->freeSlots(oldSlots, oldCount);
                return false;
            }
        }

        FUN_142920550(rect, &old);
        if (rect->slots != old.slots)
            pool->freeSlots(old.slots, oldCount);
        return true;
    }
    return false;
}
}   // namespace f4m_1429206f0

// 1.10.163: 0x142920970
namespace f4m_142920970 {
// src: unnamed fill helper (Q9) — repeats a fixed 16-byte pattern across dst.
extern "C" __m128i DAT_142ea1b10;

extern "C" void FUN_142920970(unsigned char* arg)
{
    unsigned char* dst = *(unsigned char**)(arg + 8);
    __m128 pat = _mm_castsi128_ps(_mm_load_si128(&DAT_142ea1b10));

    int n = ((int)(arg[3] - arg[1]) * (int)(arg[2] - arg[0]) + 3) >> 2;

    while (n--) {
        _mm_store_ps((float*)dst, pat);
        dst += 16;
    }
}
}   // namespace f4m_142920970
