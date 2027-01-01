#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de04c0
// finishLoadedObjecthkbBlenderGeneratorInternalState   hkbblendergeneratorinternalstatereflection.cpp:76
namespace f4m_141de04d0 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de8e20;

void finishLoadedObjecthkbBlenderGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de8e20;
    }
}
}   // namespace f4m_141de04d0

// @f4 0x141de04e0
// cleanupLoadedObjecthkbBlenderGeneratorInternalState   hkbblendergeneratorinternalstatereflection.cpp:82
namespace f4m_141de04f0 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbBlenderGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de04f0

// @f4 0x141de04f0
// getVtablehkbBlenderGeneratorInternalState   hkbblendergeneratorinternalstatereflection.cpp:86
namespace f4m_141de0500 {
extern unsigned char DAT_142de8e20[];

void* getVtablehkbBlenderGeneratorInternalState_f()
{
    return DAT_142de8e20;
}
}   // namespace f4m_141de0500

// @f4 0x141de0500
// hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>::hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de0510 {
// src: PC_PDB_2019 0x141de0510  
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141de0510

// @f4 0x141de0510
// hkArrayBase<hkbBlenderGenerator::ChildInternalState>::hkArrayBase<hkbBlenderGenerator::ChildInternalState>   hkarray.h:291
namespace f4m_141de0520 {
// src: PC_PDB_2019 0x141de0520  hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>::hkArray<hkbBlenderGenerator::ChildInternalState,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141de0520

// @f4 0x141de0520
// hkbBlenderGeneratorInternalState::hkbBlenderGeneratorInternalState   hkbblendergeneratorinternalstate.h:31
namespace f4m_141de0530 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de8e20[];

Object* hkbBlenderGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142de8e20;
    return apArg1;
}
}   // namespace f4m_141de0530

// @f4 0x141de0530
// hkbBlenderGeneratorInternalState::operator new   hkbblendergeneratorinternalstate.h:24
namespace f4m_141de0540 {
// src: PC_PDB_2019 0x141de0540  static void* hkbBlenderGeneratorInternalState::operator new(unsigned __int64, void* p)
void* hkbBlenderGeneratorInternalState_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0540

// @f4 0x142af9d80
// `dynamic initializer for 'hkbBlenderGeneratorInternalStateClass''   hkbblendergeneratorinternalstatereflection.cpp:66
namespace f4m_142af9d90 {
extern unsigned char hkbBlenderGeneratorInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbBlenderGeneratorInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbBlenderGeneratorInternalStateClass()
{
    hkClass_ctor(hkbBlenderGeneratorInternalStateClass_f, "hkbBlenderGeneratorInternalState", hkReferencedObjectClass_f, 64, 0, 0, 0, 0, hkbBlenderGeneratorInternalStateClass_Members, 8, 0, 0, 0, 0);
}
}   // namespace f4m_142af9d90

// @f4 0x142af9df0
// `dynamic initializer for 'hkbBlenderGeneratorInternalStateTypeInfo''   hkbblendergeneratorinternalstatereflection.cpp:108
namespace f4m_142af9e00 {
extern const char* hkbBlenderGeneratorInternalStateTypeInfo_f;
extern const char* DAT_146565cb8;
extern void* DAT_146565cc0;
extern void* DAT_146565cc8;
extern void* DAT_146565cd0;
extern unsigned __int64 DAT_146565cd8;
void* getVtablehkbBlenderGeneratorInternalState_f();
void finishLoadedObjecthkbBlenderGeneratorInternalState_f(void* apObject);
void cleanupLoadedObjecthkbBlenderGeneratorInternalState_f(void* apObject);

void init_hkbBlenderGeneratorInternalStateTypeInfo()
{
	void* pType = getVtablehkbBlenderGeneratorInternalState_f();
	hkbBlenderGeneratorInternalStateTypeInfo_f = "hkbBlenderGeneratorInternalState";
	DAT_146565cb8 = "!hkbBlenderGeneratorInternalState";
	DAT_146565cc0 = finishLoadedObjecthkbBlenderGeneratorInternalState_f;
	DAT_146565cc8 = cleanupLoadedObjecthkbBlenderGeneratorInternalState_f;
	DAT_146565cd0 = pType;
	DAT_146565cd8 = 0x40;
}
}   // namespace f4m_142af9e00
