#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3b50
// finishLoadedObjecthkbFootIkControlsModifierLeg   hkbfootikcontrolsmodifierreflection.cpp:162
namespace f4m_141de3b60 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbFootIkControlsModifierLeg_f() {
}
}   // namespace f4m_141de3b60

// @f4 0x141de3b60
// cleanupLoadedObjecthkbFootIkControlsModifierLeg   hkbfootikcontrolsmodifierreflection.cpp:168
namespace f4m_141de3b70 {
// src: PC_PDB_2019 0x141de3b70

struct hkRefObj_141de3b70 {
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

struct hkbClipTrigger_141de3b70 {
    uint8_t unk00[0x18];
    hkRefObj_141de3b70* m_pntr;
};

void target_141de3b70(hkbClipTrigger_141de3b70* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace f4m_141de3b70

// @f4 0x141de3bd0
// finishLoadedObjecthkbFootIkControlsModifier   hkbfootikcontrolsmodifierreflection.cpp:278
namespace f4m_141de3be0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbFootIkControlsModifier_ctor(void* apThis);

void finishLoadedObjecthkbFootIkControlsModifier_f(void* apThis)
{
	if (apThis)
		hkbFootIkControlsModifier_ctor(apThis);
}
}   // namespace f4m_141de3be0

// @f4 0x141de3bf0
// cleanupLoadedObjecthkbFootIkControlsModifier   hkbfootikcontrolsmodifierreflection.cpp:284
namespace f4m_141de3c00 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbFootIkControlsModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3c00

// @f4 0x141de3c00
// getVtablehkbFootIkControlsModifier   hkbfootikcontrolsmodifierreflection.cpp:288
namespace f4m_141de3c10 {
// src: REASONED - constructs an hkbFootIkControlsModifier on the stack (zeroed finish flag) and
// returns the pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbFootIkControlsModifier
{
public:
    hkbFootIkControlsModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0x1a];   // 0x08
};

void *getVtablehkbFootIkControlsModifier_f()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbFootIkControlsModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace f4m_141de3c10

// @f4 0x142afc3d0
// `dynamic initializer for 'hkbFootIkControlsModifierClass''   hkbfootikcontrolsmodifierreflection.cpp:268
namespace f4m_142afc3e0 {
extern unsigned char hkbFootIkControlsModifierClass_Members[];
extern unsigned char hkbFootIkControlsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbFootIkControlsModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkControlsModifierClass()
{
    hkClass_ctor(hkbFootIkControlsModifierClass_f, "hkbFootIkControlsModifier", hkbModifierClass, 224, 0, 0, 0, 0, hkbFootIkControlsModifierClass_Members, 4, hkbFootIkControlsModifier_Default, 0, 0, 1);
}
}   // namespace f4m_142afc3e0

// @f4 0x142afc440
// `dynamic initializer for 'hkbFootIkControlsModifierLegClass''   hkbfootikcontrolsmodifierreflection.cpp:152
namespace f4m_142afc450 {
extern unsigned char hkbFootIkControlsModifier_LegClass_Members[];
extern unsigned char hkbFootIkControlsModifierLeg_Default[];
extern unsigned char hkbFootIkControlsModifierLegClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbFootIkControlsModifierLegClass()
{
    hkClass_ctor(hkbFootIkControlsModifierLegClass_f, "hkbFootIkControlsModifierLeg", 0, 48, 0, 0, 0, 0, hkbFootIkControlsModifier_LegClass_Members, 6, hkbFootIkControlsModifierLeg_Default, 0, 0, 1);
}
}   // namespace f4m_142afc450

// @f4 0x142afc4b0
// `dynamic initializer for 'hkbFootIkControlsModifierTypeInfo''   hkbfootikcontrolsmodifierreflection.cpp:310
namespace f4m_142afc4c0 {
extern const void* hkbFootIkControlsModifierTypeInfo_f;
extern const void* DAT_146567438;
extern void (*DAT_146567440)();
extern void (*DAT_146567448)();
extern void* DAT_146567450;
extern unsigned __int64 DAT_146567458;
extern char DAT_142ddc998[];
extern char DAT_142e51f88[];
void* getVtablehkbFootIkControlsModifier_f();
void finishLoadedObjecthkbFootIkControlsModifier_f();
void cleanupLoadedObjecthkbFootIkControlsModifier_f();

void init_hkbFootIkControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbFootIkControlsModifier_f();
	hkbFootIkControlsModifierTypeInfo_f = DAT_142ddc998;
	DAT_146567438 = DAT_142e51f88;
	DAT_146567440 = finishLoadedObjecthkbFootIkControlsModifier_f;
	DAT_146567448 = cleanupLoadedObjecthkbFootIkControlsModifier_f;
	DAT_146567450 = pResult;
	DAT_146567458 = 0xe0;
}
}   // namespace f4m_142afc4c0
