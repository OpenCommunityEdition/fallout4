#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9800
// finishLoadedObjecthkcdPlanarGeometryPolygonCollection   hkcdplanargeometrypolygoncollectionreflection.cpp:63
namespace f4m_141de9810 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdPlanarGeometryPolygonCollection_ctor(void* apThis);

void finishLoadedObjecthkcdPlanarGeometryPolygonCollection_f(void* apThis)
{
	if (apThis)
		hkcdPlanarGeometryPolygonCollection_ctor(apThis);
}
}   // namespace f4m_141de9810

// @f4 0x141de9820
// cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection   hkcdplanargeometrypolygoncollectionreflection.cpp:69
namespace f4m_141de9830 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de9830

// @f4 0x141de9830
// getVtablehkcdPlanarGeometryPolygonCollection   hkcdplanargeometrypolygoncollectionreflection.cpp:73
namespace f4m_141de9840 {
void hkcdPlanarGeometryPolygonCollection_ctor(void* buffer, uint32_t flags);

void* getVtablehkcdPlanarGeometryPolygonCollection_f()
{
    uint8_t buffer[0xd88];
    hkcdPlanarGeometryPolygonCollection_ctor(buffer, 0);
    return *(void**)buffer;
}
}   // namespace f4m_141de9840

// @f4 0x142b01820
// `dynamic initializer for 'hkcdPlanarGeometryPolygonCollectionClass''   hkcdplanargeometrypolygoncollectionreflection.cpp:53
namespace f4m_142b01830 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkcdPlanarGeometryPolygonCollectionClass_f;
extern const hkClass hkcdPlanarGeometryPrimitivesCollection28Class;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkcdPlanarGeometryPolygonCollectionClass()
{
    hkClass_ctor(&hkcdPlanarGeometryPolygonCollectionClass_f, "hkcdPlanarGeometryPolygonCollection", &hkcdPlanarGeometryPrimitivesCollection28Class, 0xd90,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142b01830

// @f4 0x142b01880
// `dynamic initializer for 'hkcdPlanarGeometryPolygonCollectionTypeInfo''   hkcdplanargeometrypolygoncollectionreflection.cpp:95
namespace f4m_142b01890 {
extern const char* hkcdPlanarGeometryPolygonCollectionTypeInfo_f;
extern const char* DAT_14656ab48;
extern void* DAT_14656ab50;
extern void* DAT_14656ab58;
extern void* DAT_14656ab60;
extern unsigned __int64 DAT_14656ab68;
void* getVtablehkcdPlanarGeometryPolygonCollection_f();
void finishLoadedObjecthkcdPlanarGeometryPolygonCollection_f(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection_f(void* apObject);

void init_hkcdPlanarGeometryPolygonCollectionTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometryPolygonCollection_f();
	hkcdPlanarGeometryPolygonCollectionTypeInfo_f = "hkcdPlanarGeometryPolygonCollection";
	DAT_14656ab48 = "!hkcdPlanarGeometryPolygonCollection";
	DAT_14656ab50 = finishLoadedObjecthkcdPlanarGeometryPolygonCollection_f;
	DAT_14656ab58 = cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection_f;
	DAT_14656ab60 = pType;
	DAT_14656ab68 = 0xd90;
}
}   // namespace f4m_142b01890
