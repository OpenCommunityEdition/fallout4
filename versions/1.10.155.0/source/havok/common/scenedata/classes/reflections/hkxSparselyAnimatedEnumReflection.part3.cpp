#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141ab89c0
// finishLoadedObjecthkxEnumItem   hkxsparselyanimatedenumreflection.cpp:69
namespace f4m_141ab89d0 {
void hkStringPtr_ctor(void* ptr);

void finishLoadedObjecthkxEnumItem_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor((uint8_t*)object + 8);
}
}   // namespace f4m_141ab89d0

// @f4 0x141ab89e0
// cleanupLoadedObjecthkxEnumItem   hkxsparselyanimatedenumreflection.cpp:75
namespace f4m_141ab89f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkxEnumItem_f(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace f4m_141ab89f0

// @f4 0x141ab89f0
// finishLoadedObjecthkxEnum   hkxsparselyanimatedenumreflection.cpp:122
namespace f4m_141ab8a00 {
extern uint8_t DAT_142e073e8;

void finishLoadedObjecthkxEnum_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e073e8;
    }
}
}   // namespace f4m_141ab8a00

// @f4 0x141ab8a10
// cleanupLoadedObjecthkxEnum   hkxsparselyanimatedenumreflection.cpp:128
namespace f4m_141ab8a20 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxEnum_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8a20

// @f4 0x141ab8a20
// getVtablehkxEnum   hkxsparselyanimatedenumreflection.cpp:132
namespace f4m_141ab8a30 {
extern unsigned char DAT_142e073e8[];

void* getVtablehkxEnum_f()
{
    return DAT_142e073e8;
}
}   // namespace f4m_141ab8a30

// @f4 0x141ab8a30
// finishLoadedObjecthkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:191
namespace f4m_141ab8a40 {
extern uint8_t DAT_142e07410;

void finishLoadedObjecthkxSparselyAnimatedEnum_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142e07410;
    }
}
}   // namespace f4m_141ab8a40

// @f4 0x141ab8a50
// cleanupLoadedObjecthkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:197
namespace f4m_141ab8a60 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkxSparselyAnimatedEnum_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141ab8a60

// @f4 0x141ab8a60
// getVtablehkxSparselyAnimatedEnum   hkxsparselyanimatedenumreflection.cpp:201
namespace f4m_141ab8a70 {
extern unsigned char DAT_142e07410[];

void* getVtablehkxSparselyAnimatedEnum_f()
{
    return DAT_142e07410;
}
}   // namespace f4m_141ab8a70

// @f4 0x141ab8ae0
// hkxEnum::Item::Item   hkxsparselyanimatedenum.h:49
namespace f4m_141ab8af0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor(void*);

void* hkxEnum_Item_ctor(Object* apArg1)
{
    hkStringPtr_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141ab8af0

// @f4 0x142aea810
// `dynamic initializer for 'hkxEnumClass''   hkxsparselyanimatedenumreflection.cpp:112
namespace f4m_142aea820 {
extern unsigned char hkxEnumClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkxEnumClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumClass()
{
    hkClass_ctor(hkxEnumClass_f, "hkxEnum", hkReferencedObjectClass_f, 32, 0, 0, 0, 0, hkxEnumClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace f4m_142aea820

// @f4 0x142aea880
// `dynamic initializer for 'hkxEnumItemClass''   hkxsparselyanimatedenumreflection.cpp:59
namespace f4m_142aea890 {
extern unsigned char hkxEnum_ItemClass_Members[];
extern unsigned char hkxEnumItemClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkxEnumItemClass()
{
    hkClass_ctor(hkxEnumItemClass_f, "hkxEnumItem", 0, 16, 0, 0, 0, 0, hkxEnum_ItemClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace f4m_142aea890

// @f4 0x142aea8e0
// `dynamic initializer for 'hkxEnumTypeInfo''   hkxsparselyanimatedenumreflection.cpp:154
namespace f4m_142aea8f0 {
extern const char* hkxEnumTypeInfo_f;
extern const char* DAT_145b0cb18;
extern void* DAT_145b0cb20;
extern void* DAT_145b0cb28;
extern void* DAT_145b0cb30;
extern unsigned __int64 DAT_145b0cb38;
void* getVtablehkxEnum_f();
void finishLoadedObjecthkxEnum_f(void* apObject);
void cleanupLoadedObjecthkxEnum_f(void* apObject);

void init_hkxEnumTypeInfo()
{
	void* pType = getVtablehkxEnum_f();
	hkxEnumTypeInfo_f = "hkxEnum";
	DAT_145b0cb18 = "!hkxEnum";
	DAT_145b0cb20 = finishLoadedObjecthkxEnum_f;
	DAT_145b0cb28 = cleanupLoadedObjecthkxEnum_f;
	DAT_145b0cb30 = pType;
	DAT_145b0cb38 = 0x20;
}
}   // namespace f4m_142aea8f0

// @f4 0x142aea940
// `dynamic initializer for 'hkxSparselyAnimatedEnumClass''   hkxsparselyanimatedenumreflection.cpp:181
namespace f4m_142aea950 {
extern unsigned char hkxSparselyAnimatedEnumClass_Members[];
extern unsigned char hkxSparselyAnimatedIntClass[];
extern unsigned char hkxSparselyAnimatedEnumClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkxSparselyAnimatedEnumClass()
{
    hkClass_ctor(hkxSparselyAnimatedEnumClass_f, "hkxSparselyAnimatedEnum", hkxSparselyAnimatedIntClass, 56, 0, 0, 0, 0, hkxSparselyAnimatedEnumClass_Members, 1, 0, 0, 0, 1);
}
}   // namespace f4m_142aea950

// @f4 0x142aea9b0
// `dynamic initializer for 'hkxSparselyAnimatedEnumTypeInfo''   hkxsparselyanimatedenumreflection.cpp:223
namespace f4m_142aea9c0 {
extern const char* hkxSparselyAnimatedEnumTypeInfo_f;
extern const char* DAT_145b0cb98;
extern void* DAT_145b0cba0;
extern void* DAT_145b0cba8;
extern void* DAT_145b0cbb0;
extern unsigned __int64 DAT_145b0cbb8;
void* getVtablehkxSparselyAnimatedEnum_f();
void finishLoadedObjecthkxSparselyAnimatedEnum_f(void* apObject);
void cleanupLoadedObjecthkxSparselyAnimatedEnum_f(void* apObject);

void init_hkxSparselyAnimatedEnumTypeInfo()
{
	void* pType = getVtablehkxSparselyAnimatedEnum_f();
	hkxSparselyAnimatedEnumTypeInfo_f = "hkxSparselyAnimatedEnum";
	DAT_145b0cb98 = "!hkxSparselyAnimatedEnum";
	DAT_145b0cba0 = finishLoadedObjecthkxSparselyAnimatedEnum_f;
	DAT_145b0cba8 = cleanupLoadedObjecthkxSparselyAnimatedEnum_f;
	DAT_145b0cbb0 = pType;
	DAT_145b0cbb8 = 0x38;
}
}   // namespace f4m_142aea9c0
