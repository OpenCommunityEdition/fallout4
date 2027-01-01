#include "f4_common.h"
#include "BSFixedString.h"
#include <new>
#include <stdint.h>
#include <windows.h>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141734f70
// BSRagdollUtils::GetNPRagdollInterface   bsragdollutils.cpp:86
namespace f4m_141734f80 {
extern uint8_t hkbnpSerializedRagdollInterfaceClass_sInstance;

struct QueryObject_141734f80
{
    virtual void unk00();
    virtual void unk08();
    virtual void* unk10();
};

QueryObject_141734f80* BSRagdollUtils_GetNPRagdollInterface(QueryObject_141734f80* object)
{
    if (object != 0)
    {
        if (object->unk10() == &hkbnpSerializedRagdollInterfaceClass_sInstance)
            return 0;
    }
    return object;
}
}   // namespace f4m_141734f80

// @f4 0x141734fc0
// <lambda_8ecb477d8725a578874f83be5429c01e>::operator()   bsragdollutils.cpp:66
namespace f4m_141734fd0 {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
extern "C" void BSCRC32_GenerateCRC(unsigned int* aResult, unsigned int aData, unsigned int aSeed);

// BSTScatterTableKernel<...>::SetAt  // src: PDB 1.10.155
extern "C" char BSTScatterTableKernel_SetAt(void* aTable, void* aEntries, unsigned int aHash,
                              const short* aOldBone, const short* aNewBone,
                              const void* aFunctor);

// BSTScatterTableBase<...>::Rehash  // src: PDB 1.10.155
extern "C" void BSTScatterTableBase_Rehash(void* aTable);

struct ScatterTable  // src: PDB 1.10.155
{
    char reserved[0x20];
    void* pEntries;
};

struct RagdollSkeletonRemapData  // src: PDB 1.10.155
{
    char reserved[0x18];
    ScatterTable table;
};

struct NoOpPreviousValueFunctor  // src: PDB 1.10.155
{
};

// <lambda_8ecb477d8725a578874f83be5429c01e>::operator()  // src: PC_PDB_2019 0x141734fd0
int lambda_8ecb477d_op_call(RagdollSkeletonRemapData** aOwner, unsigned short aNewBoneIdx, short a3)
{
    ScatterTable* table = (ScatterTable*)((char*)*aOwner + 0x18);
    unsigned int crc;
    BSCRC32_GenerateCRC(&crc, aNewBoneIdx, 0);
    unsigned int hash = crc;
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt(table, table->pEntries, hash,
                          (const short*)&aNewBoneIdx, (const short*)&a3, &functor))
        BSTScatterTableBase_Rehash(table);
    return 1;
}
}   // namespace f4m_141734fd0

// @f4 0x141735070
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<short,short,BSTScatterT   bstscattertable.h:1505
namespace f4m_141735080 {
extern "C" uint32_t lambda_8ecb477d_op_call(void* visitor, uint16_t k0, uint16_t k1);
struct _141735080_Entry {
    uint16_t k0;
    uint16_t k1;
    uint32_t pad04;
    _141735080_Entry* next;
};

struct _141735080_Iter {
    _141735080_Entry* cur;
    _141735080_Entry* end;

    _141735080_Iter(_141735080_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _141735080_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _141735080_Entry* entries;

    _141735080_Iter Begin() const {
        return _141735080_Iter(entries, cap);
    }

    _141735080_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141735080
void _141735080_TraverseEntries(_141735080_Table* table, void* visitor) {
    _141735080_Iter it = table->Begin();
    _141735080_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_8ecb477d_op_call(visitor, it.cur->k0, it.cur->k1);
        it.Advance();
    }
}
}   // namespace f4m_141735080

// @f4 0x141735730
// hkbnpRagdollSkeletonRemapData::~hkbnpRagdollSkeletonRemapData
namespace f4m_141735740 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
void BSTScatterTableBase_dtor(void*);

void* hkbnpRagdollSkeletonRemapData_dtor(Object* apArg1)
{
    BSTScatterTableBase_dtor(&apArg1->m18);
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141735740

// @f4 0x1417358c0
// hkbnpRagdollSkeletonRemapData::`scalar deleting destructor'
namespace f4m_1417358d0 {
struct Object_1417358d0;
struct Object2_1417358d0;
struct Object3_1417358d0;

struct Object_1417358d0
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0xc];
    unsigned char m18; // +0x18
};

struct Object2_1417358d0
{
    uint8_t pad0[0x58];
    Object3_1417358d0* m58; // +0x58
};

struct Object3_1417358d0
{
    virtual void unk0();
    virtual void unk8();
    virtual void* unk10(void*, int);
};

extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142c4a7c0[];
void* BSTScatterTableBase_dtor(void*, int);

void* hkbnpRagdollSkeletonRemapData_scalar_deleting_destructor(Object_1417358d0* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor(&apArg1->m18, apArg2);
    apArg1->m0 = DAT_142c4a7c0;
    int value5 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value2 = 0x40;
        if (apArg1->ma != 0xffff)
        {
            value2 = apArg1->ma;
        }
        Object2_1417358d0* result2 = (Object2_1417358d0*)((Object2_1417358d0*)TlsGetValue(hkMemoryRouter_s_memoryRouter));
        result2->m58->unk10(apArg1, value2);
        value5 = value2;
    }
    return apArg1;
}
}   // namespace f4m_1417358d0

// @f4 0x142ae13c0
// `dynamic initializer for 'hkbnpRagdollScaledSkeletonClass::sInstance''   bsragdollutils.cpp:21
namespace f4m_142ae13d0 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbnpRagdollScaledSkeletonClass_sInstance;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpRagdollScaledSkeletonClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpRagdollScaledSkeletonClass()
{
    hkClass_ctor(&hkbnpRagdollScaledSkeletonClass_sInstance, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae13d0

// @f4 0x142ae1420
// `dynamic initializer for 'hkbnpRagdollSkeletonRemapDataClass::sInstance''   bsragdollutils.cpp:22
namespace f4m_142ae1430 {
struct HKClass;
struct HKClassEnum;
struct HKClassMember;

// Fills in a class description in place.
// src: reasoned name (twin of 0x142b01ea0 RegisterHkClass_hkcdPlanarGeometryPrimitivesPlane)
extern void hkClass_ctor(HKClass* self, const char* name, const HKClass* parent, int objectSize,
                          const HKClass** interfaces, int numInterfaces,
                          const HKClassEnum* enums, int numEnums,
                          const HKClassMember* members, int numMembers,
                          const void* defaults, const HKClass* attributes,
                          int flags, int version);

// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
extern HKClass hkbnpRagdollSkeletonRemapDataClass_sInstance;

// Registers the ragdoll skeleton remap class description with the class registry.
// src: STRING "hkbnpRagdollSkeletonRemapDataClass"
void RegisterHkClass_hkbnpRagdollSkeletonRemapDataClass()
{
    hkClass_ctor(&hkbnpRagdollSkeletonRemapDataClass_sInstance, "hkbnpRagdollSkeletonRemapDataClass", 0, 0,
                  0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1430

// @f4 0x142ae1480
// `dynamic initializer for 'hkbnpSerializedRagdollInterfaceClass::sInstance''   bsragdollutils.cpp:23
namespace f4m_142ae1490 {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbnpSerializedRagdollInterfaceClass_sInstance;

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbnpSerializedRagdollInterfaceClass"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbnpSerializedRagdollInterfaceClass()
{
    hkClass_ctor(&hkbnpSerializedRagdollInterfaceClass_sInstance, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace f4m_142ae1490
