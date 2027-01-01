#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <string.h>
#include <new>
#include <windows.h>
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1419cbe50
// finishLoadedObjecthkbNode   hkbnodereflection.cpp:252
namespace f4m_1419cbe60 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbNode_ctor(void* apThis);

void finishLoadedObjecthkbNode_f(void* apThis)
{
	if (apThis)
		hkbNode_ctor(apThis);
}
}   // namespace f4m_1419cbe60

// @f4 0x1419cbe70
// cleanupLoadedObjecthkbNode   hkbnodereflection.cpp:258
namespace f4m_1419cbe80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbNode_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419cbe80

// @f4 0x1419cbe80
// getVtablehkbNode   hkbnodereflection.cpp:262
namespace f4m_1419cbe90 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbNode
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;

    hkbNode(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x1419cbe90
void* getVtablehkbNode()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbNode u(flag);
    return u.m_vtable;
}
}   // namespace f4m_1419cbe90

// @f4 0x142ae5f90
// `dynamic initializer for 'hkbNodeClass''   hkbnodereflection.cpp:242
namespace f4m_142ae5fa0 {
extern unsigned char hkbNodeEnums[];
extern unsigned char hkbNode_Members[];
extern unsigned char hkbNodeClass_f[];
extern unsigned char hkbBindableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbNodeClass()
{
    hkClass_ctor(hkbNodeClass_f, "hkbNode", hkbBindableClass, 80, 0, 0, hkbNodeEnums, 3, hkbNode_Members, 6, 0, 0, 0, 1);
}
}   // namespace f4m_142ae5fa0

// @f4 0x142ae6000
// `dynamic initializer for 'hkbNodeTypeInfo''   hkbnodereflection.cpp:284
namespace f4m_142ae6010 {
extern const char* hkbNodeTypeInfo_f;
extern const char* DAT_145b09be8;
extern void* DAT_145b09bf0;
extern void* DAT_145b09bf8;
extern void* DAT_145b09c00;
extern unsigned __int64 DAT_145b09c08;
void* getVtablehkbNode_f();
void finishLoadedObjecthkbNode_f(void* apObject);
void cleanupLoadedObjecthkbNode_f(void* apObject);

void init_hkbNodeTypeInfo()
{
	void* pType = getVtablehkbNode_f();
	hkbNodeTypeInfo_f = "hkbNode";
	DAT_145b09be8 = "!hkbNode";
	DAT_145b09bf0 = finishLoadedObjecthkbNode_f;
	DAT_145b09bf8 = cleanupLoadedObjecthkbNode_f;
	DAT_145b09c00 = pType;
	DAT_145b09c08 = 0x50;
}
}   // namespace f4m_142ae6010
