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
