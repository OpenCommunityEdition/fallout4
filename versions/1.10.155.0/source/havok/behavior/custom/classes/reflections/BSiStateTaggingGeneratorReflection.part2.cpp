#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1418bc710
// finishLoadedObjectBSiStateTaggingGenerator   bsistatetagginggeneratorreflection.cpp:123
namespace f4m_1418bc720 {
void BSiStateTaggingGenerator_ctor(void* object);

void finishLoadedObjectBSiStateTaggingGenerator_f(void* object)
{
    if (object != 0)
        BSiStateTaggingGenerator_ctor(object);
}
}   // namespace f4m_1418bc720

// @f4 0x1418bc730
// cleanupLoadedObjectBSiStateTaggingGenerator   bsistatetagginggeneratorreflection.cpp:129
namespace f4m_1418bc740 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjectBSiStateTaggingGenerator_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418bc740

// @f4 0x1418bc740
// getVtableBSiStateTaggingGenerator   bsistatetagginggeneratorreflection.cpp:133
namespace f4m_1418bc750 {
struct BSiStateTaggingGenerator
{
    uint8_t storage[0xa0];
};

void BSiStateTaggingGenerator_ctor(BSiStateTaggingGenerator*, int);

void* getVtableBSiStateTaggingGenerator_f()
{
    BSiStateTaggingGenerator u;
    BSiStateTaggingGenerator_ctor(&u, 0);
    return *(void**)&u;
}
}   // namespace f4m_1418bc750

// @f4 0x142ae2760
// `dynamic initializer for 'BSiStateTaggingGeneratorClass''   bsistatetagginggeneratorreflection.cpp:113
namespace f4m_142ae2770 {
extern unsigned char BSiStateTaggingGeneratorClass_Members[];
extern unsigned char BSiStateTaggingGenerator_Default[];
extern unsigned char BSiStateTaggingGeneratorClass_f[];
extern unsigned char hkbGeneratorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_BSiStateTaggingGeneratorClass()
{
    hkClass_ctor(BSiStateTaggingGeneratorClass_f, "BSiStateTaggingGenerator", hkbGeneratorClass, 160, 0, 0, 0, 0, BSiStateTaggingGeneratorClass_Members, 3, BSiStateTaggingGenerator_Default, 0, 0, 1);
}
}   // namespace f4m_142ae2770

// @f4 0x142ae27d0
// `dynamic initializer for 'BSiStateTaggingGeneratorTypeInfo''   bsistatetagginggeneratorreflection.cpp:155
namespace f4m_142ae27e0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtableBSiStateTaggingGenerator_f();
void finishLoadedObjectBSiStateTaggingGenerator_f();
void cleanupLoadedObjectBSiStateTaggingGenerator_f();

extern uint64_t DAT_145b07678;
extern const char* BSiStateTaggingGeneratorTypeInfo_f;
extern const char* DAT_145b07658;
extern void (*DAT_145b07660)();
extern void (*DAT_145b07668)();
extern void* DAT_145b07670;

void init_BSiStateTaggingGeneratorTypeInfo()
{
    void* parent = getVtableBSiStateTaggingGenerator_f();
    DAT_145b07678 = 0xa0;
    BSiStateTaggingGeneratorTypeInfo_f = "BSiStateTaggingGenerator";
    DAT_145b07658 = "!BSiStateTaggingGenerator";
    DAT_145b07660 = finishLoadedObjectBSiStateTaggingGenerator_f;
    DAT_145b07668 = cleanupLoadedObjectBSiStateTaggingGenerator_f;
    DAT_145b07670 = parent;
}
}   // namespace f4m_142ae27e0
