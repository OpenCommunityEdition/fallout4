#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x141ecbfb0
// hkArray<hkbAttributeModifier::Assignment,hkContainerHeapAllocator>::~hkArray<hkbAttributeModifier::Assignment,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ecbfc0 {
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
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbAttributeModifier { public: struct Assignment { int m_attributeIndex; float m_attributeValue; }; };

// src: PC_PDB_2019 0x141ecbfc0
template <>
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace f4m_141ecbfc0

// @f4 0x141ecc100
// hkArray<hkbAttributeModifier::Assignment,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141ecc110 {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

struct hkbAttributeModifier
{
    struct Assignment
    {
        int m_attributeIndex;
        float m_attributeValue;
    };
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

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

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141ecc110
template <>
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>&
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkbAttributeModifier::Assignment T;
    const int n = a.m_size;
    const int common = n > this->m_size ? this->m_size : n;
    this->_reserve(hkContainerHeapAllocator_s_alloc, n);
    const T* src = a.m_data;
    T* dst = this->m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = this->m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i) {
        T* p = &tail[i];
        if (p)
            *p = srcTail[i];
    }
    this->m_size = n;
    return *this;
}
}   // namespace f4m_141ecc110

// @f4 0x141ecc290
// hkArrayBase<hkbAttributeModifier::Assignment>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ecc2a0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ecc2a0

// @f4 0x141ecc2f0
// hkArrayBase<hkbAttributeModifier::Assignment>::_reserve   hkarray.inl:76
namespace f4m_141ecc300 {
struct HashSlot_141ecc300
{
    uint32_t value;
};

struct HashTable_141ecc300
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ecc300* slot, void* key, HashTable_141ecc300* table, int capacity, int mode);

HashSlot_141ecc300* hkArrayBase_reserve(HashTable_141ecc300* table, HashSlot_141ecc300* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_141ecc300

// @f4 0x141ecc350
// hkArray<hkbAttributeModifier::Assignment,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ecc360 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_141ecc360 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_141ecc360 hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_141ecc360 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate(PointerArray_141ecc360* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_141ecc360* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141ecc360

// @f4 0x141ecc3e0
// hkArrayBase<hkbAttributeModifier::Assignment>::copyFromArray   hkarray.inl:137
namespace f4m_141ecc3f0 {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};
class hkbAttributeModifier {
public:
    struct Assignment {
        int m_attributeIndex;
        float m_attributeValue;
    };
};
template <typename T>
class hkArrayBase {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    int getSize() const { return m_size; }
    void reserve(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkArrayUtilT {
template <typename T>
inline void copy(T* dst, const T* src, int n) {
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}
template <typename T>
inline void constructWithArray(T* dst, int n, const T* src) {
    for (int i = 0; i < n; ++i)
        new (dst + i) T(src[i]);
}
}

// src: PC_PDB_2019 0x141ecc3f0
template <>
hkArrayBase<hkbAttributeModifier::Assignment>& hkArrayBase<hkbAttributeModifier::Assignment>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkbAttributeModifier::Assignment>& a) {
    const int newSize = a.getSize();
    const int copiedSize = newSize > m_size ? m_size : newSize;
    reserve(alloc, newSize);
    hkArrayUtilT::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilT::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141ecc3f0
