#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>

// @f4 0x141e00ab0
// finishLoadedObjecthknpExternMeshShape   hknpexternmeshshapereflection.cpp:85
namespace f4m_141e00ac0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpExternMeshShape_ctor(void* apThis);

void finishLoadedObjecthknpExternMeshShape_f(void* apThis)
{
	if (apThis)
		hknpExternMeshShape_ctor(apThis);
}
}   // namespace f4m_141e00ac0

// @f4 0x141e00ad0
// cleanupLoadedObjecthknpExternMeshShape   hknpexternmeshshapereflection.cpp:91
namespace f4m_141e00ae0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpExternMeshShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e00ae0

// @f4 0x141e00ae0
// getVtablehknpExternMeshShape   hknpexternmeshshapereflection.cpp:95
namespace f4m_141e00af0 {
// What the helper fills in; only the first field is returned.  src: reasoned name
struct Result {
    void* value;
    char unknown008[0x68];
};

void hknpExternMeshShape_ctor(Result* result, int flags);

// Builds the result with no flags and returns its value.
void* getVtablehknpExternMeshShape_f()
{
    Result result;
    hknpExternMeshShape_ctor(&result, 0);
    return result.value;
}
}   // namespace f4m_141e00af0

// @f4 0x142b0e0c0
// `dynamic initializer for 'hknpExternMeshShapeClass''   hknpexternmeshshapereflection.cpp:75
namespace f4m_142b0e0d0 {
extern unsigned char hknpExternMeshShape_Members[];
extern unsigned char hknpExternMeshShapeEnums[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpExternMeshShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpExternMeshShapeClass()
{
    hkClass_ctor(hknpExternMeshShapeClass_f, "hknpExternMeshShape", hknpCompositeShapeClass, 112, 0, 0, hknpExternMeshShapeEnums, 1, hknpExternMeshShape_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142b0e0d0

// @f4 0x142b0e130
// `dynamic initializer for 'hknpExternMeshShapeGeometryClass''   hknpexternmeshshapereflection.cpp:139
namespace f4m_142b0e140 {
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hknpExternMeshShapeGeometryClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpExternMeshShapeGeometryClass()
{
    hkClass_ctor(hknpExternMeshShapeGeometryClass_f, "hknpExternMeshShapeGeometry", hkReferencedObjectClass_f, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b0e140

// @f4 0x142b0e190
// `dynamic initializer for 'hknpExternMeshShapeTypeInfo''   hknpexternmeshshapereflection.cpp:117
namespace f4m_142b0e1a0 {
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

extern hkTypeInfo hknpExternMeshShapeTypeInfo_f;
const void* getVtablehknpExternMeshShape_f();
void finishLoadedObjecthknpExternMeshShape_2(void* object, int finishing);
void cleanupLoadedObjecthknpExternMeshShape_2(void* object);

// src: string ("hknpExternMeshShape" type info registration)
void InitTypeInfo_hknpExternMeshShape()
{
    const void* vtable = getVtablehknpExternMeshShape_f();
    hknpExternMeshShapeTypeInfo_f.typeName = "hknpExternMeshShape";
    hknpExternMeshShapeTypeInfo_f.scopedName = "!hknpExternMeshShape";
    hknpExternMeshShapeTypeInfo_f.finishLoadedObject = finishLoadedObjecthknpExternMeshShape_2;
    hknpExternMeshShapeTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthknpExternMeshShape_2;
    hknpExternMeshShapeTypeInfo_f.vtable = vtable;
    hknpExternMeshShapeTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142b0e1a0
