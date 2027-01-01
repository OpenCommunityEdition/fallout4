#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b43f0
// finishLoadedObjecthkbVariableValueSet   hkbvariablevaluesetreflection.cpp:72
namespace f4m_1419b4400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dc2f10;

void finishLoadedObjecthkbVariableValueSet_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dc2f10;
    }
}
}   // namespace f4m_1419b4400

// @f4 0x1419b4410
// cleanupLoadedObjecthkbVariableValueSet   hkbvariablevaluesetreflection.cpp:78
namespace f4m_1419b4420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbVariableValueSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b4420

// @f4 0x1419b4420
// getVtablehkbVariableValueSet   hkbvariablevaluesetreflection.cpp:82
namespace f4m_1419b4430 {
extern unsigned char DAT_142dc2f10[];

void* getVtablehkbVariableValueSet_f()
{
    return DAT_142dc2f10;
}
}   // namespace f4m_1419b4430

// @f4 0x142ae51b0
// `dynamic initializer for 'hkbVariableValueSetClass''   hkbvariablevaluesetreflection.cpp:62
namespace f4m_142ae51c0 {
extern unsigned char hkbVariableValueSet_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbVariableValueSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbVariableValueSetClass()
{
    hkClass_ctor(hkbVariableValueSetClass_f, "hkbVariableValueSet", hkReferencedObjectClass_f, 64, 0, 0, 0, 0, hkbVariableValueSet_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142ae51c0
