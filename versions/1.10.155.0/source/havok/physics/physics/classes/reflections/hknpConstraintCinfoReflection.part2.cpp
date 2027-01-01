#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a660
// finishLoadedObjecthknpConstraintCinfo   hknpconstraintcinforeflection.cpp:73
namespace f4m_141a6a670 {
void finishLoadedObjecthknpConstraintCinfo_f()
{
}
}   // namespace f4m_141a6a670

// @f4 0x141a6a670
// cleanupLoadedObjecthknpConstraintCinfo   hknpconstraintcinforeflection.cpp:79
namespace f4m_141a6a680 {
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

struct hkRefPtr_141a6a680 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141a6a680();
};

hkRefPtr_141a6a680::~hkRefPtr_141a6a680() {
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
}   // namespace f4m_141a6a680

// @f4 0x142ae8470
// `dynamic initializer for 'hknpConstraintCinfoClass''   hknpconstraintcinforeflection.cpp:63
namespace f4m_142ae8480 {
extern unsigned char hknpConstraintCinfoClass_Members_f[];
extern unsigned char hknpConstraintCinfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpConstraintCinfoClass()
{
    hkClass_ctor(hknpConstraintCinfoClass_f, "hknpConstraintCinfo", 0, 24, 0, 0, 0, 0, hknpConstraintCinfoClass_Members_f, 4, 0, 0, 0, 2);
}
}   // namespace f4m_142ae8480

// @f4 0x142ae84e0
// `dynamic initializer for 'hknpConstraintCinfoClass_Members''   hknpconstraintcinforeflection.cpp:46
namespace f4m_142ae84f0 {
extern uint64_t hknpConstraintFlagsEnumEnum;
extern uint64_t DAT_14383ec88;

void init_hknpConstraintCinfoClass_Members()
{
    DAT_14383ec88 = hknpConstraintFlagsEnumEnum;
}
}   // namespace f4m_142ae84f0
