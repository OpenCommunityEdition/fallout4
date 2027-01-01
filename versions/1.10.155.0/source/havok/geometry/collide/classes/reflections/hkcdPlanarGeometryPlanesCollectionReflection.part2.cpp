#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9790
// finishLoadedObjecthkcdPlanarGeometryPlanesCollection   hkcdplanargeometryplanescollectionreflection.cpp:94
namespace f4m_141de97a0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdPlanarGeometryPlanesCollection_ctor(void* apThis);

void finishLoadedObjecthkcdPlanarGeometryPlanesCollection_f(void* apThis)
{
	if (apThis)
		hkcdPlanarGeometryPlanesCollection_ctor(apThis);
}
}   // namespace f4m_141de97a0

// @f4 0x141de97b0
// cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection   hkcdplanargeometryplanescollectionreflection.cpp:100
namespace f4m_141de97c0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de97c0

// @f4 0x141de97c0
// getVtablehkcdPlanarGeometryPlanesCollection   hkcdplanargeometryplanescollectionreflection.cpp:104
namespace f4m_141de97d0 {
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
void hkcdPlanarGeometryPlanesCollection_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag_141de9030 flag);
}

void* getVtablehkcdPlanarGeometryPlanesCollection_f()
{
    hkFinishLoadedObjectFlag_141de9030 flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hkcdPlanarGeometryPlanesCollection_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_141de97d0

// @f4 0x142b01750
// `dynamic initializer for 'hkcdPlanarGeometryPlanesCollectionClass''   hkcdplanargeometryplanescollectionreflection.cpp:84
namespace f4m_142b01760 {
extern unsigned char hkcdPlanarGeometryPlanesCollectionEnums[];
extern unsigned char hkcdPlanarGeometryPlanesCollection_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkcdPlanarGeometryPlanesCollectionClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryPlanesCollectionClass()
{
    hkClass_ctor(hkcdPlanarGeometryPlanesCollectionClass_f, "hkcdPlanarGeometryPlanesCollection", hkReferencedObjectClass_f, 64, 0, 0, hkcdPlanarGeometryPlanesCollectionEnums, 1, hkcdPlanarGeometryPlanesCollection_Members, 4, 0, 0, 0, 0);
}
}   // namespace f4m_142b01760

// @f4 0x142b017c0
// `dynamic initializer for 'hkcdPlanarGeometryPlanesCollectionTypeInfo''   hkcdplanargeometryplanescollectionreflection.cpp:126
namespace f4m_142b017d0 {
extern const char* hkcdPlanarGeometryPlanesCollectionTypeInfo_f;
extern const char* DAT_14656aac8;
extern void* DAT_14656aad0;
extern void* DAT_14656aad8;
extern void* DAT_14656aae0;
extern unsigned __int64 DAT_14656aae8;
void* getVtablehkcdPlanarGeometryPlanesCollection_f();
void finishLoadedObjecthkcdPlanarGeometryPlanesCollection_f(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection_f(void* apObject);

void init_hkcdPlanarGeometryPlanesCollectionTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometryPlanesCollection_f();
	hkcdPlanarGeometryPlanesCollectionTypeInfo_f = "hkcdPlanarGeometryPlanesCollection";
	DAT_14656aac8 = "!hkcdPlanarGeometryPlanesCollection";
	DAT_14656aad0 = finishLoadedObjecthkcdPlanarGeometryPlanesCollection_f;
	DAT_14656aad8 = cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection_f;
	DAT_14656aae0 = pType;
	DAT_14656aae8 = 0x40;
}
}   // namespace f4m_142b017d0
