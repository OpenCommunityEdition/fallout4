#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <windows.h>

// @f4 0x141de3e50
// finishLoadedObjecthkbFootIkModifierLeg   hkbfootikmodifierreflection.cpp:341
namespace f4m_141de3e60 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkModifierLeg_f() {
}
}   // namespace f4m_141de3e60

// @f4 0x141de3e60
// cleanupLoadedObjecthkbFootIkModifierLeg   hkbfootikmodifierreflection.cpp:347
namespace f4m_141de3e70 {
// src: PC_PDB_2019 0x141de3e70

struct hkRefObj_141de3e70 {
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

struct hkbClipTrigger_141de3e70 {
    uint8_t unk00[0x58];
    hkRefObj_141de3e70* m_pntr;
};

void target_141de3e70(hkbClipTrigger_141de3e70* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3e70

// @f4 0x141de3ed0
// cleanupLoadedObjecthkbFootIkModifierInternalLegData   hkbfootikmodifierreflection.cpp:400
namespace f4m_141de3ee0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkbFootIkModifierInternalLegData_f() {
}
}   // namespace f4m_141de3ee0

// @f4 0x141de3ee0
// finishLoadedObjecthkbFootIkModifier   hkbfootikmodifierreflection.cpp:680
namespace f4m_141de3ef0 {
void hkbFootIkModifier_ctor(void* object);

void finishLoadedObjecthkbFootIkModifier_f(void* object)
{
    if (object != 0)
        hkbFootIkModifier_ctor(object);
}
}   // namespace f4m_141de3ef0

// @f4 0x141de3f00
// cleanupLoadedObjecthkbFootIkModifier   hkbfootikmodifierreflection.cpp:686
namespace f4m_141de3f10 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbFootIkModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3f10

// @f4 0x141de3f10
// getVtablehkbFootIkModifier   hkbfootikmodifierreflection.cpp:690
namespace f4m_141de3f20 {
// src: PC_PDB_2019 0x141de3f20

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbFootIkModifier
{
public:
    hkbFootIkModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xe0];
};

void* getVtablehkbFootIkModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbFootIkModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de3f20

// @f4 0x141de3f40
// hkbFootIkModifier::Leg::~Leg
namespace f4m_141de3f50 {
// src: PC_PDB_2019 0x141de3f50

struct hkRefObj_141de3f50 {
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

struct hkbClipTrigger_141de3f50 {
    uint8_t unk00[0x58];
    hkRefObj_141de3f50* m_pntr;
};

void target_141de3f50(hkbClipTrigger_141de3f50* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3f50

// @f4 0x141de3fd0
// hkbFootIkModifier::Leg::operator delete   hkbfootikmodifier.h:85
namespace f4m_141de3fe0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbFootIkModifier_Leg_op_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return;
}
}   // namespace f4m_141de3fe0

// @f4 0x141de4010
// hkbFootIkModifier::Leg::`scalar deleting destructor'
namespace f4m_141de4020 {
class hkbFootIkModifier_Leg {
public:
    char pad[0x58];
    hkReferencedObject* m_ground;
    char pad2[0x90 - 0x60];

    __forceinline void operator delete(void* p, hk_size_t) {
        if (p) hkMemoryRouter::getInstance().heap().blockFree(p, 0x90);
    }
};

// src: PC_PDB_2019 0x141de4020
extern "C" hkbFootIkModifier_Leg* hkbFootIkModifier_Leg_scalar_deleting_destructor(hkbFootIkModifier_Leg* self, unsigned int flags)
{
    hkReferencedObject** g = (hkReferencedObject**)((char*)self + 0x58);
    if (*g) (*g)->removeReference();
    *g = 0;
    if ((flags & 1) && self) {
        hkbFootIkModifier_Leg::operator delete(self, 0x90);
    }
    return self;
}
}   // namespace f4m_141de4020

// @f4 0x142afc640
// `dynamic initializer for 'hkbFootIkModifier::Members''   hkbfootikmodifierreflection.cpp:622
namespace f4m_142afc650 {
extern uint64_t hkbFootIkModifierAlignModeEnum;
extern uint64_t DAT_143857c18;

void init_Members()
{
    DAT_143857c18 = hkbFootIkModifierAlignModeEnum;
}
}   // namespace f4m_142afc650

// @f4 0x142afc650
// `dynamic initializer for 'hkbFootIkModifierClass''   hkbfootikmodifierreflection.cpp:670
namespace f4m_142afc660 {
extern unsigned char hkbFootIkModifierEnums[];
extern unsigned char hkbFootIkModifier_Default[];
extern unsigned char hkbFootIkModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbFootIkModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkModifierClass()
{
    hkClass_ctor(hkbFootIkModifierClass_f, "hkbFootIkModifier", hkbModifierClass, 224, 0, 0, hkbFootIkModifierEnums, 1, hkbFootIkModifier_Members, 20, hkbFootIkModifier_Default, 0, 0, 4);
}
}   // namespace f4m_142afc660

// @f4 0x142afc6d0
// `dynamic initializer for 'hkbFootIkModifierInternalLegDataClass''   hkbfootikmodifierreflection.cpp:390
namespace f4m_142afc6e0 {
extern unsigned char hkbFootIkModifier_InternalLegDataClass_Members[];
extern unsigned char hkbFootIkModifierInternalLegDataClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbFootIkModifierInternalLegDataClass()
{
    hkClass_ctor(hkbFootIkModifierInternalLegDataClass_f, "hkbFootIkModifierInternalLegData", 0, 32, 0, 0, 0, 0, hkbFootIkModifier_InternalLegDataClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142afc6e0

// @f4 0x142afc740
// `dynamic initializer for 'hkbFootIkModifierLegClass''   hkbfootikmodifierreflection.cpp:331
namespace f4m_142afc750 {
extern unsigned char hkbFootIkModifier_LegClass_Members[];
extern const char hkbFootIkModifierLeg_Default[];
extern unsigned char hkbFootIkModifierLegClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbFootIkModifierLegClass()
{
    hkClass_ctor(hkbFootIkModifierLegClass_f, "hkbFootIkModifierLeg", 0, 144, 0, 0, 0, 0, hkbFootIkModifier_LegClass_Members, 17, hkbFootIkModifierLeg_Default, 0, 0, 2);
}
}   // namespace f4m_142afc750

// @f4 0x142afc7b0
// `dynamic initializer for 'hkbFootIkModifierTypeInfo''   hkbfootikmodifierreflection.cpp:712
namespace f4m_142afc7c0 {
extern const void* hkbFootIkModifierTypeInfo_f;
extern const void* DAT_146567628;
extern void (*DAT_146567630)();
extern void (*DAT_146567638)();
extern void* DAT_146567640;
extern unsigned __int64 DAT_146567648;
extern char DAT_142ddd6e8[];
extern char DAT_142e533b8[];
void* getVtablehkbFootIkModifier_f();
void finishLoadedObjecthkbFootIkModifier_f();
void cleanupLoadedObjecthkbFootIkModifier_f();

void init_hkbFootIkModifierTypeInfo()
{
	void* pResult = getVtablehkbFootIkModifier_f();
	hkbFootIkModifierTypeInfo_f = DAT_142ddd6e8;
	DAT_146567628 = DAT_142e533b8;
	DAT_146567630 = finishLoadedObjecthkbFootIkModifier_f;
	DAT_146567638 = cleanupLoadedObjecthkbFootIkModifier_f;
	DAT_146567640 = pResult;
	DAT_146567648 = 0xe0;
}
}   // namespace f4m_142afc7c0
