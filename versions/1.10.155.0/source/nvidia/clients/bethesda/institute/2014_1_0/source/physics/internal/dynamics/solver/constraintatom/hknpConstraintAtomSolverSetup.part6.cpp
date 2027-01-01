#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1418f8e80
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>::~hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1418f8e90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f8e90)

struct hkMemoryAllocator_1418f8e90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1418f8e90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418f8e90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f8e90*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f8e90<Elem_1418f8e90>;
}   // namespace f4m_1418f8e90

// @f4 0x1418f8fe0
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::_reserve   hkarray.inl:76
namespace f4m_1418f8ff0 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;
struct HashSlot_1418f6430;
struct HashTable_1418f6430;

struct HashSlot_1418f8ff0
{
    uint32_t value;
};

struct HashTable_1418f8ff0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f8ff0* hkArrayBase_reserve(HashTable_1418f8ff0* table, HashSlot_1418f8ff0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)((HashSlot_1418f6430*)slot), key, (HashTable_1418f6390*)((HashTable_1418f6430*)table), capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f8ff0

// @f4 0x1418f9030
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_reserve   hkarray.inl:76
namespace f4m_1418f9040 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f9040
{
    uint32_t value;
};

struct HashTable_1418f9040
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f9040* hkArrayBase_reserve_2(HashTable_1418f9040* table, HashSlot_1418f9040* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f9040

// @f4 0x1418f9080
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize   hkarray.inl:310
namespace f4m_1418f9090 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418f9090 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418f9090
template <>
void hkArrayBase<Elem_1418f9090>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418f9090)));
    }
    m_size = n;
}
}   // namespace f4m_1418f9090

// @f4 0x1418f90e0
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize   hkarray.inl:319
namespace f4m_1418f90f0 {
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
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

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

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1418f90f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintState
    {
        unsigned short   m_islandIndex;
        unsigned short   m_linkIndex;
        hknpConstraintId m_constraintId;
    };
};

template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize(hkMemoryAllocator& alloc, int n, hknpConstraintAtomSolverSetup::ConstraintState const& fill);
}   // namespace f4m_1418f90f0

// @f4 0x1418f91c0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418f91d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f91d0)

struct hkMemoryAllocator_1418f91d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1418f91d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418f91d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f91d0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f91d0<Elem_1418f91d0>;
}   // namespace f4m_1418f91d0

// @f4 0x1418f9370
// hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1418f9380 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f9380
{
    uint32_t value;
};

struct HashTable_1418f9380
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f9380* hkArray_reserve(HashTable_1418f9380* table, HashSlot_1418f9380* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable_1418f6390*)table, capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f9380

// @f4 0x1418f93d0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_1418f93e0 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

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

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot* hkArray_reserve_2(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, &hkContainerTempAllocator_s_alloc, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f93e0

// @f4 0x1418f9480
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1418f9490 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418f9490 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1418f9490 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418f9490
template <>
void hkArray<Elem_1418f9490, Alloc_1418f9490>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418f9490::get(), this, newCap, static_cast<int>(sizeof(Elem_1418f9490)));
    }
    m_size = n;
}
}   // namespace f4m_1418f9490

// @f4 0x1418f94e0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>::setSize   hkarray.h:349
namespace f4m_1418f94f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerTempAllocator { hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    static void constructWithCopy(T* t, int n, const T& tcopy) { for (int i = 0; i < n; ++i) { t[i] = tcopy; } }
    __forceinline hkResult _reserve(hkMemoryAllocator& a, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(a, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    __forceinline void _setSize(hkMemoryAllocator& a, int n, const T& fill) {
        _reserve(a, n);
        const int numToAdd = n - m_size;
        constructWithCopy(m_data + m_size, numToAdd, fill);
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size, const T& fill);
};
template <typename T, T INVALID, typename D>
struct hkHandle { hkHandle& operator=(const hkHandle& o) { m_value = o.m_value; return *this; } T m_value; };
struct hknpConstraintIdDiscriminant;
class hknpConstraintAtomSolverSetup { public: struct ConstraintState { unsigned short m_islandIndex; unsigned short m_linkIndex; hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId; }; };
typedef hknpConstraintAtomSolverSetup::ConstraintState CState;

// src: PC_PDB_2019 0x1418f94f0
template <>
void hkArray<CState, hkContainerTempAllocator>::setSize(int size, const CState& fill)
{
    hkArrayBase<CState>::_setSize(hkContainerTempAllocator().get(this), size, fill);
}
}   // namespace f4m_1418f94f0
