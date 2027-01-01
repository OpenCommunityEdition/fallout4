#include "f4_common.h"
#include <cstdint>
#include <Windows.h>
#include <intrin.h>

// @f4 0x14178afc0
// hknpHybridBroadPhase::markBodiesDirty   hknphybridbroadphase.cpp:586
namespace f4m_14178afd0 {
struct hknpBodyId
{
    uint32_t m_value;
};

struct DirtyBodyBits
{
    uint32_t* m_words;
    int m_wordCount;
    int m_capacityAndFlags;
    int m_bitCount;

    void set(int index)
    {
        uint32_t& word = m_words[index >> 5];
        word |= 1u << (index & 31);
    }
};

extern void hkBitFieldBase_setSizeAndFill(DirtyBodyBits*, int, int, int);

// src: PC_PDB_2019
class hknpHybridBroadPhase
{
public:
    virtual void markBodiesDirty(hknpBodyId* ids, int numIds);

private:
    unsigned char m_broadPhaseState[0x70];
    DirtyBodyBits m_dirtyBodies;
    uint32_t m_minDirtyBody;
    uint32_t m_maxDirtyBody;
};

void hknpHybridBroadPhase::markBodiesDirty(hknpBodyId* ids, int numIds)
{
    for (int64_t index = 0; index < numIds; ++index)
    {
        if (ids[index].m_value >= static_cast<uint32_t>(m_dirtyBodies.m_bitCount))
            hkBitFieldBase_setSizeAndFill(&m_dirtyBodies, 0, (ids[index].m_value + 32) & ~31u, 0);

        m_dirtyBodies.set(ids[index].m_value);
        m_minDirtyBody = m_minDirtyBody < ids[index].m_value ? m_minDirtyBody : ids[index].m_value;
        m_maxDirtyBody = m_maxDirtyBody > ids[index].m_value ? m_maxDirtyBody : ids[index].m_value;
    }
}
}   // namespace f4m_14178afd0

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

// @f4 0x1417999d0
// `anonymous namespace'::ClosestPointVisitor::~ClosestPointVisitor
namespace f4m_1417999e0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

namespace {
class ClosestPointVisitor {
public:
    ~ClosestPointVisitor();

private:
    uint8_t pad00[0x230];
    hkReferencedObject* first;
    hkReferencedObject* second;
    int32_t flag;
};
}

// src: PC_PDB_2019 0x1417999e0
ClosestPointVisitor::~ClosestPointVisitor()
{
    if (flag == 0) {
        first->removeReference();
        second->removeReference();
    }
}
}   // namespace f4m_1417999e0

// @f4 0x141799a80
// `anonymous namespace'::PointQueryVisitor::~PointQueryVisitor
namespace f4m_141799a90 {
// src: PC_PDB_2019 0x141799a90

struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void v08();
    virtual void v10();
    virtual void deleteThis();

    union {
        volatile long m_memSizeAndRefCount;
        struct {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void removeReference() {
        if (m_memSize != 0) {
            long before;
            long after;
            do {
                before = m_memSizeAndRefCount;
                after = (before & ~0xffff) | ((before - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, after, before) != before);
            if (static_cast<uint16_t>(after) == 0) {
                deleteThis();
            }
        }
    }
};

class PointQueryVisitor {
public:
    uint8_t pad00[0x200];
    hkReferencedObject* m_shapeA;
    hkReferencedObject* m_shapeB;
    uint32_t m_skipRelease;

    void PointQueryVisitor_dtor();
};

void PointQueryVisitor::PointQueryVisitor_dtor() {
    if (m_skipRelease == 0) {
        m_shapeA->removeReference();
        m_shapeB->removeReference();
    }
}
}   // namespace f4m_141799a90

// @f4 0x141799b30
// `anonymous namespace'::RayCastVisitor::~RayCastVisitor
namespace f4m_141799b40 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

class RayCastVisitor {
public:
    ~RayCastVisitor();

    uint8_t pad00[0x140];
    hkReferencedObject* first;
    hkReferencedObject* second;
    int32_t flag;
};

// src: PC_PDB_2019 0x141799b40
RayCastVisitor::~RayCastVisitor()
{
    if (flag == 0) {
        first->removeReference();
        second->removeReference();
    }
}
}   // namespace f4m_141799b40

// @f4 0x141799be0
// `anonymous namespace'::ShapeCastVisitor::~ShapeCastVisitor
namespace f4m_141799bf0 {
// src: PC_PDB_2019 0x141799bf0

typedef unsigned int hkUint32;

// Every Havok reference counted object keeps its memory size in the high half of one
// 32-bit word and its reference count in the low half.
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xFFFF0001) {}
    virtual ~hkReferencedObject() {}

    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;

    void removeReference() const;

protected:
    virtual void deleteThisReferencedObject() const;

private:
    mutable hkUint32 m_memSizeAndRefCount;
};

__forceinline void hkReferencedObject::removeReference() const
{
    if (((m_memSizeAndRefCount >> 16) & 0xFFFF) == 0)
    {
        return;
    }

    hkUint32 oldValue;
    hkUint32 newValue;
    do
    {
        oldValue = m_memSizeAndRefCount;
        newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
    } while ((hkUint32)_InterlockedCompareExchange((long*)&m_memSizeAndRefCount, (long)newValue, (long)oldValue) != oldValue);

    if ((newValue & 0xFFFF) == 0)
    {
        deleteThisReferencedObject();
    }
}

namespace
{
    class ShapeCastVisitor
    {
    public:
        ~ShapeCastVisitor();

    private:
        unsigned char m_unknown[0x230];     // 0x000
        hkReferencedObject* m_shapeA;       // 0x230
        hkReferencedObject* m_shapeB;       // 0x238
        unsigned int m_released;            // 0x240
    };
}

namespace
{
    ShapeCastVisitor::~ShapeCastVisitor()
    {
        if (m_released == 0)
        {
            m_shapeA->removeReference();
            m_shapeB->removeReference();
        }
    }
}
}   // namespace f4m_141799bf0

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
