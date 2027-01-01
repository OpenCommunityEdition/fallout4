#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9710
// hkcdPlanarGeometry::staticClass   hkcdplanargeometryreflection.cpp:67
namespace f4m_141de9720 {
extern unsigned char hkcdPlanarGeometryClass_f[];

void* hkcdPlanarGeometry_staticClass()
{
    return hkcdPlanarGeometryClass_f;
}
}   // namespace f4m_141de9720

// @f4 0x141de9720
// finishLoadedObjecthkcdPlanarGeometry   hkcdplanargeometryreflection.cpp:74
namespace f4m_141de9730 {
void hkcdPlanarGeometry_ctor(void* p);

// Null-checked forward to the release/destroy helper at 0x141f06780
void finishLoadedObjecthkcdPlanarGeometry_f(void* p) {
    if (p)
        hkcdPlanarGeometry_ctor(p);
}
}   // namespace f4m_141de9730

// @f4 0x141de9740
// cleanupLoadedObjecthkcdPlanarGeometry   hkcdplanargeometryreflection.cpp:80
namespace f4m_141de9750 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkcdPlanarGeometry_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9750

// @f4 0x141de9750
// getVtablehkcdPlanarGeometry   hkcdplanargeometryreflection.cpp:84
namespace f4m_141de9760 {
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
void hkcdPlanarGeometry_ctor(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* getVtablehkcdPlanarGeometry_f()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    hkcdPlanarGeometry_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de9760

// @f4 0x142b01680
// `dynamic initializer for 'hkcdPlanarGeometryClass''   hkcdplanargeometryreflection.cpp:64
namespace f4m_142b01690 {
extern unsigned char hkcdPlanarGeometry_Members[];
extern unsigned char hkcdPlanarEntityClass[];
extern unsigned char hkcdPlanarGeometryClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryClass()
{
    hkClass_ctor(hkcdPlanarGeometryClass_f, "hkcdPlanarGeometry", hkcdPlanarEntityClass, 48, 0, 0, 0, 0, hkcdPlanarGeometry_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142b01690

// @f4 0x142b016f0
// `dynamic initializer for 'hkcdPlanarGeometryTypeInfo''   hkcdplanargeometryreflection.cpp:106
namespace f4m_142b01700 {
extern const char* hkcdPlanarGeometryTypeInfo_f;
extern const char* DAT_14656aa48;
extern void* DAT_14656aa50;
extern void* DAT_14656aa58;
extern void* DAT_14656aa60;
extern unsigned __int64 DAT_14656aa68;
void* getVtablehkcdPlanarGeometry_f();
void finishLoadedObjecthkcdPlanarGeometry_f(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometry_f(void* apObject);

void init_hkcdPlanarGeometryTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometry_f();
	hkcdPlanarGeometryTypeInfo_f = "hkcdPlanarGeometry";
	DAT_14656aa48 = "!hkcdPlanarGeometry";
	DAT_14656aa50 = finishLoadedObjecthkcdPlanarGeometry_f;
	DAT_14656aa58 = cleanupLoadedObjecthkcdPlanarGeometry_f;
	DAT_14656aa60 = pType;
	DAT_14656aa68 = 0x30;
}
}   // namespace f4m_142b01700
