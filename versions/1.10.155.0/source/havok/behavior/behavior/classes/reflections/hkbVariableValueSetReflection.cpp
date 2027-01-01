#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x1419b43f0
// finishLoadedObjecthkbVariableValueSet   hkbvariablevaluesetreflection.cpp:72
namespace f4m_1419b4400 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dc2f10;

void finishLoadedObjecthkbVariableValueSet_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dc2f10;
    }
}
}   // namespace f4m_1419b4400

// @f4 0x1419b4410
// cleanupLoadedObjecthkbVariableValueSet   hkbvariablevaluesetreflection.cpp:78
namespace f4m_1419b4420 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbVariableValueSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b4420

// @f4 0x1419b4420
// getVtablehkbVariableValueSet   hkbvariablevaluesetreflection.cpp:82
namespace f4m_1419b4430 {
extern unsigned char DAT_142dc2f10[];

void* getVtablehkbVariableValueSet_f()
{
    return DAT_142dc2f10;
}
}   // namespace f4m_1419b4430

// @f4 0x1419b4430
// hkArray<hkbVariableValue,hkContainerHeapAllocator>::hkArray<hkbVariableValue,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_1419b4440 {
// src: PC_PDB_2019 0x1419b4440  
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_1419b4440

// @f4 0x1419b4440
// hkArrayBase<hkbVariableValue>::hkArrayBase<hkbVariableValue>   hkarray.h:291
namespace f4m_1419b4450 {
// src: PC_PDB_2019 0x1419b4450  hkArray<hkbVariableValue,hkContainerHeapAllocator>::hkArray<hkbVariableValue,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_1419b4450

// @f4 0x1419b4450
// hkbVariableValueSet::hkbVariableValueSet   hkbvariablevalueset.h:107
namespace f4m_1419b4460 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142dc2f10[];

Object* hkbVariableValueSet_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142dc2f10;
    return apArg1;
}
}   // namespace f4m_1419b4460

// @f4 0x1419b4460
// hkbVariableValueSet::operator new   hkbvariablevalueset.h:23
namespace f4m_1419b4470 {
// src: PC_PDB_2019 0x1419b4470  static void* hkbVariableValueSet::operator new(unsigned __int64, void* p)
void* hkbVariableValueSet_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b4470

// @f4 0x142ae51b0
// `dynamic initializer for 'hkbVariableValueSetClass''   hkbvariablevaluesetreflection.cpp:62
namespace f4m_142ae51c0 {
extern unsigned char hkbVariableValueSet_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbVariableValueSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbVariableValueSetClass()
{
    hkClass_ctor(hkbVariableValueSetClass_f, "hkbVariableValueSet", hkReferencedObjectClass_f, 64, 0, 0, 0, 0, hkbVariableValueSet_Members, 3, 0, 0, 0, 1);
}
}   // namespace f4m_142ae51c0
