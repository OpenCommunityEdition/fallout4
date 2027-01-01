#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>

// @f4 0x1417975c0
// hkAllocateStack<KeyCenter2>   hkmemoryrouter.h:370
namespace f4m_1417975d0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1417975d0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_f(int count)
{
    hkLifoAllocator_1417975d0* stack = (hkLifoAllocator_1417975d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_1417975d0

// @f4 0x141797610
// hkAllocateStack<hkRadixSort::SortData32>   hkmemoryrouter.h:370
namespace f4m_141797620 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141797620)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141797620 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_141797620* self, int size);

void* hkAllocateStack_2(int n, const char*) {
    StackAlloc_141797620* s = reinterpret_cast<StackAlloc_141797620*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_141797620

// @f4 0x141797660
// hkAllocateStack<TreeSortData>   hkmemoryrouter.h:370
namespace f4m_141797670 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141797670)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_141797670 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_141797670* self, int size);

void* hkAllocateStack_3(int n, const char*) {
    StackAlloc_141797670* s = reinterpret_cast<StackAlloc_141797670*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_141797670

// @f4 0x1417976b0
// hkAllocateStack<hkAabb16>   hkmemoryrouter.h:370
namespace f4m_1417976c0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1417976c0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_4(int count)
{
    hkLifoAllocator_1417976c0* stack = (hkLifoAllocator_1417976c0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_1417976c0

// @f4 0x141797770
// hkDeallocateStack<KeyCenter2>   hkmemoryrouter.h:383
namespace f4m_141797780 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element_141797780 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x141797780 (hkDeallocateStack<KeyCenter2>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_f(Element_141797780* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_141797780) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_141797780

// @f4 0x1417977e0
// hkDeallocateStack<hkRadixSort::SortData32>   hkmemoryrouter.h:383
namespace f4m_1417977f0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1417977f0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_1417977f0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_1417977f0* self, void* ptr, int size);

void hkDeallocateStack_2(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1417977f0* s = reinterpret_cast<StackAlloc_1417977f0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_1417977f0

// @f4 0x141797850
// hkDeallocateStack<TreeSortData>   hkmemoryrouter.h:383
namespace f4m_141797860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void blockFree(void* p, int numBytes)
	{
		const int nbytes = (numBytes + 15) & ~15;
		if (numBytes <= m_slabSize && static_cast<char*>(p) + nbytes == m_cur && m_firstNonLifoEnd != p)
			m_cur = p;
		else
			slowBlockFree(p, nbytes);
	}

	uint64_t unk00;           // 00
	uint64_t unk08;           // 08
	int m_slabSize;           // 10
	int pad14;                // 14
	void* m_cur;              // 18
	void* m_end;              // 20
	void* m_firstNonLifoEnd;  // 28

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
	static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
	hkLifoAllocator& stack() { return m_stack; }

	hkLifoAllocator m_stack;  // 00
};

struct TreeSortData { uint64_t raw; };

template <class T> void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x141797860
template <>
void hkDeallocateStack<TreeSortData>(TreeSortData* ptr, int n)
{
	const int bytes = (n * static_cast<int>(sizeof(TreeSortData)) + 127) & ~127;
	hkMemoryRouter::getInstance().stack().blockFree(ptr, bytes);
}
}   // namespace f4m_141797860

// @f4 0x1417978c0
// hkDeallocateStack<hkAabb16>   hkmemoryrouter.h:383
namespace f4m_1417978d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void hkLifoAllocator_slowBlockFree(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            hkLifoAllocator_slowBlockFree(this, p, numBytes);
        }
    }
};

struct Element_1417978d0 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x1417978d0 (hkDeallocateStack<hkAabb16>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void hkDeallocateStack_3(Element_1417978d0* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_1417978d0) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_1417978d0

// @f4 0x141797a10
// hkAlgorithm::quickSort<hkRadixSort::SortData32,Less>   hksort.inl:143
namespace f4m_141797a20 {
// src: PC_PDB_2019 0x141797a20

struct TreeSortData;

namespace hkAlgorithm
{
template <typename T>
struct less
{
};
}

// The recursion step's instantiation is reached by its address.
void hkAlgorithm_quickSortRecursive(TreeSortData* pArr, int lo, int hi, hkAlgorithm::less<TreeSortData> cmpLess);

void hkAlgorithm_quickSort(TreeSortData* pArr, int iSize, hkAlgorithm::less<TreeSortData> cmpLess)
{
    if (iSize > 1)
    {
        hkAlgorithm_quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace f4m_141797a20

// @f4 0x141797a50
// hkAlgorithm::quickSort<TreeSortData,hkAlgorithm::less<TreeSortData> >   hksort.inl:143
namespace f4m_141797a60 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void hkAlgorithm_quickSortRecursive_2(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x141797a60
void hkAlgorithm_quickSort_2(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        hkAlgorithm_quickSortRecursive_2(apData, 0, count - 1, less);
}
}   // namespace f4m_141797a60

// @f4 0x141797a90
// hkAlgorithm::quickSort<hkAabb16,hkAlgorithm::less<hkAabb16> >   hksort.inl:143
namespace f4m_141797aa0 {
// src: PC_PDB_2019 0x141797aa0
// hkAlgorithm::quickSort<hkAabb16, hkAlgorithm::less<hkAabb16>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

struct hkAabb16
{
};

template void hkAlgorithm::quickSort<hkAabb16, hkAlgorithm::less<hkAabb16>>(hkAabb16* pArr, int iSize, hkAlgorithm::less<hkAabb16> cmpLess);
}   // namespace f4m_141797aa0
