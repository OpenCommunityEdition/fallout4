#include "f4_common.h"


// @f4 0x141df35d0
// finishLoadedObjecthkbnpPhysicsInterface   hkbnpphysicsinterfacereflection.cpp:87
namespace f4m_141df35e0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbnpPhysicsInterface_ctor(void* apThis);

void finishLoadedObjecthkbnpPhysicsInterface_f(void* apThis)
{
	if (apThis)
		hkbnpPhysicsInterface_ctor(apThis);
}
}   // namespace f4m_141df35e0

// @f4 0x141df35f0
// cleanupLoadedObjecthkbnpPhysicsInterface   hkbnpphysicsinterfacereflection.cpp:93
namespace f4m_141df3600 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbnpPhysicsInterface_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df3600

// @f4 0x141df3600
// getVtablehkbnpPhysicsInterface   hkbnpphysicsinterfacereflection.cpp:97
namespace f4m_141df3610 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x98];
};

void hkbnpPhysicsInterface_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehkbnpPhysicsInterface_f()
{
    Result result;
    hkbnpPhysicsInterface_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141df3610

// @f4 0x142b097c0
// `dynamic initializer for 'hkbnpPhysicsInterfaceClass''   hkbnpphysicsinterfacereflection.cpp:77
namespace f4m_142b097d0 {
extern unsigned char hkbnpPhysicsInterface_Members[];
extern unsigned char hkbPhysicsInterfaceClass[];
extern unsigned char hkbnpPhysicsInterfaceClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbnpPhysicsInterfaceClass()
{
    hkClass_ctor(hkbnpPhysicsInterfaceClass_f, "hkbnpPhysicsInterface", hkbPhysicsInterfaceClass, 160, 0, 0, 0, 0, hkbnpPhysicsInterface_Members, 11, 0, 0, 0, 0);
}
}   // namespace f4m_142b097d0

// @f4 0x142b09830
// `dynamic initializer for 'hkbnpPhysicsInterfaceTypeInfo''   hkbnpphysicsinterfacereflection.cpp:119
namespace f4m_142b09840 {
extern const char DAT_142dd1b70[];  // "hkbnpPhysicsInterface"
extern const char DAT_142e81250[];  // "!hkbnpPhysicsInterface"
extern unsigned __int64 hkbnpPhysicsInterfaceTypeInfo_f;
extern unsigned __int64 DAT_14656fd08;
extern unsigned __int64 DAT_14656fd10;
extern unsigned __int64 DAT_14656fd18;
extern unsigned __int64 DAT_14656fd20;
extern unsigned __int64 DAT_14656fd28;

void* getVtablehkbnpPhysicsInterface_f(void);
void finishLoadedObjecthkbnpPhysicsInterface_f(void);
void cleanupLoadedObjecthkbnpPhysicsInterface_f(void);

// dynamic initializer for 'hkbnpPhysicsInterfaceTypeInfo'  // src: PDB 1.10.155
void* init_hkbnpPhysicsInterfaceTypeInfo()
{
    void* vtable = getVtablehkbnpPhysicsInterface_f();
    DAT_14656fd28 = 0xa0;
    hkbnpPhysicsInterfaceTypeInfo_f = (unsigned __int64)DAT_142dd1b70;
    DAT_14656fd20 = (unsigned __int64)vtable;
    DAT_14656fd08 = (unsigned __int64)DAT_142e81250;
    DAT_14656fd10 = (unsigned __int64)finishLoadedObjecthkbnpPhysicsInterface_f;
    DAT_14656fd18 = (unsigned __int64)cleanupLoadedObjecthkbnpPhysicsInterface_f;
    return vtable;
}
}   // namespace f4m_142b09840
