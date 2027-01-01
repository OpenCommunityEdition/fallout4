#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x1419b3f90
// finishLoadedObjecthkbBehaviorGraphData   hkbbehaviorgraphdatareflection.cpp:79
namespace f4m_1419b3fa0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de43c8;

void finishLoadedObjecthkbBehaviorGraphData_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de43c8;
    }
}
}   // namespace f4m_1419b3fa0

// @f4 0x1419b3fb0
// cleanupLoadedObjecthkbBehaviorGraphData   hkbbehaviorgraphdatareflection.cpp:85
namespace f4m_1419b3fc0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBehaviorGraphData_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_1419b3fc0

// @f4 0x1419b3fc0
// getVtablehkbBehaviorGraphData   hkbbehaviorgraphdatareflection.cpp:89
namespace f4m_1419b3fd0 {
extern unsigned char DAT_142de43c8[];

void* getVtablehkbBehaviorGraphData_f()
{
    return DAT_142de43c8;
}
}   // namespace f4m_1419b3fd0

// @f4 0x1419b3fd0
// hkArray<hkbVariableBounds,hkContainerHeapAllocator>::hkArray<hkbVariableBounds,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_1419b3fe0 {
// src: PC_PDB_2019 0x1419b3fe0  hkArrayBase<hkbVariableBounds>::hkArrayBase<hkbVariableBounds>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_1419b3fe0

// @f4 0x1419b3fe0
// hkArray<hkbEventInfo,hkContainerHeapAllocator>::hkArray<hkbEventInfo,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_1419b3ff0 {
// src: PC_PDB_2019 0x1419b3ff0  hkArray<hkbEventInfo,hkContainerHeapAllocator>::hkArray<hkbEventInfo,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArray_ctor_2
{
    hkArray_ctor_2();
};

hkArray_ctor_2::hkArray_ctor_2()
{
}
}   // namespace f4m_1419b3ff0

// @f4 0x1419b3ff0
// hkArrayBase<hkbVariableBounds>::hkArrayBase<hkbVariableBounds>   hkarray.h:291
namespace f4m_1419b4000 {
// src: PC_PDB_2019 0x1419b4000  hkRefPtr<hkbBehaviorGraphStringData>::hkRefPtr<hkbBehaviorGraphStringData>(hkFinishLoadedObjectFlag)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_1419b4000

// @f4 0x1419b4000
// hkArrayBase<hkbEventInfo>::hkArrayBase<hkbEventInfo>   hkarray.h:291
namespace f4m_1419b4010 {
// src: PC_PDB_2019 0x1419b4010  hkArrayBase<hkbEventInfo>::hkArrayBase<hkbEventInfo>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor_2
{
    hkArrayBase_ctor_2();
};

hkArrayBase_ctor_2::hkArrayBase_ctor_2()
{
}
}   // namespace f4m_1419b4010

// @f4 0x1419b4010
// hkRefPtr<hkbBehaviorGraphStringData>::hkRefPtr<hkbBehaviorGraphStringData>   hkrefptr.inl:15
namespace f4m_1419b4020 {
// src: PC_PDB_2019 0x1419b4020  
struct hkRefPtr_ctor
{
    hkRefPtr_ctor();
};

hkRefPtr_ctor::hkRefPtr_ctor()
{
}
}   // namespace f4m_1419b4020

// @f4 0x1419b4020
// hkbBehaviorGraphData::hkbBehaviorGraphData   hkbbehaviorgraphdata.h:102
namespace f4m_1419b4030 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de43c8[];

Object* hkbBehaviorGraphData_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142de43c8;
    return apArg1;
}
}   // namespace f4m_1419b4030

// @f4 0x1419b4030
// hkbBehaviorGraphData::operator new   hkbbehaviorgraphdata.h:30
namespace f4m_1419b4040 {
// src: PC_PDB_2019 0x1419b4040  static void* hkbBehaviorGraphData::operator new(unsigned __int64, void* p)
void* hkbBehaviorGraphData_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_1419b4040

// @f4 0x142ae4f20
// `dynamic initializer for 'hkbBehaviorGraphDataClass''   hkbbehaviorgraphdatareflection.cpp:69
namespace f4m_142ae4f30 {
extern unsigned char hkbBehaviorGraphData_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbBehaviorGraphDataClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorGraphDataClass()
{
    hkClass_ctor(hkbBehaviorGraphDataClass_f, "hkbBehaviorGraphData", hkReferencedObjectClass_f, 112, 0, 0, 0, 0, hkbBehaviorGraphData_Members, 7, 0, 0, 0, 3);
}
}   // namespace f4m_142ae4f30

// @f4 0x142ae4f90
// `dynamic initializer for 'hkbBehaviorGraphDataTypeInfo''   hkbbehaviorgraphdatareflection.cpp:111
namespace f4m_142ae4fa0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkbBehaviorGraphData_f();
extern unsigned char finishLoadedObjecthkbBehaviorGraphData_2[];
extern unsigned char cleanupLoadedObjecthkbBehaviorGraphData_2[];
extern const char* hkbBehaviorGraphDataTypeInfo_f;
extern const char* DAT_145b09148;
extern void* DAT_145b09150;
extern void* DAT_145b09158;
extern void* DAT_145b09160;
extern uint64_t DAT_145b09168;

void init_hkbBehaviorGraphDataTypeInfo()
{
    void* parent = getVtablehkbBehaviorGraphData_f();
    DAT_145b09168 = 0x70;
    hkbBehaviorGraphDataTypeInfo_f = "hkbBehaviorGraphData";
    DAT_145b09148 = "!hkbBehaviorGraphData";
    DAT_145b09150 = finishLoadedObjecthkbBehaviorGraphData_2;
    DAT_145b09158 = cleanupLoadedObjecthkbBehaviorGraphData_2;
    DAT_145b09160 = parent;
}
}   // namespace f4m_142ae4fa0
