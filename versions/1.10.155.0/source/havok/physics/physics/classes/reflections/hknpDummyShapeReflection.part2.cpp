#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e06020
// finishLoadedObjecthknpDummyShape   hknpdummyshapereflection.cpp:72
namespace f4m_141e06030 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpDummyShape_ctor(void* apThis);

void finishLoadedObjecthknpDummyShape_f(void* apThis)
{
	if (apThis)
		hknpDummyShape_ctor(apThis);
}
}   // namespace f4m_141e06030

// @f4 0x141e06040
// cleanupLoadedObjecthknpDummyShape   hknpdummyshapereflection.cpp:78
namespace f4m_141e06050 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpDummyShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06050

// @f4 0x141e06050
// getVtablehknpDummyShape   hknpdummyshapereflection.cpp:82
namespace f4m_141e06060 {
void hknpDummyShape_ctor(void* pObject, int flag);

void* getVtablehknpDummyShape_f()
{
    char object[0x60];
    hknpDummyShape_ctor(object, 0);
    return *(void**)object;
}
}   // namespace f4m_141e06060

// @f4 0x142b10750
// `dynamic initializer for 'hknpDummyShapeClass''   hknpdummyshapereflection.cpp:62
namespace f4m_142b10760 {
extern unsigned char hknpDummyShape_Members[];
extern unsigned char hknpShapeClass[];
extern unsigned char hknpDummyShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpDummyShapeClass()
{
    hkClass_ctor(hknpDummyShapeClass_f, "hknpDummyShape", hknpShapeClass, 96, 0, 0, 0, 0, hknpDummyShape_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10760

// @f4 0x142b107c0
// `dynamic initializer for 'hknpDummyShapeTypeInfo''   hknpdummyshapereflection.cpp:104
namespace f4m_142b107d0 {
// The class information registered for the dummy shape.  src: reasoned name
struct ClassInfo {
    const char* name;      // 0x00
    const char* typeName;  // 0x08
    void* destroy;         // 0x10
    void* create;          // 0x18
    void* type;            // 0x20
    size_t size;           // 0x28
};

extern "C" ClassInfo hknpDummyShapeTypeInfo_f;
extern "C" char DAT_142e903a8[];  // "hknpDummyShape"
extern "C" char DAT_142e903b8[];  // "!hknpDummyShape"
extern "C" void* finishLoadedObjecthknpDummyShape_2;
extern "C" void* cleanupLoadedObjecthknpDummyShape_2;
extern "C" void* getVtablehknpDummyShape_f();

// Fills in the dummy shape's class information.  src: reasoned name
void RegisterDummyShape()
{
    void* type = getVtablehknpDummyShape_f();
    hknpDummyShapeTypeInfo_f.size = 0x60;
    hknpDummyShapeTypeInfo_f.name = DAT_142e903a8;
    hknpDummyShapeTypeInfo_f.typeName = DAT_142e903b8;
    hknpDummyShapeTypeInfo_f.destroy = &finishLoadedObjecthknpDummyShape_2;
    hknpDummyShapeTypeInfo_f.create = &cleanupLoadedObjecthknpDummyShape_2;
    hknpDummyShapeTypeInfo_f.type = type;
}
}   // namespace f4m_142b107d0
