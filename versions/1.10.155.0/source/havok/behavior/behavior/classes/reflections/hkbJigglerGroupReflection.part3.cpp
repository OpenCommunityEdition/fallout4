#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4870
// hkRefPtr<hkbBoneIndexArray>::hkRefPtr<hkbBoneIndexArray>   hkrefptr.inl:15
namespace f4m_141de4880 {
struct Obj_141de4880
{
    void* hkRefPtr_ctor();
};

void* Obj_141de4880::hkRefPtr_ctor()
{
    return this;
}
}   // namespace f4m_141de4880

// @f4 0x141de48a0
// hkRefPtr<hkbBoneIndexArray>::~hkRefPtr<hkbBoneIndexArray>   hkrefptr.inl:61
namespace f4m_141de48b0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141de48b0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141de48b0();
};

hkRefPtr_141de48b0::~hkRefPtr_141de48b0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141de48b0
