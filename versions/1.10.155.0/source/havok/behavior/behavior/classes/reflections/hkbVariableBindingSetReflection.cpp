#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141a95d30
// finishLoadedObjecthkbVariableBindingSetBinding   hkbvariablebindingsetreflection.cpp:125
namespace f4m_141a95d40 {
void hkStringPtr_ctor(void* object);

void finishLoadedObjecthkbVariableBindingSetBinding_f(void* object)
{
    if (object != 0)
        hkStringPtr_ctor(object);
}
}   // namespace f4m_141a95d40

// @f4 0x141a95d50
// cleanupLoadedObjecthkbVariableBindingSetBinding   hkbvariablebindingsetreflection.cpp:131
namespace f4m_141a95d60 {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkbVariableBindingSetBinding_f(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace f4m_141a95d60

// @f4 0x141a95d60
// finishLoadedObjecthkbVariableBindingSet   hkbvariablebindingsetreflection.cpp:203
namespace f4m_141a95d70 {
extern uint8_t DAT_142de8a30;

void finishLoadedObjecthkbVariableBindingSet_f(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142de8a30;
    }
}
}   // namespace f4m_141a95d70

// @f4 0x141a95d80
// cleanupLoadedObjecthkbVariableBindingSet   hkbvariablebindingsetreflection.cpp:209
namespace f4m_141a95d90 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbVariableBindingSet_f(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141a95d90

// @f4 0x141a95d90
// getVtablehkbVariableBindingSet   hkbvariablebindingsetreflection.cpp:213
namespace f4m_141a95da0 {
extern unsigned char DAT_142de8a30[];

void* getVtablehkbVariableBindingSet_f()
{
    return DAT_142de8a30;
}
}   // namespace f4m_141a95da0

// @f4 0x141a95da0
// hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator>::hkArray<hkbVariableBindingSet::Binding,hkContainerHeapAllocator>   hkarray.h:327
namespace f4m_141a95db0 {
// src: PC_PDB_2019 0x141a95db0  hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char>::hkEnum<hkbVariableBindingSet::Binding::BindingType,signed char>()
struct hkArray_ctor
{
    hkArray_ctor();
};

hkArray_ctor::hkArray_ctor()
{
}
}   // namespace f4m_141a95db0

// @f4 0x141a95db0
// hkArrayBase<hkbVariableBindingSet::Binding>::hkArrayBase<hkbVariableBindingSet::Binding>   hkarray.h:291
namespace f4m_141a95dc0 {
// src: PC_PDB_2019 0x141a95dc0  hkArrayBase<hkbVariableBindingSet::Binding>::hkArrayBase<hkbVariableBindingSet::Binding>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_ctor
{
    hkArrayBase_ctor();
};

hkArrayBase_ctor::hkArrayBase_ctor()
{
}
}   // namespace f4m_141a95dc0

// @f4 0x141a95dc0
// hkEnum<enum hkbVariableBindingSet::Binding::BindingType,signed char>::hkEnum<enum hkbVariableBindingSet::Binding::BindingType,signed char>   hkbasetypes.h:749
namespace f4m_141a95dd0 {
// src: PC_PDB_2019 0x141a95dd0  hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>::hkFlags<hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>()
struct hkEnum_ctor
{
    hkEnum_ctor();
};

hkEnum_ctor::hkEnum_ctor()
{
}
}   // namespace f4m_141a95dd0

// @f4 0x141a95dd0
// hkEnum<enum hkClassMember::Type,unsigned char>::hkEnum<enum hkClassMember::Type,unsigned char>   hkbasetypes.h:749
namespace f4m_141a95de0 {
// src: PC_PDB_2019 0x141a95de0  hkEnum<hkClassMember::Type,unsigned char>::hkEnum<hkClassMember::Type,unsigned char>()
struct hkEnum_ctor_2
{
    hkEnum_ctor_2();
};

hkEnum_ctor_2::hkEnum_ctor_2()
{
}
}   // namespace f4m_141a95de0

// @f4 0x141a95de0
// hkFlags<enum hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>::hkFlags<enum hkbVariableBindingSet::Binding::InternalBindingFlags,signed char>   hkbasetypes.h:792
namespace f4m_141a95df0 {
// src: PC_PDB_2019 0x141a95df0  
struct hkFlags_ctor
{
    hkFlags_ctor();
};

hkFlags_ctor::hkFlags_ctor()
{
}
}   // namespace f4m_141a95df0

// @f4 0x141a95df0
// hkbVariableBindingSet::Binding::Binding   hkbvariablebindingset.h:138
namespace f4m_141a95e00 {
void hkStringPtr_ctor(void*);

void* hkbVariableBindingSet_Binding_ctor(void* apArg1)
{
    hkStringPtr_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141a95e00

// @f4 0x142ae9360
// `dynamic initializer for 'hkbVariableBindingSet::Binding::Members''   hkbvariablebindingsetreflection.cpp:75
namespace f4m_142ae9370 {
extern uint64_t hkbVariableBindingSetBindingBindingTypeEnum;
extern uint64_t DAT_14383fc88;

void init_Members()
{
    DAT_14383fc88 = hkbVariableBindingSetBindingBindingTypeEnum;
}
}   // namespace f4m_142ae9370

// @f4 0x142ae9370
// `dynamic initializer for 'hkbVariableBindingSetBindingClass''   hkbvariablebindingsetreflection.cpp:115
namespace f4m_142ae9380 {
extern unsigned char hkbVariableBindingSetBindingEnums[];
extern unsigned char hkbVariableBindingSetBinding_Default[];
extern unsigned char hkbVariableBindingSet_Binding_Members[];
extern unsigned char hkbVariableBindingSetBindingClass_f[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbVariableBindingSetBindingClass()
{
    hkClass_ctor(hkbVariableBindingSetBindingClass_f, "hkbVariableBindingSetBinding", 0, 40, 0, 0, hkbVariableBindingSetBindingEnums, 2, hkbVariableBindingSet_Binding_Members, 11, hkbVariableBindingSetBinding_Default, 0, 0, 1);
}
}   // namespace f4m_142ae9380

// @f4 0x142ae93f0
// `dynamic initializer for 'hkbVariableBindingSetClass''   hkbvariablebindingsetreflection.cpp:193
namespace f4m_142ae9400 {
extern unsigned char hkbVariableBindingSet_Default[];
extern unsigned char hkbVariableBindingSet_Members[];
extern unsigned char hkReferencedObjectClass_f[];
extern unsigned char hkbVariableBindingSetClass_f[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbVariableBindingSetClass()
{
    hkClass_ctor(hkbVariableBindingSetClass_f, "hkbVariableBindingSet", hkReferencedObjectClass_f, 40, 0, 0, 0, 0, hkbVariableBindingSet_Members, 4, hkbVariableBindingSet_Default, 0, 0, 2);
}
}   // namespace f4m_142ae9400

// @f4 0x142ae9460
// `dynamic initializer for 'hkbVariableBindingSetTypeInfo''   hkbvariablebindingsetreflection.cpp:235
namespace f4m_142ae9470 {
extern uint64_t DAT_145b0bcd8;
extern const char* hkbVariableBindingSetTypeInfo_f;
extern void* DAT_145b0bcd0;
extern const char* DAT_145b0bcb8;
extern void (*DAT_145b0bcc0)();
extern void (*DAT_145b0bcc8)();

void* getVtablehkbVariableBindingSet_f();
void finishLoadedObjecthkbVariableBindingSet_f();
void cleanupLoadedObjecthkbVariableBindingSet_f();

// Fills a global class descriptor record.
void init_hkbVariableBindingSetTypeInfo()
{
    void* parent = getVtablehkbVariableBindingSet_f();
    DAT_145b0bcd8 = 0x28;
    hkbVariableBindingSetTypeInfo_f = "hkbVariableBindingSet";
    DAT_145b0bcb8 = "!hkbVariableBindingSet";
    DAT_145b0bcc0 = finishLoadedObjecthkbVariableBindingSet_f;
    DAT_145b0bcc8 = cleanupLoadedObjecthkbVariableBindingSet_f;
    DAT_145b0bcd0 = parent;
}
}   // namespace f4m_142ae9470
