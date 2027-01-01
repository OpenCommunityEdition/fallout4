#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>
#include <cstdint>
#include <new>

// @f4 0x14175fed0
// hkAlignedAllocate<hknpMotion>   hkmemoryrouter.h:304
namespace f4m_14175fee0 {
extern int hkMemoryRouter_s_memoryRouter;

void hkMemoryRouter_alignedAlloc(void* threadData, int shiftedIndex, int value);

void hkAlignedAllocate_f(int value, int index)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int shiftedIndex = index << 7;
    return hkMemoryRouter_alignedAlloc(*(void**)((char*)tls + 0x58), shiftedIndex, value);
}
}   // namespace f4m_14175fee0

// @f4 0x14175ff10
// hkAlignedDeallocate<hknpMotion>   hkmemoryrouter.h:312
namespace f4m_14175ff20 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkMemoryRouter_alignedFree(uint64_t, uint64_t);

void hkAlignedDeallocate_f(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  hkMemoryRouter_alignedFree((uint64_t)(*(uint64_t *)(value1 + 0x58)), (uint64_t)(argument1));
  return;
}
}   // namespace f4m_14175ff20

// @f4 0x14175ff40
// hkAllocateStack<hknpMotionId>   hkmemoryrouter.h:372
namespace f4m_14175ff50 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14175ff50)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14175ff50 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(StackAlloc_14175ff50* self, int size);

void* hkAllocateStack_f(int n, const char*) {
    StackAlloc_14175ff50* s = reinterpret_cast<StackAlloc_14175ff50*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return hkLifoAllocator_allocateFromNewSlab(s, sz);
}
}   // namespace f4m_14175ff50

// @f4 0x14175ff90
// hkDeallocateStack<hknpMotionId>   hkmemoryrouter.h:385
namespace f4m_14175ffa0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14175ffa0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct StackAlloc_14175ffa0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void hkLifoAllocator_slowBlockFree(StackAlloc_14175ffa0* self, void* ptr, int size);

void hkDeallocateStack_f(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc_14175ffa0* s = reinterpret_cast<StackAlloc_14175ffa0*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    hkLifoAllocator_slowBlockFree(s, ptr, aligned);
}
}   // namespace f4m_14175ffa0

// @f4 0x141760020
// hkAlgorithm::quickSort<hknpMotionId,hkAlgorithm::less<hknpMotionId> >   hksort.inl:143
namespace f4m_141760030 {
// src: PC_PDB_2019 0x141760030
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// One motion id the sort orders.
struct hknpMotionId;

// The comparison functor the sort carries along.
struct MotionIdLess
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive(hknpMotionId* pArr, int lo, int hi, MotionIdLess cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort(hknpMotionId* pArr, int iSize, MotionIdLess cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_141760030

// @f4 0x1417601c0
// hkLocalBuffer<hknpMotionId>::hkLocalBuffer<hknpMotionId>   hklocalbuffer.h:69
namespace f4m_1417601d0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1417601d0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	void* allocate(int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		char* pResult = m_pCur;
		char* pNewCur = pResult + iSize;
		if (iSize > m_iBlockSize || pNewCur > m_pBlockEnd)
			return allocateFromNewSlab(iSize);
		m_pCur = pNewCur;
		return pResult;
	}

	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char* m_pBlockEnd;
	void* m_pBlockStart;

protected:
	void* allocateFromNewSlab(int numBytes);
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_1417601d0
{
	char m_pad[4];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	hkLocalBuffer(int iSize, const char* pName)
	{
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		m_pData = (T*)pAlloc->allocate(iSize * (int)sizeof(T));
		m_iSize = iSize;
	}

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_1417601d0>;
}   // namespace f4m_1417601d0

// @f4 0x141760380
// hkArray<hknpMotion,hkContainerHeapAllocator>::~hkArray<hknpMotion,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141760390 {
// src: PC_PDB_2019 0x140060630 (twin 0x141760390)

struct hkMemoryAllocator_141760390 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141760390 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141760390 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760390*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141760390<Elem_141760390>;
}   // namespace f4m_141760390

// @f4 0x141760400
// hkLocalBuffer<hknpMotionId>::~hkLocalBuffer<hknpMotionId>   hklocalbuffer.h:76
namespace f4m_141760410 {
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

struct Element_141760410 {
    char bytes[0x4];
};

struct Buffer_141760410 {
    Element_141760410* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x141760410 (hkLocalBuffer<hknpMotionId>::~hkLocalBuffer<hknpMotionId>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void hkLocalBuffer_dtor(Buffer_141760410* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(Element_141760410) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(p, numBytes);
}
}   // namespace f4m_141760410

// @f4 0x1417604d0
// hknpMotionManager::CellData::operator delete   hknpmotionmanager.h:169
namespace f4m_1417604e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, uint64_t __formal)
    {
        if (p)
        {
            hkMemoryRouter& memoryRouter = hkMemoryRouter::getInstance();
            memoryRouter.heap().blockFree(p, 0x10);
        }
    }
    virtual ~hkReferencedObject() {}
};

void hknpMotionManager_CellData_op_delete(void* p, uint64_t __formal)
{
    hkReferencedObject::operator delete(p, __formal);
}
}   // namespace f4m_1417604e0

// @f4 0x141760580
// hknpMotionManager::CellData::`scalar deleting destructor'
namespace f4m_141760590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct HeapAlloc {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void* p, uint32_t size);
};

extern "C" void* hkContainerHeapAllocator_s_alloc[];

struct TlsAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    TlsAlloc* alloc58;
};

struct hkArr {
    void* data;
    uint32_t size;
    uint32_t capAndFlags;
};

hkArr* target_141760590(hkArr* self, uint32_t flags) {
    uint32_t cap = self->capAndFlags;
    self->size = 0;
    if ((cap & 0x80000000u) == 0) {
        reinterpret_cast<HeapAlloc*>(hkContainerHeapAllocator_s_alloc)->Free(self->data, static_cast<uint32_t>((cap & 0x3fffffffu) * static_cast<size_t>(4)));
    }
    self->data = nullptr;
    self->capAndFlags = 0x80000000u;
    if (flags & 1) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x10);
    }
    return self;
}
}   // namespace f4m_141760590

// @f4 0x1417606d0
// hkArrayBase<hknpMotion>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_1417606e0 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1417606e0)

struct hkMemoryAllocator_1417606e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1417606e0 {
    uint64_t f[16];
};

template <typename T>
struct hkArrayBase_1417606e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1417606e0& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1417606e0<Elem_1417606e0>;
}   // namespace f4m_1417606e0

// @f4 0x141760a80
// hkArray<hknpMotion,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141760a90 {
// src: PC_PDB_2019 0x140060630 (twin 0x141760a90)

struct hkMemoryAllocator_141760a90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141760a90 {
    uint64_t f[16];
};

template <typename T>
struct hkArray_141760a90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141760a90*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141760a90<Elem_141760a90>;
}   // namespace f4m_141760a90

// @f4 0x141760bf0
// hkArray<hknpMotionId,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141760c00 {
struct HashSlot_141763e10;
struct HashTable_141763e10;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141763e10*,void*,HashTable_141763e10*,int,int);

HashSlot* hkArray_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141763e10*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_141763e10*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141760c00

// @f4 0x141760de0
// hkPadSpu<hknpMotionId *>::val   hkbasetypes.h:868
namespace f4m_141760df0 {
// src: PC_PDB_2019 0x141760df0  hkPadSpu<hknpMotionId*>::val
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* val() const;
};

void* hkPadSpu::val() const
{
    return ptr;
}
}   // namespace f4m_141760df0
