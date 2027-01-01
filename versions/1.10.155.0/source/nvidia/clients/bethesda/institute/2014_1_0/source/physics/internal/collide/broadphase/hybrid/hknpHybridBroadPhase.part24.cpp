#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141798000
// hkArray<hknpBodyId,hkContainerTempAllocator>::hkArray<hknpBodyId,hkContainerTempAllocator>   hkarray.inl:540
namespace f4m_141798010 {
// The heap every buffer's block comes from.
class Allocator;

extern uint32_t hkContainerTempAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_141798010 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_141798010 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_141798010& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_141798010* hkArray_ctor(ItemArray_141798010* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_141798010::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_141798010::Allocate(*reinterpret_cast<BufferHeap_141798010*>(reinterpret_cast<Allocator*>(&hkContainerTempAllocator_s_alloc)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_141798010::kNotOwned);
    return array;
}
}   // namespace f4m_141798010

// @f4 0x141798350
// hkLocalArray<unsigned char>::hkLocalArray<unsigned char>   hklocalarray.h:35
namespace f4m_141798360 {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator_141798360 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray_141798360 {
    uint8_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint8_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray_141798360(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x141798360
hkLocalArray_141798360::hkLocalArray_141798360(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint8_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator_141798360* lifo = static_cast<hkLifoAllocator_141798360*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint8_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint8_t*>(cur);
        } else {
            mem = static_cast<uint8_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141798360

// @f4 0x141798460
// hkLocalBuffer<unsigned int>::hkLocalBuffer<unsigned int>   hklocalbuffer.h:69
namespace f4m_141798470 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141798470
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

struct Elem_141798470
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

template class hkLocalBuffer<Elem_141798470>;
}   // namespace f4m_141798470

// @f4 0x1417984c0
// hkLocalBuffer<KeyCenter2>::hkLocalBuffer<KeyCenter2>   hklocalbuffer.h:69
namespace f4m_1417984d0 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct hkLifoAllocator_1417984d0
{
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20
};

void* hkLifoAllocator_allocateFromNewSlab(hkLifoAllocator_1417984d0* allocator, int size);

struct KeyCenter2
{
    char data[16];
};

struct hkLocalBuffer_1417984d0
{
    KeyCenter2* data;       // 0x00
    int size;               // 0x08

    hkLocalBuffer_1417984d0* hkLocalBuffer_ctor(int capacity, const char* what);
};

hkLocalBuffer_1417984d0* hkLocalBuffer_1417984d0::hkLocalBuffer_ctor(int capacity, const char* what)
{
    hkLifoAllocator_1417984d0* a = (hkLifoAllocator_1417984d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = (capacity * 16 + 127) & ~127;
    char* p = a->cur;
    char* next = p + bytes;
    if (bytes > a->slabSize || next > a->end)
        p = (char*)hkLifoAllocator_allocateFromNewSlab(a, bytes);
    else
        a->cur = next;
    data = (KeyCenter2*)p;
    size = capacity;
    return this;
}
}   // namespace f4m_1417984d0

// @f4 0x141798520
// hkLocalBuffer<TreeSortData>::hkLocalBuffer<TreeSortData>   hklocalbuffer.h:69
namespace f4m_141798530 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks come off the top of the current slab.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
            m_cur = nextPtr;
        else
            ret = allocateFromNewSlab(numBytes);
        return ret;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}

struct TreeSortData {
    uint32_t m_key;
    int m_index;
};

template <typename T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x141798530
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    this->m_data = hkAllocateStack<T>(capacity, what);
    this->m_size = capacity;
}

template class hkLocalBuffer<TreeSortData>;
}   // namespace f4m_141798530

// @f4 0x141798580
// hkLocalBuffer<hkAabb16>::hkLocalBuffer<hkAabb16>   hklocalbuffer.h:69
namespace f4m_141798590 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks come off the top of the current slab.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(m_cur) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end)
            m_cur = nextPtr;
        else
            ret = allocateFromNewSlab(numBytes);
        return ret;
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long hkMemoryRouter_s_memoryRouter;
};

template <typename TYPE>
TYPE* hkAllocateStack(int n, const char* what)
{
    hkMemoryRouter& a = hkMemoryRouter::getInstance();
    return static_cast<TYPE*>(a.stack().fastBlockAlloc((n * static_cast<int>(sizeof(TYPE)) + 127) & ~127));
}

struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key1;
};

template <typename T>
class hkFixedArray {
public:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x141798590
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    this->m_data = hkAllocateStack<T>(capacity, what);
    this->m_size = capacity;
}

template class hkLocalBuffer<hkAabb16>;
}   // namespace f4m_141798590

// @f4 0x1417985e0
// hkLocalBuffer<hknpBodyId>::hkLocalBuffer<hknpBodyId>   hklocalbuffer.h:69
namespace f4m_1417985f0 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1417985f0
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

struct Elem_1417985f0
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

template class hkLocalBuffer<Elem_1417985f0>;
}   // namespace f4m_1417985f0

// @f4 0x141798e40
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *,hkContainerHeapAllocator>::~hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141798e50 {
// src: PC_PDB_2019 0x140060630 (twin 0x141798e50)

struct hkMemoryAllocator_141798e50 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141798e50 {
    uint64_t f;
};

template <typename T>
struct hkArray_141798e50 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798e50*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798e50<Elem_141798e50>;
}   // namespace f4m_141798e50

// @f4 0x141798ea0
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerHeapAllocator>::~hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerHeapAll   hkarray.inl:533
namespace f4m_141798eb0 {
// src: PC_PDB_2019 0x141798eb0
// hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*,
//         hkContainerHeapAllocator>::~hkArray
// Releases the array's element storage and leaves the array empty and non-owning.

// The allocator interface the engine's containers release storage through.
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// The heap allocator the container templates use.
struct hkContainerHeapAllocator
{
	class Allocator : public hkMemoryAllocator
	{
	public:
		virtual void* blockAlloc(int numBytes);
		virtual void blockFree(void* p, int numBytes);
		virtual void* bufAlloc(int& reqNumBytesInOut);
		virtual void bufFree(void* p, int numBytes);
	};
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

struct hkAabb16
{
};

template <typename T0, typename T1, typename T2>
class hknpHybridAabbTree
{
public:
	struct Node
	{
	};
};

template <typename T, typename Allocator>
class hkArray
{
public:
	~hkArray();

	T* m_data;                // 0x0
	int m_size;               // 0x8
	int m_capacityAndFlags;   // 0xc
};

template <typename T, typename Allocator>
hkArray<T, Allocator>::~hkArray()
{
	int capacityAndFlags = m_capacityAndFlags;
	m_size = 0;
	if (capacityAndFlags >= 0)
	{
		hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
		allocator.bufFree(m_data, (capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = (int)0x80000000;
}

template class hkArray<hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::Node const*, hkContainerHeapAllocator>;
}   // namespace f4m_141798eb0

// @f4 0x141798f00
// hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerTempAllocator>::~hkArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,hkContainerTempAll   hkarray.inl:533
namespace f4m_141798f10 {
// src: PC_PDB_2019 0x140060630 (twin 0x141798f10)

struct hkMemoryAllocator_141798f10 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141798f10 {
    uint64_t f;
};

template <typename T>
struct hkArray_141798f10 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798f10*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798f10<Elem_141798f10>;
}   // namespace f4m_141798f10

// @f4 0x141798f60
// hkArray<BuildWorkStruct,hkContainerTempAllocator>::~hkArray<BuildWorkStruct,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141798f70 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141798f70)

struct hkMemoryAllocator_141798f70 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141798f70 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141798f70 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141798f70() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798f70*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798f70<Elem_141798f70>;
}   // namespace f4m_141798f70

// @f4 0x141798fc0
// hkArray<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData,hkContainerTempAllocator>::~hkArray<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141798fd0 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141798fd0)

struct hkMemoryAllocator_141798fd0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141798fd0 {
    uint32_t f[5];
};

template <typename T>
struct hkArray_141798fd0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141798fd0() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141798fd0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141798fd0<Elem_141798fd0>;
}   // namespace f4m_141798fd0
