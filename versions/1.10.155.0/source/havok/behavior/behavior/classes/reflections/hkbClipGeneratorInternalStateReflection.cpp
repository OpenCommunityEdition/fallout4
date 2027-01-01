#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0c40
// finishLoadedObjecthkbClipGeneratorInternalState   hkbclipgeneratorinternalstatereflection.cpp:77
namespace f4m_141de0c50 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142de4220;

void finishLoadedObjecthkbClipGeneratorInternalState_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de4220;
    }
}
}   // namespace f4m_141de0c50

// @f4 0x141de0c60
// cleanupLoadedObjecthkbClipGeneratorInternalState   hkbclipgeneratorinternalstatereflection.cpp:83
namespace f4m_141de0c70 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbClipGeneratorInternalState_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141de0c70

// @f4 0x141de0c70
// getVtablehkbClipGeneratorInternalState   hkbclipgeneratorinternalstatereflection.cpp:87
namespace f4m_141de0c80 {
extern unsigned char DAT_142de4220[];

void* getVtablehkbClipGeneratorInternalState_f()
{
    return DAT_142de4220;
}
}   // namespace f4m_141de0c80

// @f4 0x141de0c80
// hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>::hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141de0c90 {
// src: PC_PDB_2019 0x141de0c90  
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141de0c90

// @f4 0x141de0c90
// hkArrayBase<hkbClipGenerator::Echo>::hkArrayBase<hkbClipGenerator::Echo>   hkarray.h:291
namespace f4m_141de0ca0 {
// src: PC_PDB_2019 0x141de0ca0  hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>::hkArray<hkbClipGenerator::Echo,hkContainerHeapAllocator>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141de0ca0

// @f4 0x141de0ca0
// hkbClipGeneratorInternalState::hkbClipGeneratorInternalState   hkbclipgeneratorinternalstate.h:30
namespace f4m_141de0cb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char DAT_142de4220[];

Object* hkbClipGeneratorInternalState_ctor(Object* apArg1)
{
    apArg1->m0 = DAT_142de4220;
    return apArg1;
}
}   // namespace f4m_141de0cb0

// @f4 0x141de0cb0
// hkbClipGeneratorInternalState::operator new   hkbclipgeneratorinternalstate.h:24
namespace f4m_141de0cc0 {
// src: PC_PDB_2019 0x141de0cc0  static void* hkbClipGeneratorInternalState::operator new(unsigned __int64, void* p)
void* hkbClipGeneratorInternalState_op_new(unsigned __int64 size, void* p)
{
    return p;
}
}   // namespace f4m_141de0cc0

// @f4 0x142afa500
// `dynamic initializer for 'hkbClipGeneratorInternalStateClass''   hkbclipgeneratorinternalstatereflection.cpp:67
namespace f4m_142afa510 {
extern unsigned char hkbClipGeneratorInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbClipGeneratorInternalStateClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbClipGeneratorInternalStateClass()
{
    hkClass_ctor(hkbClipGeneratorInternalStateClass_f, "hkbClipGeneratorInternalState", hkReferencedObjectClass_f, 112, 0, 0, 0, 0, hkbClipGeneratorInternalStateClass_Members, 9, 0, 0, 0, 0);
}
}   // namespace f4m_142afa510

// @f4 0x142afa570
// `dynamic initializer for 'hkbClipGeneratorInternalStateTypeInfo''   hkbclipgeneratorinternalstatereflection.cpp:109
namespace f4m_142afa580 {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkbClipGeneratorInternalStateTypeInfo_f;
const void* getVtablehkbClipGeneratorInternalState_f();
void finishLoadedObjecthkbClipGeneratorInternalState_2(void* object, int finishing);
void cleanupLoadedObjecthkbClipGeneratorInternalState_2(void* object);

// src: string ("hkbClipGeneratorInternalState" type info registration)
void InitTypeInfo_hkbClipGeneratorInternalState()
{
    const void* vtable = getVtablehkbClipGeneratorInternalState_f();
    hkbClipGeneratorInternalStateTypeInfo_f.typeName = "hkbClipGeneratorInternalState";
    hkbClipGeneratorInternalStateTypeInfo_f.scopedName = "!hkbClipGeneratorInternalState";
    hkbClipGeneratorInternalStateTypeInfo_f.finishLoadedObject = finishLoadedObjecthkbClipGeneratorInternalState_2;
    hkbClipGeneratorInternalStateTypeInfo_f.cleanupLoadedObject = cleanupLoadedObjecthkbClipGeneratorInternalState_2;
    hkbClipGeneratorInternalStateTypeInfo_f.vtable = vtable;
    hkbClipGeneratorInternalStateTypeInfo_f.size = 0x70;
}
}   // namespace f4m_142afa580
