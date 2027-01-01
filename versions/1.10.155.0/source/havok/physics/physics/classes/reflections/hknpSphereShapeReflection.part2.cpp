#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9260
// hknpSphereShape::staticClass   hknpsphereshapereflection.cpp:56
namespace f4m_141de9270 {
extern unsigned char hknpSphereShapeClass_f[];

void* hknpSphereShape_staticClass()
{
    return hknpSphereShapeClass_f;
}
}   // namespace f4m_141de9270

// @f4 0x141de9270
// finishLoadedObjecthknpSphereShape   hknpsphereshapereflection.cpp:63
namespace f4m_141de9280 {
void hknpSphereShape_ctor(void* object);

void finishLoadedObjecthknpSphereShape_f(void* object)
{
    if (object != 0)
        hknpSphereShape_ctor(object);
}
}   // namespace f4m_141de9280

// @f4 0x141de9290
// cleanupLoadedObjecthknpSphereShape   hknpsphereshapereflection.cpp:69
namespace f4m_141de92a0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpSphereShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de92a0

// @f4 0x141de92a0
// getVtablehknpSphereShape   hknpsphereshapereflection.cpp:73
namespace f4m_141de92b0 {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag_141de9030
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hknpSphereShape_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* getVtablehknpSphereShape_f()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hknpSphereShape_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de92b0

// @f4 0x142b012e0
// `dynamic initializer for 'hknpSphereShapeClass''   hknpsphereshapereflection.cpp:53
namespace f4m_142b012f0 {
extern unsigned char hknpSphereShapeClass_f[];
extern unsigned char hknpConvexShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpSphereShapeClass()
{
    hkClass_ctor(hknpSphereShapeClass_f, "hknpSphereShape", hknpConvexShapeClass, 64, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b012f0

// @f4 0x142b01340
// `dynamic initializer for 'hknpSphereShapeTypeInfo''   hknpsphereshapereflection.cpp:95
namespace f4m_142b01350 {
extern const char* hknpSphereShapeTypeInfo_f;
extern const char* DAT_14656a7d8;
extern void* DAT_14656a7e0;
extern void* DAT_14656a7e8;
extern void* DAT_14656a7f0;
extern unsigned __int64 DAT_14656a7f8;
void* getVtablehknpSphereShape_f();
void finishLoadedObjecthknpSphereShape_f(void* apObject);
void cleanupLoadedObjecthknpSphereShape_f(void* apObject);

void init_hknpSphereShapeTypeInfo()
{
	void* pType = getVtablehknpSphereShape_f();
	hknpSphereShapeTypeInfo_f = "hknpSphereShape";
	DAT_14656a7d8 = "!hknpSphereShape";
	DAT_14656a7e0 = finishLoadedObjecthknpSphereShape_f;
	DAT_14656a7e8 = cleanupLoadedObjecthknpSphereShape_f;
	DAT_14656a7f0 = pType;
	DAT_14656a7f8 = 0x40;
}
}   // namespace f4m_142b01350
