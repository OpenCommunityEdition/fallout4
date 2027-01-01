#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>

// @f4 0x1416e41b0
// hknpBodyManager::allocateBody   hknpbodymanager.cpp:234
namespace f4m_1416e41c0 {
struct hkAabb16;
class hknpWorld;
class hknpMotionManager;

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId : public hknpBodyIdBase
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(int i) : hknpBodyIdBase(i) {}
    __forceinline hknpBodyId(hknpBodyIdBase bodyIdBase) { m_value = bodyIdBase.value(); }
};

// hknpBody (PDB layout from sibling packs, size 0x90): only m_transform is used here; while a body
// is on the free list, its first 4 bytes hold the id of the next free body.
struct hknpBody
{
    hkTransformf m_transform;       // 0x00
    char m_otherFields[0x90 - 0x40]; // 0x40 m_flags .. 0x88 m_userData (not used here)
};

class hknpBodyManager
{
public:
    struct PropertyBuffer;
    struct ScheduledBodyChange;

    hknpBodyId allocateBody();

    hknpWorld* m_world;                                                         // 0x00
    hknpMotionManager* m_motionManager;                                         // 0x08
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;                       // 0x10
    hkBool m_bodyBufferIsUserOwned;                                             // 0x20
    hknpBodyId m_firstFreeBodyId;                                               // 0x24
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;                // 0x28
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;                 // 0x38
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap; // 0x48
    unsigned int m_numAllocatedBodies;                                          // 0x58
    unsigned int m_numMarkedBodies;                                             // 0x5c
    unsigned int m_peakBodyIndex;                                               // 0x60
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;              // 0x68
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;    // 0x78
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges; // 0x88
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;  // 0x98
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;        // 0xa8
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;      // 0xb8
};

// src: PC_PDB_2019 0x1416e41c0
hknpBodyId hknpBodyManager::allocateBody()
{
    if (m_firstFreeBodyId.isValid())
    {
        hknpBodyId id = m_firstFreeBodyId;
        hknpBody& body = m_bodies[id.value()];
        m_firstFreeBodyId = reinterpret_cast<const hknpBodyId&>(body);
        m_bodyIdToCellIndexMap[id.value()] = 0xff;
        m_peakBodyIndex = hkMath::max2(m_peakBodyIndex, id.value());
        m_numAllocatedBodies++;
        return id;
    }
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "Body buffer is full.";
        if (hkError::messageError(0x506609a5, assertBuf, "Dynamics\\Body\\hknpBodyManager.cpp", 265))
            __debugbreak();
    }
    return hknpBodyId(hknpBodyIdBase::invalid());
}
}   // namespace f4m_1416e41c0

// @f4 0x1416e46d0
// hknpBodyManager::setBodyName   hknpbodymanager.cpp:930
namespace f4m_1416e46e0 {
// The container heap allocator instance, by its placeholder (havok_base.h).
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpBody;

struct hknpBodyIdBaseDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyIdBase;

struct hknpBodyId : public hknpBodyIdBase
{
    hknpBodyId() {}
    explicit hknpBodyId(int i) : hknpBodyIdBase(i) {}
};

class hknpBodyManager
{
public:
    void setBodyName(hknpBodyId bodyId, const char* name);

    uint64_t unk00;
    uint64_t unk08;
    hkArray<hknpBody> m_bodies;            // +0x10
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    hkArray<hkStringPtr> m_bodyNames;      // +0x38
};

// src: PC_PDB_2019 0x1416e46e0
void hknpBodyManager::setBodyName(hknpBodyId bodyId, const char* name)
{
    if (name && bodyId.value() >= (hkUint32)m_bodyNames.getSize())
    {
        // setSize through the heap allocator, passed by its placeholder: the instance has no name in the symbol map.
        m_bodyNames._setSize(hkContainerHeapAllocator_s_alloc, m_bodies.getCapacity(), 0);
    }

    if (bodyId.value() < (hkUint32)m_bodyNames.getSize())
    {
        m_bodyNames[bodyId.value()] = name;
    }
}
}   // namespace f4m_1416e46e0

// @f4 0x1416e5a10
// hkArrayBase<hkStringPtr>::_setSize   hkarray.inl:319
namespace f4m_1416e5a20 {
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
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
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

    // Resizes to n elements, destroying removed ones and copy-constructing new ones from fill.
    // src: PC_PDB_2019 0x1416e5a20
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::constructWithCopy(m_data + m_size, n - m_size, fill);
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

class hkStringPtr
{
public:
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

template void hkArrayBase<hkStringPtr>::_setSize(hkMemoryAllocator& alloc, int n, const hkStringPtr& fill);
}   // namespace f4m_1416e5a20
