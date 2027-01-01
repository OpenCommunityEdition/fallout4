#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x141dea050
// hknpCapsuleShape::staticClass   hknpcapsuleshapereflection.cpp:61
namespace f4m_141dea060 {
extern unsigned char hknpCapsuleShapeClass_f[];

void* hknpCapsuleShape_staticClass()
{
    return hknpCapsuleShapeClass_f;
}
}   // namespace f4m_141dea060

// @f4 0x141dea060
// finishLoadedObjecthknpCapsuleShape   hknpcapsuleshapereflection.cpp:68
namespace f4m_141dea070 {
void hknpCapsuleShape_ctor(void* object);

void finishLoadedObjecthknpCapsuleShape_f(void* object)
{
    if (object != 0)
        hknpCapsuleShape_ctor(object);
}
}   // namespace f4m_141dea070

// @f4 0x141dea080
// cleanupLoadedObjecthknpCapsuleShape   hknpcapsuleshapereflection.cpp:74
namespace f4m_141dea090 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpCapsuleShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dea090

// @f4 0x141dea090
// getVtablehknpCapsuleShape   hknpcapsuleshapereflection.cpp:78
namespace f4m_141dea0a0 {
// src: PC_PDB_2019 0x141dea0a0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpCapsuleShape
{
public:
    hknpCapsuleShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x70];
};

void* getVtablehknpCapsuleShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpCapsuleShape shape(flag);
    return *(void**)&shape;
}
}   // namespace f4m_141dea0a0

// @f4 0x142b01ef0
// `dynamic initializer for 'hknpCapsuleShapeClass''   hknpcapsuleshapereflection.cpp:58
namespace f4m_142b01f00 {
extern unsigned char hknpCapsuleShapeClass_Members[];
extern unsigned char hknpConvexPolytopeShapeClass[];
extern unsigned char hknpCapsuleShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpCapsuleShapeClass()
{
    hkClass_ctor(hknpCapsuleShapeClass_f, "hknpCapsuleShape", hknpConvexPolytopeShapeClass, 112, 0, 0, 0, 0, hknpCapsuleShapeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b01f00

// @f4 0x142b01f60
// `dynamic initializer for 'hknpCapsuleShapeTypeInfo''   hknpcapsuleshapereflection.cpp:100
namespace f4m_142b01f70 {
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

extern hkTypeInfo hknpCapsuleShapeTypeInfo_f;
const void* getVtablehknpCapsuleShape_f();
void finishLoadedObjecthknpCapsuleShape_f(void* object, int finishing);
void cleanupLoadedObjecthknpCapsuleShape_f(void* object);

// src: string ("hknpCapsuleShape" type info registration)
void InitTypeInfo_hknpCapsuleShape()
{
    const void* vtable = getVtablehknpCapsuleShape_f();
    hknpCapsuleShapeTypeInfo_f.typeName = "hknpCapsuleShape";
    hknpCapsuleShapeTypeInfo_f.scopedName = "!hknpCapsuleShape";
    hknpCapsuleShapeTypeInfo_f.finishLoadedObject = finishLoadedObjecthknpCapsuleShape_f;
    hknpCapsuleShapeTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthknpCapsuleShape_f;
    hknpCapsuleShapeTypeInfo_f.vtable = vtable;
    hknpCapsuleShapeTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142b01f70
