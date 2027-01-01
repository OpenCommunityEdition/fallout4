#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>
#include <new>

// @f4 0x141dee2a0
// finishLoadedObjecthknpTriangleShape   hknptriangleshapereflection.cpp:63
namespace f4m_141dee2b0 {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpTriangleShape_ctor(void* apThis);

void finishLoadedObjecthknpTriangleShape_f(void* apThis)
{
	if (apThis)
		hknpTriangleShape_ctor(apThis);
}
}   // namespace f4m_141dee2b0

// @f4 0x141dee2c0
// cleanupLoadedObjecthknpTriangleShape   hknptriangleshapereflection.cpp:69
namespace f4m_141dee2d0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpTriangleShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141dee2d0

// @f4 0x141dee2d0
// getVtablehknpTriangleShape   hknptriangleshapereflection.cpp:73
namespace f4m_141dee2e0 {
// src: PC_PDB_2019 0x141dee2e0
// getVtablehknpTriangleShape
// Returns the vtable pointer a freshly constructed triangle shape carries in its
// first word.

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishLoadedObject(0) {}

    int m_finishLoadedObject;
};

class hknpTriangleShape
{
public:
    hknpTriangleShape(hkFinishLoadedObjectFlag flag);

    void* m_vtable;                  // 0x00, set by the constructor
    unsigned char m_data[0x48];      // 0x08
};

void* getVtablehknpTriangleShape()
{
    hknpTriangleShape u((hkFinishLoadedObjectFlag()));
    return u.m_vtable;
}
}   // namespace f4m_141dee2e0

// @f4 0x142b04610
// `dynamic initializer for 'hknpTriangleShapeClass''   hknptriangleshapereflection.cpp:53
namespace f4m_142b04620 {
extern unsigned char hknpConvexPolytopeShapeClass[];
extern unsigned char hknpTriangleShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hknpTriangleShapeClass()
{
    hkClass_ctor(hknpTriangleShapeClass_f, "hknpTriangleShape", hknpConvexPolytopeShapeClass, 80, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1);
}
}   // namespace f4m_142b04620

// @f4 0x142b04670
// `dynamic initializer for 'hknpTriangleShapeTypeInfo''   hknptriangleshapereflection.cpp:95
namespace f4m_142b04680 {
extern const void* hknpTriangleShapeTypeInfo_f;
extern const void* DAT_14656c7c8;
extern void (*DAT_14656c7d0)();
extern void (*DAT_14656c7d8)();
extern void* DAT_14656c7e0;
extern unsigned __int64 DAT_14656c7e8;
extern char DAT_142e6d610[];
extern char DAT_142e6d628[];
void* getVtablehknpTriangleShape_f();
void finishLoadedObjecthknpTriangleShape_f();
void cleanupLoadedObjecthknpTriangleShape_f();

void init_hknpTriangleShapeTypeInfo()
{
	void* pResult = getVtablehknpTriangleShape_f();
	hknpTriangleShapeTypeInfo_f = DAT_142e6d610;
	DAT_14656c7c8 = DAT_142e6d628;
	DAT_14656c7d0 = finishLoadedObjecthknpTriangleShape_f;
	DAT_14656c7d8 = cleanupLoadedObjecthknpTriangleShape_f;
	DAT_14656c7e0 = pResult;
	DAT_14656c7e8 = 0x50;
}
}   // namespace f4m_142b04680
