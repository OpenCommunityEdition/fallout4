#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a4f0
// hkbBehaviorGraphStringData::staticClass   hkbbehaviorgraphstringdatareflection.cpp:65
namespace f4m_141a6a500 {
extern unsigned char hkbBehaviorGraphStringDataClass_f[];

void* hkbBehaviorGraphStringData_staticClass()
{
    return hkbBehaviorGraphStringDataClass_f;
}
}   // namespace f4m_141a6a500

// @f4 0x141a6a500
// finishLoadedObjecthkbBehaviorGraphStringData   hkbbehaviorgraphstringdatareflection.cpp:72
namespace f4m_141a6a510 {
extern uint8_t DAT_142dce780;

void finishLoadedObjecthkbBehaviorGraphStringData_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dce780;
    }
}
}   // namespace f4m_141a6a510

// @f4 0x141a6a520
// cleanupLoadedObjecthkbBehaviorGraphStringData   hkbbehaviorgraphstringdatareflection.cpp:78
namespace f4m_141a6a530 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBehaviorGraphStringData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a6a530

// @f4 0x141a6a530
// getVtablehkbBehaviorGraphStringData   hkbbehaviorgraphstringdatareflection.cpp:82
namespace f4m_141a6a540 {
extern unsigned char DAT_142dce780[];

void* getVtablehkbBehaviorGraphStringData_f()
{
    return DAT_142dce780;
}
}   // namespace f4m_141a6a540

// @f4 0x141a6a540
// hkbBehaviorGraphStringData::hkbBehaviorGraphStringData   hkbbehaviorgraphstringdata.h:49
namespace f4m_141a6a550 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dce780[];

Object* hkbBehaviorGraphStringData_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dce780;
    return apArg1;
}
}   // namespace f4m_141a6a550

// @f4 0x141a6a550
// hkbBehaviorGraphStringData::operator new   hkbbehaviorgraphstringdata.h:25
namespace f4m_141a6a560 {
// src: PC_PDB_2019 0x141a6a560  static void* hkbBehaviorGraphStringData::operator new(unsigned __int64, void* p)
void* hkbBehaviorGraphStringData_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141a6a560

// @f4 0x142ae8230
// `dynamic initializer for 'hkbBehaviorGraphStringDataClass''   hkbbehaviorgraphstringdatareflection.cpp:62
namespace f4m_142ae8240 {
extern unsigned char hkbBehaviorGraphStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbBehaviorGraphStringDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorGraphStringDataClass()
{
    hkClass_ctor(hkbBehaviorGraphStringDataClass_f, "hkbBehaviorGraphStringData", hkReferencedObjectClass_f, 80, 0, 0, 0, 0, hkbBehaviorGraphStringDataClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace f4m_142ae8240

// @f4 0x142ae82a0
// `dynamic initializer for 'hkbBehaviorGraphStringDataTypeInfo''   hkbbehaviorgraphstringdatareflection.cpp:104
namespace f4m_142ae82b0 {
extern const void* hkbBehaviorGraphStringDataTypeInfo_f;
extern const void* DAT_145b0afb8;
extern void (*DAT_145b0afc0)();
extern void (*DAT_145b0afc8)();
extern void* DAT_145b0afd0;
extern unsigned __int64 DAT_145b0afd8;
extern char DAT_142dde9c0[];
extern char DAT_142dff510[];
void* getVtablehkbBehaviorGraphStringData_f();
void finishLoadedObjecthkbBehaviorGraphStringData_f();
void cleanupLoadedObjecthkbBehaviorGraphStringData_f();

void init_hkbBehaviorGraphStringDataTypeInfo()
{
	void* pResult = getVtablehkbBehaviorGraphStringData_f();
	hkbBehaviorGraphStringDataTypeInfo_f = DAT_142dde9c0;
	DAT_145b0afb8 = DAT_142dff510;
	DAT_145b0afc0 = finishLoadedObjecthkbBehaviorGraphStringData_f;
	DAT_145b0afc8 = cleanupLoadedObjecthkbBehaviorGraphStringData_f;
	DAT_145b0afd0 = pResult;
	DAT_145b0afd8 = 0x50;
}
}   // namespace f4m_142ae82b0
