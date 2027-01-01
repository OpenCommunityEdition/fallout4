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

// @f4 0x141734a50
// hkbnpSerializedRagdollInterfaceClass::hkbnpSerializedRagdollInterfaceClass   bsragdollutils.cpp:26
namespace f4m_141734a60 {
void hkClass_ctor(void*, const char*, int, int, __int64, int, __int64, int, __int64, int, __int64, __int64, int, int);

void* hkbnpSerializedRagdollInterfaceClass_ctor(void* apArg1)
{
    hkClass_ctor(apArg1, "hkbnpSerializedRagdollInterfaceClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return apArg1;
}
}   // namespace f4m_141734a60

// @f4 0x141734ab0
// hkbnpSerializedRagdollInterface::getClassType   bsragdollutils.cpp:30
namespace f4m_141734ac0 {
extern unsigned char hkbnpSerializedRagdollInterfaceClass_sInstance[];

void* hkbnpSerializedRagdollInterface_getClassType()
{
    return hkbnpSerializedRagdollInterfaceClass_sInstance;
}
}   // namespace f4m_141734ac0

// @f4 0x141734ac0
// hkbnpSerializedRagdollInterface::hkbnpSerializedRagdollInterface   bsragdollutils.cpp:33
namespace f4m_141734ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142dc2a08[];

Object* hkbnpSerializedRagdollInterface_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = apArg2;
    apArg1->m0 = DAT_142dc2a08;
    return apArg1;
}
}   // namespace f4m_141734ad0

// @f4 0x141734ae0
// hkbnpSerializedRagdollInterface::isInWorld   bsragdollutils.cpp:36
namespace f4m_141734af0 {
// A predicate with no reason to refuse.
// src: PC_PDB_2019 0x141734af0
extern "C" bool hkbnpSerializedRagdollInterface_isInWorld()
{
    return false;
}
}   // namespace f4m_141734af0

// @f4 0x141734af0
// hkbnpSerializedRagdollInterface::clone   bsragdollutils.cpp:37
namespace f4m_141734b00 {
// src: PC_PDB_2019 (hkbRagdollInterface), 16 bytes
class hkbRagdollInterface {
public:
    uint8_t m_data[16];
};

// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual hkbRagdollInterface* clone() const;
};

// A serialized interface has no live ragdoll to copy.
// src: PC_PDB_2019 0x141734b00
hkbRagdollInterface* hkbnpSerializedRagdollInterface::clone() const
{
    return NULL;
}
}   // namespace f4m_141734b00

// @f4 0x141734b00
// hkbnpSerializedRagdollInterface::scaleBy   bsragdollutils.cpp:38
namespace f4m_141734b10 {
// src: PC_PDB_2019 0x141734b10
extern "C" void hkbnpSerializedRagdollInterface_scaleBy()
{
}
}   // namespace f4m_141734b10

// @f4 0x141734b10
// hkbnpSerializedRagdollInterface::getRigidBodyOfBone   bsragdollutils.cpp:39
namespace f4m_141734b20 {
int hkbnpSerializedRagdollInterface_getRigidBodyOfBone()
{
    return 0;
}
}   // namespace f4m_141734b20

// @f4 0x141734b20
// hkbnpSerializedRagdollInterface::getConstraintOfBone   bsragdollutils.cpp:40
namespace f4m_141734b30 {
// Returns a null result for this interface slot.
int hkbnpSerializedRagdollInterface_getConstraintOfBone()
{
    return 0;
}
}   // namespace f4m_141734b30

// @f4 0x141734b30
// hkbnpSerializedRagdollInterface::updateConstraints   bsragdollutils.cpp:41
namespace f4m_141734b40 {
// src: PC_PDB_2019 0x141734b40
class hkbBaseObject {
public:
    virtual void hkbnpSerializedRagdollInterface_updateConstraints();
};

void hkbBaseObject::hkbnpSerializedRagdollInterface_updateConstraints() {}
}   // namespace f4m_141734b40

// @f4 0x141734c60
// hkbnpSerializedRagdollInterface::setSkeleton   bsragdollutils.cpp:43
namespace f4m_141734c70 {
class hkQsTransformf;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void setPoseWorldSpace(hkQsTransformf const* pose);
};

// src: PC_PDB_2019 0x141734c70
void hkbnpSerializedRagdollInterface::setPoseWorldSpace(hkQsTransformf const* pose)
{
}
}   // namespace f4m_141734c70

// @f4 0x141734c70
// hkbnpSerializedRagdollInterface::getPoseWorldSpace   bsragdollutils.cpp:44
namespace f4m_141734c80 {
class hkQsTransformf;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void getPoseWorldSpace(hkQsTransformf* pose) const;
};

// src: PC_PDB_2019 0x141734c80
void hkbnpSerializedRagdollInterface::getPoseWorldSpace(hkQsTransformf* pose) const
{
}
}   // namespace f4m_141734c80

// @f4 0x141734c80
// hkbnpSerializedRagdollInterface::setPoseWorldSpace   bsragdollutils.cpp:45
namespace f4m_141734c90 {
class hkbnpSerializedRagdollInterface
{
public:
    virtual void removeFromWorld() const;
};

// src: PC_PDB_2019 0x141734c90
void hkbnpSerializedRagdollInterface::removeFromWorld() const
{
}
}   // namespace f4m_141734c90

// @f4 0x141734c90
// hkbnpSerializedRagdollInterface::addToWorld   bsragdollutils.cpp:46
namespace f4m_141734ca0 {
class hkbPhysicsInterface;

class hkbnpSerializedRagdollInterface
{
public:
    virtual void addToWorld(hkbPhysicsInterface* physics) const;
};

// src: PC_PDB_2019 0x141734ca0
void hkbnpSerializedRagdollInterface::addToWorld(hkbPhysicsInterface* physics) const
{
}
}   // namespace f4m_141734ca0

// @f4 0x141734ca0
// hkbnpSerializedRagdollInterface::removeFromWorld   bsragdollutils.cpp:47
namespace f4m_141734cb0 {
class hkBaseObject
{
public:
    virtual void __vtable_slot_15__();
};

// src: PC_PDB_2019 0x141734cb0
void hkBaseObject::__vtable_slot_15__()
{
}
}   // namespace f4m_141734cb0

// @f4 0x141734cb0
// hkbnpSerializedRagdollInterface::setRigidBodyDisabled   bsragdollutils.cpp:48
namespace f4m_141734cc0 {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    unsigned int m_memSizeAndRefCount;
};

class hkbRagdollInterface {
public:
    virtual ~hkbRagdollInterface();
};

class hkbnpSerializedRagdollInterface : public hkbRagdollInterface {
public:
    // src: PC_PDB_2019 0x141734cc0
    virtual void setRigidBodyDisabled(hkReferencedObject* object, bool disabled);
    void* pRagdollData;
};

void hkbnpSerializedRagdollInterface::setRigidBodyDisabled(hkReferencedObject*, bool)
{
}
}   // namespace f4m_141734cc0

// @f4 0x141734cc0
// hkbnpSerializedRagdollInterface::isRigidBodyDisabled   bsragdollutils.cpp:49
namespace f4m_141734cd0 {
// src: PC_PDB_2019 0x141734cd0
extern "C" bool hkbnpSerializedRagdollInterface_isRigidBodyDisabled()
{
    return false;
}
}   // namespace f4m_141734cd0

// @f4 0x141734cd0
// hkbnpSerializedRagdollInterface::addRagdollToWorld   bsragdollutils.cpp:50
namespace f4m_141734ce0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkbnpSerializedRagdollInterface_addRagdollToWorld(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141734ce0

// @f4 0x141734ce0
// hkbnpSerializedRagdollInterface::setDisabledRigidBodiesSize   bsragdollutils.cpp:51
namespace f4m_141734cf0 {
// src: PC_PDB_2019 0x141734cf0
extern "C" void hkbnpSerializedRagdollInterface_setDisabledRigidBodiesSize()
{
}
}   // namespace f4m_141734cf0

// @f4 0x141734cf0
// hkbnpSerializedRagdollInterface::isAnyRigidBodyDisabled   bsragdollutils.cpp:52
namespace f4m_141734d00 {
// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual bool isAnyRigidBodyDisabled() const;
};

// A serialized interface has no live rigid bodies.
// src: PC_PDB_2019 0x141734d00
bool hkbnpSerializedRagdollInterface::isAnyRigidBodyDisabled() const
{
    return false;
}
}   // namespace f4m_141734d00

// @f4 0x141734d00
// hkbnpSerializedRagdollInterface::isBoneDisabled   bsragdollutils.cpp:53
namespace f4m_141734d10 {
// A predicate that has no reason to answer true.
// src: PC_PDB_2019 0x141734d10
extern "C" bool hkbnpSerializedRagdollInterface_isBoneDisabled()
{
    return false;
}
}   // namespace f4m_141734d10

// @f4 0x141734d10
// hkbnpSerializedRagdollInterface::getDisabledRigidBodySize   bsragdollutils.cpp:54
namespace f4m_141734d20 {
// src: PC_PDB_2019 (hkbnpSerializedRagdollInterface), 24 bytes
class hkbnpSerializedRagdollInterface {
public:
    virtual int getDisabledRigidBodySize() const;
};

// A serialized interface has no live rigid bodies, so none are disabled.
// src: PC_PDB_2019 0x141734d20
int hkbnpSerializedRagdollInterface::getDisabledRigidBodySize() const
{
    return 0;
}
}   // namespace f4m_141734d20

// @f4 0x141734d20
// hkbnpRagdollSkeletonRemapDataClass::hkbnpRagdollSkeletonRemapDataClass   bsragdollutils.cpp:57
namespace f4m_141734d30 {
// hkClass::hkClass(name, parent, objectSize, interfaces, numInterfaces,
//                  enums, numEnums, members, numMembers, defaults,
//                  attributes, flags, version)
void* hkClass_ctor(void* self, const char* className, const void* parentClass,
                    int objectSizeInBytes, const void** implementedInterfaces,
                    int numImplementedInterfaces, const void* declaredEnums,
                    int numDeclaredEnums, const void* declaredMembers,
                    int numDeclaredMembers, const void* defaults,
                    const void* attributes, unsigned int flags,
                    unsigned int describedVersion);

// addr: 0x141734d30
// src: STRING hkbnpRagdollSkeletonRemapDataClass (class reflection constructor)
void* hkbnpRagdollSkeletonRemapDataClass_ctor(void* self)
{
    hkClass_ctor(self, "hkbnpRagdollSkeletonRemapDataClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return self;
}
}   // namespace f4m_141734d30

// @f4 0x141734ed0
// hkbnpRagdollSkeletonRemapData::getClassType   bsragdollutils.cpp:61
namespace f4m_141734ee0 {
extern unsigned char hkbnpRagdollSkeletonRemapDataClass_sInstance[];

void* hkbnpRagdollSkeletonRemapData_getClassType()
{
    return hkbnpRagdollSkeletonRemapDataClass_sInstance;
}
}   // namespace f4m_141734ee0

// @f4 0x141734ee0
// hkbnpRagdollScaledSkeletonClass::hkbnpRagdollScaledSkeletonClass   bsragdollutils.cpp:74
namespace f4m_141734ef0 {
// hkClass::hkClass(name, parent, objectSize, interfaces, numInterfaces,
//                  enums, numEnums, members, numMembers, defaults,
//                  attributes, flags, version)
void* hkClass_ctor(void* self, const char* className, const void* parentClass,
                    int objectSizeInBytes, const void** implementedInterfaces,
                    int numImplementedInterfaces, const void* declaredEnums,
                    int numDeclaredEnums, const void* declaredMembers,
                    int numDeclaredMembers, const void* defaults,
                    const void* attributes, unsigned int flags,
                    unsigned int describedVersion);

// addr: 0x141734ef0
// src: STRING hkbnpRagdollScaledSkeletonClass (class reflection constructor)
void* hkbnpRagdollScaledSkeletonClass_ctor(void* self)
{
    hkClass_ctor(self, "hkbnpRagdollScaledSkeletonClass", 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    return self;
}
}   // namespace f4m_141734ef0

// @f4 0x141734f40
// hkbnpRagdollScaledSkeleton::hkbnpRagdollScaledSkeleton   bsragdollutils.cpp:81
namespace f4m_141734f50 {
// src: PC_PDB_2019 0x141734f50 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkReferencedObject
{
public:
    hkReferencedObject() : unk08((uint32_t)0xffff0001) {}
    virtual ~hkReferencedObject();

    uint32_t unk08;   // 08
    uint8_t pad0C[0x4];
};

class hkbnpRagdollScaledSkeleton : public hkReferencedObject
{
public:
    hkbnpRagdollScaledSkeleton(float);

    float fScale;   // 10
};

hkbnpRagdollScaledSkeleton::hkbnpRagdollScaledSkeleton(float afScale)
    : fScale(afScale)
{
}
}   // namespace f4m_141734f50

// @f4 0x141734f60
// hkbnpRagdollScaledSkeleton::getClassType   bsragdollutils.cpp:78
namespace f4m_141734f70 {
extern unsigned char hkbnpRagdollScaledSkeletonClass_sInstance[];

void* hkbnpRagdollScaledSkeleton_getClassType()
{
    return hkbnpRagdollScaledSkeletonClass_sInstance;
}
}   // namespace f4m_141734f70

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

// @f4 0x141735110
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTa   bstscattertable.h:962
namespace f4m_141735120 {
// src: PC_PDB_2019 0x141735120
// BSTScatterTableBase<...>::KillTable<void __cdecl(short const&, short const&)>

extern "C" {
    void MemoryManager_Deallocate(void* manager, void* block, bool release);
    void MemoryManager_UpdateInitState(char* cbuffer, unsigned int* fence);
    extern unsigned int DAT_1438cce00;
    extern char DAT_1438cc980[];
}

typedef struct
{
    short key;             // +0
    short value;           // +2
    unsigned char pad[4];  // +4 .. +7
    void* next;            // +8
} Entry;

typedef struct
{
    unsigned char pad0[4];    // +0
    unsigned int count;       // +4
    unsigned int field8;      // +8
    unsigned int fieldC;      // +c
    unsigned char pad1[0x10]; // +0x10 .. +0x1f
    Entry* pTable;            // +0x20
    unsigned char pad2[8];    // +0x28 .. +0x2f
} Table;

typedef void (__cdecl *Functor)(short const&, short const&);

void BSTScatterTableBase_KillTable(Table* self, Functor aFunctor, bool abFreeMemory)
{
    Entry* entries = self->pTable;
    unsigned int z = 0;
    Functor f = aFunctor;
    Table* s = self;
    if (entries)
    {
        unsigned int remaining = s->count;
        if (remaining)
        {
            do
            {
                --remaining;
                if (entries->next != (void*)z)
                {
                    f(entries->key, entries->value);
                    entries->next = (void*)z;
                }
                ++entries;
            } while (remaining);
        }
        if (abFreeMemory)
        {
            Entry* tbl = s->pTable;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(DAT_1438cc980, tbl, false);
            s->count = z;
            s->pTable = (Entry*)z;
        }
    }
    else
    {
        s->count = z;
    }
    unsigned int c = s->count;
    s->field8 = c;
    s->fieldC = c;
}
}   // namespace f4m_141735120

// @f4 0x141735360
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTa   bstscattertable.h:1058
namespace f4m_141735370 {
struct Object_141735370
{
    uint8_t unk00[0x20];   
    void* unk20;           
};

void BSCRC32_GenerateCRC(uint32_t* result, uint16_t key, int flags);
bool BSTScatterTableKernel_SetAt(Object_141735370* object, void* field, uint32_t value, uint16_t* key, void* third, void* fourth);
void BSTScatterTableBase_Rehash(Object_141735370* object);

void BSTScatterTableBase_SetAtImpl(Object_141735370* object, uint16_t* key, void* third, void* fourth)
{
    uint32_t computed;
    BSCRC32_GenerateCRC(&computed, *key, 0);
    uint32_t value = computed;
    while (!BSTScatterTableKernel_SetAt(object, object->unk20, value, key, third, fourth))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_141735370

// @f4 0x1417353f0
// BSTDefaultScatterTable<short,short>::BSTDefaultScatterTable<short,short>   bstscattertable.h:1679
namespace f4m_141735400 {
void BSTScatterTableBase_ctor(void*);

void* BSTDefaultScatterTable_ctor(void* apArg1)
{
    BSTScatterTableBase_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141735400

// @f4 0x141735410
// BSTHashMap<short,short,BSTDefaultScatterTable>::BSTHashMap<short,short,BSTDefaultScatterTable>   bsthashmap.h:455
namespace f4m_141735420 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ctor(void*);

void* BSTHashMap_ctor(Object* apArg1)
{
    BSTScatterTableBase_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141735420

// @f4 0x141735430
// BSTHashMapBase<BSTHashMapTraits<short,short,BSTDefaultScatterTable<short,short> > >::BSTHashMapBase<BSTHashMapTraits<short,short,BSTDefaultScatterTable<short,short> > >   bsthashmap.h:153
namespace f4m_141735440 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_ctor(void*);

void* BSTHashMapBase_ctor(Object* apArg1)
{
    BSTScatterTableBase_ctor(&apArg1->m8);
    return apArg1;
}
}   // namespace f4m_141735440

// @f4 0x141735450
// BSTScatterTable<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator,8>::BSTScatterTable<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTabl   bstscattertable.h:1593
namespace f4m_141735460 {
void BSTScatterTableBase_ctor(void*);

void* BSTScatterTable_ctor(void* apArg1)
{
    BSTScatterTableBase_ctor(apArg1);
    return apArg1;
}
}   // namespace f4m_141735460

// @f4 0x141735470
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTa   bstscattertable.h:1012
namespace f4m_141735480 {
struct HashEntry_141735480
{
    uint64_t key;
    HashEntry_141735480* next;
};

struct HashTable_141735480
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry_141735480* chainEnd;
    uint64_t field_18;
    HashEntry_141735480* entries;
};

extern char DAT_14382f48c;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable_141735480* BSTScatterTableBase_ctor(HashTable_141735480* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry_141735480*>(&DAT_14382f48c);
    HashEntry_141735480* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry_141735480*>(MemoryManager_Allocate(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry_141735480* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}




}   // namespace f4m_141735480

// @f4 0x141735620
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTa   bstscattertable.h:1024
namespace f4m_141735630 {
extern "C" {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
}

struct Object
{
    uint8_t pad0[0x4];
    uint32_t m4;
    uint8_t pad8[0x4];
    uint32_t mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    void* m8;
};

void BSTScatterTableBase_dtor(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        uint32_t count = apArg1->m4;
        Object2* cur = (Object2*)value;

        while (count--)
        {
            if (cur->m8 != 0)
            {
                BSTScatterTableKernel_NoOpFunctor(cur, (uint8_t*)cur + 2);
                cur->m8 = 0;
            }
            cur = (Object2*)((uint8_t*)cur + 0x10);
        }

        void* value6 = apArg1->m20;
        if (DAT_1438cce00 != 2)
        {
            void* value5 = apArg1->m20;
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            value6 = value5;
        }
        MemoryManager_Deallocate(DAT_1438cc980, value6, 0);

        *(void**)((uint8_t*)apArg1 + 4) = 0;
        apArg1->m20 = 0;
        apArg1->mc = 0;
        return;
    }

    *(void**)((uint8_t*)apArg1 + 4) = 0;
    apArg1->mc = 0;
}
}   // namespace f4m_141735630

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

// @f4 0x141735770
// hkbRagdollInterface::operator delete   hkbragdollinterface.h:27
namespace f4m_141735780 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbRagdollInterface_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141735780

// @f4 0x141735800
// hkbRagdollInterface::`scalar deleting destructor'
namespace f4m_141735810 {
// src: PC_PDB_2019 0x141735810
// Deleting destructor of a Havok referenced object: the destructor only walks the base
// classes (writing the base-most vtable), and the delete flag returns the block to the
// heap allocator of the thread's memory router.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);     // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

// The Havok object root; its destructor is the last one to run and so the vtable the
// object is left with.
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// The size the object was allocated with rides in the header word right under the
// reference count; 0xFFFF means "not recorded".
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_pad08;      // +0x08
    unsigned short m_memSize;    // +0x0a
};

class hkbRagdollInterface : public hkReferencedObject
{
};

void* hkbRagdollInterface_scalar_deleting_destructor(hkbRagdollInterface* self, unsigned int flags)
{
    self->hkReferencedObject::~hkReferencedObject();
    if (flags & 1)
    {
        unsigned int numBytes = sizeof(hkbRagdollInterface);
        unsigned short recorded = self->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(self, numBytes);
    }
    return self;
}
}   // namespace f4m_141735810

// @f4 0x141735860
// hkbnpRagdollScaledSkeleton::`scalar deleting destructor'
namespace f4m_141735870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141735870(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141735870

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

// @f4 0x141735930
// hkbnpSerializedRagdollInterface::`scalar deleting destructor'
namespace f4m_141735940 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141735940(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141735940

// @f4 0x141735990
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_1417359a0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate(uint64_t argument1,uint32_t argument2)
{
  if (DAT_1438cce00 != 2) {
    MemoryManager_UpdateInitState((uint64_t)(DAT_1438cc980), (uint64_t)(&DAT_1438cce00));
  }
  MemoryManager_Allocate((uint64_t)(DAT_1438cc980), (uint64_t)((uint64_t)argument2 << 4), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace f4m_1417359a0

// @f4 0x141735a40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_141735a50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, apArg2, 0);
}
}   // namespace f4m_141735a50

// @f4 0x141735ac0
// BSTScatterTableKernel<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatter   bstscattertable.h:236
namespace f4m_141735ad0 {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[8];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_141735ad0

// @f4 0x141735b10
// BSTScatterTableKernel<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableScrapAllocator<BSTScatterTableEntry<short,short,BSTScatte   bstscattertable.h:171
namespace f4m_141735b20 {
// addr: 0x141735b20
// src: reasoned first-occupied-slot scan over a slot range

struct Slot_141735b20
{
    const void* pKey;
    const void* pValue;
};

struct SlotIter_141735b20
{
    const Slot_141735b20* p;
    const Slot_141735b20* e;
};

const Slot_141735b20* BSTScatterTableKernel_GetOccupied(const Slot_141735b20* a, const Slot_141735b20* e)
{
    SlotIter_141735b20 i = { a, e };
    while (true) { bool c = i.p < i.e && i.p->pValue == 0; if (!c) break; i.p++; }
    return i.p;
}
}   // namespace f4m_141735b20

// @f4 0x141735b30
// BSTScatterTableKernel<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatter   bstscattertable.h:217
namespace f4m_141735b40 {
int64_t BSTScatterTableKernel_HashToEntry(int64_t argument1,int64_t argument2,uint32_t argument3)
{
  return (uint64_t)(*(int *)(argument1 + 4) - 1U & argument3) * 0x10 + argument2;
}
}   // namespace f4m_141735b40

// @f4 0x141735b50
// BSTScatterTableKernel<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatter   bstscattertable.h:701
namespace f4m_141735b60 {
struct Object_141735b60;
struct Object2_141735b60;
struct Object3_141735b60;

struct Object_141735b60
{
    uint8_t pad0[0x4];
    int m4; // +0x4
};

struct Object2_141735b60
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3_141735b60
{
    void* m0; // +0x0
};


void BSTScatterTableKernel_InitializeTable(Object_141735b60* apArg1, Object2_141735b60* apArg2)
{
    if (apArg2 != 0 && apArg1->m4 != 0)
    {
        int value = apArg1->m4;
        int cur = value;
        Object3_141735b60* cur2 = (Object3_141735b60*)&apArg2->m8;
        do
        {
            cur2->m0 = 0;
            cur = cur - 1;
            cur2 = (Object3_141735b60*)((uint8_t*)cur2 + 0x10);
        } while ((cur) != 0);
    }
}
}   // namespace f4m_141735b60

// @f4 0x141735b70
// BSTScatterTableKernel<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatter   bstscattertable.h:148
namespace f4m_141735b80 {
// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<T>)
template <class T>
struct BSTScatterTableDefaultHashPolicy {
};

// src: PC_PDB_2019 (BSTScatterTableEntry<K,V,Storage>)
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator {
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,Storage,HashPolicy,Allocator,MaxLoad>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int MaxLoad>
struct BSTScatterTableTraits {
};

// src: PC_PDB_2019 (BSTScatterTableKernel<Traits>)
template <class Traits>
struct BSTScatterTableKernel {
    // src: PC_PDB_2019 0x141735b80
    static void NoOpFunctor(const short&, const short&) {}
};

// The scatter table the functor belongs to.  src: PC_PDB_2019
typedef BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<short>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> >,
                              8> ScatterTraits;

typedef BSTScatterTableKernel<ScatterTraits> ScatterKernel;

// Taking the address emits the functor out of line.
void (*g_pfnNoOpFunctor)(const short&, const short&) = &ScatterKernel::NoOpFunctor;
}   // namespace f4m_141735b80

// @f4 0x141735b80
// BSTScatterTableKernel<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatter   bstscattertable.h:163
namespace f4m_141735b90 {
extern unsigned char DAT_14382f48c[];

void* BSTScatterTableKernel_QTerminatorAddr()
{
    return DAT_14382f48c;
}
}   // namespace f4m_141735b90

// @f4 0x141735b90
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTa   bstscattertable.h:916
namespace f4m_141735ba0 {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::Instance()
{
    if (DAT_1438cce00 != 2) {
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b107a0
    void GenerateCRC(uint32_t& crc, uint32_t value, uint32_t seed);
}

// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};



// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, static_cast<uint16_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<short, short, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<short, short, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<short>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x141735ba0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace f4m_141735ba0

// @f4 0x141735ce0
// BSTScatterTableKernel<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatter   bstscattertable.h:370
namespace f4m_141735cf0 {
struct ScatterEntry_141735cf0 {
    uint16_t key;
    uint8_t val[6];
    ScatterEntry_141735cf0* next;
};

struct ScatterTable_141735cf0;

extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141735cf0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141735cf0* sentinel;

    __forceinline ScatterEntry_141735cf0* GetNewEntry(ScatterEntry_141735cf0* entries) {
        ScatterEntry_141735cf0* freeEntry = 0;
        if (freeCount) {
            uint32_t mask = capacity - 1;
            do {
                lastFreeIndex = (lastFreeIndex - 1) & mask;
                ScatterEntry_141735cf0* cand = &entries[lastFreeIndex];
                if (!cand->next) {
                    freeEntry = cand;
                }
            } while (!freeEntry);
            --freeCount;
        }
        return freeEntry;
    }
    bool SetAt(ScatterEntry_141735cf0* entries, uint32_t hash, ScatterEntry_141735cf0* srcEntry);
};

// src: PC_PDB_2019 0x141735cf0
bool ScatterTable_141735cf0::SetAt(ScatterEntry_141735cf0* entries, uint32_t hash, ScatterEntry_141735cf0* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_141735cf0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_141735cf0), srcEntry, sizeof(ScatterEntry_141735cf0));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141735cf0* freeEntry = GetNewEntry(entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, (uint16_t)entry->key, 0);
            ScatterEntry_141735cf0* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_141735cf0), srcEntry, sizeof(ScatterEntry_141735cf0));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_141735cf0), entry, sizeof(ScatterEntry_141735cf0));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_141735cf0), srcEntry, sizeof(ScatterEntry_141735cf0));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_141735cf0

// @f4 0x141735e80
// BSTScatterTableBase<BSTScatterTableTraits<short,short,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<short>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<short,short,BSTScatterTa   bstscattertable.h:1077
namespace f4m_141735e90 {
extern "C" {
void __fastcall BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t val, uint32_t seed);
bool __fastcall BSTScatterTableKernel_SetAt(void* self, void* entries, uint32_t hash, const void* key, const void* val, void* functor);
void __fastcall BSTScatterTableBase_Rehash(void* self);
}

struct ScatterBaseNode {
    uint8_t pad00[0x20];
    void* entries;

    // src: PC_PDB_2019 0x141735e90
    bool SetAtImpl(const uint16_t* key, const void* val);
};

bool ScatterBaseNode::SetAtImpl(const uint16_t* key, const void* val) {
    uint8_t functor;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    uint32_t h = hash;
    bool ok = BSTScatterTableKernel_SetAt(this, entries, h, key, val, &functor);
    while (!ok) {
        BSTScatterTableBase_Rehash(this);
        ok = BSTScatterTableKernel_SetAt(this, entries, h, key, val, &functor);
    }
    return ok;
}
}   // namespace f4m_141735e90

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
