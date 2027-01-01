#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>
#include <stdint.h>

// @f4 0x1418916a0
// finishLoadedObjecthknpDynamicCompoundShape   hknpdynamiccompoundshapereflection.cpp:77
namespace f4m_1418916b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpDynamicCompoundShape_ctor(void* apThis);

void finishLoadedObjecthknpDynamicCompoundShape_f(void* apThis)
{
	if (apThis)
		hknpDynamicCompoundShape_ctor(apThis);
}
}   // namespace f4m_1418916b0

// @f4 0x1418916c0
// cleanupLoadedObjecthknpDynamicCompoundShape   hknpdynamiccompoundshapereflection.cpp:83
namespace f4m_1418916d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDynamicCompoundShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1418916d0

// @f4 0x1418916d0
// getVtablehknpDynamicCompoundShape   hknpdynamiccompoundshapereflection.cpp:87
namespace f4m_1418916e0 {
// src: PC_PDB_2019 0x1418916e0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpDynamicCompoundShape
{
public:
    hknpDynamicCompoundShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0xd0];
};

void* getVtablehknpDynamicCompoundShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpDynamicCompoundShape shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_1418916e0

// @f4 0x142ae20b0
// `dynamic initializer for 'hknpDynamicCompoundShapeClass''   hknpdynamiccompoundshapereflection.cpp:67
namespace f4m_142ae20c0 {
struct HkClass;
struct HkClassInterface;
struct HkClassEnum;
struct HkClassMember;
struct HkCustomAttributes;

extern HkClass hknpDynamicCompoundShapeClass_f;
extern HkClass hknpCompoundShapeClass;
extern const HkClassMember hknpDynamicCompoundShape_Members;
extern const HkCustomAttributes hknpDynamicCompoundShape_Attributes;

HkClass* hkClass_ctor(HkClass* descriptor, const char* name, const HkClass* parent, int32_t objectSize,
                      const HkClassInterface* interfaces, int32_t interfaceCount,
                      const HkClassEnum* enums, int32_t enumCount,
                      const HkClassMember* members, int32_t memberCount,
                      const void* defaults, const HkCustomAttributes* attributes,
                      uint32_t flags, int32_t version);

void init_hknpDynamicCompoundShapeClass()
{
    hkClass_ctor(&hknpDynamicCompoundShapeClass_f, "hknpDynamicCompoundShape", &hknpCompoundShapeClass, 0xd0,
                  0, 0, 0, 0, &hknpDynamicCompoundShape_Members, 1, 0, &hknpDynamicCompoundShape_Attributes, 0, 1);
}
}   // namespace f4m_142ae20c0

// @f4 0x142ae2120
// `dynamic initializer for 'hknpDynamicCompoundShapeTypeInfo''   hknpdynamiccompoundshapereflection.cpp:109
namespace f4m_142ae2130 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehknpDynamicCompoundShape_f();
void finishLoadedObjecthknpDynamicCompoundShape_f();
void cleanupLoadedObjecthknpDynamicCompoundShape_f();

extern const char* hknpDynamicCompoundShapeTypeInfo_f;
extern const char* DAT_145b07238;
extern void (*DAT_145b07240)();
extern void (*DAT_145b07248)();
extern void* DAT_145b07250;
extern uint64_t DAT_145b07258;

void init_hknpDynamicCompoundShapeTypeInfo()
{
    void* parent = getVtablehknpDynamicCompoundShape_f();
    DAT_145b07258 = 0xd0;
    hknpDynamicCompoundShapeTypeInfo_f = "hknpDynamicCompoundShape";
    DAT_145b07238 = "!hknpDynamicCompoundShape";
    DAT_145b07240 = finishLoadedObjecthknpDynamicCompoundShape_f;
    DAT_145b07248 = cleanupLoadedObjecthknpDynamicCompoundShape_f;
    DAT_145b07250 = parent;
}
}   // namespace f4m_142ae2130
