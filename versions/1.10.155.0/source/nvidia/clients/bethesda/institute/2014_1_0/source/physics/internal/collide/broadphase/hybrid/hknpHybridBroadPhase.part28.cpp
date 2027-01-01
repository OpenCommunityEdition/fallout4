#include "f4_common.h"
#include <cstdint>
#include <Windows.h>
#include <intrin.h>

// @f4 0x141795100
// hkMemoryAllocator::_bufAlloc<hknpBodyId>   hkmemoryallocator.h:187
namespace f4m_141795110 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* hkMemoryAllocator_bufAlloc(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace f4m_141795110

// @f4 0x141799020
// hkArray<OptimizeStruct,hkContainerTempAllocator>::~hkArray<OptimizeStruct,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_141799030 {
// src: PC_PDB_2019 0x140060630 (twin 0x141799030)

struct hkMemoryAllocator_141799030 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141799030 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141799030 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141799030*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141799030<Elem_141799030>;
}   // namespace f4m_141799030

// @f4 0x141799080
// hkArray<hkRadixSort::SortData32,hkContainerHeapAllocator>::~hkArray<hkRadixSort::SortData32,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141799090 {
// src: PC_PDB_2019 0x140060630 (twin 0x141799090)

struct hkMemoryAllocator_141799090 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141799090 {
    uint64_t f;
};

template <typename T>
struct hkArray_141799090 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141799090*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141799090<Elem_141799090>;
}   // namespace f4m_141799090

// @f4 0x1417990e0
// hkArray<UpdateWorkStruct,hkContainerTempAllocator>::~hkArray<UpdateWorkStruct,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1417990f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
struct UpdateWorkStruct { uint64_t a, b, c; };

// src: PC_PDB_2019 0x1417990f0
template <>
hkArray<UpdateWorkStruct, hkContainerTempAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_1417990f0

// @f4 0x141799330
// hkInplaceArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *,32,hkContainerHeapAllocator>::~hkInplaceArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node *,32,hkContaine   hkarray.h:389
namespace f4m_141799340 {
// src: PC_PDB_2019 0x140060630 (twin 0x141799340)

struct hkMemoryAllocator_141799340 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141799340 {
    uint64_t f;
};

template <typename T>
struct hkArray_141799340 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141799340*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141799340<Elem_141799340>;
}   // namespace f4m_141799340

// @f4 0x141799390
// hkInplaceArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,128,hkContainerTempAllocator>::~hkInplaceArray<hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::Node const *,   hkarray.h:389
namespace f4m_1417993a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417993a0)

struct hkMemoryAllocator_1417993a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417993a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417993a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417993a0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417993a0<Elem_1417993a0>;
}   // namespace f4m_1417993a0

// @f4 0x1417993f0
// hkInplaceArray<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData,32,hkContainerTempAllocator>::~hkInplaceArray<TraverseHelper<unsigned int,unsigned int,hkAabb16>::LevelData,32,hkContainerT   hkarray.h:389
namespace f4m_141799400 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray();
    T m_storage[N];
};
struct hkAabb16 { uint16_t m_min[4]; uint16_t m_max[4]; };
template <class A, class B, class C> struct TraverseHelper { struct LevelData { uint32_t a, b, c, d, e; }; };
typedef TraverseHelper<unsigned int, unsigned int, hkAabb16>::LevelData TLevelData;

// src: PC_PDB_2019 0x141799400
template <>
hkInplaceArray<TLevelData, 32, hkContainerTempAllocator>::~hkInplaceArray() {
}
}   // namespace f4m_141799400

// @f4 0x141799450
// hkInplaceArray<UpdateWorkStruct,64,hkContainerTempAllocator>::~hkInplaceArray<UpdateWorkStruct,64,hkContainerTempAllocator>   hkarray.h:389
namespace f4m_141799460 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141799460)

struct hkMemoryAllocator_141799460 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_141799460 {
    uint64_t f[3];
};

template <typename T>
struct hkArray_141799460 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141799460() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141799460*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141799460<Elem_141799460>;
}   // namespace f4m_141799460

// @f4 0x1417994b0
// hkInplaceArray<hknpBodyId,64,hkContainerHeapAllocator>::~hkInplaceArray<hknpBodyId,64,hkContainerHeapAllocator>   hkarray.h:389
namespace f4m_1417994c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417994c0)

struct hkMemoryAllocator_1417994c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417994c0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1417994c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417994c0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417994c0<Elem_1417994c0>;
}   // namespace f4m_1417994c0

// @f4 0x141799510
// hkInplaceArrayAligned16<OptimizeStruct,64,hkContainerTempAllocator>::~hkInplaceArrayAligned16<OptimizeStruct,64,hkContainerTempAllocator>   hkarray.h:433
namespace f4m_141799520 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <typename T, unsigned N, typename Allocator>
class hkInplaceArrayAligned16 : public hkArray<T, Allocator> {
public:
    ~hkInplaceArrayAligned16();
    int m_padding;                                     // 10
    __declspec(align(16)) uint8_t m_storage[N * sizeof(T)];   // 20
};
struct OptimizeStruct {
    uint64_t a, b, c, d;
};

// src: PC_PDB_2019 0x141799520
template <>
hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator>::~hkInplaceArrayAligned16() {
}
}   // namespace f4m_141799520

// @f4 0x141799570
// hkInplaceArrayAligned16<hkAabb16,64,hkContainerHeapAllocator>::~hkInplaceArrayAligned16<hkAabb16,64,hkContainerHeapAllocator>   hkarray.h:433
namespace f4m_141799580 {
// src: PC_PDB_2019 0x140060630 (twin 0x141799580)

struct hkMemoryAllocator_141799580 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141799580 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_141799580 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141799580*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141799580<Elem_141799580>;
}   // namespace f4m_141799580

// @f4 0x141799740
// hkLocalBuffer<unsigned int>::~hkLocalBuffer<unsigned int>   hklocalbuffer.h:76
namespace f4m_141799750 {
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

struct Element_141799750 {
    char bytes[0x4];
};

struct Buffer_141799750 {
    Element_141799750* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x141799750 (hkLocalBuffer<unsigned int>::~hkLocalBuffer<unsigned int>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void hkLocalBuffer_dtor(Buffer_141799750* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(Element_141799750) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(p, numBytes);
}
}   // namespace f4m_141799750

// @f4 0x1417997b0
// hkLocalBuffer<KeyCenter2>::~hkLocalBuffer<KeyCenter2>   hklocalbuffer.h:76
namespace f4m_1417997c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
template <class T>
void hkDeallocateStack(T* ptr, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(ptr, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
struct KeyCenter2 { uint64_t m_key; float m_center[2]; };
template <class T>
class hkLocalBuffer {
public:
    ~hkLocalBuffer();
    T* m_p;
    int m_size;
};

// src: PC_PDB_2019 0x1417997c0
template <>
hkLocalBuffer<KeyCenter2>::~hkLocalBuffer() {
    hkDeallocateStack(m_p, m_size);
}
}   // namespace f4m_1417997c0

// @f4 0x141799820
// hkLocalBuffer<TreeSortData>::~hkLocalBuffer<TreeSortData>   hklocalbuffer.h:76
namespace f4m_141799830 {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141799830
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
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
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem_141799830
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem_141799830>;
}   // namespace f4m_141799830

// @f4 0x141799890
// hkLocalBuffer<hkAabb16>::~hkLocalBuffer<hkAabb16>   hklocalbuffer.h:76
namespace f4m_1417998a0 {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};
struct hkAabb16 { unsigned short m_min[4]; unsigned short m_max[4]; };

// src: PC_PDB_2019 0x1417998a0
template <>
hkLocalBuffer<hkAabb16>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkAabb16)) + 127) & ~127;
    hkAabb16* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_1417998a0

// @f4 0x141799900
// hkLocalBuffer<hknpBodyId>::~hkLocalBuffer<hknpBodyId>   hklocalbuffer.h:76
namespace f4m_141799910 {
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

struct Element_141799910 {
    char bytes[0x4];
};

struct Buffer_141799910 {
    Element_141799910* m_p;  // 00
    int m_size;       // 08
};

// src: PC_PDB_2019 0x141799910 (hkLocalBuffer<hknpBodyId>::~hkLocalBuffer<hknpBodyId>)
// Frees the buffer's stack (LIFO) allocation: pops it when it is the top block, otherwise the slow path.
void hkLocalBuffer_dtor_2(Buffer_141799910* buffer)
{
    void* p = buffer->m_p;
    int numBytes = (buffer->m_size * (int)sizeof(Element_141799910) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->fastBlockFree(p, numBytes);
}
}   // namespace f4m_141799910

// @f4 0x141799970
// hkRefPtr<hknpBroadPhaseConfig const >::~hkRefPtr<hknpBroadPhaseConfig const >   hkrefptr.inl:61
namespace f4m_141799980 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141799980 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141799980();
};

hkRefPtr_141799980::~hkRefPtr_141799980() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141799980

// @f4 0x141799d80
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::operator new   hknphybridaabbtree.h:130
namespace f4m_141799d90 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpHybridAabbTree_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x58));
  return;
}
}   // namespace f4m_141799d90

// @f4 0x141799db0
// hknpHybridBroadPhaseTaskContext::operator new   hknphybridbroadphasetasks.h:33
namespace f4m_141799dc0 {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpHybridBroadPhaseTaskContext_op_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x100));
  return;
}
}   // namespace f4m_141799dc0

// @f4 0x141799de0
// hknpHybridAabbTree<unsigned int,unsigned int,hkAabb16>::operator delete   hknphybridaabbtree.h:130
namespace f4m_141799df0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

class hkMemoryRouter {
public:
    char pad_00[0x58];
    hkMemoryAllocator* m_heap;

    static hkMemoryRouter& getInstance() {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() {
        return *m_heap;
    }
};

class hknpBroadPhase {
public:
    virtual ~hknpBroadPhase();
    static void operator delete(void* p, unsigned __int64 nbytes);
};

// src: PC_PDB_2019 0x141799df0
void hknpBroadPhase::operator delete(void* p, unsigned __int64 nbytes) {
    (void)nbytes;
    if (p) {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x58);
    }
}
}   // namespace f4m_141799df0

// @f4 0x141799e20
// hknpBroadPhase::operator delete   hknpbroadphase.h:63
namespace f4m_141799e30 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpBroadPhase_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace f4m_141799e30

// @f4 0x141799e60
// hknpHybridBroadPhase::operator delete   hknphybridbroadphase.h:34
namespace f4m_141799e70 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpHybridBroadPhase_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0xa0));
  }
  return;
}
}   // namespace f4m_141799e70

// @f4 0x141799ea0
// hknpHybridBroadPhaseTaskContext::operator delete   hknphybridbroadphasetasks.h:33
namespace f4m_141799eb0 {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

struct TaskContext_141799eb0
{
    uint8_t unk00[0x58];
    void* dispatcher;              
};

struct TaskDispatcher_141799eb0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* task, uint32_t flags) = 0;
};

void hknpHybridBroadPhaseTaskContext_op_delete(void* task)
{
    if (task == 0)
        return;

    void* tls = ((void* (*)(uint32_t))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
    TaskContext_141799eb0* context = (TaskContext_141799eb0*)tls;
    TaskDispatcher_141799eb0* dispatcher = (TaskDispatcher_141799eb0*)context->dispatcher;
    dispatcher->unk10(task, 0x100);
}
}   // namespace f4m_141799eb0

// @f4 0x141799f30
// hkRefPtr<hknpBroadPhaseConfig const >::operator=   hkrefptr.inl:109
namespace f4m_141799f40 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

class Obj_141799f40 : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void operator=(T* e);
};

// src: PC_PDB_2019 0x141799f40
template <>
void hkRefPtr<Obj_141799f40>::operator=(Obj_141799f40* e) {
    if (e) {
        e->addReference();
    }
    if (m_pntr) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace f4m_141799f40
