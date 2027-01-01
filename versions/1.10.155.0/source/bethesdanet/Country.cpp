#include "f4_common.h"
#include <new>
#include <algorithm>
#include <utility>
#include <stdint.h>

// @f4 0x1425a8060
// ??$LowerBound@V?$FixedVector@UStringCountryPair@?A0x46af65c9@bnet@@$0ON@$0A@V?$StdAllocator@UStringCountryPair@?A0x46af65c9@bnet@@@_impl@3@@_impl@bnet@@PEBDV?$MemberComparer@UStringCountryPair@?A0x46a
namespace f4m_1425a8070 {
extern "C" void FUN_1425a83c0(void* self, void* end, void* r8, uint32_t r9d, uint64_t zero);

extern "C" void FUN_1425a8060(void* self, void* rdx, uint32_t* r8)
{
    uint64_t count = *reinterpret_cast<uint64_t*>(self);
    uint32_t value = *r8;
    void* end = reinterpret_cast<uint8_t*>(self) + 8 + (count << 4);
    void* start = reinterpret_cast<uint8_t*>(self) + 8;
    FUN_1425a83c0(start, end, rdx, value, 0);
}
}   // namespace f4m_1425a8070

// @f4 0x1425a8100
// ??$_Adjust_heap@PEAUStringCountryPair@?A0x46af65c9@bnet@@_JU123@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@_J1$$QEAU123@V<lambda_570381085bf2fcca0950
namespace f4m_1425a8110 {
struct HeapEntry_1425a8110
{
    uint64_t unk00;                     
    uint64_t unk08;                     
};

int impl_StringUtil_Compare(uint64_t first, uint64_t second);

void FUN_1425a8100(HeapEntry_1425a8110* heap, int64_t hole, int64_t count, HeapEntry_1425a8110* value)
{
    int64_t child = 2 * (hole + 1);
    int64_t top = hole;
    while (child < count)
    {
        if (impl_StringUtil_Compare(heap[child].unk00, heap[child - 1].unk00) < 0)
            --child;
        heap[hole] = heap[child];
        hole = child;
        child = 2 * (hole + 1);
    }
    if (child == count)
    {
        heap[hole] = heap[count - 1];
        hole = count - 1;
    }
    int64_t parent = (hole - 1) / 2;
    while (top < hole)
    {
        if (impl_StringUtil_Compare(heap[parent].unk00, value->unk00) >= 0)
            break;
        heap[hole] = heap[parent];
        hole = parent;
        parent = (hole - 1) / 2;
    }
    heap[hole] = *value;
}
}   // namespace f4m_1425a8110

// @f4 0x1425a8390
// ??$_Insertion_sort@PEAUStringCountryPair@?A0x46af65c9@bnet@@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@0V<lambda_570381085bf2fcca0950c86bd697a111>@@@
namespace f4m_1425a83a0 {
struct Reference { void *value; };
void FUN_1425a8280(void *a, void *b, void *c, bool flag);

void FUN_1425a8390(void *a, Reference unused, void *c)
{
    FUN_1425a8280(a, unused.value, c, false);
}
}   // namespace f4m_1425a83a0

// @f4 0x1425a85f0
// ??$_Med3@PEAUStringCountryPair@?A0x46af65c9@bnet@@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@00V<lambda_570381085bf2fcca0950c86bd697a111>@@@Z
namespace f4m_1425a8600 {
int32_t impl_StringUtil_Compare(const void* a_lhs, const void* a_rhs);  // compare keys

struct SortPair
{
	const void* key;    // 00
	void*       value;  // 08
};

inline bool KeyLess(const SortPair& a_lhs, const SortPair& a_rhs)
{
	return impl_StringUtil_Compare(a_lhs.key, a_rhs.key) < 0;
}

void FUN_1425a85f0(SortPair* a_first, SortPair* a_mid, SortPair* a_last)
{
	if (KeyLess(*a_mid, *a_first))
		std::swap(*a_mid, *a_first);
	if (KeyLess(*a_last, *a_mid)) {
		std::swap(*a_last, *a_mid);
		if (KeyLess(*a_mid, *a_first))
			std::swap(*a_mid, *a_first);
	}
}
}   // namespace f4m_1425a8600

// @f4 0x1425a87f0
// ??$_Pop_heap@PEAUStringCountryPair@?A0x46af65c9@bnet@@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@0V<lambda_570381085bf2fcca0950c86bd697a111>@@@Z
namespace f4m_1425a8800 {
uint64_t FUN_1425a8100(uint64_t, uint32_t, uint64_t, uint64_t, uint8_t);

uint64_t FUN_1425a87f0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 - 0x10);
    localState1.value1 = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2 - 0x8);
    localState1.value2 = value3;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg2 - 0x10) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg2 - 0x8) = value7;
    const uint64_t callResult1 = FUN_1425a8100(arg1, 0, static_cast<uint64_t>((static_cast<int64_t>(((arg2 - arg1) - 16)) >> 4)), reinterpret_cast<uintptr_t>(&localState1), static_cast<uint8_t>(arg3));
    return callResult1;
}
}   // namespace f4m_1425a8800

// @f4 0x1425a8840
// ??$_Pop_heap@PEAUStringCountryPair@?A0x46af65c9@bnet@@_JU123@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@00$$QEAU123@V<lambda_570381085bf2fcca0950c86b
namespace f4m_1425a8850 {
// A 16-byte element.
struct Element_1425a8850
{
    void* unk00;
    void* unk08;
};

// A comparison functor passed by value.
struct Less_1425a8850
{
    bool unused;
};

void FUN_1425a8100(Element_1425a8850* first, int start, int64_t count, void* d, Less_1425a8850 pred);

// Copies the first element out, then processes the range.
void FUN_1425a8840(Element_1425a8850* first, Element_1425a8850* last, Element_1425a8850* out, void* d, Less_1425a8850 pred)
{
    *out = *first;
    FUN_1425a8100(first, 0, last - first, d, pred);
}
}   // namespace f4m_1425a8850

// @f4 0x1425a8880
// ??$_Pop_heap_0@PEAUStringCountryPair@?A0x46af65c9@bnet@@U123@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@0V<lambda_570381085bf2fcca0950c86bd697a111>@@
namespace f4m_1425a8890 {
// A heap element holds a country string plus its associated data. // src: PDB 1.10.155
struct CountryStringPair {
    __int64 value0;
    __int64 value1;
};

// Stateless comparison functor captured by the caller. // src: PDB 1.10.155
struct CountryPairComparator {
    char state;
};

extern "C" void FUN_1425a8100(CountryStringPair* first, __int64 holeIndex, __int64 bottom,
                              CountryStringPair* value, CountryPairComparator comp);

// std::_Pop_heap_0 over country/string pairs: move the last element to the root and sift it down.
// src: PDB 1.10.155
void FUN_1425a8880(CountryStringPair* first, CountryStringPair* last, CountryPairComparator comp,
                   CountryStringPair* result)
{
    CountryStringPair value;
    value = last[-1];
    last[-1] = *first;
    FUN_1425a8100(first, 0, ((char*)last - (char*)first - 16) >> 4, &value, comp);
}
}   // namespace f4m_1425a8890

// @f4 0x1425a89b0
// ??$_Sort@PEAUStringCountryPair@?A0x46af65c9@bnet@@_JV<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@0_JV<lambda_570381085bf2fcca0950c86bd697a111>@@@Z
namespace f4m_1425a89c0 {
struct SortEntry {
    uint64_t uiKey;
    uint64_t uiValue;
};

struct SortPredicate {
};

struct SortRange {
    SortEntry* first;
    SortEntry* second;
};

SortRange FUN_1425a8bc0(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred);                               // std::_Unguarded_partition
void FUN_1425a8280(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred, SortEntry*);                        // std::_Insertion_sort1
void FUN_1425a8450(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred, int64_t*, SortEntry*);              // std::_Make_heap
void FUN_1425a8b00(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred);                                    // std::sort_heap

inline void MakeHeap(SortEntry* apFirst, SortEntry* apLast, SortPredicate aPred) {
    if (1 < apLast - apFirst)
        FUN_1425a8450(apFirst, apLast, aPred, 0, 0);
}

// std::_Sort<SortEntry*, __int64, SortPredicate>: introsort (quicksort, heap sort after too many divisions, insertion sort for small ranges).
void FUN_1425a89b0(SortEntry* apFirst, SortEntry* apLast, int64_t aiIdeal, SortPredicate aPred) {
    int64_t iCount;
    for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
        SortRange kMid = FUN_1425a8bc0(apFirst, apLast, aPred);
        aiIdeal /= 2, aiIdeal += aiIdeal / 2;
        if (kMid.first - apFirst < apLast - kMid.second) {
            FUN_1425a89b0(apFirst, kMid.first, aiIdeal, aPred);
            apFirst = kMid.second;
        } else {
            FUN_1425a89b0(kMid.second, apLast, aiIdeal, aPred);
            apLast = kMid.first;
        }
    }
    if (32 < iCount) {
        MakeHeap(apFirst, apLast, aPred);
        FUN_1425a8b00(apFirst, apLast, aPred);
    } else if (1 < iCount) {
        FUN_1425a8280(apFirst, apLast, aPred, 0);
    }
}
}   // namespace f4m_1425a89c0

// @f4 0x1425a8f00
// ??$lower_bound@PEBUStringCountryPair@?A0x46af65c9@bnet@@PEBDV?$MemberComparer@UStringCountryPair@?A0x46af65c9@bnet@@PEBD@AlgorithmUtil@_impl@3@@std@@YAPEBUStringCountryPair@?A0x46af65c9@bnet@@PEBU123@
namespace f4m_1425a8f10 {
void FUN_1425a83c0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1425a8f00(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1425a83c0(auiArg0, auiArg1, auiArg2, auiArg3, 0);
}
}   // namespace f4m_1425a8f10

// @f4 0x1425a8f20
// ??$make_heap@PEAUStringCountryPair@?A0x46af65c9@bnet@@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@0V<lambda_570381085bf2fcca0950c86bd697a111>@@@Z
namespace f4m_1425a8f30 {
uint64_t FUN_1425a8450(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t);

uint64_t FUN_1425a8f20(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (static_cast<int64_t>(((arg2 - arg1) & 0xfffffffffffffff0ULL)) <= static_cast<int64_t>(16)) {
        return ((arg2 - arg1) & 0xfffffffffffffff0ULL);
    }
    const uint64_t callResult1 = FUN_1425a8450(arg1, arg2, arg3, 0, 0);
    return callResult1;
}
}   // namespace f4m_1425a8f30

// @f4 0x1425a8f80
// ??$sort@PEAUStringCountryPair@?A0x46af65c9@bnet@@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@0V<lambda_570381085bf2fcca0950c86bd697a111>@@@Z
namespace f4m_1425a8f90 {
struct FUN_1425a8f90_Element
{
    uint64_t a;
    uint64_t b;
};

struct FUN_1425a8f90_Less
{
    uint8_t unused;
};

void FUN_1425a89b0(FUN_1425a8f90_Element* first, FUN_1425a8f90_Element* last, ptrdiff_t count, FUN_1425a8f90_Less pred);

// Reasoned: std::sort-style entry: sorts the range with the element count.
void FUN_1425a8f80(FUN_1425a8f90_Element* first, FUN_1425a8f90_Element* last, FUN_1425a8f90_Less pred)
{
    FUN_1425a89b0(first, last, last - first, pred);
}
}   // namespace f4m_1425a8f90

// @f4 0x1425a8fa0
// ??$sort_heap@PEAUStringCountryPair@?A0x46af65c9@bnet@@V<lambda_570381085bf2fcca0950c86bd697a111>@@@std@@YAXPEAUStringCountryPair@?A0x46af65c9@bnet@@0V<lambda_570381085bf2fcca0950c86bd697a111>@@@Z
namespace f4m_1425a8fb0 {
// FUN_1425a8fa0: a sort entry point: passes the range and the (empty) comparison object on to FUN_1425a8b00. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

struct Less_1425a8fb0 {
};

void FUN_1425a8b00(void* a_first, void* a_last, Less_1425a8fb0 a_pred);

void FUN_1425a8fa0(void* a_first, void* a_last, Less_1425a8fb0 a_pred)
{
    FUN_1425a8b00(a_first, a_last, a_pred);
}
}   // namespace f4m_1425a8fb0

// @f4 0x1425a8fd0
// ??0?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425a8fe0 {
// src: PC_PDB_2019 0x1425a8fe0
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425a8fe0 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425a8fe0();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1425a8fe0::FixedVectorImpl2_1425a8fe0()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425a8fe0

// @f4 0x1425a9010
// ??0?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@PEBD@Z
namespace f4m_1425a9020 {
// src: PC_PDB_2019 0x1425a9020
struct FixedVectorBase
{
	void* volatile m_p0;
	void* volatile m_p1;
	void* m_p2;

	FixedVectorBase() : m_p0(0), m_p1(0), m_p2(0) {}
	~FixedVectorBase();
};

struct FixedVectorImpl2_1425a9020 : FixedVectorBase
{
	void* m_p3;
	unsigned char m_b0;

	FixedVectorImpl2_1425a9020();
};

void detail_FixedString_Append(void* apThis);

FixedVectorImpl2_1425a9020::FixedVectorImpl2_1425a9020()
{
	m_p3 = 0;
	m_b0 = 0;
	m_p1 = m_p0;
	detail_FixedString_Append(this);
}
}   // namespace f4m_1425a9020

// @f4 0x1425a90d0
// ??1?$FixedString@$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_impl@bnet@@QEAA@XZ
namespace f4m_1425a90e0 {
struct ArrayBuffer
{
    void* data;
    uint64_t size;
    uint64_t capacity;
};

typedef void (*DataReleaser)(void* data);

extern DataReleaser DAT_1465a34c0;

void impl_FixedString_dtor(ArrayBuffer* buffer)
{
    if (buffer->data != NULL)
    {
        DAT_1465a34c0(buffer->data);
        buffer->data = NULL;
        buffer->size = 0;
        buffer->capacity = 0;
    }
}
}   // namespace f4m_1425a90e0

// @f4 0x1425a9100
// ??1?$FixedString@D$0CI@$00$00V?$StdAllocator@D@_impl@bnet@@@_detail@_impl@bnet@@QEAA@XZ
namespace f4m_1425a9110 {
extern "C" __declspec(dllimport) void __stdcall FUN_1465a34c0(void*);

struct Object
{
    void* field1;
    void* field2;
    void* field3;
};

void detail_FixedString_dtor(Object* apArg1)
{
    void* ptr = apArg1->field1;
    if (ptr) {
        FUN_1465a34c0(ptr);
        apArg1->field1 = nullptr;
        apArg1->field2 = nullptr;
        apArg1->field3 = nullptr;
    }
}
}   // namespace f4m_1425a9110
