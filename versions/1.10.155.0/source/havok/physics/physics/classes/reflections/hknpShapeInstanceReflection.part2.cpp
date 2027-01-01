#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a5e730
// hknpShapeInstance::staticClass   hknpshapeinstancereflection.cpp:84
namespace f4m_141a5e740 {
extern unsigned char hknpShapeInstanceClass_f[];

void* hknpShapeInstance_staticClass()
{
    return hknpShapeInstanceClass_f;
}
}   // namespace f4m_141a5e740

// @f4 0x141a5e740
// finishLoadedObjecthknpShapeInstance   hknpshapeinstancereflection.cpp:91
namespace f4m_141a5e750 {
void finishLoadedObjecthknpShapeInstance_f()
{
}
}   // namespace f4m_141a5e750

// @f4 0x141a5e750
// cleanupLoadedObjecthknpShapeInstance   hknpshapeinstancereflection.cpp:97
namespace f4m_141a5e760 {
// src: PC_PDB_2019 0x141a5e760

struct hkRefObj_141a5e760 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger_141a5e760 {
    uint8_t unk00[0x50];
    hkRefObj_141a5e760* m_pntr;
};

void target_141a5e760(hkbClipTrigger_141a5e760* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141a5e760

// @f4 0x142ae7670
// `dynamic initializer for 'hknpShapeInstanceClass''   hknpshapeinstancereflection.cpp:81
namespace f4m_142ae7680 {
extern unsigned char hknpShapeInstance_Members[];
extern unsigned char hknpShapeInstanceEnums[];
extern unsigned char hknpShapeInstanceClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpShapeInstanceClass()
{
    hkClass_ctor(hknpShapeInstanceClass_f, "hknpShapeInstance", 0, 128, 0, 0, hknpShapeInstanceEnums, 1, hknpShapeInstance_Members, 6, 0, 0, 0, 1);
}
}   // namespace f4m_142ae7680
