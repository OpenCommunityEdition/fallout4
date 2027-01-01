#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "Setting.h"

// @f4 0x140254350
// hkArrayBase<hkAabb>::getSize   hkarray.inl:41
namespace f4m_140254360 {
// src: PC_PDB_2019 0x140254360  hkArrayBase::hkArrayBase_getSize_2
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int hkArrayBase_getSize_2() const;
};

int hkArrayBase::hkArrayBase_getSize_2() const
{
    return size;
}
}   // namespace f4m_140254360

// @f4 0x140254360
// hkArrayBase<hknpMaterial>::getSize   hkarray.inl:41
namespace f4m_140254370 {
// src: PC_PDB_2019 0x140254370
struct hkArrayBase
{
    int size;                 // 0x00
    virtual int hkArrayBase_getSize_3() const;
};

int hkArrayBase::hkArrayBase_getSize_3() const
{
    return size;
}
}   // namespace f4m_140254370

// @f4 0x140254370
// hkRelArray<hknpConvexPolytopeShape::Face>::getSize   hkrelarray.inl:42
namespace f4m_140254380 {
// src: PC_PDB_2019 0x140254380  hkRelArray::hkRelArray_getSize
struct hkRelArray
{
    unsigned short size;      // 0x00
    unsigned short hkRelArray_getSize() const;
};

unsigned short hkRelArray::hkRelArray_getSize() const
{
    return size;
}
}   // namespace f4m_140254380

// @f4 0x1402543f0
// hknpCapsuleShape::getType   hknpcapsuleshape.h:56
namespace f4m_140254400 {
// src: RTTI, NiColorInterpolator, virtual function slot 63.
int hknpCapsuleShape_getType()
{
    return 3;
}
}   // namespace f4m_140254400

// @f4 0x140254400
// hknpConvexPolytopeShape::getType   hknpconvexpolytopeshape.h:75
namespace f4m_140254410 {
// Slot 60 of NiFloatInterpolator (RTTI): always returns true.
int hknpConvexPolytopeShape_getType()
{
    return 1;
}
}   // namespace f4m_140254410

// @f4 0x140254590
// hkArray<hkAabb,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1402545a0 {
struct Object_1402545a0
{
    __m128 unk00;   
    __m128 unk10;   
};

struct EntryArray_1402545a0
{
    Object_1402545a0* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserveMore(void*, void*, int);

void hkArray_pushBack(EntryArray_1402545a0* array, const Object_1402545a0* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x20);

    Object_1402545a0* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
    }

    ++array->size;
}
}   // namespace f4m_1402545a0

// @f4 0x140254600
// hkArrayBase<hknpShapeInstance>::removeAt   hkarray.inl:202
namespace f4m_140254610 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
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

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
        }
    }
}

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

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

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x140254610
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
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

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

class hkMatrix3f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkRotationf : public hkMatrix3f
{
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

class hknpShape : public hkReferencedObject
{
};

struct hknpShapeInstance
{
    hkTransformf              m_transform;
    hkVector4f                m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short            m_shapeTag;
    unsigned short            m_destructionTag;
    unsigned char             m_padding[30];
};

template void hkArrayBase<hknpShapeInstance>::removeAt(int index);
}   // namespace f4m_140254610

// @f4 0x140254910
// hkRefPtr<hknpTriangleShape>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_140254920 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount_2(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_140254920
