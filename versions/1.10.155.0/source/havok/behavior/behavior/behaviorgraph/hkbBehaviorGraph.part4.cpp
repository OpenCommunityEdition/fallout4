#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <new>
#include <stdint.h>

// @f4 0x141747050
// hkArrayBase<hkRefVariant>::clear   hkarray.inl:90
namespace f4m_141747060 {
struct hkReferencedObject_141747060 {
    virtual void dtor() = 0;
    virtual void f08() = 0;
    virtual void f10() = 0;
    virtual void deleteThis() const = 0;
    union {
        long m_refCountAndSize;
        struct {
            unsigned short m_referenceCount;
            unsigned short m_memSizeAndFlags;
        };
    };
};

struct hkRefPtr_141747060 {
    const hkReferencedObject_141747060* m_pntr;
    ~hkRefPtr_141747060() {
        const hkReferencedObject_141747060* p = m_pntr;
        if (p && p->m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = p->m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange((long*)&p->m_refCountAndSize, nextVal, oldVal) != oldVal);
            if ((short)nextVal == 0) {
                p->deleteThis();
            }
        }
        m_pntr = 0;
    }
};

struct hkArrayBase_141747060 {
    hkRefPtr_141747060* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141747060
void hkArrayBase_141747060::clear() {
    hkRefPtr_141747060* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hkRefPtr_141747060();
    }
    m_size = 0;
}
}   // namespace f4m_141747060

// @f4 0x141747110
// hkArray<hkbNodeInfo *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141747120 {
// src: PC_PDB_2019 0x140060630 (twin 0x141747120)

struct hkMemoryAllocator_141747120 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141747120 {
    uint64_t f;
};

template <typename T>
struct hkArray_141747120 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141747120*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141747120<Elem_141747120>;
}   // namespace f4m_141747120

// @f4 0x141747170
// hkArray<hkbBehaviorGraph::GlobalTransitionData *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141747180 {
// src: PC_PDB_2019 0x140060630 (twin 0x141747180)

struct hkMemoryAllocator_141747180 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141747180 {
    uint64_t f;
};

template <typename T>
struct hkArray_141747180 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141747180*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141747180<Elem_141747180>;
}   // namespace f4m_141747180

// @f4 0x1417471d0
// hkArray<hkbGenerateNodesJob *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417471e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417471e0)

struct hkMemoryAllocator_1417471e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417471e0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417471e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417471e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417471e0<Elem_1417471e0>;
}   // namespace f4m_1417471e0

// @f4 0x141747230
// hkArray<hkbGeneratorOutput *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141747240 {
// src: PC_PDB_2019 0x140060630 (twin 0x141747240)

struct hkMemoryAllocator_141747240 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141747240 {
    uint64_t f;
};

template <typename T>
struct hkArray_141747240 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141747240*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141747240<Elem_141747240>;
}   // namespace f4m_141747240

// @f4 0x141747290
// hkArray<hkbNode *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417472a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417472a0)

struct hkMemoryAllocator_1417472a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417472a0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417472a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417472a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417472a0<Elem_1417472a0>;
}   // namespace f4m_1417472a0

// @f4 0x1417472f0
// hkArray<hkbStateListener *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141747300 {
// src: PC_PDB_2019 0x141747300

class hkbStateListener;

namespace hk
{

// Havok's memory allocator interface. The array frees its storage through
// bufFree; the entries before it are the rest of the interface.
class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();                        // 0x00
    virtual void* blockAlloc(int numBytes);            // 0x08
    virtual void blockFree(void* p, int numBytes);     // 0x10
    virtual void* bufAlloc(int& numBytes);             // 0x18
    virtual void bufFree(void* p, int numBytes);       // 0x20
};

} // namespace hk

// The heap allocator singleton every array of the behavior graph allocates from.
extern hk::MemoryAllocator hkContainerHeapAllocator_s_alloc;

// Allocator of the behavior graph's arrays: the global heap allocator.
struct hkContainerHeapAllocator
{
    static hk::MemoryAllocator& getInstance() { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray
{
public:
    void clearAndDeallocate();

private:
    T* m_data;              // 0x00: the elements
    int m_size;             // 0x08: number of elements in use
    int m_capacityAndFlags; // 0x0c: capacity in the low 30 bits, flags above
};

// Frees the storage the array owns, then resets it to the empty, non-owning
// state: a null data pointer, no elements, and the "do not deallocate" flag.
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate()
{
    m_size = 0;
    if (!(m_capacityAndFlags & 0x80000000))
    {
        int numBytes = (m_capacityAndFlags & 0x3FFFFFFF) * (int)sizeof(T);
        Allocator::getInstance().bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = (int)0x80000000;
}

template void hkArray<hkbStateListener*, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace f4m_141747300

// @f4 0x141747350
// hkArray<void *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141747360 {
// src: PC_PDB_2019 0x140060630 (twin 0x141747360)

struct hkMemoryAllocator_141747360 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141747360 {
    uint64_t f;
};

template <typename T>
struct hkArray_141747360 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141747360*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141747360<Elem_141747360>;
}   // namespace f4m_141747360

// @f4 0x1417473b0
// hkArray<hkbUtils::NodeBehaviorPair,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417473c0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417473c0)

struct hkMemoryAllocator_1417473c0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1417473c0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417473c0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417473c0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417473c0<Elem_1417473c0>;
}   // namespace f4m_1417473c0

// @f4 0x141747410
// hkArray<hkRefVariant,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141747420 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x141747420
template <>
void hkArray<hkRefVariant, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefVariant));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141747420

// @f4 0x1417474e0
// hkArray<hkbVariableValue,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417474f0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417474f0)

struct hkMemoryAllocator_1417474f0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_1417474f0 {
    uint32_t f;
};

template <typename T>
struct hkArray_1417474f0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417474f0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417474f0<Elem_1417474f0>;
}   // namespace f4m_1417474f0

// @f4 0x141747580
// hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >::countOnes   hkbitfield.inl:441
namespace f4m_141747590 {
struct hkContainerHeapAllocator;
template <typename T, typename A> class hkArray;
template <typename S> struct hkBitFieldStorage;

template <typename S> class hkBitFieldBase
{
public:
    static int countOnes(const unsigned int* words, int numBits);
};

extern const __m128i DAT_142dbc110;
extern const __m128i DAT_142dbc100;
extern const __m128i DAT_142dbc0f0;

// src: PC_PDB_2019 0x141747590
template <>
int hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > >::countOnes(const unsigned int* words, int numBits)
{
    int count = 0;
    unsigned int mask = ~(0xffffffffu << ((numBits - 1) & 31));
    mask = (mask << 1) | 1;
    int index = ((numBits + 31) >> 5) - 1;
    __int64 wideIndex = index;
    if (wideIndex >= 0)
    {
        const __m128i alternatingBits = DAT_142dbc110;
        const __m128i alternatingPairs = DAT_142dbc100;
        const __m128i lowNibbles = DAT_142dbc0f0;
        const __m128i zero = _mm_castps_si128(_mm_setzero_ps());
        do
        {
            __m128i wordBits = _mm_cvtsi32_si128(words[wideIndex] & mask);
            __m128i evenBits = _mm_and_si128(wordBits, alternatingBits);
            __m128i pairCounts = _mm_add_epi8(_mm_and_si128(_mm_srli_epi16(wordBits, 1), alternatingBits), evenBits);
            __m128i lowPairCounts = _mm_and_si128(pairCounts, alternatingPairs);
            __m128i nibbleCounts = _mm_add_epi8(_mm_and_si128(_mm_srli_epi16(pairCounts, 2), alternatingPairs), lowPairCounts);
            __m128i byteCounts = _mm_and_si128(_mm_add_epi8(_mm_srli_epi16(nibbleCounts, 4), nibbleCounts), lowNibbles);
            __m128i partialSums = _mm_sad_epu8(byteCounts, zero);
            count += _mm_cvtsi128_si32(_mm_add_epi32(_mm_shuffle_epi32(partialSums, 0x4e), partialSums));

            --wideIndex;
            mask = ~0u;
        } while (wideIndex >= 0);
    }
    return count;
}
}   // namespace f4m_141747590

// @f4 0x141747630
// hkbNode::createAndAccessNodeInfo   hkbnode.inl:74
namespace f4m_141747640 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter::s_memoryRouter (TLS index)

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

class hkbNode;
class hkbBehaviorGraph;
struct hkbNodeChildInfo;

template <class T>
struct hkArray
{
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkbNodeInfo
{
    hkbNodeInfo(hkbNode* nodeClone) throw()
    {
        m_nodeTemplate = 0;
        m_behavior = 0;
        m_rootwardmostParentClone = 0;
        m_parentClone = 0;
        m_nodeClone = nodeClone;
        m_index = -1;
        m_numParents = 0;
        m_countParents = 0;
        m_flags = 0;
    }

    void* operator new(size_t, void* p) throw() { return p; }

    hkbNode* m_nodeTemplate;
    hkbNode* m_nodeClone;
    hkbBehaviorGraph* m_behavior;
    hkbNode* m_rootwardmostParentClone;
    hkbNode* m_parentClone;
    hkArray<hkbNodeChildInfo> m_activeChildren;
    short m_index;
    unsigned char m_numParents;
    unsigned char m_countParents;
    signed char m_flags;
};

class hkbNode
{
public:
    char pad[0x48];
    hkbNodeInfo* m_nodeInfo;
    hkbNodeInfo& createAndAccessNodeInfo();
};

// src: PC_PDB_2019 0x141747640
hkbNodeInfo& hkbNode::createAndAccessNodeInfo()
{
    if (!m_nodeInfo)
    {
        void* mem = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkbNodeInfo));
        m_nodeInfo = mem ? new (mem) hkbNodeInfo(this) : 0;
    }
    return *m_nodeInfo;
}
}   // namespace f4m_141747640

// @f4 0x1417476d0
// hkStringMap<int,hkContainerHeapAllocator>::get   hkstringmap.h:93
namespace f4m_1417476e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkContainerHeapAllocator;
struct hkStringMapOperations;

struct hkResult
{
    uint32_t value;
    explicit hkResult(uint32_t status) : value(status) {}
};

template <typename T, typename Allocator>
struct hkCachedHashMap
{
    hkResult get(uint64_t key, uint64_t* outValue) const;
};

template <typename T, typename Allocator>
struct hkStringMap
{
    hkCachedHashMap<hkStringMapOperations, Allocator> map;
    hkResult hkStringMap_get(char const* key, int* outValue) const;
};

hkResult hkStringMap<int, hkContainerHeapAllocator>::hkStringMap_get(char const* key, int* outValue) const
{
    uint64_t hash;
    if (map.get((uint64_t)key, &hash).value == 0)
    {
        hkResult result(0);
        *outValue = (int)hash;
        return result;
    }
    return hkResult(1);
}
}   // namespace f4m_1417476e0

// @f4 0x141747b60
// hkPointerMap<hkbGenerator *,int,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_141747b70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};

struct Object2
{
    unsigned char m0; // +0x0
};

int hkMapBase_findKey(void*, void*, void*);

void* hkPointerMap_hasKey(Object* apArg1, Object2* apArg2, void* apArg3)
{
    apArg2->m0 = (hkMapBase_findKey(apArg1, apArg3, apArg3) <= apArg1->mc);
    return apArg2;
}
}   // namespace f4m_141747b70

// @f4 0x141747ba0
// hkbGeneratorPartitionInfo::hasSameNumBones   hkbgeneratorpartitioninfo.inl:76
namespace f4m_141747bb0 {
int __declspec(noalias) hkBitFieldBase_countOnes(__int64, int);

struct PartitionInfo
{
    unsigned int m_boneMask[8]; // +0x0
    unsigned int m_partitionMask; // +0x20
    short m_numBones; // +0x24
    short m_numMaxPartitions; // +0x26
};

bool hkbGeneratorPartitionInfo_hasSameNumBones(__int64 selfPtr, __int64 infoPtr, unsigned short numBonesInOutput)
{
    int count;
    if (((const PartitionInfo*)selfPtr)->m_numMaxPartitions > 0)
    {
        count = hkBitFieldBase_countOnes(selfPtr + 0x20, 0x20);
        if ((unsigned short)count != (unsigned short)((const PartitionInfo*)selfPtr)->m_numMaxPartitions)
            goto checkBones;
    }
    if (((const PartitionInfo*)infoPtr)->m_numMaxPartitions <= 0)
        goto returnTrue;
    count = hkBitFieldBase_countOnes(infoPtr + 0x20, 0x20);
    if ((unsigned short)count == (unsigned short)((const PartitionInfo*)infoPtr)->m_numMaxPartitions)
        goto returnTrue;
checkBones:
    if ((unsigned short)((const PartitionInfo*)selfPtr)->m_numBones != numBonesInOutput)
        return false;
returnTrue:
    return true;
}
}   // namespace f4m_141747bb0

// @f4 0x141747db0
// hkbGeneratorPartitionInfo::isAllPartitions   hkbgeneratorpartitioninfo.inl:71
namespace f4m_141747dc0 {
extern uint16_t hkBitFieldBase_countOnes(void* buffer, uint32_t size);

struct Record_141747dc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t data[0x20];
    uint16_t checksum;
};

bool hkbGeneratorPartitionInfo_isAllPartitions(Record_141747dc0* record)
{
    uint16_t expected = *(uint16_t*)((uint8_t*)record + 0x26);
    if ((int16_t)expected > 0)
    {
        if (hkBitFieldBase_countOnes(record->data, 0x20) != expected)
            return false;
    }
    return true;
}
}   // namespace f4m_141747dc0

// @f4 0x141747e60
// hkStringMap<int,hkContainerHeapAllocator>::isValid   hkstringmap.h:161
namespace f4m_141747e70 {
void hkCachedHashMap_isValid(void*, void*);

void* hkStringMap_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace f4m_141747e70

// @f4 0x141747ea0
// hkArray<short,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141747eb0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141747eb0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<short, hkContainerHeapAllocator>::pushBack(short const& e);
}   // namespace f4m_141747eb0

// @f4 0x141747f00
// hkArray<hkbNodeInfo *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141747f10 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141747f10

// @f4 0x141747f60
// hkArray<hkbBehaviorGraph::GlobalTransitionData *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141747f70 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_141747f70

// @f4 0x141747fc0
// hkArray<hkbGeneratorOutput *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141747fd0 {
// hkArray_pushBack_3: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_3(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_3(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_3(const uint64_t& t);
}   // namespace f4m_141747fd0
