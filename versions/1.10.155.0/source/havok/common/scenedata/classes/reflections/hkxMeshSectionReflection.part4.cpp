#include "f4_common.h"
#include "havok_base.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141a863d0
// finishLoadedObjecthkxMeshSection   hkxmeshsectionreflection.cpp:80
namespace f4m_141a863e0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e01cc0;

void finishLoadedObjecthkxMeshSection_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e01cc0;
    }
}
}   // namespace f4m_141a863e0

// @f4 0x141a863f0
// cleanupLoadedObjecthkxMeshSection   hkxmeshsectionreflection.cpp:86
namespace f4m_141a86400 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkxMeshSection_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a86400

// @f4 0x141a86400
// getVtablehkxMeshSection   hkxmeshsectionreflection.cpp:90
namespace f4m_141a86410 {
extern unsigned char DAT_142e01cc0[];

void* getVtablehkxMeshSection_f()
{
    return DAT_142e01cc0;
}
}   // namespace f4m_141a86410

// @f4 0x142ae8f80
// `dynamic initializer for 'hkxMeshSectionClass''   hkxmeshsectionreflection.cpp:70
namespace f4m_142ae8f90 {
extern unsigned char hkxMeshSectionClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxMeshSectionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxMeshSectionClass()
{
    hkClass_ctor(hkxMeshSectionClass_f, "hkxMeshSection", hkReferencedObjectClass_f, 112, 0, 0, 0, 0, hkxMeshSectionClass_Members, 7, 0, 0, 0, 5);
}
}   // namespace f4m_142ae8f90

// @f4 0x142ae8ff0
// `dynamic initializer for 'hkxMeshSectionTypeInfo''   hkxmeshsectionreflection.cpp:112
namespace f4m_142ae9000 {
extern const char* hkxMeshSectionTypeInfo_f;
extern const char* DAT_145b0b9d8;
extern void* DAT_145b0b9e0;
extern void* DAT_145b0b9e8;
extern void* DAT_145b0b9f0;
extern unsigned __int64 DAT_145b0b9f8;
void* getVtablehkxMeshSection_f();
void finishLoadedObjecthkxMeshSection_f(void* apObject);
void cleanupLoadedObjecthkxMeshSection_f(void* apObject);

void init_hkxMeshSectionTypeInfo()
{
	void* pType = getVtablehkxMeshSection_f();
	hkxMeshSectionTypeInfo_f = "hkxMeshSection";
	DAT_145b0b9d8 = "!hkxMeshSection";
	DAT_145b0b9e0 = finishLoadedObjecthkxMeshSection_f;
	DAT_145b0b9e8 = cleanupLoadedObjecthkxMeshSection_f;
	DAT_145b0b9f0 = pType;
	DAT_145b0b9f8 = 0x70;
}
}   // namespace f4m_142ae9000
