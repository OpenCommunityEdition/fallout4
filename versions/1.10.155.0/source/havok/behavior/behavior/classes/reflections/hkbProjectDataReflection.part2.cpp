#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x14174c5c0
// hkbProjectData::staticClass   hkbprojectdatareflection.cpp:65
namespace f4m_14174c5d0 {
extern unsigned char hkbProjectDataClass_f[];

void* hkbProjectData_staticClass()
{
    return hkbProjectDataClass_f;
}
}   // namespace f4m_14174c5d0

// @f4 0x14174c5d0
// finishLoadedObjecthkbProjectData   hkbprojectdatareflection.cpp:72
namespace f4m_14174c5e0 {
void hkbProjectData_ctor(void* flag);

void finishLoadedObjecthkbProjectData_f(void* thisPtr)
{
    if (thisPtr != nullptr)
    {
        hkbProjectData_ctor(thisPtr);
    }
}
}   // namespace f4m_14174c5e0

// @f4 0x14174c5f0
// cleanupLoadedObjecthkbProjectData   hkbprojectdatareflection.cpp:78
namespace f4m_14174c600 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbProjectData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_14174c600

// @f4 0x14174c600
// getVtablehkbProjectData   hkbprojectdatareflection.cpp:82
namespace f4m_14174c610 {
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
void hkbProjectData_ctor(Geometry_141de5db0* self, hkFinishLoadedObjectFlag_141de5db0 flag);
}

void* getVtablehkbProjectData_f()
{
    hkFinishLoadedObjectFlag_141de5db0 flag = {0};
    Geometry_141de5db0 obj;
    hkbProjectData_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace f4m_14174c610

// @f4 0x142ae1800
// `dynamic initializer for 'hkbProjectDataClass''   hkbprojectdatareflection.cpp:62
namespace f4m_142ae1810 {
extern unsigned char hkbProjectDataClass_Members_f[];
extern unsigned char hkbProjectDataClass_f[];
extern unsigned char hkReferencedObjectClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbProjectDataClass()
{
    hkClass_ctor(hkbProjectDataClass_f, "hkbProjectData", hkReferencedObjectClass_f, 48, 0, 0, 0, 0, hkbProjectDataClass_Members_f, 3, 0, 0, 0, 2);
}
}   // namespace f4m_142ae1810

// @f4 0x142ae1870
// `dynamic initializer for 'hkbProjectDataClass_Members''   hkbprojectdatareflection.cpp:45
namespace f4m_142ae1880 {
extern uint64_t hkbTransitionEffectEventModeEnum;
extern uint64_t DAT_14382f780;

void init_hkbProjectDataClass_Members()
{
    DAT_14382f780 = hkbTransitionEffectEventModeEnum;
}
}   // namespace f4m_142ae1880

// @f4 0x142ae1880
// `dynamic initializer for 'hkbProjectDataTypeInfo''   hkbprojectdatareflection.cpp:104
namespace f4m_142ae1890 {
extern const char* hkbProjectDataTypeInfo_f;
extern const char* DAT_145b06a38;
extern void* DAT_145b06a40;
extern void* DAT_145b06a48;
extern void* DAT_145b06a50;
extern unsigned __int64 DAT_145b06a58;
void* getVtablehkbProjectData_f();
void finishLoadedObjecthkbProjectData_f(void* apObject);
void cleanupLoadedObjecthkbProjectData_f(void* apObject);

void init_hkbProjectDataTypeInfo()
{
	void* pType = getVtablehkbProjectData_f();
	hkbProjectDataTypeInfo_f = "hkbProjectData";
	DAT_145b06a38 = "!hkbProjectData";
	DAT_145b06a40 = finishLoadedObjecthkbProjectData_f;
	DAT_145b06a48 = cleanupLoadedObjecthkbProjectData_f;
	DAT_145b06a50 = pType;
	DAT_145b06a58 = 0x30;
}
}   // namespace f4m_142ae1890
