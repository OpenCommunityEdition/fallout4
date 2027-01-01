#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>
#include <intrin.h>
#include <new>

// @f4 0x141ee9680
// hkArray<hkbKeyframeBonesModifier::KeyframeInfo,hkContainerHeapAllocator>::~hkArray<hkbKeyframeBonesModifier::KeyframeInfo,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141ee9690 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141ee9690)

struct hkMemoryAllocator_141ee9690 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ee9690 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141ee9690 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141ee9690() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ee9690*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ee9690<Elem_141ee9690>;
}   // namespace f4m_141ee9690

// @f4 0x141ee9940
// hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141ee9950 {
// src: PC_PDB_2019 0x141ee9950

struct hkMemoryAllocator_141ee9950 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase_141ee9950 {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target_141ee9950(hkArrayBase_141ee9950* self, hkMemoryAllocator_141ee9950* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace f4m_141ee9950

// @f4 0x141ee9990
// hkArrayBase<hkbKeyframeBonesModifier::KeyframeInfo>::_reserve   hkarray.inl:76
namespace f4m_141ee99a0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_141ee99a0 {
    uint8_t unk00[48];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141ee99a0
template <>
hkResult hkArrayBase<Elem_141ee99a0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_141ee99a0)));
    }
    return hkResult(0);
}
}   // namespace f4m_141ee99a0

// @f4 0x141ee99f0
// hkArray<hkbKeyframeBonesModifier::KeyframeInfo,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141ee9a00 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141ee9a00)

struct hkMemoryAllocator_141ee9a00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141ee9a00 {
    uint64_t f[6];
};

template <typename T>
struct hkArray_141ee9a00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray_141ee9a00() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141ee9a00*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141ee9a00<Elem_141ee9a00>;
}   // namespace f4m_141ee9a00
