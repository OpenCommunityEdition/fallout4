#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x141f553e0
// hkVariableTweakingHelper::~hkVariableTweakingHelper   hkvariabletweakinghelper.cpp:127
namespace f4m_141f553f0 {
class hkMemoryAllocator {
public:
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc[];

struct hkContainerHeapAllocator {
    static __forceinline hkMemoryAllocator& get() {
        return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    }
};

class hkStringPtr {
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void vfn08();
    virtual void vfn10();
    virtual void deleteThis() const;

    union {
        long m_refCountAndSize;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };

    __forceinline void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long nextVal;
            do {
                oldVal = m_refCountAndSize;
                nextVal = oldVal ^ (((oldVal - 1) ^ oldVal) & 0xFFFF);
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refCountAndSize), nextVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(nextVal) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
struct hkPodArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkPodArray() {
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

template <class T>
struct hkObjArray {
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    __forceinline ~hkObjArray() {
        T* data = m_data;
        for (int32_t i = m_size - 1; i >= 0; --i) {
            data[i].~T();
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            hkContainerHeapAllocator::get().bufFree(m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    }
};

struct hkTweakEntry16 {
    hkStringPtr m_name;
    uint64_t unk08;
};

struct hkTweakEntry32 {
    hkStringPtr m_name;
    uint8_t unk08[0x18];
};

class hkVariableTweakingHelper {
public:
    ~hkVariableTweakingHelper();

    hkObjArray<hkTweakEntry16> m_boolVars;
    hkObjArray<hkTweakEntry16> m_intVars;
    hkObjArray<hkTweakEntry16> m_realVars;
    hkObjArray<hkTweakEntry32> m_vecVars;
    hkReferencedObject* m_tweaker;
    hkPodArray<uint32_t> m_boolActions;
    hkPodArray<uint32_t> m_intActions;
    hkPodArray<uint32_t> m_realActions;
    hkPodArray<uint32_t> m_vecActions;
};

// src: PC_PDB_2019 0x141f553f0
hkVariableTweakingHelper::~hkVariableTweakingHelper() {
    m_tweaker->removeReference();
}
}   // namespace f4m_141f553f0
