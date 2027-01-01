#include "f4_common.h"
#include <new>
#include <algorithm>
#include <utility>
#include <stdint.h>


// 1.10.163: 0x1425a80c0
namespace f4m_1425a80c0 {
// A two-word value.
struct WordPair
{
    uint64_t first;
    uint64_t second;  // 0x08

    WordPair(const WordPair& other) : first(other.first), second(other.second) {}
};

// Copy-constructs a pair in place (null storage yields null).
WordPair* FUN_1425a80c0(void* storage, const WordPair& value)
{
    return new (storage) WordPair(value);
}
}   // namespace f4m_1425a80c0

// 1.10.163: 0x1425a80e0
namespace f4m_1425a80e0 {
struct Owner {
    int64_t count;
    void FUN_1425a80e0(uint8_t* flagPtr);
};

void FUN_1425a89c0(uint8_t* __restrict first, uint8_t* last, int64_t count, uint32_t flag);

void Owner::FUN_1425a80e0(uint8_t* flagPtr)
{
    int64_t count = this->count;
    uint8_t flag = *flagPtr;
    auto t1 = (uint8_t*)this;
    uint8_t* last = (t1 + (count << 4)) + 8;
    uint8_t* first = 8 + (uint8_t*)this;
    int64_t n = (last - first) >> 4;
    FUN_1425a89c0(first, last, n, flag);
}
}   // namespace f4m_1425a80e0

// 1.10.163: 0x1425a8290
namespace f4m_1425a8290 {
typedef struct { void* key; void* value; } SortEntry;
extern "C" int FUN_14259b780(void*, void*);
typedef struct {
    bool operator()(SortEntry const& a, SortEntry const& b) const {
        return FUN_14259b780(a.key, b.key) < 0;
    }
} SortPred;
// src: MSVC 2012 <algorithm> _Insertion_sort1
// src: reasoned from the target's insertion-sort body
template void std::_Insertion_sort1<SortEntry*, SortPred, SortEntry>(SortEntry*, SortEntry*, SortPred, SortEntry*);
}   // namespace f4m_1425a8290

// 1.10.163: 0x1425a83d0
namespace f4m_1425a83d0 {
struct StringEntry {
    const char* key;
    const char* value;
};

int FUN_14259b780(const char* left, const char* right);

struct CompareField {
    int32_t offset;

    bool operator()(const StringEntry& entry, const char* name) const
    {
        const char* bytes = reinterpret_cast<const char*>(&entry);
        const char* field = *reinterpret_cast<const char* const*>(bytes + offset);
        return FUN_14259b780(field, name) < 0;
    }
};

const StringEntry* FUN_1425a83d0(const StringEntry* first, const StringEntry* last,
                                 const char* const& name, CompareField compare)
{
    ptrdiff_t count = last - first;
    while (count > 0) {
        const ptrdiff_t half = count / 2;
        const StringEntry* middle = first + half;
        if (compare(*middle, name)) {
            first = middle + 1;
            count -= half + 1;
        } else {
            count = half;
        }
    }
    return first;
}
}   // namespace f4m_1425a83d0

// 1.10.163: 0x1425a8460
namespace f4m_1425a8460 {
// src: PDB 1.10.155 -- std::_Make_heap<Pair*, __int64, Pair, Lambda>
struct Pair_1425a8460
{
    uint64_t key;
    uint64_t value;
};

extern "C" int FUN_14259b780(uint64_t left, uint64_t right);

void FUN_1425a8460(Pair_1425a8460* first, Pair_1425a8460* last)
{
    typedef Pair_1425a8460 T;
    typedef intptr_t Diff;
    Diff bottom = last - first;
    for (Diff hole = bottom / 2; 0 < hole; )
    {
        --hole;
        T* position = first + hole;
        T val = *position;
        Diff top = hole;
        Diff idx = 2 * hole + 2;
        Diff h = hole;
        for (; idx < bottom; idx = 2 * idx + 2)
        {
            if (FUN_14259b780(first[idx].key, first[idx - 1].key) < 0)
                --idx;
            first[h] = first[idx];
            h = idx;
        }
        if (idx == bottom)
        {
            first[h] = first[bottom - 1];
            h = bottom - 1;
        }
        Diff anc = (h - 1) / 2;
        for (; top < h && FUN_14259b780(first[anc].key, val.key) < 0; anc = (h - 1) / 2)
        {
            first[h] = first[anc];
            h = anc;
        }
        first[h] = val;
    }
}
}   // namespace f4m_1425a8460

// 1.10.163: 0x1425a86b0
namespace f4m_1425a86b0 {
// One element of the country pair table sorted by the caller: a 16-byte record.
struct StringCountryPair
{
    char m_Bytes[16];
};

// Sorting predicate the caller passes by value; its one byte of state is
// carried through every nested comparison.
struct CountryPairLess
{
    unsigned char m_Value;
};

void FUN_1425a8600(StringCountryPair* first, StringCountryPair* mid, StringCountryPair* last, CountryPairLess pred);

// Median-of-three / median-of-nine pivot selection for small-table quicksort.
// src: PDB 1.10.155
void FUN_1425a86b0(StringCountryPair* first, StringCountryPair* mid, StringCountryPair* last, CountryPairLess pred)
{
    if (40 < last - first)
    {
        // median of nine: sample three elements at each eighth of the range
        size_t step = (last - first + 1) / 8;
        FUN_1425a8600(first, first + step, first + 2 * step, pred);
        FUN_1425a8600(mid - step, mid, mid + step, pred);
        FUN_1425a8600(last - 2 * step, last - step, last, pred);
        FUN_1425a8600(first + step, mid, last - step, pred);
    }
    else
    {
        FUN_1425a8600(first, mid, last, pred);
    }
}
}   // namespace f4m_1425a86b0

// 1.10.163: 0x1425a88f0
namespace f4m_1425a88f0 {
// Compares a heap entry with the inserted element.  src: reasoned name
extern "C" int FUN_14259b780(void* aEntry, void* aValue);

// A 16-byte priority-queue entry.
// src: reasoned name
struct HeapEntry
{
    void* m_pField0;  // +0x00
    void* m_pField8;  // +0x08
};

// Sifts the element up the binary heap from the given position.
// src: reasoned name
void FUN_1425a88f0(HeapEntry* aHeap, long long aIndex, long long aFirst, const HeapEntry* aItem)
{
    long long parent = (aIndex - 1) / 2;
    while (aFirst < aIndex)
    {
        if (FUN_14259b780(aHeap[parent].m_pField0, aItem->m_pField0) >= 0)
            break;
        aHeap[aIndex] = aHeap[parent];
        aIndex = parent;
        parent = (parent - 1) / 2;
    }
    aHeap[aIndex] = *aItem;
}
}   // namespace f4m_1425a88f0

// 1.10.163: 0x1425a8b10
namespace f4m_1425a8b10 {
// FUN_1425a8b10: 156 bytes.
// src: bnet::FixedVector assign-with-move helper (reasoned from disasm + sibling FUN_1425a8fe0).
typedef struct { unsigned __int64 a, b; } Elem;
typedef struct { unsigned char f; } FB;
extern "C" void FUN_1425a8110(Elem*, void*, __int64, Elem*, unsigned char);

void FUN_1425a8b10(Elem* dst, Elem* src, FB flag)
{
    __int64 n = (char*)src - (char*)dst;
    if ((n & 0xfffffffffffffff0LL) > 0x10)
    {
        Elem* tail = src - 1;
        auto call = [&](Elem* t) { FUN_1425a8110(dst, 0, (n - 0x10) >> 4, t, flag.f); };
        for (;;)
        {
            Elem tmp = *tail;
            *tail = *dst;
            call(&tmp);
            --tail;
            n = (char*)tail - (char*)dst + sizeof(Elem);
            if ((n & 0xfffffffffffffff0LL) <= 0x10) break;
        }
    }
}
}   // namespace f4m_1425a8b10

// 1.10.163: 0x1425a8ec0
namespace f4m_1425a8ec0 {
void* FUN_1425a8ec0(void* value)
{
    return value;
}
}   // namespace f4m_1425a8ec0

// 1.10.163: 0x1425a8ed0
namespace f4m_1425a8ed0 {
void* FUN_1425a8ed0(void* value)
{
    return value;
}
}   // namespace f4m_1425a8ed0

// 1.10.163: 0x1425a8ee0
namespace f4m_1425a8ee0 {
// Returns its argument unchanged.
void* FUN_1425a8ee0(void* object)
{
    return object;
}
}   // namespace f4m_1425a8ee0

// 1.10.163: 0x1425a8ef0
namespace f4m_1425a8ef0 {
struct Pair_1425a8ef0 {
    void* first;
    void* second;
};

// Swaps the contents of the two pairs.
void FUN_1425a8ef0(Pair_1425a8ef0* left, Pair_1425a8ef0* right)
{
    Pair_1425a8ef0 saved = *left;
    *left = *right;
    *right = saved;
}
}   // namespace f4m_1425a8ef0
