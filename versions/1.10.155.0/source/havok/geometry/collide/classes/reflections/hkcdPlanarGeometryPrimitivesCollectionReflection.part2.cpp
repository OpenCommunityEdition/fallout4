#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9940
// finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28   hkcdplanargeometryprimitivescollectionreflection.cpp:71
namespace f4m_141de9950 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142e638a0;

void finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e638a0;
    }
}
}   // namespace f4m_141de9950

// @f4 0x141de9960
// cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28   hkcdplanargeometryprimitivescollectionreflection.cpp:77
namespace f4m_141de9970 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9970

// @f4 0x141de9970
// getVtablehkcdPlanarGeometryPrimitivesCollection28   hkcdplanargeometryprimitivescollectionreflection.cpp:81
namespace f4m_141de9980 {
extern unsigned char DAT_142e638a0[];

void* getVtablehkcdPlanarGeometryPrimitivesCollection28_f()
{
    return DAT_142e638a0;
}
}   // namespace f4m_141de9980

// @f4 0x142b01940
// `dynamic initializer for 'hkcdPlanarGeometryPrimitivesCollection28Class''   hkcdplanargeometryprimitivescollectionreflection.cpp:65
namespace f4m_142b01950 {
extern unsigned char hkcdPlanarGeometryPrimitives_Collection_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkcdPlanarGeometryPrimitivesCollection28Class_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryPrimitivesCollection28Class()
{
    hkClass_ctor(hkcdPlanarGeometryPrimitivesCollection28Class_f, "hkcdPlanarGeometryPrimitivesCollection28", hkReferencedObjectClass_f, 3472, 0, 0, 0, 0, hkcdPlanarGeometryPrimitives_Collection_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01950

// @f4 0x142b019b0
// `dynamic initializer for 'hkcdPlanarGeometryPrimitivesCollection28TypeInfo''   hkcdplanargeometryprimitivescollectionreflection.cpp:103
namespace f4m_142b019c0 {
extern const void* hkcdPlanarGeometryPrimitivesCollection28TypeInfo_f;
extern const void* DAT_14656ac18;
extern void (*DAT_14656ac20)();
extern void (*DAT_14656ac28)();
extern void* DAT_14656ac30;
extern unsigned __int64 DAT_14656ac38;
extern char DAT_142e638c0[];
extern char DAT_142e638f0[];
void* getVtablehkcdPlanarGeometryPrimitivesCollection28_f();
void finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f();
void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f();

void init_hkcdPlanarGeometryPrimitivesCollection28TypeInfo()
{
	void* pResult = getVtablehkcdPlanarGeometryPrimitivesCollection28_f();
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_f = DAT_142e638c0;
	DAT_14656ac18 = DAT_142e638f0;
	DAT_14656ac20 = finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f;
	DAT_14656ac28 = cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28_f;
	DAT_14656ac30 = pResult;
	DAT_14656ac38 = 0xd90;
}
}   // namespace f4m_142b019c0
