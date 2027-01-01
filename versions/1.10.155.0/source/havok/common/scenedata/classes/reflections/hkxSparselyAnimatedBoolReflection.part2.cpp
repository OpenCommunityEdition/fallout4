#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141ab8610
// finishLoadedObjecthkxSparselyAnimatedBool   hkxsparselyanimatedboolreflection.cpp:71
namespace f4m_141ab8620 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e07268;

void finishLoadedObjecthkxSparselyAnimatedBool_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07268;
    }
}
}   // namespace f4m_141ab8620

// @f4 0x141ab8630
// cleanupLoadedObjecthkxSparselyAnimatedBool   hkxsparselyanimatedboolreflection.cpp:77
namespace f4m_141ab8640 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxSparselyAnimatedBool_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8640

// @f4 0x141ab8640
// getVtablehkxSparselyAnimatedBool   hkxsparselyanimatedboolreflection.cpp:81
namespace f4m_141ab8650 {
extern unsigned char DAT_142e07268[];

void* getVtablehkxSparselyAnimatedBool_f()
{
    return DAT_142e07268;
}
}   // namespace f4m_141ab8650

// @f4 0x142aea670
// `dynamic initializer for 'hkxSparselyAnimatedBoolClass''   hkxsparselyanimatedboolreflection.cpp:61
namespace f4m_142aea680 {
extern unsigned char hkxSparselyAnimatedBoolClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxSparselyAnimatedBoolClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedBoolClass()
{
    hkClass_ctor(hkxSparselyAnimatedBoolClass_f, "hkxSparselyAnimatedBool", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkxSparselyAnimatedBoolClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142aea680

// @f4 0x142aea6e0
// `dynamic initializer for 'hkxSparselyAnimatedBoolTypeInfo''   hkxsparselyanimatedboolreflection.cpp:103
namespace f4m_142aea6f0 {
// The class description a Havok serializer registers at start-up.
// src: STRING "hkxSparselyAnimatedBool" (class name in the executable)
struct hkClassDescription {
    const char* name;        // 0x00
    const char* typeName;    // 0x08
    void* first;             // 0x10
    void* second;            // 0x18
    void* registered;        // 0x20
    uint64_t objectSize;     // 0x28
};

extern hkClassDescription hkxSparselyAnimatedBoolTypeInfo_f;
extern "C" void* getVtablehkxSparselyAnimatedBool_f();
extern "C" unsigned char finishLoadedObjecthkxSparselyAnimatedBool_2[];
extern "C" unsigned char cleanupLoadedObjecthkxSparselyAnimatedBool_2[];

// src: STRING "hkxSparselyAnimatedBool"
void hkxSparselyAnimatedBool_Register()
{
    void* registered = getVtablehkxSparselyAnimatedBool_f();
    hkxSparselyAnimatedBoolTypeInfo_f.name = "hkxSparselyAnimatedBool";
    hkxSparselyAnimatedBoolTypeInfo_f.typeName = "!hkxSparselyAnimatedBool";
    hkxSparselyAnimatedBoolTypeInfo_f.first = finishLoadedObjecthkxSparselyAnimatedBool_2;
    hkxSparselyAnimatedBoolTypeInfo_f.second = cleanupLoadedObjecthkxSparselyAnimatedBool_2;
    hkxSparselyAnimatedBoolTypeInfo_f.registered = registered;
    hkxSparselyAnimatedBoolTypeInfo_f.objectSize = 0x30;
}
}   // namespace f4m_142aea6f0
