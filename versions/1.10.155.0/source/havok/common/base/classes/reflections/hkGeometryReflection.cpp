#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5d60
// cleanupLoadedObjecthkGeometryTriangle   hkgeometryreflection.cpp:84
namespace f4m_141de5d70 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkGeometryTriangle_f() {
}
}   // namespace f4m_141de5d70

// @f4 0x141de5d70
// finishLoadedObjecthkGeometry   hkgeometryreflection.cpp:133
namespace f4m_141de5d80 {
void hkGeometry_ctor(void* object);

void finishLoadedObjecthkGeometry_f(void* object)
{
    if (object != 0)
        hkGeometry_ctor(object);
}
}   // namespace f4m_141de5d80

// @f4 0x141de5d90
// cleanupLoadedObjecthkGeometry   hkgeometryreflection.cpp:139
namespace f4m_141de5da0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkGeometry_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de5da0

// @f4 0x141de5da0
// getVtablehkGeometry   hkgeometryreflection.cpp:143
namespace f4m_141de5db0 {
// addr: 0x141de5db0
// src: reasoned from disassembly of hkGeometry construction

struct hkFinishLoadedObjectFlag_141de5db0
{
    int m_finishing;
};

struct Geometry_141de5db0
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
};

extern "C" {
void hkGeometry_ctor(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* getVtablehkGeometry_f()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    hkGeometry_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de5db0

// @f4 0x142afe570
// `dynamic initializer for 'hkGeometryClass''   hkgeometryreflection.cpp:123
namespace f4m_142afe580 {
extern const char hkGeometryClass_Members[];
extern unsigned char hkGeometryEnums[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkGeometryClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, const char*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkGeometryClass()
{
    hkClass_ctor(hkGeometryClass_f, "hkGeometry", hkReferencedObjectClass_f, 48, 0, 0, hkGeometryEnums, 1, hkGeometryClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace f4m_142afe580

// @f4 0x142afe5e0
// `dynamic initializer for 'hkGeometryTriangleClass''   hkgeometryreflection.cpp:74
namespace f4m_142afe5f0 {
extern unsigned char hkGeometry_TriangleClass_Members[];
extern unsigned char hkGeometryTriangleClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkGeometryTriangleClass()
{
    hkClass_ctor(hkGeometryTriangleClass_f, "hkGeometryTriangle", 0, 16, 0, 0, 0, 0, hkGeometry_TriangleClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142afe5f0

// @f4 0x142afe640
// `dynamic initializer for 'hkGeometryTypeInfo''   hkgeometryreflection.cpp:165
namespace f4m_142afe650 {
struct TypeInfo_142afe650
{
    const char* name;           // 0x00
    const char* nameInverted;   // 0x08
    void* construct;            // 0x10
    void* destruct;             // 0x18
    void* parent;               // 0x20
    size_t size;                // 0x28
};

extern TypeInfo_142afe650 hkGeometryTypeInfo_f;

void* getVtablehkGeometry_f();
void finishLoadedObjecthkGeometry_f();
void cleanupLoadedObjecthkGeometry_f();

void init_hkGeometryTypeInfo()
{
    void* parent = getVtablehkGeometry_f();
    hkGeometryTypeInfo_f.name = "hkGeometry";
    hkGeometryTypeInfo_f.nameInverted = "!hkGeometry";
    hkGeometryTypeInfo_f.construct = (void*)finishLoadedObjecthkGeometry_f;
    hkGeometryTypeInfo_f.destruct = (void*)cleanupLoadedObjecthkGeometry_f;
    hkGeometryTypeInfo_f.parent = parent;
    hkGeometryTypeInfo_f.size = 0x30;
}
}   // namespace f4m_142afe650
