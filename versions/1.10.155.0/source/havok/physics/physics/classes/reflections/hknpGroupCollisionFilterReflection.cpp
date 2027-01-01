#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x141e062e0
// finishLoadedObjecthknpGroupCollisionFilter   hknpgroupcollisionfilterreflection.cpp:63
namespace f4m_141e062f0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dd1ac8;

void finishLoadedObjecthknpGroupCollisionFilter_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1ac8;
    }
}
}   // namespace f4m_141e062f0

// @f4 0x141e06300
// cleanupLoadedObjecthknpGroupCollisionFilter   hknpgroupcollisionfilterreflection.cpp:69
namespace f4m_141e06310 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpGroupCollisionFilter_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06310

// @f4 0x141e06310
// getVtablehknpGroupCollisionFilter   hknpgroupcollisionfilterreflection.cpp:73
namespace f4m_141e06320 {
extern unsigned char DAT_142dd1ac8[];

void* getVtablehknpGroupCollisionFilter_f()
{
    return DAT_142dd1ac8;
}
}   // namespace f4m_141e06320

// @f4 0x141e06320
// finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516   hknpgroupcollisionfilterreflection.cpp:132
namespace f4m_141e06330 {
extern uint8_t DAT_142dd1a78;

void finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dd1a78;
    }
}
}   // namespace f4m_141e06330

// @f4 0x141e06340
// cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516   hknpgroupcollisionfilterreflection.cpp:138
namespace f4m_141e06350 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141e06350

// @f4 0x141e06350
// getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516   hknpgroupcollisionfilterreflection.cpp:142
namespace f4m_141e06360 {
extern unsigned char DAT_142dd1a78[];

void* getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f()
{
    return DAT_142dd1a78;
}
}   // namespace f4m_141e06360

// @f4 0x141e06360
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >   hknpgroupcollisionfilter.h:95
namespace f4m_141e06370 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1a78[];

Object* hknpGroupCollisionFilterBase_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1a78;
    return apArg1;
}
}   // namespace f4m_141e06370

// @f4 0x141e06370
// hknpGroupCollisionFilter::hknpGroupCollisionFilter   hknpgroupcollisionfilter.h:167
namespace f4m_141e06380 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dd1ac8[];

Object* hknpGroupCollisionFilter_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dd1ac8;
    return apArg1;
}
}   // namespace f4m_141e06380

// @f4 0x141e06380
// hknpGroupCollisionFilterBase<hknpGroupCollisionFilterTypes::Config<5,5,5,16> >::operator new   hknpgroupcollisionfilter.h:87
namespace f4m_141e06390 {
// src: PC_PDB_2019 0x141e06390
class hknpGroupCollisionFilter {
public:
    static void * operator new(unsigned __int64, void *);
};

void * hknpGroupCollisionFilter::operator new(unsigned __int64, void * arg1)
{
    return arg1;
}
}   // namespace f4m_141e06390

// @f4 0x141e06390
// hknpGroupCollisionFilter::operator new   hknpgroupcollisionfilter.h:162
namespace f4m_141e063a0 {
void* hknpGroupCollisionFilter_op_new(__int64, void* p)
{
    return p;
}
}   // namespace f4m_141e063a0

// @f4 0x142b10d30
// `dynamic initializer for 'hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class''   hknpgroupcollisionfilterreflection.cpp:126
namespace f4m_142b10d40 {
extern unsigned char hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_typenameClass_Members[];
extern unsigned char hknpCollisionFilterClass[];
extern unsigned char hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class()
{
    hkClass_ctor(hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class_f, "hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516", hknpCollisionFilterClass, 176, 0, 0, 0, 0, hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_typenameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142b10d40

// @f4 0x142b10da0
// `dynamic initializer for 'hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo''   hknpgroupcollisionfilterreflection.cpp:164
namespace f4m_142b10db0 {
extern const void* hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_f;
extern const void* DAT_146574c98;
extern void (*DAT_146574ca0)();
extern void (*DAT_146574ca8)();
extern void* DAT_146574cb0;
extern unsigned __int64 DAT_146574cb8;
extern char DAT_142e91070[];
extern char DAT_142e910c0[];
void* getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f();
void finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f();
void cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f();

void init_hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo()
{
	void* pResult = getVtablehknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f();
	hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516TypeInfo_f = DAT_142e91070;
	DAT_146574c98 = DAT_142e910c0;
	DAT_146574ca0 = finishLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f;
	DAT_146574ca8 = cleanupLoadedObjecthknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516_f;
	DAT_146574cb0 = pResult;
	DAT_146574cb8 = 0xb0;
}
}   // namespace f4m_142b10db0

// @f4 0x142b10e00
// `dynamic initializer for 'hknpGroupCollisionFilterClass''   hknpgroupcollisionfilterreflection.cpp:53
namespace f4m_142b10e10 {
extern unsigned char hknpGroupCollisionFilterClass_f[];
extern unsigned char hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, uint32_t);

void init_hknpGroupCollisionFilterClass()
{
    hkClass_ctor(hknpGroupCollisionFilterClass_f, "hknpGroupCollisionFilter", hknpGroupCollisionFilterBasehknpGroupCollisionFilterTypesConfig55516Class_f, 176, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2);
}
}   // namespace f4m_142b10e10

// @f4 0x142b10e60
// `dynamic initializer for 'hknpGroupCollisionFilterTypeInfo''   hknpgroupcollisionfilterreflection.cpp:95
namespace f4m_142b10e70 {
extern const void* hknpGroupCollisionFilterTypeInfo_f;
extern const void* DAT_146574c18;
extern void (*DAT_146574c20)();
extern void (*DAT_146574c28)();
extern void* DAT_146574c30;
extern unsigned __int64 DAT_146574c38;
extern char DAT_142e91030[];
extern char DAT_142e91050[];
void* getVtablehknpGroupCollisionFilter_f();
void finishLoadedObjecthknpGroupCollisionFilter_f();
void cleanupLoadedObjecthknpGroupCollisionFilter_f();

void init_hknpGroupCollisionFilterTypeInfo()
{
	void* pResult = getVtablehknpGroupCollisionFilter_f();
	hknpGroupCollisionFilterTypeInfo_f = DAT_142e91030;
	DAT_146574c18 = DAT_142e91050;
	DAT_146574c20 = finishLoadedObjecthknpGroupCollisionFilter_f;
	DAT_146574c28 = cleanupLoadedObjecthknpGroupCollisionFilter_f;
	DAT_146574c30 = pResult;
	DAT_146574c38 = 0xb0;
}
}   // namespace f4m_142b10e70
