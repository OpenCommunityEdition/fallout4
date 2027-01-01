#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de59f0
// finishLoadedObjecthkbMoveBoneAttachmentModifier   hkbmoveboneattachmentmodifierreflection.cpp:128
namespace f4m_141de5a00 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbMoveBoneAttachmentModifier_ctor(void* apThis);

void finishLoadedObjecthkbMoveBoneAttachmentModifier_f(void* apThis)
{
	if (apThis)
		hkbMoveBoneAttachmentModifier_ctor(apThis);
}
}   // namespace f4m_141de5a00

// @f4 0x141de5a10
// cleanupLoadedObjecthkbMoveBoneAttachmentModifier   hkbmoveboneattachmentmodifierreflection.cpp:134
namespace f4m_141de5a20 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMoveBoneAttachmentModifier_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5a20

// @f4 0x141de5a20
// getVtablehkbMoveBoneAttachmentModifier   hkbmoveboneattachmentmodifierreflection.cpp:138
namespace f4m_141de5a30 {
// src: PC_PDB_2019 0x141de5a30

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkbMoveBoneAttachmentModifier
{
public:
    hkbMoveBoneAttachmentModifier(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehkbMoveBoneAttachmentModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbMoveBoneAttachmentModifier shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141de5a30

// @f4 0x142afe070
// `dynamic initializer for 'hkbMoveBoneAttachmentModifierClass''   hkbmoveboneattachmentmodifierreflection.cpp:118
namespace f4m_142afe080 {
extern unsigned char hkbMoveBoneAttachmentModifierClass_Members[];
extern unsigned char hkbMoveBoneAttachmentModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbMoveBoneAttachmentModifierClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbMoveBoneAttachmentModifierClass()
{
    hkClass_ctor(hkbMoveBoneAttachmentModifierClass_f, "hkbMoveBoneAttachmentModifier", hkbModifierClass, 112, 0, 0, 0, 0, hkbMoveBoneAttachmentModifierClass_Members, 3, hkbMoveBoneAttachmentModifier_Default, 0, 0, 0);
}
}   // namespace f4m_142afe080

// @f4 0x142afe0e0
// `dynamic initializer for 'hkbMoveBoneAttachmentModifierTypeInfo''   hkbmoveboneattachmentmodifierreflection.cpp:160
namespace f4m_142afe0f0 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkbMoveBoneAttachmentModifierTypeInfo_f;
const void* getVtablehkbMoveBoneAttachmentModifier_f();
void finishLoadedObjecthkbMoveBoneAttachmentModifier_2(void* object, int finishing);
void cleanupLoadedObjecthkbMoveBoneAttachmentModifier_2(void* object);

// src: string ("hkbMoveBoneAttachmentModifier" type info registration)
void InitTypeInfo_hkbMoveBoneAttachmentModifier()
{
    const void* vtable = getVtablehkbMoveBoneAttachmentModifier_f();
    hkbMoveBoneAttachmentModifierTypeInfo_f.typeName = "hkbMoveBoneAttachmentModifier";
    hkbMoveBoneAttachmentModifierTypeInfo_f.scopedName = "!hkbMoveBoneAttachmentModifier";
    hkbMoveBoneAttachmentModifierTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbMoveBoneAttachmentModifier_2;
    hkbMoveBoneAttachmentModifierTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbMoveBoneAttachmentModifier_2;
    hkbMoveBoneAttachmentModifierTypeInfo_f.vtable = vtable;
    hkbMoveBoneAttachmentModifierTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142afe0f0
