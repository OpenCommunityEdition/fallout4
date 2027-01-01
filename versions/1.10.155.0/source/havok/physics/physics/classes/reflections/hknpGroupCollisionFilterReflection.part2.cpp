#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e06320
// finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516   hknpgroupcollisionfilterreflection.cpp:132
namespace f4m_141e06330 {
extern uint8_t DAT_142dd1a78;

void finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1a78;
    }
}
}   // namespace f4m_141e06330

// @f4 0x141e06340
// cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516   hknpgroupcollisionfilterreflection.cpp:138
namespace f4m_141e06350 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06350

// @f4 0x141e06350
// getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516   hknpgroupcollisionfilterreflection.cpp:142
namespace f4m_141e06360 {
extern unsigned char DAT_142dd1a78[];

void* getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f()
{
    return DAT_142dd1a78;
}
}   // namespace f4m_141e06360

// @f4 0x142b10d30
// `dynamic initializer for 'hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class''   hknpgroupcollisionfilterreflection.cpp:126
namespace f4m_142b10d40 {
extern unsigned char hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_typenameClass_Members[];
extern unsigned char hknpCollisionFilterClass[];
extern unsigned char hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class()
{
    hkClass_ctor(hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class_f, "hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516", hknpCollisionFilterClass, 176, 0, 0, 0, 0, hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_typenameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10d40

// @f4 0x142b10da0
// `dynamic initializer for 'hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo''   hknpgroupcollisionfilterreflection.cpp:164
namespace f4m_142b10db0 {
extern const void* hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_f;
extern const void* DAT_146574c98;
extern void (*DAT_146574ca0)();
extern void (*DAT_146574ca8)();
extern void* DAT_146574cb0;
extern unsigned __int64 DAT_146574cb8;
extern char DAT_142e91070[];
extern char DAT_142e910c0[];
void* getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f();
void finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f();
void cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f();

void init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo()
{
	void* pResult = getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f();
	hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_f = DAT_142e91070;
	DAT_146574c98 = DAT_142e910c0;
	DAT_146574ca0 = finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f;
	DAT_146574ca8 = cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f;
	DAT_146574cb0 = pResult;
	DAT_146574cb8 = 0xb0;
}
}   // namespace f4m_142b10db0
