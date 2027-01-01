#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141df0310
// finishLoadedObjecthkMemoryMeshShapeSection   hkmemorymeshshapereflection.cpp:80
namespace f4m_141df0320 {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkMemoryMeshShapeSection_f() {
}
}   // namespace f4m_141df0320

// @f4 0x141df0320
// cleanupLoadedObjecthkMemoryMeshShapeSection   hkmemorymeshshapereflection.cpp:86
namespace f4m_141df0330 {
void hkMemoryMeshShape_Section_dtor();

void cleanupLoadedObjecthkMemoryMeshShapeSection_f(void)
{
    hkMemoryMeshShape_Section_dtor();
    return;
}
}   // namespace f4m_141df0330

// @f4 0x141df0330
// finishLoadedObjecthkMemoryMeshShape   hkmemorymeshshapereflection.cpp:137
namespace f4m_141df0340 {
void hkMemoryMeshShape_ctor(void* object);

void finishLoadedObjecthkMemoryMeshShape_f(void* object)
{
    if (object != 0)
        hkMemoryMeshShape_ctor(object);
}
}   // namespace f4m_141df0340

// @f4 0x141df0350
// cleanupLoadedObjecthkMemoryMeshShape   hkmemorymeshshapereflection.cpp:143
namespace f4m_141df0360 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryMeshShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141df0360

// @f4 0x141df0360
// getVtablehkMemoryMeshShape   hkmemorymeshshapereflection.cpp:147
namespace f4m_141df0370 {
// src: PC_PDB_2019 0x141df0370
// getVtablehkMemoryMeshShape
// Returns the vtable pointer a freshly constructed memory mesh shape carries in its
// first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hkMemoryMeshShape
{
public:
    hkMemoryMeshShape(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // 0x00, set by the constructor
    unsigned char m_data[0x48];      // 0x08
};

void* getVtablehkMemoryMeshShape()
{
    hkMemoryMeshShape u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace f4m_141df0370

// @f4 0x142b05ef0
// `dynamic initializer for 'hkMemoryMeshShapeClass''   hkmemorymeshshapereflection.cpp:127
namespace f4m_142b05f00 {
extern unsigned char hkMemoryMeshShape_Members[];
extern unsigned char hkMeshShapeClass[];
extern unsigned char hkMemoryMeshShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkMemoryMeshShapeClass()
{
    hkClass_ctor(hkMemoryMeshShapeClass_f, "hkMemoryMeshShape", hkMeshShapeClass, 72, 0, 0, 0, 0, hkMemoryMeshShape_Members, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142b05f00

// @f4 0x142b05f60
// `dynamic initializer for 'hkMemoryMeshShapeSectionClass''   hkmemorymeshshapereflection.cpp:70
namespace f4m_142b05f70 {
extern unsigned char hkMemoryMeshShape_SectionClass_Members_f[];
extern unsigned char hkMemoryMeshShapeSectionClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkMemoryMeshShapeSectionClass()
{
    hkClass_ctor(hkMemoryMeshShapeSectionClass_f, "hkMemoryMeshShapeSection", 0, 56, 0, 0, 0, 0, hkMemoryMeshShape_SectionClass_Members_f, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142b05f70

// @f4 0x142b05fc0
// `dynamic initializer for 'hkMemoryMeshShapeTypeInfo''   hkmemorymeshshapereflection.cpp:169
namespace f4m_142b05fd0 {
extern const void* hkMemoryMeshShapeTypeInfo_f;
extern const void* DAT_14656d8f8;
extern void (*DAT_14656d900)();
extern void (*DAT_14656d908)();
extern void* DAT_14656d910;
extern unsigned __int64 DAT_14656d918;
extern char DAT_142e71e88[];
extern char DAT_142e71ea0[];
void* getVtablehkMemoryMeshShape_f();
void finishLoadedObjecthkMemoryMeshShape_f();
void cleanupLoadedObjecthkMemoryMeshShape_f();

void init_hkMemoryMeshShapeTypeInfo()
{
	void* pResult = getVtablehkMemoryMeshShape_f();
	hkMemoryMeshShapeTypeInfo_f = DAT_142e71e88;
	DAT_14656d8f8 = DAT_142e71ea0;
	DAT_14656d900 = finishLoadedObjecthkMemoryMeshShape_f;
	DAT_14656d908 = cleanupLoadedObjecthkMemoryMeshShape_f;
	DAT_14656d910 = pResult;
	DAT_14656d918 = 0x48;
}
}   // namespace f4m_142b05fd0

// @f4 0x142b06020
// `dynamic initializer for 'hkMemoryMeshShape_SectionClass_Members''   hkmemorymeshshapereflection.cpp:49
namespace f4m_142b06030 {
extern uint64_t hkMeshSectionPrimitiveTypeEnum;
extern uint64_t DAT_14385cc58;
extern uint64_t hkMeshSectionMeshSectionIndexTypeEnum;
extern uint64_t DAT_14385cca8;

// src: REASONED; Copies two static values in order.
void init_hkMemoryMeshShape_SectionClass_Members() {
    DAT_14385cc58 = hkMeshSectionPrimitiveTypeEnum;
    DAT_14385cca8 = hkMeshSectionMeshSectionIndexTypeEnum;
}
}   // namespace f4m_142b06030
