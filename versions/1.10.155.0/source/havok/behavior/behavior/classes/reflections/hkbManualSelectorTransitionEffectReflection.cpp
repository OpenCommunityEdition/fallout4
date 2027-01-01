#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5520
// finishLoadedObjecthkbManualSelectorTransitionEffect   hkbmanualselectortransitioneffectreflection.cpp:137
namespace f4m_141de5530 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbManualSelectorTransitionEffect_ctor(void* apThis);

void finishLoadedObjecthkbManualSelectorTransitionEffect_f(void* apThis)
{
	if (apThis)
		hkbManualSelectorTransitionEffect_ctor(apThis);
}
}   // namespace f4m_141de5530

// @f4 0x141de5540
// cleanupLoadedObjecthkbManualSelectorTransitionEffect   hkbmanualselectortransitioneffectreflection.cpp:143
namespace f4m_141de5550 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbManualSelectorTransitionEffect_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5550

// @f4 0x141de5550
// getVtablehkbManualSelectorTransitionEffect   hkbmanualselectortransitioneffectreflection.cpp:147
namespace f4m_141de5560 {
void hkbManualSelectorTransitionEffect_ctor(void* buffer, uint32_t flags);

void* getVtablehkbManualSelectorTransitionEffect_f()
{
    uint8_t buffer[0xF0];
    hkbManualSelectorTransitionEffect_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de5560

// @f4 0x142afdb80
// `dynamic initializer for 'hkbManualSelectorTransitionEffectClass''   hkbmanualselectortransitioneffectreflection.cpp:127
namespace f4m_142afdb90 {
extern unsigned char hkbManualSelectorTransitionEffect_Members[];
extern unsigned char hkbManualSelectorTransitionEffect_Attributes[];
extern unsigned char hkbManualSelectorTransitionEffect_Default[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbManualSelectorTransitionEffectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, void*, int, int);

void init_hkbManualSelectorTransitionEffectClass()
{
    hkClass_ctor(hkbManualSelectorTransitionEffectClass_f, "hkbManualSelectorTransitionEffect", hkbTransitionEffectClass, 232, 0, 0, 0, 0, hkbManualSelectorTransitionEffect_Members, 7, hkbManualSelectorTransitionEffect_Default, hkbManualSelectorTransitionEffect_Attributes, 0, 0);
}
}   // namespace f4m_142afdb90

// @f4 0x142afdc00
// `dynamic initializer for 'hkbManualSelectorTransitionEffectTypeInfo''   hkbmanualselectortransitioneffectreflection.cpp:169
namespace f4m_142afdc10 {
void finishLoadedObjecthkbManualSelectorTransitionEffect_f(void* object);
void cleanupLoadedObjecthkbManualSelectorTransitionEffect_f(void* object);
void* getVtablehkbManualSelectorTransitionEffect_f();

struct TypeInfo_142afdc10
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo_142afdc10 hkbManualSelectorTransitionEffectTypeInfo_f;

// Registers the Havok type info for hkbManualSelectorTransitionEffect (src: STRING "hkbManualSelectorTransitionEffect").
void init_hkbManualSelectorTransitionEffectTypeInfo()
{
    void* classInfo = getVtablehkbManualSelectorTransitionEffect_f();
    hkbManualSelectorTransitionEffectTypeInfo_f.name = "hkbManualSelectorTransitionEffect";
    hkbManualSelectorTransitionEffectTypeInfo_f.scopedName = "!hkbManualSelectorTransitionEffect";
    hkbManualSelectorTransitionEffectTypeInfo_f.finishLoaded = finishLoadedObjecthkbManualSelectorTransitionEffect_f;
    hkbManualSelectorTransitionEffectTypeInfo_f.cleanupLoaded = cleanupLoadedObjecthkbManualSelectorTransitionEffect_f;
    hkbManualSelectorTransitionEffectTypeInfo_f.classInfo = classInfo;
    hkbManualSelectorTransitionEffectTypeInfo_f.size = 0xe8;
}
}   // namespace f4m_142afdc10
