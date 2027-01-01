#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de10a0
// hkbComputeDirectionModifier::staticClass   hkbcomputedirectionmodifierreflection.cpp:185
namespace f4m_141de10b0 {
extern unsigned char hkbComputeDirectionModifierClass_f[];

void* hkbComputeDirectionModifier_staticClass()
{
    return hkbComputeDirectionModifierClass_f;
}
}   // namespace f4m_141de10b0

// @f4 0x141de10b0
// finishLoadedObjecthkbComputeDirectionModifier   hkbcomputedirectionmodifierreflection.cpp:192
namespace f4m_141de10c0 {
void hkbComputeDirectionModifier_ctor(void* object);

void finishLoadedObjecthkbComputeDirectionModifier_f(void* object)
{
    if (object != 0)
        hkbComputeDirectionModifier_ctor(object);
}
}   // namespace f4m_141de10c0

// @f4 0x141de10d0
// cleanupLoadedObjecthkbComputeDirectionModifier   hkbcomputedirectionmodifierreflection.cpp:198
namespace f4m_141de10e0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbComputeDirectionModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de10e0

// @f4 0x141de10e0
// getVtablehkbComputeDirectionModifier   hkbcomputedirectionmodifierreflection.cpp:202
namespace f4m_141de10f0 {
// src: REASONED 0x141de10f0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbComputeDirectionModifier
{
public:
    hkbComputeDirectionModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[152];
};

void* getDefaulthkbComputeDirectionModifierName()
{
    hkbComputeDirectionModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace f4m_141de10f0

// @f4 0x142afa9b0
// `dynamic initializer for 'hkbComputeDirectionModifierClass''   hkbcomputedirectionmodifierreflection.cpp:182
namespace f4m_142afa9c0 {
extern unsigned char hkbComputeDirectionModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbComputeDirectionModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbComputeDirectionModifierClass()
{
    hkClass_ctor(hkbComputeDirectionModifierClass_f, "hkbComputeDirectionModifier", hkbModifierClass, 160, 0, 0, 0, 0, hkbComputeDirectionModifier_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142afa9c0

// @f4 0x142afaa20
// `dynamic initializer for 'hkbComputeDirectionModifierTypeInfo''   hkbcomputedirectionmodifierreflection.cpp:224
namespace f4m_142afaa30 {
extern const void* hkbComputeDirectionModifierTypeInfo_f;
extern const void* DAT_1465663d8;
extern void (*DAT_1465663e0)();
extern void (*DAT_1465663e8)();
extern void* DAT_1465663f0;
extern unsigned __int64 DAT_1465663f8;
extern char DAT_142e4cc80[];
extern char DAT_142e4cca0[];
void* getVtablehkbComputeDirectionModifier_f();
void finishLoadedObjecthkbComputeDirectionModifier_f();
void cleanupLoadedObjecthkbComputeDirectionModifier_f();

void init_hkbComputeDirectionModifierTypeInfo()
{
	void* pResult = getVtablehkbComputeDirectionModifier_f();
	hkbComputeDirectionModifierTypeInfo_f = DAT_142e4cc80;
	DAT_1465663d8 = DAT_142e4cca0;
	DAT_1465663e0 = finishLoadedObjecthkbComputeDirectionModifier_f;
	DAT_1465663e8 = cleanupLoadedObjecthkbComputeDirectionModifier_f;
	DAT_1465663f0 = pResult;
	DAT_1465663f8 = 0xa0;
}
}   // namespace f4m_142afaa30
