#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include <stdint.h>
#include <windows.h>

// @f4 0x1414d8410
// hknpShape::staticClass   hknpshapereflection.cpp:120
namespace f4m_1414d8420 {
extern char hknpShapeClass_f;

class BGSProcedureRangeExecState
{
public:
    const void* hknpShape_staticClass() const;
};

const void* BGSProcedureRangeExecState::hknpShape_staticClass() const
{
    return &hknpShapeClass_f;
}
}   // namespace f4m_1414d8420

// @f4 0x1414d8420
// hknpShapeMassProperties::staticClass   hknpshapereflection.cpp:188
namespace f4m_1414d8430 {
extern char hknpShapeMassPropertiesClass_f;

char *hknpShapeMassProperties_staticClass() { return &hknpShapeMassPropertiesClass_f; }
}   // namespace f4m_1414d8430

// @f4 0x1414d8430
// finishLoadedObjecthknpShape   hknpshapereflection.cpp:127
namespace f4m_1414d8440 {
void hknpShape_ctor(void* apThis);

void finishLoadedObjecthknpShape_f(void* apThis)
{
	if (apThis)
		hknpShape_ctor(apThis);
}
}   // namespace f4m_1414d8440

// @f4 0x1414d8450
// cleanupLoadedObjecthknpShape   hknpshapereflection.cpp:133
namespace f4m_1414d8460 {
// cleanupLoadedObjecthknpShape_f: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_1414d8460 {
public:
    virtual void Unk00(uint32_t a_arg);

    void cleanupLoadedObjecthknpShape_f();
};

void Object_1414d8460::cleanupLoadedObjecthknpShape_f()
{
    Unk00(0);
}
}   // namespace f4m_1414d8460

// @f4 0x1414d8460
// getVtablehknpShape   hknpshapereflection.cpp:137
namespace f4m_1414d8470 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpShape_f()
{
    Result result;
    hknpShape_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_1414d8470

// @f4 0x1414d8480
// finishLoadedObjecthknpShapeMassProperties   hknpshapereflection.cpp:195
namespace f4m_1414d8490 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpShapeMassProperties_ctor(void* apThis);

void finishLoadedObjecthknpShapeMassProperties_f(void* apThis)
{
	if (apThis)
		hknpShapeMassProperties_ctor(apThis);
}
}   // namespace f4m_1414d8490

// @f4 0x1414d84a0
// cleanupLoadedObjecthknpShapeMassProperties   hknpshapereflection.cpp:201
namespace f4m_1414d84b0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpShapeMassProperties_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1414d84b0

// @f4 0x1414d84b0
// getVtablehknpShapeMassProperties   hknpshapereflection.cpp:205
namespace f4m_1414d84c0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x28];
};

void hknpShapeMassProperties_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpShapeMassProperties_f()
{
    Result result;
    hknpShapeMassProperties_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_1414d84c0

// @f4 0x142adfc90
// `dynamic initializer for 'hknpShape::Members''   hknpshapereflection.cpp:95
namespace f4m_142adfca0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern uint64_t hknpShapeFlagsEnumEnum;
extern uint64_t DAT_14382a0d0;
extern uint64_t hknpCollisionDispatchTypeEnumEnum;
extern uint64_t DAT_14382a120;

void init_Members()
{
    DAT_14382a0d0 = hknpShapeFlagsEnumEnum;
    DAT_14382a120 = hknpCollisionDispatchTypeEnumEnum;
}
}   // namespace f4m_142adfca0

// @f4 0x142adfcb0
// `dynamic initializer for 'hknpShapeClass''   hknpshapereflection.cpp:117
namespace f4m_142adfcc0 {
extern unsigned char hknpShapeEnums[];
extern unsigned char hknpShape_Members[];
extern unsigned char hknpShapeClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpShapeClass()
{
    hkClass_ctor(hknpShapeClass_f, "hknpShape", hkReferencedObjectClass_f, 48, 0, 0, hknpShapeEnums, 3, hknpShape_Members, 6, 0, 0, 0, 2);
}
}   // namespace f4m_142adfcc0

// @f4 0x142adfd20
// `dynamic initializer for 'hknpShapeMassPropertiesClass''   hknpshapereflection.cpp:185
namespace f4m_142adfd30 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpShapeMassPropertiesClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpShapeMassPropertiesClass_f[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpShapeMassPropertiesClass()
{
    hkClass_ctor(hknpShapeMassPropertiesClass_f, "hknpShapeMassProperties", hkReferencedObjectClass_f, 48,
                  0, 0, 0, 0, hknpShapeMassPropertiesClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142adfd30

// @f4 0x142adfd90
// `dynamic initializer for 'hknpShapeMassPropertiesTypeInfo''   hknpshapereflection.cpp:227
namespace f4m_142adfda0 {
struct TypeRecord
{
    const char* name;
    const char* otherName;
    const void* first;
    const void* second;
    void* parent;
    size_t size;
};

extern TypeRecord hknpShapeMassPropertiesTypeInfo_f;
extern char DAT_142dbbea8;
extern char DAT_142dbbec0;
extern char finishLoadedObjecthknpShapeMassProperties_2;
extern char cleanupLoadedObjecthknpShapeMassProperties_2;
extern void* getVtablehknpShapeMassProperties_f();

// Fills in a static type record at startup.
void init_hknpShapeMassPropertiesTypeInfo()
{
    void* parent = getVtablehknpShapeMassProperties_f();
    hknpShapeMassPropertiesTypeInfo_f.size = 0x30;
    hknpShapeMassPropertiesTypeInfo_f.name = &DAT_142dbbea8;
    hknpShapeMassPropertiesTypeInfo_f.otherName = &DAT_142dbbec0;
    hknpShapeMassPropertiesTypeInfo_f.first = &finishLoadedObjecthknpShapeMassProperties_2;
    hknpShapeMassPropertiesTypeInfo_f.second = &cleanupLoadedObjecthknpShapeMassProperties_2;
    hknpShapeMassPropertiesTypeInfo_f.parent = parent;
}
}   // namespace f4m_142adfda0

// @f4 0x142adfdf0
// `dynamic initializer for 'hknpShapeTypeInfo''   hknpshapereflection.cpp:159
namespace f4m_142adfe00 {
extern const char* hknpShapeTypeInfo_f;
extern const char* DAT_145b02ae8;
extern void* DAT_145b02af0;
extern void* DAT_145b02af8;
extern void* DAT_145b02b00;
extern unsigned __int64 DAT_145b02b08;
void* getVtablehknpShape_f();
void finishLoadedObjecthknpShape_f(void* apObject);
void cleanupLoadedObjecthknpShape_f(void* apObject);

void init_hknpShapeTypeInfo()
{
	void* pType = getVtablehknpShape_f();
	hknpShapeTypeInfo_f = "hknpShape";
	DAT_145b02ae8 = "!hknpShape";
	DAT_145b02af0 = finishLoadedObjecthknpShape_f;
	DAT_145b02af8 = cleanupLoadedObjecthknpShape_f;
	DAT_145b02b00 = pType;
	DAT_145b02b08 = 0x30;
}
}   // namespace f4m_142adfe00
