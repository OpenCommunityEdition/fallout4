#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e06410
// hknpLodShape::LevelOfDetailInfo::staticClass   hknplodshapereflection.cpp:65
namespace f4m_141e06420 {
extern unsigned char hknpLodShapeLevelOfDetailInfoClass_f[];

void* hknpLodShape_LevelOfDetailInfo_staticClass()
{
    return hknpLodShapeLevelOfDetailInfoClass_f;
}
}   // namespace f4m_141e06420

// @f4 0x141e06420
// hknpLodShape::staticClass   hknplodshapereflection.cpp:119
namespace f4m_141e06430 {
extern unsigned char hknpLodShapeClass_f[];

void* hknpLodShape_staticClass()
{
    return hknpLodShapeClass_f;
}
}   // namespace f4m_141e06430

// @f4 0x141e06430
// cleanupLoadedObjecthknpLodShapeLevelOfDetailInfo   hknplodshapereflection.cpp:72
namespace f4m_141e06440 {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpLodShapeLevelOfDetailInfo_f() {
}
}   // namespace f4m_141e06440

// @f4 0x141e06440
// finishLoadedObjecthknpLodShape   hknplodshapereflection.cpp:126
namespace f4m_141e06450 {
class hkFinishLoadedObjectFlag
{
public:
    int unk00;
};

class hknpLodShape
{
public:
    hknpLodShape(hkFinishLoadedObjectFlag finishing) throw();
};

// src: PC_PDB_2019 0x141e06450
void finishLoadedObjecthknpLodShape(hknpLodShape* p, int finishing)
{
    if (p)
    {
        hkFinishLoadedObjectFlag flag;
        flag.unk00 = finishing;
        new (p) hknpLodShape(flag);
    }
}
}   // namespace f4m_141e06450

// @f4 0x141e06460
// cleanupLoadedObjecthknpLodShape   hknplodshapereflection.cpp:132
namespace f4m_141e06470 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpLodShape_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06470

// @f4 0x141e06470
// getVtablehknpLodShape   hknplodshapereflection.cpp:136
namespace f4m_141e06480 {
// src: PC_PDB_2019 0x141e06480

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing; // 0x00
};

class hknpLodShape
{
public:
    hknpLodShape(hkFinishLoadedObjectFlag flag);

    void* m_unknown00;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
    void* m_unknown30;
    void* m_unknown38;
    void* m_unknown40;
    void* m_unknown48;
    void* m_unknown50;
    void* m_unknown58;
    void* m_unknown60;
    void* m_unknown68;
    void* m_unknown70;
    void* m_unknown78;
    void* m_unknown80;
    void* m_unknown88;
    void* m_unknown90;
    void* m_unknown98;
    void* m_unknowna0;
    void* m_unknowna8;
    void* m_unknownb0;
    void* m_unknownb8;
    void* m_unknownc0;
    void* m_unknownc8;
    void* m_unknownd0;
    void* m_unknownd8;
    void* m_unknowne0;
    void* m_unknowne8;
    void* m_unknownf0;
    void* m_unknownf8;
    void* m_unknown100;
    void* m_unknown108;
    void* m_unknown110;
    void* m_unknown118;
    void* m_unknown120;
    void* m_unknown128;
    void* m_unknown130;
    void* m_unknown138;
};

void* getVtablehknpLodShape_f()
{
    const hkFinishLoadedObjectFlag flag = hkFinishLoadedObjectFlag();
    hknpLodShape local(flag);
    return local.m_unknown00;
}
}   // namespace f4m_141e06480

// @f4 0x142b10fb0
// `dynamic initializer for 'hknpLodShapeClass''   hknplodshapereflection.cpp:116
namespace f4m_142b10fc0 {
extern unsigned char hknpLodShapeClass_Members[];
extern unsigned char hknpCompositeShapeClass[];
extern unsigned char hknpLodShapeClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpLodShapeClass()
{
    hkClass_ctor(hknpLodShapeClass_f, "hknpLodShape", hknpCompositeShapeClass, 320, 0, 0, 0, 0, hknpLodShapeClass_Members, 7, 0, 0, 0, 1);
}
}   // namespace f4m_142b10fc0

// @f4 0x142b11020
// `dynamic initializer for 'hknpLodShapeLevelOfDetailInfoClass''   hknplodshapereflection.cpp:62
namespace f4m_142b11030 {
extern const char hknpLodShape_LevelOfDetailInfoClass_Members[];
extern unsigned char hknpLodShapeLevelOfDetailInfoClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, const char*, uint32_t, int64_t, int64_t, int, int);

void init_hknpLodShapeLevelOfDetailInfoClass()
{
    hkClass_ctor(hknpLodShapeLevelOfDetailInfoClass_f, "hknpLodShapeLevelOfDetailInfo", 0, 8, 0, 0, 0, 0, hknpLodShape_LevelOfDetailInfoClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b11030

// @f4 0x142b11080
// `dynamic initializer for 'hknpLodShapeTypeInfo''   hknplodshapereflection.cpp:158
namespace f4m_142b11090 {
extern const void* hknpLodShapeTypeInfo_f;
extern const void* DAT_146574de8;
extern void (*DAT_146574df0)();
extern void (*DAT_146574df8)();
extern void* DAT_146574e00;
extern unsigned __int64 DAT_146574e08;
extern char DAT_142e91460[];
extern char DAT_142e91470[];
void* getVtablehknpLodShape_f();
void finishLoadedObjecthknpLodShape_f();
void cleanupLoadedObjecthknpLodShape_f();

void init_hknpLodShapeTypeInfo()
{
	void* pResult = getVtablehknpLodShape_f();
	hknpLodShapeTypeInfo_f = DAT_142e91460;
	DAT_146574de8 = DAT_142e91470;
	DAT_146574df0 = finishLoadedObjecthknpLodShape_f;
	DAT_146574df8 = cleanupLoadedObjecthknpLodShape_f;
	DAT_146574e00 = pResult;
	DAT_146574e08 = 0x140;
}
}   // namespace f4m_142b11090
