#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea0c0
// finishLoadedObjecthkcdDynamicAabbTree   hkcddynamicaabbtreereflection.cpp:68
namespace f4m_141dea0d0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdDynamicAabbTree_ctor(void* apThis);

void finishLoadedObjecthkcdDynamicAabbTree_f(void* apThis)
{
	if (apThis)
		hkcdDynamicAabbTree_ctor(apThis);
}
}   // namespace f4m_141dea0d0

// @f4 0x141dea0e0
// cleanupLoadedObjecthkcdDynamicAabbTree   hkcddynamicaabbtreereflection.cpp:74
namespace f4m_141dea0f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdDynamicAabbTree_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dea0f0

// @f4 0x141dea0f0
// getVtablehkcdDynamicAabbTree   hkcddynamicaabbtreereflection.cpp:78
namespace f4m_141dea100 {
// The flag the loader passes when it finishes an object that was constructed in place.
class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag(int flags) : m_flags(flags) {}

    int m_flags;
};

class hkcdDynamicAabbTree {
public:
    hkcdDynamicAabbTree(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // +0x00
    unsigned char m_treeState[0x18]; // +0x08
};

// src: PC_PDB_2019 0x141dea100
void* getVtablehkcdDynamicAabbTree()
{
    hkcdDynamicAabbTree obj(hkFinishLoadedObjectFlag(0));
    return obj.m_vtable;
}
}   // namespace f4m_141dea100

// @f4 0x142b01fc0
// `dynamic initializer for 'hkcdDynamicAabbTreeClass''   hkcddynamicaabbtreereflection.cpp:58
namespace f4m_142b01fd0 {
// Havok reflection descriptors.
struct hkClass;
struct hkClassEnum;
struct hkClassMember;
struct hkCustomAttributes;

extern hkClass hkcdDynamicAabbTreeClass_f;
extern hkClass hkReferencedObjectClass_f;
extern hkClassMember hkcdDynamicAabbTree_Members;

hkClass* hkClass_ctor(hkClass* self, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                       const hkClass** implementedInterfaces, int numImplementedInterfaces,
                       const hkClassEnum* declaredEnums, int numDeclaredEnums, const hkClassMember* declaredMembers,
                       int numDeclaredMembers, const void* defaults, const hkCustomAttributes* attributes,
                       uint32_t flags, uint32_t describedVersion);

// Dynamic initializer: builds the reflection class for hkcdDynamicAabbTree (2 members, 0x20 bytes).
void init_hkcdDynamicAabbTreeClass()
{
    hkClass_ctor(&hkcdDynamicAabbTreeClass_f, "hkcdDynamicAabbTree", &hkReferencedObjectClass_f, 0x20, 0, 0, 0, 0, &hkcdDynamicAabbTree_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b01fd0

// @f4 0x142b02030
// `dynamic initializer for 'hkcdDynamicAabbTreeTypeInfo''   hkcddynamicaabbtreereflection.cpp:100
namespace f4m_142b02040 {
extern const char* hkcdDynamicAabbTreeTypeInfo_f;
extern const char* DAT_14656b078;
extern void* DAT_14656b080;
extern void* DAT_14656b088;
extern void* DAT_14656b090;
extern unsigned __int64 DAT_14656b098;
void* getVtablehkcdDynamicAabbTree_f();
void finishLoadedObjecthkcdDynamicAabbTree_f(void* apObject);
void cleanupLoadedObjecthkcdDynamicAabbTree_f(void* apObject);

void init_hkcdDynamicAabbTreeTypeInfo()
{
	void* pType = getVtablehkcdDynamicAabbTree_f();
	hkcdDynamicAabbTreeTypeInfo_f = "hkcdDynamicAabbTree";
	DAT_14656b078 = "!hkcdDynamicAabbTree";
	DAT_14656b080 = finishLoadedObjecthkcdDynamicAabbTree_f;
	DAT_14656b088 = cleanupLoadedObjecthkcdDynamicAabbTree_f;
	DAT_14656b090 = pType;
	DAT_14656b098 = 0x20;
}
}   // namespace f4m_142b02040
