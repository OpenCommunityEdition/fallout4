#include "f4_common.h"


// @f4 0x141df22a0
// finishLoadedObjectBSRetargetBodyBlend   bsretargetbodyblendreflection.cpp:69
namespace f4m_141df22b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void BSRetargetBodyBlend_ctor(void* apThis);

void finishLoadedObjectBSRetargetBodyBlend_f(void* apThis)
{
	if (apThis)
		BSRetargetBodyBlend_ctor(apThis);
}
}   // namespace f4m_141df22b0

// @f4 0x141df22c0
// cleanupLoadedObjectBSRetargetBodyBlend   bsretargetbodyblendreflection.cpp:75
namespace f4m_141df22d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjectBSRetargetBodyBlend_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df22d0

// @f4 0x141df22d0
// getVtableBSRetargetBodyBlend   bsretargetbodyblendreflection.cpp:79
namespace f4m_141df22e0 {
// src: PC_PDB_2019 0x141df22e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class BSRetargetBodyBlend
{
public:
    BSRetargetBodyBlend(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xb0];
};

void* getVtableBSRetargetBodyBlend()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    BSRetargetBodyBlend shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141df22e0

// @f4 0x142b08600
// `dynamic initializer for 'BSRetargetBodyBlendClass''   bsretargetbodyblendreflection.cpp:59
namespace f4m_142b08610 {
extern unsigned char BSRetargetBodyBlendClass_Members[];
extern unsigned char hkbGeneratorClass[];
extern unsigned char BSRetargetBodyBlendClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_BSRetargetBodyBlendClass()
{
    hkClass_ctor(BSRetargetBodyBlendClass_f, "BSRetargetBodyBlend", hkbGeneratorClass, 176, 0, 0, 0, 0, BSRetargetBodyBlendClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b08610

// @f4 0x142b08670
// `dynamic initializer for 'BSRetargetBodyBlendTypeInfo''   bsretargetbodyblendreflection.cpp:101
namespace f4m_142b08680 {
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

extern hkTypeInfo BSRetargetBodyBlendTypeInfo_f;
const void* getVtableBSRetargetBodyBlend_f();
void finishLoadedObjectBSRetargetBodyBlend_2(void* object, int finishing);
void cleanupLoadedObjectBSRetargetBodyBlend_2(void* object);

// src: string ("BSRetargetBodyBlend" type info registration)
void InitTypeInfo_BSRetargetBodyBlend()
{
    const void* vtable = getVtableBSRetargetBodyBlend_f();
    BSRetargetBodyBlendTypeInfo_f.typeName = "BSRetargetBodyBlend";
    BSRetargetBodyBlendTypeInfo_f.scopedName = "!BSRetargetBodyBlend";
    BSRetargetBodyBlendTypeInfo_f.finishLoadedObject = finishLoadedObjectBSRetargetBodyBlend_2;
    BSRetargetBodyBlendTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjectBSRetargetBodyBlend_2;
    BSRetargetBodyBlendTypeInfo_f.vtable = vtable;
    BSRetargetBodyBlendTypeInfo_f.size = 0xb0;
}
}   // namespace f4m_142b08680
