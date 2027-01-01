#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <windows.h>
#include "havok_base.h"
#include <stdint.h>

// @f4 0x1419b6f60
// finishLoadedObjecthkbStateListener   hkbstatelistenerreflection.cpp:62
namespace f4m_1419b6f70 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dc2318;

void finishLoadedObjecthkbStateListener_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dc2318;
    }
}
}   // namespace f4m_1419b6f70

// @f4 0x1419b6f80
// cleanupLoadedObjecthkbStateListener   hkbstatelistenerreflection.cpp:68
namespace f4m_1419b6f90 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbStateListener_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b6f90

// @f4 0x1419b6f90
// getVtablehkbStateListener   hkbstatelistenerreflection.cpp:72
namespace f4m_1419b6fa0 {
extern unsigned char DAT_142dc2318[];

void* getVtablehkbStateListener_f()
{
    return DAT_142dc2318;
}
}   // namespace f4m_1419b6fa0

// @f4 0x1419b6fa0
// hkbStateListener::operator new   hkbstatelistener.h:29
namespace f4m_1419b6fb0 {
// src: PC_PDB_2019 0x1419b6fb0  static void* hkbStateListener::operator new(unsigned __int64, void* p)
void* hkbStateListener_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b6fb0

// @f4 0x142ae5900
// `dynamic initializer for 'hkbStateListenerClass''   hkbstatelistenerreflection.cpp:52
namespace f4m_142ae5910 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbStateListenerClass_f;
extern const hkClass hkReferencedObjectClass_f;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbStateListener"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbStateListener()
{
    hkClass_ctor(&hkbStateListenerClass_f, "hkbStateListener", &hkReferencedObjectClass_f, 0x10, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae5910

// @f4 0x142ae5960
// `dynamic initializer for 'hkbStateListenerTypeInfo''   hkbstatelistenerreflection.cpp:94
namespace f4m_142ae5970 {
extern const void* hkbStateListenerTypeInfo_f;
extern const void* DAT_145b097a8;
extern void (*DAT_145b097b0)();
extern void (*DAT_145b097b8)();
extern void* DAT_145b097c0;
extern unsigned __int64 DAT_145b097c8;
extern char DAT_142ddde68[];
extern char DAT_142de8a50[];
void* getVtablehkbStateListener_f();
void finishLoadedObjecthkbStateListener_f();
void cleanupLoadedObjecthkbStateListener_f();

void init_hkbStateListenerTypeInfo()
{
	void* pResult = getVtablehkbStateListener_f();
	hkbStateListenerTypeInfo_f = DAT_142ddde68;
	DAT_145b097a8 = DAT_142de8a50;
	DAT_145b097b0 = finishLoadedObjecthkbStateListener_f;
	DAT_145b097b8 = cleanupLoadedObjecthkbStateListener_f;
	DAT_145b097c0 = pResult;
	DAT_145b097c8 = 0x10;
}
}   // namespace f4m_142ae5970
