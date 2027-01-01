#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141de3dc0
// cleanupLoadedObjecthknpConvexPolytopeShapeFace   hknpconvexpolytopeshapereflection.cpp:70
namespace f4m_141de3dd0 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpConvexPolytopeShapeFace_f() {
}
}   // namespace f4m_141de3dd0

// @f4 0x141de3dd0
// finishLoadedObjecthknpConvexPolytopeShape   hknpconvexpolytopeshapereflection.cpp:120
namespace f4m_141de3de0 {
void hknpConvexPolytopeShape_ctor(void* object);

void finishLoadedObjecthknpConvexPolytopeShape_f(void* object)
{
    if (object != 0)
        hknpConvexPolytopeShape_ctor(object);
}
}   // namespace f4m_141de3de0

// @f4 0x141de3df0
// cleanupLoadedObjecthknpConvexPolytopeShape   hknpconvexpolytopeshapereflection.cpp:126
namespace f4m_141de3e00 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpConvexPolytopeShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de3e00

// @f4 0x141de3e00
// getVtablehknpConvexPolytopeShape   hknpconvexpolytopeshapereflection.cpp:130
namespace f4m_141de3e10 {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hknpConvexPolytopeShape
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;

    hknpConvexPolytopeShape(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de3e10
void* getVtablehknpConvexPolytopeShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpConvexPolytopeShape u(flag);
    return u.m_vtable;
}
}   // namespace f4m_141de3e10

// @f4 0x142afc510
// `dynamic initializer for 'hknpConvexPolytopeShapeClass''   hknpconvexpolytopeshapereflection.cpp:110
namespace f4m_142afc520 {
extern unsigned char hknpConvexPolytopeShape_Members[];
extern unsigned char hknpConvexPolytopeShapeClass_f[];
extern unsigned char hknpConvexShapeClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpConvexPolytopeShapeClass()
{
    hkClass_ctor(hknpConvexPolytopeShapeClass_f, "hknpConvexPolytopeShape", hknpConvexShapeClass, 80, 0, 0, 0, 0, hknpConvexPolytopeShape_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142afc520

// @f4 0x142afc580
// `dynamic initializer for 'hknpConvexPolytopeShapeFaceClass''   hknpconvexpolytopeshapereflection.cpp:60
namespace f4m_142afc590 {
extern unsigned char hknpConvexPolytopeShape_FaceClass_Members[];
extern unsigned char hknpConvexPolytopeShapeFaceClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConvexPolytopeShapeFaceClass()
{
    hkClass_ctor(hknpConvexPolytopeShapeFaceClass_f, "hknpConvexPolytopeShapeFace", 0, 4, 0, 0, 0, 0, hknpConvexPolytopeShape_FaceClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace f4m_142afc590

// @f4 0x142afc5e0
// `dynamic initializer for 'hknpConvexPolytopeShapeTypeInfo''   hknpconvexpolytopeshapereflection.cpp:152
namespace f4m_142afc5f0 {
extern const void* hknpConvexPolytopeShapeTypeInfo_f;
extern const void* DAT_146567508;
extern void (*DAT_146567510)();
extern void (*DAT_146567518)();
extern void* DAT_146567520;
extern unsigned __int64 DAT_146567528;
extern char DAT_142e52110[];
extern char DAT_142e52128[];
void* getVtablehknpConvexPolytopeShape_f();
void finishLoadedObjecthknpConvexPolytopeShape_f();
void cleanupLoadedObjecthknpConvexPolytopeShape_f();

void init_hknpConvexPolytopeShapeTypeInfo()
{
	void* pResult = getVtablehknpConvexPolytopeShape_f();
	hknpConvexPolytopeShapeTypeInfo_f = DAT_142e52110;
	DAT_146567508 = DAT_142e52128;
	DAT_146567510 = finishLoadedObjecthknpConvexPolytopeShape_f;
	DAT_146567518 = cleanupLoadedObjecthknpConvexPolytopeShape_f;
	DAT_146567520 = pResult;
	DAT_146567528 = 0x50;
}
}   // namespace f4m_142afc5f0
