#include "f4_common.h"
#include <algorithm>
#include <string.h>


// 1.10.163: 0x142924b50
namespace f4m_142924b50 {
struct Bounds142924b50 {
    int min[4];
};

Bounds142924b50* FUN_142924b50(Bounds142924b50* result, const Bounds142924b50* left, const Bounds142924b50* right)
{
    const int* a3 = right->min + 3;
    const int* a2 = right->min + 2;
    int first = right->min[0];
    const int* a0 = right->min;
    const int* b0 = left->min;
    const int* a1 = right->min + 1;
    const int* b1 = left->min + 1;
    const int* b2 = left->min + 2;
    const int* b3 = left->min + 3;

    if (*b0 >= first)
        a0 = b0;
    result->min[0] = *a0;

    first = *a1;
    if (*b1 >= first)
        a1 = b1;
    result->min[1] = *a1;

    first = *a2;
    if (*b2 <= first)
        a2 = b2;
    result->min[2] = *a2;

    first = *a3;
    if (*b3 <= first)
        a3 = b3;
    result->min[3] = *a3;

    return result;
}
}   // namespace f4m_142924b50

// 1.10.163: 0x142924bd0
namespace f4m_142924bd0 {
// src: modding community (NiRect<int>)
struct NiRectI_142924bd0
{
    NiRectI_142924bd0(int32_t l, int32_t r, int32_t t, int32_t b) : left(l), right(r), top(t), bottom(b) {}

    int32_t left;
    int32_t right;
    int32_t top;
    int32_t bottom;
};

template <class T> inline const T& Min(const T& x, const T& y) { return x <= y ? x : y; }
template <class T> inline const T& Max(const T& x, const T& y) { return x >= y ? x : y; }

// The bounding rectangle of the two rectangles.
NiRectI_142924bd0 FUN_142924bd0(const NiRectI_142924bd0& a, const NiRectI_142924bd0& b)
{
    return NiRectI_142924bd0(Min(a.left, b.left), Min(a.right, b.right), Max(a.top, b.top), Max(a.bottom, b.bottom));
}
}   // namespace f4m_142924bd0

// 1.10.163: 0x142924c50
namespace f4m_142924c50 {
// Umbra fixed-size slot pool: a bit per 32-byte slot marks it used; slotsEnd is one past the last used slot.
struct __declspec(align(16)) UmbraPoolSlot
{
    uint8_t data[32];
};

struct UmbraSlotPool
{
    uint32_t usedBits[33];  // 0x00
    int slotsEnd;                // 0x84
    UmbraPoolSlot slots[1];      // 0x90

    void freeSlots(UmbraPoolSlot* first, int count);
};

static __forceinline void clearBitRange(uint32_t* bits, int start, int end)
{
    uint32_t* word = bits + (start >> 5);
    int shift = start & 31;
    int left = end - start;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xFFFFFFFF && ((end ^ start) & ~31) != 0)
    {
        *word++ &= ~mask;
        left += shift - 32;
        mask = 0xFFFFFFFF;
    }
    while (left >= 32)
    {
        *word++ = 0;
        left -= 32;
    }
    if (left != 0)
        *word &= ~(((1u << (end & 31)) - 1) & mask);
}

// src: reasoned name (Umbra slot pool release; clears the used bits of count slots starting at first)
void UmbraSlotPool::freeSlots(UmbraPoolSlot* first, int count)
{
    int index = (int)((char*)first - (char*)slots) >> 5;
    if (index >= slotsEnd)
        return;
    int end = index + count;
    clearBitRange(usedBits, index, end);
    if (end == slotsEnd)
        slotsEnd = index;
}
}   // namespace f4m_142924c50

// 1.10.163: 0x142924d30
namespace f4m_142924d30 {
struct UmbraPoolSlot;

// src: PC_PDB_2019 0x142924d30
struct UmbraAreaRef
{
    uint8_t m_x0;
    uint8_t m_y0;
    uint8_t m_x1;
    uint8_t m_y1;
    uint32_t m_unknown04;
    UmbraPoolSlot* m_pSlot;
};

class UmbraSlotPool
{
public:
    void freeSlots(UmbraPoolSlot* apSlot, int aiCount);

    void FUN_142924d30(const UmbraAreaRef& aArea);

private:
    char m_unknown000[0x8090];
    UmbraPoolSlot* m_pUnusedSlotHead;
};

void UmbraSlotPool::FUN_142924d30(const UmbraAreaRef& aArea)
{
    UmbraPoolSlot* pSlot = aArea.m_pSlot;
    if (!pSlot || pSlot == m_pUnusedSlotHead)
        return;
    int b[4];
    b[0] = aArea.m_x0;
    b[1] = aArea.m_y0;
    b[2] = aArea.m_x1;
    b[3] = aArea.m_y1;
    const int slots = (b[2] - b[0]) * (b[3] - b[1]);
    freeSlots(pSlot, (int)(((unsigned __int64)((__int64)slots * 4) + 0x1f) >> 5));
}
}   // namespace f4m_142924d30

// 1.10.163: 0x142924d80
namespace f4m_142924d80 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned char u0;
	char pad01[0x3];
	unsigned char u4;
	char pad05[0x3];
	unsigned char u8;
	char pad09[0x3];
	unsigned char uc;
};

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
};



void FUN_142924d80(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u4;
	apThis->u2 = (unsigned char)apArg1->u8;
	unsigned char v0 = apArg1->uc;
	apThis->u3 = (unsigned char)v0;
}
}   // namespace f4m_142924d80

// 1.10.163: 0x142924da0
namespace f4m_142924da0 {
// Sets the bits [start, end) of a bit array.
void FUN_142924da0(uint32_t* bits, int32_t start, int32_t end) {
    uint32_t* word = bits + (start >> 5);
    int32_t remaining = end - start;
    uint32_t offset = start & 0x1f;
    uint32_t mask = ~((1u << offset) - 1);
    if (mask != 0xffffffff && ((start ^ end) & ~0x1f) != 0) {
        *word |= mask;
        remaining -= 32 - offset;
        ++word;
        mask = 0xffffffff;
    }
    uint32_t words = remaining >> 5;
    memset(word, 0xff, words * 4);
    if (remaining & 0x1f) {
        word[words] |= ((1u << (end & 0x1f)) - 1) & mask;
    }
}
}   // namespace f4m_142924da0
