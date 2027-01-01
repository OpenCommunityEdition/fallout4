#include "f4_common.h"
#include <new>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x14176e440
// hknpCollisionCacheManager::appendBodyPairsToStream   hknpcollisioncachemanager.cpp:123
namespace f4m_14176e450 {
struct Object_14176e450 {
    int32_t x;
    int32_t y;
};

struct PointArray_14176e450 {
    Object_14176e450* items;
    int32_t count;
};

struct Object2_14176e450 {
    uint64_t unk00;      
    uint8_t* data;       
    uint32_t unk10;      
    uint32_t unk14;      
    uint32_t unk18;      
    uint32_t unk1c;      
    uint32_t unk20;      
    uint32_t unk24;      
    uint32_t unk28;      
    uint32_t unk2c;      
};

void hkBlockStreamBase_Writer_setToEndOfStream(Object2_14176e450* buffer, void* source);
uint8_t* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Object2_14176e450* buffer);
void hkBlockStreamBase_Writer_finalize(Object2_14176e450* buffer);

void hknpCollisionCacheManager_appendBodyPairsToStream(void* source, PointArray_14176e450* points)
{
    Object2_14176e450 buffer;
    buffer.unk00 = 0;
    hkBlockStreamBase_Writer_setToEndOfStream(&buffer, source);

    for (int32_t i = 0; i < points->count; ++i)
    {
        uint8_t* dest;
        uint32_t offset = buffer.unk10;
        if ((int32_t)(offset + 8) <= 0xfe0)
        {
            uint8_t* base = buffer.data + 0x20;
            dest = base + (int32_t)offset;
        }
        else
        {
            dest = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(&buffer);
        }

        Object_14176e450* src = &points->items[i];
        *(int32_t*)dest = src->x;
        *(int32_t*)(dest + 4) = src->y;

        ++buffer.unk14;
        buffer.unk10 += 8;
    }

    hkBlockStreamBase_Writer_finalize(&buffer);
}
}   // namespace f4m_14176e450

// @f4 0x14176e4e0
// hknpCollisionCacheManager::hknpCollisionCacheManager   hknpcollisioncachemanager.cpp:19
namespace f4m_14176e4f0 {
// src: PC_PDB_2019 0x14176e4f0
// hknpCollisionCacheManager: twelve collision cache block streams, the forced new body pairs and three link-cell
// grids of stream ranges (Havok/Physics/Physics/Dynamics/World/CacheManager/hknpCollisionCacheManager.cpp).

class hkMemoryAllocator;
class hkThreadLocalBlockStreamAllocator;

struct hkResult
{
    int m_enum;
    hkResult() {}
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// default-constructs n elements in place
template <typename T>
__forceinline void hkArrayUtil_construct(T* t, int n)
{
    for (int i = 0; i < n; ++i)
    {
        ::new (static_cast<void*>(t + i)) T;
    }
}

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}
    hkArray(T* buffer, int size, int capacity) : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | 0x80000000) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }

    __forceinline void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize, sizeof(T));
        }
    }

    __forceinline void setSize(int n)
    {
        reserve(n);
        hkArrayUtil_construct(m_data + m_size, n - m_size);
        m_size = n;
    }
};

// an array whose first N elements live in the object; storage starts 0x20 bytes after the array header
template <typename T, int N>
struct hkInplaceArray : public hkArray<T>
{
    hkInplaceArray() : hkArray<T>(m_storage, 0, N) {}

    char m_storagePad[0x10];
    T m_storage[N];
};

namespace hkBlockStreamBase
{
    struct Block;

    struct Range
    {
        Block* m_startBlock;
        int m_startByteLocation;
        int m_numElements;

        Range() : m_numElements(0) {}
        void setEmpty() { m_startBlock = 0; m_numElements = 0; }
    };

    class Stream
    {
    public:
        void initBlockStream(hkThreadLocalBlockStreamAllocator* tlAllocator, bool zeroNewBlocks = false);

        char m_header[0x20];
        hkInplaceArray<Block*, 24> m_blocks;
    };
}

struct hknpBodyIdPair
{
    unsigned int m_bodyA;
    unsigned int m_bodyB;
};

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream
{
};

template <typename T>
struct hknpGrid
{
    hkArray<T> m_entries;

    __forceinline void setSize(int size)
    {
        m_entries.setSize(size);
        for (int i = 0; i < m_entries.getSize(); i++)
        {
            m_entries[i].setEmpty();
        }
    }
};

class hknpCollisionCacheManager
{
public:
    hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator* tlAllocator, int numLinkCells);

    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    hknpCollisionCacheStream m_inactiveCacheStream;
    hknpCollisionCacheStream m_inactiveChildCacheStream;
    hknpCollisionCacheStream m_newUserCacheStream;
    hknpCollisionCacheStream m_newUserChildCacheStream;
    hknpCollisionCacheStream m_crossGridCacheStream;
    hknpCollisionCacheStream m_crossGridChildCacheStream;
    hkArray<hknpBodyIdPair> m_forcedNewBodyPairs;
    hknpGrid<hkBlockStreamBase::Range> m_cacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    hknpGrid<hkBlockStreamBase::Range> m_inactiveCacheGrid;
};

hknpCollisionCacheManager::hknpCollisionCacheManager(hkThreadLocalBlockStreamAllocator* tlAllocator, int numLinkCells)
{
    m_cacheStream.initBlockStream(tlAllocator);
    m_newCacheStream.initBlockStream(tlAllocator);
    m_mergeCacheStream.initBlockStream(tlAllocator);
    m_newUserCacheStream.initBlockStream(tlAllocator);
    m_inactiveCacheStream.initBlockStream(tlAllocator);
    m_crossGridCacheStream.initBlockStream(tlAllocator);

    m_cacheGrid.setSize(numLinkCells);
    m_mergeCacheGrid.setSize(numLinkCells);

    m_childCacheStream.initBlockStream(tlAllocator);
    m_newChildCacheStream.initBlockStream(tlAllocator);
    m_mergeChildCacheStream.initBlockStream(tlAllocator);
    m_newUserChildCacheStream.initBlockStream(tlAllocator);
    m_inactiveChildCacheStream.initBlockStream(tlAllocator);
    m_crossGridChildCacheStream.initBlockStream(tlAllocator);
}
}   // namespace f4m_14176e4f0

// @f4 0x14176ed60
// hknpCollisionCacheManager::clear   hknpcollisioncachemanager.cpp:47
namespace f4m_14176ed70 {
struct Object;

struct Object
{
    uint8_t pad0[0x100];
    unsigned char m100; // +0x100
    uint8_t pad101[0xff];
    unsigned char m200; // +0x200
    uint8_t pad201[0xff];
    unsigned char m300; // +0x300
    uint8_t pad301[0xff];
    unsigned char m400; // +0x400
    uint8_t pad401[0xff];
    unsigned char m500; // +0x500
    uint8_t pad501[0xff];
    unsigned char m600; // +0x600
    uint8_t pad601[0xff];
    unsigned char m700; // +0x700
    uint8_t pad701[0xff];
    unsigned char m800; // +0x800
    uint8_t pad801[0xff];
    unsigned char m900; // +0x900
    uint8_t pad901[0xff];
    unsigned char ma00; // +0xa00
    uint8_t pada01[0xff];
    unsigned char mb00; // +0xb00
};

void hkBlockStreamBase_Stream_clear(void*, void*);

void hknpCollisionCacheManager_clear(Object* apArg1, void* apArg2)
{
    hkBlockStreamBase_Stream_clear(apArg1, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m400, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m200, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m800, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m600, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->ma00, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m100, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m500, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m300, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m900, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->m700, apArg2);
    hkBlockStreamBase_Stream_clear(&apArg1->mb00, apArg2);
}
}   // namespace f4m_14176ed70

// @f4 0x14176ee30
// hknpCollisionCacheManager::dispatchBodyPairs   hknpcollisioncachemanager.cpp:65
namespace f4m_14176ee40 {
extern void hkBlockStreamBase_Writer_setToEndOfStream(uint64_t, uint64_t, uint64_t);
extern void hkBlockStreamBase_Writer_finalize(uint64_t);
extern void hknpCollisionDispatcher_dispatchBodyPairs(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCollisionCacheManager_dispatchBodyPairs(int64_t argument1,int64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  uint64_t buffer38 [6];

  buffer38[0] = 0;
  hkBlockStreamBase_Writer_setToEndOfStream((uint64_t)(buffer38), (uint64_t)(argument3), (uint64_t)(argument1 + 0x400));
  hknpCollisionDispatcher_dispatchBodyPairs((uint64_t)(*(uint64_t *)(argument2 + 0x1f8)), (uint64_t)(argument2), (uint64_t)(argument4), (uint64_t)(buffer38), (uint64_t)(argument5));
  hkBlockStreamBase_Writer_finalize((uint64_t)(buffer38));
  return;
}
}   // namespace f4m_14176ee40

// @f4 0x14176eea0
// hknpCollisionCacheManager::sortNewCaches   hknpcollisioncachemanager.cpp:73
namespace f4m_14176eeb0 {
class hkThreadLocalBlockStreamAllocator;

namespace hkBlockStreamBase {
class Range { public:
    void* m_blocks;
    int m_a;
    int m_numBlocks;
};
class Stream { public:
    void* m_allocator;
    int m_numTotalElements;
    int m_pad;
    char m_rest[0xf0];
    void reset(hkThreadLocalBlockStreamAllocator* __restrict a);
    void append(hkThreadLocalBlockStreamAllocator* __restrict a, Stream* s);
};
}

class hknpCollisionCacheStream : public hkBlockStreamBase::Stream {};

template <class T> class hknpGrid { public:
    T* m_data;
    int m_size;
    int m_cap;
    int m_pad;
};

class hknpSimulationThreadContext { public:
    char pad[0x278];
    hkThreadLocalBlockStreamAllocator* m_tempAllocator;
};

class hknpCollisionCacheSorter { public:
    static void sortCaches(const hknpSimulationThreadContext& ctx, hknpCollisionCacheStream* a,
                           hknpCollisionCacheStream* b, hknpGrid<hkBlockStreamBase::Range>* g,
                           hknpGrid<hkBlockStreamBase::Range>* g2);
};

class hknpCollisionCacheManager { public:
    hknpCollisionCacheStream m_cacheStream;
    hknpCollisionCacheStream m_childCacheStream;
    hknpCollisionCacheStream m_mergeCacheStream;
    hknpCollisionCacheStream m_mergeChildCacheStream;
    hknpCollisionCacheStream m_newCacheStream;
    hknpCollisionCacheStream m_newChildCacheStream;
    char m_pad[0xc20 - 0x600];
    hknpGrid<hkBlockStreamBase::Range> m_mergeCacheGrid;
    void sortNewCaches(const hknpSimulationThreadContext& threadContext);
};

// src: PC_PDB_2019 0x14176eeb0
void hknpCollisionCacheManager::sortNewCaches(const hknpSimulationThreadContext& threadContext)
{
    if (m_newCacheStream.m_numTotalElements) {
        hknpGrid<hkBlockStreamBase::Range>& grid = m_mergeCacheGrid;
        for (int i = 0; i < grid.m_size; ++i) {
            hkBlockStreamBase::Range& r = grid.m_data[i];
            r.m_blocks = 0;
            r.m_numBlocks = 0;
        }
        hknpCollisionCacheSorter::sortCaches(threadContext, &m_newCacheStream, &m_newChildCacheStream, &grid, 0);
        m_mergeCacheStream.append(threadContext.m_tempAllocator, &m_newCacheStream);
        m_mergeChildCacheStream.append(threadContext.m_tempAllocator, &m_newChildCacheStream);
        m_newCacheStream.reset(threadContext.m_tempAllocator);
        m_newChildCacheStream.reset(threadContext.m_tempAllocator);
    }
}
}   // namespace f4m_14176eeb0

// @f4 0x14176f060
// hkArray<hkBlockStreamBase::Range,hkContainerHeapAllocator>::~hkArray<hkBlockStreamBase::Range,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_14176f070 {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f070)

struct hkMemoryAllocator_14176f070 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14176f070 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14176f070 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14176f070*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14176f070<Elem_14176f070>;
}   // namespace f4m_14176f070

// @f4 0x14176f0d0
// hknpGrid<hkBlockStreamBase::Range>::~hknpGrid<hkBlockStreamBase::Range>
namespace f4m_14176f0e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f0e0)

struct hkMemoryAllocator_14176f0e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14176f0e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14176f0e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14176f0e0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14176f0e0<Elem_14176f0e0>;
}   // namespace f4m_14176f0e0

// @f4 0x14176f150
// hkArrayBase<hkBlockStreamBase::Range>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_14176f160 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x14176f160)

struct hkMemoryAllocator_14176f160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_14176f160 {
    uint64_t f[2];
};

template <typename T>
struct hkArrayBase_14176f160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_14176f160& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_14176f160<Elem_14176f160>;
}   // namespace f4m_14176f160

// @f4 0x14176f1b0
// hkArrayBase<hkBlockStreamBase::Range>::_reserve   hkarray.inl:76
namespace f4m_14176f1c0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_14176f1c0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x14176f1c0
template <>
hkResult hkArrayBase<Elem_14176f1c0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_14176f1c0)));
    }
    return hkResult(0);
}
}   // namespace f4m_14176f1c0

// @f4 0x14176f200
// hkArrayBase<hkBlockStreamBase::Range>::_setSize   hkarray.inl:310
namespace f4m_14176f210 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // src: PC_PDB_2019 0x14176f210
    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

template void hkArrayBase<hkBlockStreamBase::Range>::_setSize(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_14176f210

// @f4 0x14176f290
// hkArray<hkBlockStreamBase::Range,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_14176f2a0 {
// src: PC_PDB_2019 0x140060630 (twin 0x14176f2a0)

struct hkMemoryAllocator_14176f2a0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_14176f2a0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_14176f2a0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_14176f2a0*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_14176f2a0<Elem_14176f2a0>;
}   // namespace f4m_14176f2a0

// @f4 0x14176f300
// hkArray<hkBlockStreamBase::Range,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_14176f310 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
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

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14176f310
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkBlockStreamBase
{
public:
    struct Block;

    class Range
    {
    public:
        Range() : m_numElements(0) {}

        Block* m_startBlock;
        int    m_startByteLocation;
        int    m_numElements;
    };

    class LinkedRange : public Range
    {
    public:
        LinkedRange() : m_next(0) {}

        LinkedRange* m_next;
        int          m_startBlockNumElements;
    };
};

template void hkArray<hkBlockStreamBase::Range, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_14176f310

// @f4 0x14176f380
// hknpGrid<hkBlockStreamBase::Range>::setSize   hknpgrid.inl:29
namespace f4m_14176f390 {
struct Elem16 {
    void* m_ptr;
    int m_8;
    int m_c;
    Elem16() : m_c(0) {}
};

void hknpGrid_setSize(hkArray<Elem16>* arr, int n) {
    arr->setSize(n);
    for (int i = 0; i < arr->getSize(); ++i) {
        Elem16& e = (*arr)[i];
        e.m_ptr = 0;
        e.m_c = 0;
    }
}
}   // namespace f4m_14176f390
