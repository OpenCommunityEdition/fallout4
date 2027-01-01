#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0220
// finishLoadedObjecthkMemoryMeshMaterial   hkmemorymeshmaterialreflection.cpp:78
namespace f4m_141df0230 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkMemoryMeshMaterial_ctor(void* apThis);

void finishLoadedObjecthkMemoryMeshMaterial_f(void* apThis)
{
	if (apThis)
		hkMemoryMeshMaterial_ctor(apThis);
}
}   // namespace f4m_141df0230

// @f4 0x141df0240
// cleanupLoadedObjecthkMemoryMeshMaterial   hkmemorymeshmaterialreflection.cpp:84
namespace f4m_141df0250 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkMemoryMeshMaterial_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0250

// @f4 0x141df0250
// getVtablehkMemoryMeshMaterial   hkmemorymeshmaterialreflection.cpp:88
namespace f4m_141df0260 {
// src: REASONED 0x141df0260
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkMemoryMeshMaterial
{
public:
	hkMemoryMeshMaterial(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkMemoryMeshMaterial()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkMemoryMeshMaterial obj(flag);
	return *(void**)(&obj);
}
}   // namespace f4m_141df0260

// @f4 0x142b05d30
// `dynamic initializer for 'hkMemoryMeshMaterialClass''   hkmemorymeshmaterialreflection.cpp:68
namespace f4m_142b05d40 {
extern unsigned char hkMemoryMeshMaterialClass_Members[];
extern unsigned char hkMeshMaterialClass[];
extern unsigned char hkMemoryMeshMaterialClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshMaterialClass()
{
    hkClass_ctor(hkMemoryMeshMaterialClass_f, "hkMemoryMeshMaterial", hkMeshMaterialClass, 128, 0, 0, 0, 0, hkMemoryMeshMaterialClass_Members, 9, 0, 0, 0, 2);
}
}   // namespace f4m_142b05d40

// @f4 0x142b05da0
// `dynamic initializer for 'hkMemoryMeshMaterialTypeInfo''   hkmemorymeshmaterialreflection.cpp:110
namespace f4m_142b05db0 {
extern const void* hkMemoryMeshMaterialTypeInfo_f;
extern const void* DAT_14656d7a8;
extern void (*DAT_14656d7b0)();
extern void (*DAT_14656d7b8)();
extern void* DAT_14656d7c0;
extern unsigned __int64 DAT_14656d7c8;
extern char DAT_142e71718[];
extern char DAT_142e71730[];
void* getVtablehkMemoryMeshMaterial_f();
void finishLoadedObjecthkMemoryMeshMaterial_f();
void cleanupLoadedObjecthkMemoryMeshMaterial_f();

void init_hkMemoryMeshMaterialTypeInfo()
{
	void* pResult = getVtablehkMemoryMeshMaterial_f();
	hkMemoryMeshMaterialTypeInfo_f = DAT_142e71718;
	DAT_14656d7a8 = DAT_142e71730;
	DAT_14656d7b0 = finishLoadedObjecthkMemoryMeshMaterial_f;
	DAT_14656d7b8 = cleanupLoadedObjecthkMemoryMeshMaterial_f;
	DAT_14656d7c0 = pResult;
	DAT_14656d7c8 = 0x80;
}
}   // namespace f4m_142b05db0
