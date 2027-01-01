#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1419cbee0
// finishLoadedObjecthkbEvent   hkbeventreflection.cpp:70
namespace f4m_1419cbef0 {
void finishLoadedObjecthkbEvent_f()
{
}
}   // namespace f4m_1419cbef0

// @f4 0x1419cbef0
// cleanupLoadedObjecthkbEvent   hkbeventreflection.cpp:76
namespace f4m_1419cbf00 {
// Nothing to unload for an event.
// src: PC_PDB_2019 0x1419cbf00
void cleanupLoadedObjecthkbEvent()
{
}
}   // namespace f4m_1419cbf00

// @f4 0x1419cbf00
// finishLoadedObjecthkbEventBase   hkbeventreflection.cpp:162
namespace f4m_1419cbf10 {
// Nothing to finish for an event property.  The generated name is shared with
// 0x1419cbf30, so both copies keep their own placeholder names.
// src: PC_PDB_2019 0x1419cbf10
extern "C" void finishLoadedObjecthkbEventBase_f()
{
}
}   // namespace f4m_1419cbf10

// @f4 0x1419cbf10
// cleanupLoadedObjecthkbEventBase   hkbeventreflection.cpp:168
namespace f4m_1419cbf20 {
// Nothing to unload for an event base.
// src: PC_PDB_2019 0x1419cbf20
void cleanupLoadedObjecthkbEventBase()
{
}
}   // namespace f4m_1419cbf20

// @f4 0x1419cbf20
// finishLoadedObjecthkbEventProperty   hkbeventreflection.cpp:211
namespace f4m_1419cbf30 {
// Nothing to finish for an event property (duplicate generated name; own
// placeholder so the two copies never collide).
// src: PC_PDB_2019 0x1419cbf30
extern "C" void finishLoadedObjecthkbEventProperty_f()
{
}
}   // namespace f4m_1419cbf30

// @f4 0x1419cbf30
// cleanupLoadedObjecthkbEventProperty   hkbeventreflection.cpp:217
namespace f4m_1419cbf40 {
// src: PC_PDB_2019 0x1419cbf40

struct hkRefObj_1419cbf40 {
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

struct hkbClipTrigger_1419cbf40 {
    uint8_t unk00[0x8];
    hkRefObj_1419cbf40* m_pntr;
};

void target_1419cbf40(hkbClipTrigger_1419cbf40* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_1419cbf40

// @f4 0x142ae6060
// `dynamic initializer for 'hkbEventBaseClass''   hkbeventreflection.cpp:152
namespace f4m_142ae6070 {
extern unsigned char hkbEventBase_Default[];
extern unsigned char hkbEventBaseEnums[];
extern unsigned char hkbEventBaseClass_Members[];
extern unsigned char hkbEventBaseClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventBaseClass()
{
    hkClass_ctor(hkbEventBaseClass_f, "hkbEventBase", 0, 16, 0, 0, hkbEventBaseEnums, 1, hkbEventBaseClass_Members, 2, hkbEventBase_Default, 0, 0, 0);
}
}   // namespace f4m_142ae6070

// @f4 0x142ae60d0
// `dynamic initializer for 'hkbEventClass''   hkbeventreflection.cpp:60
namespace f4m_142ae60e0 {
extern unsigned char hkbEvent_Members[];
extern unsigned char hkbEventClass_f[];
extern unsigned char hkbEventBaseClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbEventClass()
{
    hkClass_ctor(hkbEventClass_f, "hkbEvent", hkbEventBaseClass_f, 24, 0, 0, 0, 0, hkbEvent_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142ae60e0

// @f4 0x142ae6140
// `dynamic initializer for 'hkbEventPropertyClass''   hkbeventreflection.cpp:201
namespace f4m_142ae6150 {
extern unsigned char hkbEventBaseClass_f[];
extern unsigned char hkbEventPropertyClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hkbEventPropertyClass()
{
    hkClass_ctor(hkbEventPropertyClass_f, "hkbEventProperty", hkbEventBaseClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace f4m_142ae6150
