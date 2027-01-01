#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x1418ba9c0
// finishLoadedObjecthkbCharacterData   hkbcharacterdatareflection.cpp:113
namespace f4m_1418ba9d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbCharacterData_ctor(void* apThis);

void finishLoadedObjecthkbCharacterData_f(void* apThis)
{
	if (apThis)
		hkbCharacterData_ctor(apThis);
}
}   // namespace f4m_1418ba9d0

// @f4 0x1418ba9e0
// cleanupLoadedObjecthkbCharacterData   hkbcharacterdatareflection.cpp:119
namespace f4m_1418ba9f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbCharacterData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418ba9f0

// @f4 0x1418ba9f0
// getVtablehkbCharacterData   hkbcharacterdatareflection.cpp:123
namespace f4m_1418baa00 {
void hkbCharacterData_ctor(void* buffer, uint32_t flags);

void* getVtablehkbCharacterData_f()
{
    uint8_t buffer[0xF0];
    hkbCharacterData_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_1418baa00

// @f4 0x142ae25c0
// `dynamic initializer for 'hkbCharacterDataClass''   hkbcharacterdatareflection.cpp:103
namespace f4m_142ae25d0 {
extern unsigned char hkbCharacterData_Default[];
extern unsigned char hkbCharacterDataClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbCharacterDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbCharacterDataClass()
{
    hkClass_ctor(hkbCharacterDataClass_f, "hkbCharacterData", hkReferencedObjectClass_f, 240, 0, 0, 0, 0, hkbCharacterDataClass_Members, 17, hkbCharacterData_Default, 0, 0, 10);
}
}   // namespace f4m_142ae25d0

// @f4 0x142ae2630
// `dynamic initializer for 'hkbCharacterDataTypeInfo''   hkbcharacterdatareflection.cpp:145
namespace f4m_142ae2640 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbCharacterData_f();

extern unsigned char finishLoadedObjecthkbCharacterData_2[];
extern unsigned char cleanupLoadedObjecthkbCharacterData_2[];
extern const char* hkbCharacterDataTypeInfo_f;
extern const char* DAT_145b07548;
extern void* DAT_145b07550;
extern void* DAT_145b07558;
extern void* DAT_145b07560;
extern uint64_t DAT_145b07568;

void init_hkbCharacterDataTypeInfo()
{
    void* parent = getVtablehkbCharacterData_f();
    DAT_145b07568 = 0xf0;
    hkbCharacterDataTypeInfo_f = "hkbCharacterData";
    DAT_145b07548 = "!hkbCharacterData";
    DAT_145b07550 = finishLoadedObjecthkbCharacterData_2;
    DAT_145b07558 = cleanupLoadedObjecthkbCharacterData_2;
    DAT_145b07560 = parent;
}
}   // namespace f4m_142ae2640
