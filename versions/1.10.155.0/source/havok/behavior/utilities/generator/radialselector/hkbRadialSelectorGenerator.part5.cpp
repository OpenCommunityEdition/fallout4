#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <Windows.h>
#include <cstdint>
#include <xmmintrin.h>
#include <new>

// @f4 0x141f54150
// hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>::~hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141f54160 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f54160)

struct hkMemoryAllocator_141f54160 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f54160 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141f54160 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f54160() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f54160*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f54160<Elem_141f54160>;
}   // namespace f4m_141f54160

// @f4 0x141f542b0
// hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>::operator=   hkarray.inl:583
#pragma push_macro("s_alloc")
namespace f4m_141f542c0 {
extern "C" unsigned char hkContainerHeapAllocator_s_alloc[];
#define s_alloc hkContainerHeapAllocator_s_alloc

namespace hkbRadialSelectorGenerator
{
struct GeneratorPair
{
	unsigned __int64 m_a;
	unsigned __int64 m_b;
	unsigned __int64 m_c;
	unsigned __int64 m_d;
	unsigned __int64 m_e;
};
}

// src: PC_PDB_2019 0x141f542c0
hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>& hkArray_op_assign(hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>* self, hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator> const* a)
{
	*self = *a;
	return *self;
}
}   // namespace f4m_141f542c0
#pragma pop_macro("s_alloc")

// @f4 0x141f54490
// hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141f544a0 {
class Allocator_141f544a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct Buffer_141f544a0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArrayBase_clearAndDeallocate(Buffer_141f544a0* buffer, Allocator_141f544a0* allocator)
{
    buffer->field08 = 0;
    int32_t count = buffer->count;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 40;
        allocator->unk20(buffer->data, bytes);
    }
    int32_t* countSlot = &buffer->count;
    void** dataSlot = &buffer->data;
    *countSlot = static_cast<int32_t>(0x80000000u);
    *dataSlot = 0;
}
}   // namespace f4m_141f544a0

// @f4 0x141f544e0
// hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::_reserve   hkarray.inl:76
namespace f4m_141f544f0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141f544f0 {
    uint8_t unk00[40];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141f544f0
template <>
hkResult hkArrayBase<Elem_141f544f0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141f544f0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141f544f0

// @f4 0x141f54550
// hkArray<hkbRadialSelectorGenerator::GeneratorPair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141f54560 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f54560)

struct hkMemoryAllocator_141f54560 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141f54560 {
    uint64_t f[5];
};

template <typename T>
struct hkArray_141f54560 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141f54560() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141f54560*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141f54560<Elem_141f54560>;
}   // namespace f4m_141f54560

// @f4 0x141f54600
// hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::copyFromArray   hkarray.inl:137
namespace f4m_141f54610 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int32_t numBytes) = 0;
    virtual void blockFree(void* p, int32_t numBytes) = 0;
    virtual void* bufAlloc(int32_t& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int32_t numBytes) = 0;
};

struct hkResult {
    int32_t m_enum;
    hkResult() {}
};

struct hkArrayUtil {
    static hkResult __cdecl _reserve(hkMemoryAllocator& a, void* array, int32_t reqElem, int32_t sizeElem);
};

class hkStringPtr {
public:
    const char* m_stringAndFlag;
    hkStringPtr();
    hkStringPtr(const hkStringPtr& other);
    ~hkStringPtr();
    hkStringPtr& operator=(const hkStringPtr& other);
};

namespace hkTrait {
template <bool B>
struct TraitBool {};
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    static __forceinline void destruct(T* p, int32_t n)
    {
        for (int32_t i = n - 1; i >= 0; --i) {
            p[i].~T();
        }
    }

    static __forceinline void copy(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    static __forceinline void construct(T* dst, const T* src, int32_t n)
    {
        for (int32_t i = 0; i < n; ++i) {
            new (&dst[i]) T(src[i]);
        }
    }

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<false>);
    hkArrayBase& copyFromArray(hkMemoryAllocator& a, const hkArrayBase& other, hkTrait::TraitBool<true>);
};

class hkbRadialSelectorGenerator {
public:
    class GeneratorPair {
    public:
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    };
};

// src: PC_PDB_2019 0x141f54610
template <>
hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>&
hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>::copyFromArray(
    hkMemoryAllocator& a,
    const hkArrayBase<hkbRadialSelectorGenerator::GeneratorPair>& other,
    hkTrait::TraitBool<false>)
{
    int32_t oldSize = m_size;
    int32_t newSize = other.m_size;
    int32_t common = (newSize > oldSize) ? oldSize : newSize;
    int32_t cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int32_t cap2 = 2 * cap;
        int32_t nextCap = (newSize < cap2) ? cap2 : newSize;
        hkArrayUtil::_reserve(a, this, nextCap, sizeof(hkbRadialSelectorGenerator::GeneratorPair));
    }
    destruct(m_data + newSize, oldSize - newSize);
    copy(m_data, other.m_data, common);
    construct(m_data + common, other.m_data + common, newSize - common);
    m_size = newSize;
    return *this;
}
}   // namespace f4m_141f54610
