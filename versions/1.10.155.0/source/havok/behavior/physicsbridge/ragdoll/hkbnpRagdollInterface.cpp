#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include <cstdint>

// @f4 0x141736090
// hkbnpRagdollInterface::hkbnpRagdollInterface   hkbnpragdollinterface.cpp:54
namespace f4m_1417360a0 {
// src: PC_PDB_2019 0x1417360a0
class hkReferencedObject {
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void deleteThisInternal();
    long m_refDword;
    hkReferencedObject() : m_refDword(0xffff0001) {}
    void addReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur + 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
        }
    }
    void removeReference()
    {
        if ((short)(m_refDword >> 16)) {
            long cur, nxt;
            do {
                cur = m_refDword;
                nxt = cur ^ (((cur - 1) ^ cur) & 0xffff);
            } while (_InterlockedCompareExchange(&m_refDword, nxt, cur) != cur);
            if ((short)nxt == 0)
                deleteThisInternal();
        }
    }
};
class hkbnpPhysicsInterface : public hkReferencedObject { public: char pad[160 - 16]; };
class hknpRagdoll : public hkReferencedObject { public: char pad[88 - 16]; };
class hkbRagdollInterface : public hkReferencedObject {};
template<class T> struct hkRefPtr_t {
    T* m_pntr;
    hkRefPtr_t() : m_pntr(0) {}
    hkRefPtr_t(T* p) { if (p) p->addReference(); m_pntr = p; }
    __forceinline void set(T* p) { if (p) p->addReference(); T* o = m_pntr; if (o) o->removeReference(); m_pntr = p; }
};
struct hkArr { void* data; int size; int capAndFlags; hkArr() : data(0), size(0), capAndFlags(0x80000000) {} };
class hkbnpRagdollInterface : public hkbRagdollInterface {
public:
    hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll);
    virtual void vs0();
protected:
    void cacheRigidBodyHandles();
public:
    hkRefPtr_t<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr_t<hknpRagdoll> m_ragdoll;
    hkArr m_scaledObjects;
    hkArr m_rigidBodyHandles;
    hkArr m_bits;
    int m_numBits;
    int padBits;
    char m_addedToWorld;
};
hkbnpRagdollInterface::hkbnpRagdollInterface(hkbnpPhysicsInterface* physicsInterface, hknpRagdoll* ragdoll)
    : m_physicsInterface(physicsInterface), m_numBits(0), m_addedToWorld(0)
{
    m_ragdoll.set(ragdoll);
    cacheRigidBodyHandles();
}
}   // namespace f4m_1417360a0

// @f4 0x1417363e0
// hkbnpRagdollInterface::isInWorld   hkbnpragdollinterface.cpp:76
namespace f4m_1417363f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};


bool hkbnpRagdollInterface_isInWorld(Object* apArg1)
{
    return (apArg1->m58 != 0);
}
}   // namespace f4m_1417363f0

// @f4 0x141736a10
// hkbnpRagdollInterface::getRigidBodyOfBone   hkbnpragdollinterface.cpp:453
namespace f4m_141736a20 {
struct TableHolder_141736a20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** table;               
};

void* hkbnpRagdollInterface_getRigidBodyOfBone(TableHolder_141736a20* holder, int index)
{
    return holder->table[index];
}
}   // namespace f4m_141736a20

// @f4 0x141736a30
// hkbnpRagdollInterface::getConstraintOfBone   hkbnpragdollinterface.cpp:459
namespace f4m_141736a40 {
struct hknpConstraintIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffffu, hknpConstraintIdDiscriminant> ConstraintHandle;

template<class T>
struct hkbnpRefCountedId;

struct hkbnpPhysicsInterface {
    hkbnpRefCountedId<ConstraintHandle>* createHandle(ConstraintHandle handle) const;
};

struct Data {
    char pad0[0x30];
    uint32_t* m30;
    char pad38[0x10];
    uint32_t* m48;
};

struct Outer {
    char pad0[0x10];
    hkbnpPhysicsInterface* m10;
    Data* m18;
};

hkbnpRefCountedId<ConstraintHandle>* hkbnpRagdollInterface_getConstraintOfBone(Outer* self, int index)
{
    Data* data = self->m18;
    int slot = (int)data->m48[index] - 1;
    ConstraintHandle handle = (slot < 0) ? ConstraintHandle::invalid() : ConstraintHandle((int)data->m30[slot]);
    return self->m10->createHandle(handle);
}
}   // namespace f4m_141736a40

// @f4 0x141736cb0
// hkbnpRagdollInterface::getSkeleton   hkbnpragdollinterface.cpp:497
namespace f4m_141736cc0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};


void* hkbnpRagdollInterface_getSkeleton(Object* apArg1)
{
    return apArg1->m18->m40;
}
}   // namespace f4m_141736cc0

// @f4 0x141736cc0
// hkbnpRagdollInterface::setSkeleton   hkbnpragdollinterface.cpp:502
namespace f4m_141736cd0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10; // +0x10
    uint8_t pad18[0x28];
    void* m40; // +0x40
};

struct Object3
{
    uint8_t pad0[0x78];
    void* m78; // +0x78
};



struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbnpRagdollInterface_setSkeleton(Object* apArg1, void* apArg2)
{
    Object3* value3 = apArg1->m18->m10;
    if (apArg2 != 0)
    {
        void* value2 = apArg1->m18->m10;
        HkAddReference(apArg2);
        value3 = (Object3*)value2;
    }
    if (value3->m78 != 0)
    {
        HkRemoveReference(value3->m78);
    }
    value3->m78 = apArg2;
    Object2* value5 = apArg1->m18;
    if (apArg2 != 0)
    {
        void* value4 = apArg1->m18;
        HkAddReference(apArg2);
        value5 = (Object2*)value4;
    }
    if (value5->m40 != 0)
    {
        HkRemoveReference(value5->m40);
    }
    value5->m40 = apArg2;
}
}   // namespace f4m_141736cd0

// @f4 0x141736dd0
// hkbnpRagdollInterface::getPoseWorldSpace   hkbnpragdollinterface.cpp:509
namespace f4m_141736de0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hknpRagdoll_getPoseWorldSpace(void*);

void hkbnpRagdollInterface_getPoseWorldSpace(Object* apArg1)
{
    hknpRagdoll_getPoseWorldSpace(apArg1->m18);
}
}   // namespace f4m_141736de0

// @f4 0x141736de0
// hkbnpRagdollInterface::setPoseWorldSpace   hkbnpragdollinterface.cpp:514
namespace f4m_141736df0 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void hknpRagdoll_setPoseWorldSpace(void*);

void hkbnpRagdollInterface_setPoseWorldSpace(Object* apArg1)
{
    hknpRagdoll_setPoseWorldSpace(apArg1->m18);
}
}   // namespace f4m_141736df0

// @f4 0x141736df0
// hkbnpRagdollInterface::addToWorld   hkbnpragdollinterface.cpp:519
namespace f4m_141736e00 {
class hkbPhysicsInterface {
};

class hkbRagdoll {
};

class hkbnpRagdollInterface {
public:
    virtual void addToWorld(hkbPhysicsInterface* physicsInterface) const;

private:
    void* unk08;
    void* unk10;
    hkbRagdoll* m_ragdoll;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    mutable bool m_addedToWorld;
};

extern "C" void hknpPhysicsSystem_addToWorld(hkbRagdoll* ragdoll, int count, bool flag, int level);

// src: PC_PDB_2019 0x141736e00
void hkbnpRagdollInterface::addToWorld(hkbPhysicsInterface* physicsInterface) const
{
    hknpPhysicsSystem_addToWorld(m_ragdoll, 1, false, 1);
    m_addedToWorld = true;
}
}   // namespace f4m_141736e00

// @f4 0x141736e20
// hkbnpRagdollInterface::removeFromWorld   hkbnpragdollinterface.cpp:531
namespace f4m_141736e30 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
    uint8_t pad20[0x38];
    unsigned char m58; // +0x58
};

void hknpPhysicsSystem_removeFromWorld(void*);

void hkbnpRagdollInterface_removeFromWorld(Object* apArg1)
{
    hknpPhysicsSystem_removeFromWorld(apArg1->m18);
    apArg1->m58 = 0;
}
}   // namespace f4m_141736e30

// @f4 0x141736e50
// hkbnpRagdollInterface::getPhysicsInterface   hkbnpragdollinterface.cpp:109
namespace f4m_141736e60 {
// hkbnpRagdollInterface_getPhysicsInterface: returns the 64-bit value stored at offset 0x10 of its object.
struct FUN_14231e9c0_Object
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    uint64_t unk10;
};

uint64_t hkbnpRagdollInterface_getPhysicsInterface(FUN_14231e9c0_Object *object)
{
    return object->unk10;
}
}   // namespace f4m_141736e60

// @f4 0x141736e60
// hkbnpRagdollInterface::getRagdollData   hkbnpragdollinterface.cpp:114
namespace f4m_141736e70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};


void* hkbnpRagdollInterface_getRagdollData(Object* apArg1)
{
    return apArg1->m18->m10;
}
}   // namespace f4m_141736e70

// @f4 0x141736e70
// hkbnpRagdollInterface::setRigidBodyDisabled   hkbnpragdollinterface.cpp:624
namespace f4m_141736e80 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void hkbnpRagdollInterface_setRigidBodyDisabled(void*, int);

void hkbnpRagdollInterface_setRigidBodyDisabled_2(void* apArg1, Object* apArg2)
{
    hkbnpRagdollInterface_setRigidBodyDisabled(apArg1, apArg2->m10);
}
}   // namespace f4m_141736e80

// @f4 0x141736e80
// hkbnpRagdollInterface::isRigidBodyDisabled   hkbnpragdollinterface.cpp:558
namespace f4m_141736e90 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

void hkbnpRagdollInterface_isRigidBodyDisabled(void*, int);

void hkbnpRagdollInterface_isRigidBodyDisabled_2(void* apArg1, Object* apArg2)
{
    hkbnpRagdollInterface_isRigidBodyDisabled(apArg1, apArg2->m10);
}
}   // namespace f4m_141736e90

// @f4 0x141736f90
// hkbnpRagdollInterface::isRigidBodyDisabled   hkbnpragdollinterface.cpp:565
namespace f4m_141736fa0 {
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(unsigned int v) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
};

class hknpPhysicsSystemData;
class hknpWorld;
class hkaSkeleton;
class hkbnpPhysicsInterface;

class hknpRagdoll : public hkReferencedObject
{
public:
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    hknpWorld* m_world;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodyIds;
    hkArray<hkUint32, hkContainerHeapAllocator> m_constraintIds;
    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int, hkContainerHeapAllocator> m_boneToBody;

    __forceinline int getBoneIndexOfBody(hknpBodyId bodyId) const
    {
        int bodyIdx = m_bodyIds.indexOf(bodyId);
        return (bodyIdx != -1) ? m_boneToBody.indexOf(bodyIdx) : -1;
    }
};

class hkBitField
{
public:
    hkArray<hkUint32, hkContainerHeapAllocator> m_words;
    int m_numBits;

    __forceinline hkUint32 get(int index) const
    {
        return (m_words.begin()[index >> 5] >> (index & 0x1f)) & 1;
    }
};

class hkbnpRagdollInterface : public hkReferencedObject
{
public:
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;

private:
    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    hkBitField m_disabledRigidBodies;
    hkBool m_addedToWorld;
};

// src: PC_PDB_2019 0x141736fa0
bool hkbnpRagdollInterface::isRigidBodyDisabled(hknpBodyId bodyId) const
{
    int boneIdx = m_ragdoll ? m_ragdoll->getBoneIndexOfBody(bodyId) : -1;
    return (boneIdx != -1) ? (m_disabledRigidBodies.get(boneIdx) != 0) : false;
}
}   // namespace f4m_141736fa0

// @f4 0x141737030
// hkbnpRagdollInterface::isBoneDisabled   hkbnpragdollinterface.cpp:579
namespace f4m_141737040 {
struct BitField_141737040 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t* bits;
};

bool hkbnpRagdollInterface_isBoneDisabled(BitField_141737040* field, int index)
{
    return (field->bits[index >> 5] >> (index & 0x1f)) & 1;
}
}   // namespace f4m_141737040

// @f4 0x141737060
// hkbnpRagdollInterface::isAnyRigidBodyDisabled   hkbnpragdollinterface.cpp:572
namespace f4m_141737070 {
struct hkBitField
{
    unsigned int* m_data;
    int m_size;
    int m_capacityAndFlags;
    int m_numBits;
};

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    unsigned short m_memSizeAndFlags;
    short m_referenceCount;
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17();
    virtual bool isAnyRigidBodyDisabled() const;

    void* m_physicsInterface;
    void* m_ragdoll;
    char m_scaled[16];
    char m_handles[16];
    hkBitField m_disabledRigidBodies;
};

// src: PC_PDB_2019 0x141737070
bool hkbnpRagdollInterface::isAnyRigidBodyDisabled() const
{
    int numWords = m_disabledRigidBodies.m_size;
    unsigned int mask = (~(~0u << ((m_disabledRigidBodies.m_numBits - 1) & 31)) << 1) | 1;
    int i = numWords - 1;
    while (i >= 0)
    {
        if (m_disabledRigidBodies.m_data[i] & mask)
            return true;
        --i;
        mask = ~0u;
    }
    return false;
}
}   // namespace f4m_141737070

// @f4 0x1417370b0
// hkbnpRagdollInterface::addRagdollToWorld   hkbnpragdollinterface.cpp:593
namespace f4m_1417370c0 {
struct hknpBodyIdDiscriminant;
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraint
{
public:
    hknpBodyId m_bodyIdA;
    hknpBodyId m_bodyIdB;                 // +0x04
    hkRefPtr<hkReferencedObject> m_data;  // +0x08
    hknpConstraintId m_id;                // +0x10
    hkUint16 m_immediateId;               // +0x14
    hkUint8 m_flags;                      // +0x16
    hkUint8 m_type;                       // +0x17
    const void* m_atoms;                  // +0x18
    hkUint16 m_sizeOfAtoms;               // +0x20
    hkUint16 m_sizeOfSchemas;             // +0x22
    hkUint8 m_numSolverResults;           // +0x24
    hkUint8 m_numSolverElemTemps;         // +0x25
    hkUint16 m_runtimeSize;               // +0x26
    void* m_runtime;                      // +0x28
    hkUint64 m_userData;                  // +0x30
};

class hknpWorld;

class hknpConstraintManager
{
public:
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;   // +0x08
    hkUint32 m_capacity;                  // +0x10
};

struct hknpActivationMode
{
    enum Enum { KEEP_DEACTIVATED = 0, ACTIVATE = 1 };
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld
{
public:
    enum AdditionMode { ADD_BODIES_NOW = 0, ADD_BODIES_LATER = 1 };
    enum AdditionFlagsEnum { NO_FLAGS = 0 };
    typedef hkFlags<AdditionFlagsEnum, hkUint8> AdditionFlags;

    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode mode, AdditionFlags flags);
    void enableConstraint(hknpConstraintId id, hknpActivationMode::Enum activation);

    // Only the members this function reads; their offsets come from the game (the rest of the class is not declared).
    __forceinline const hknpConstraintManager& constraintManager() const
    {
        return *reinterpret_cast<const hknpConstraintManager*>(reinterpret_cast<const char*>(this) + 0x120);
    }

    __forceinline hknpThreadSafetyCheck& threadSafetyCheck() const
    {
        return *reinterpret_cast<hknpThreadSafetyCheck*>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x690);
    }
};

struct hkArrayBodyIds
{
    hknpBodyId* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkaBone;
class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;                 // +0x10
    hkArray<hkInt16> m_parentIndices;   // +0x18
    hkArray<hkaBone*> m_bones;          // +0x28
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    void addToWorld(hknpWorld::AdditionMode mode, hknpWorld::AdditionFlags flags, hknpActivationMode::Enum activation);

    hkReferencedObject* m_data;               // +0x10
    hknpWorld* m_world;                       // +0x18
    hkArrayBodyIds m_bodyIds;                 // +0x20
    hkArray<hknpConstraintId> m_constraintIds; // +0x30
};

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    hkaSkeleton* m_skeleton;                  // +0x40
};

struct hkBitFieldStorage
{
    unsigned int* m_data;   // +0
    int m_size;             // +8
    int m_capacity;         // +0xc
    int m_numBits;          // +0x10
};

struct hkbPhysicsInterface;

class hkbRagdollInterface : public hkReferencedObject
{
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
public:
    void* m_physicsInterface;                 // +0x10
    hknpRagdoll* m_ragdoll;                   // +0x18
    hkArray<hkReferencedObject*> m_scaledObjects;                     // +0x20
    hkArray<hkRefPtr<hkReferencedObject> > m_rigidBodyHandles;        // +0x30
    hkBitFieldStorage m_disabledRigidBodies;  // +0x40
    unsigned char m_addedToWorld;             // +0x58

    virtual hkResult addRagdollToWorld(hkbPhysicsInterface* physicsInterface); // src: PC_PDB_2019 0x1417370c0
    bool isRigidBodyDisabled(hknpBodyId bodyId) const;
};

struct hkLocalArrayBodyId
{
    hknpBodyId* m_data;          // +0
    int m_size;                  // +8
    int m_capacityAndFlags;      // +0xc
    hknpBodyId* m_localMemory;   // +0x10
    int m_initialCapacity;       // +0x18
};

// hkbnpRagdollInterface::addRagdollToWorld  // src: PC_PDB_2019 0x1417370c0
hkResult hkbnpRagdollInterface::addRagdollToWorld(hkbPhysicsInterface* physicsInterface)
{
    hkResult result(HK_FAILURE);
    hknpRagdoll* ragdoll = m_ragdoll;
    if (ragdoll == nullptr || ragdoll->m_world == nullptr)
        return result;

    unsigned int mask = (2 * ~(0xffffffffu << ((m_disabledRigidBodies.m_numBits - 1) & 0x1F))) | 1;
    bool anySet = false;
    int k = m_disabledRigidBodies.m_size - 1;
    while (k >= 0)
    {
        if (m_disabledRigidBodies.m_data[k] & mask) { anySet = true; break; }
        k--;
        mask = 0xffffffffu;
    }
    if (!anySet)
    {
        ragdoll->addToWorld(hknpWorld::ADD_BODIES_LATER, hknpWorld::AdditionFlags(0), hknpActivationMode::ACTIVATE);
    }
    else
    {
        int bonesSize = ragdoll->m_skeleton->m_bones.getSize();
        hkLocalArrayBodyId addBodyA;
        addBodyA.m_data = nullptr;
        int count = 0;
        addBodyA.m_size = 0;
        addBodyA.m_capacityAndFlags = 0x80000000;
        addBodyA.m_initialCapacity = bonesSize;
        hknpBodyId* localMemory;
        if (bonesSize != 0)
        {
            hkLifoAllocator* allocator = &hkMemoryRouter::getInstance().stack();
            localMemory = (hknpBodyId*)allocator->fastBlockAlloc((4 * bonesSize + 127) & ~127);
            count = addBodyA.m_size;
            addBodyA.m_data = localMemory;
        }
        else
        {
            localMemory = nullptr;
            addBodyA.m_data = nullptr;
        }
        hknpRagdoll* bodyOwner = m_ragdoll;
        addBodyA.m_localMemory = localMemory;
        addBodyA.m_capacityAndFlags = bonesSize | 0x80000000;
        for (int i = 0; i < bodyOwner->m_bodyIds.m_size; ++i)
        {
            hknpBodyId bodyId = bodyOwner->m_bodyIds.m_data[i];
            if (!isRigidBodyDisabled(bodyId))
            {
                if (count == (addBodyA.m_capacityAndFlags & 0x3FFFFFFF))
                {
                    hkArrayUtil::_reserveMore(hkContainerHeapAllocator::s_alloc, &addBodyA, 4);
                    count = addBodyA.m_size;
                    localMemory = addBodyA.m_data;
                }
                hknpBodyId* slot = &localMemory[count];
                if (slot != nullptr)
                {
                    slot->m_value = bodyId.m_value;
                    count = addBodyA.m_size;
                    localMemory = addBodyA.m_data;
                }
                addBodyA.m_size = ++count;
            }
        }
        m_ragdoll->m_world->addBodies(localMemory, count, hknpWorld::ADD_BODIES_LATER, hknpWorld::AdditionFlags(0));
        const hkArray<hknpConstraintId>& constraintIds = m_ragdoll->m_constraintIds;
        for (int j = 0; j < constraintIds.getSize(); ++j)
        {
            hkUint32 id = constraintIds[j].value();
            hknpWorld* world = m_ragdoll->m_world;
            if (id != hknpConstraintId::InvalidValue && id < world->constraintManager().m_capacity &&
                world->constraintManager().m_constraintBuffer[id].m_bodyIdA.isValid())
            {
                // Same steps as hknpWorld::getConstraint (read access held while the entry is looked up).
                hkUint32 constraintIndex = constraintIds[j].value();
                world->threadSafetyCheck().acquireReadAccess();
                world->threadSafetyCheck().acquireReadAccess();
                world->threadSafetyCheck().releaseReadAccess();
                const hknpConstraint* constraint = &world->constraintManager().m_constraintBuffer[constraintIndex];
                world->threadSafetyCheck().releaseReadAccess();
                if (constraint != nullptr &&
                    !isRigidBodyDisabled(constraint->m_bodyIdA) &&
                    !isRigidBodyDisabled(constraint->m_bodyIdB))
                {
                    m_ragdoll->m_world->enableConstraint(constraintIds[j], hknpActivationMode::ACTIVATE);
                }
            }
        }
        hknpBodyId* localMemoryToFree = addBodyA.m_localMemory;
        if (localMemoryToFree == addBodyA.m_data)
        {
            addBodyA.m_size = 0;
        }
        hkDeallocateStack<hknpBodyId>(localMemoryToFree, addBodyA.m_initialCapacity);
        addBodyA.m_size = 0;
        if ((addBodyA.m_capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator::s_alloc;
            allocator.bufFree(addBodyA.m_data, (addBodyA.m_capacityAndFlags & 0x3FFFFFFF) * 4);
        }
        addBodyA.m_data = 0;
        addBodyA.m_capacityAndFlags = 0x80000000;
    }
    m_addedToWorld = 1;
    result.m_enum = HK_SUCCESS;
    return result;
}
}   // namespace f4m_1417370c0

// @f4 0x141737420
// hkbnpRagdollInterface::setDisabledRigidBodiesSize   hkbnpragdollinterface.cpp:643
namespace f4m_141737430 {
void hkBitFieldBase_setSizeAndFill(void* obj, int a, int b, int c);

void hkbnpRagdollInterface_setDisabledRigidBodiesSize(void* obj, int16_t value)
{
	hkBitFieldBase_setSizeAndFill((char*)obj + 0x40, 0, (int)value, 0);
}
}   // namespace f4m_141737430

// @f4 0x141737440
// hkbnpRagdollInterface::getDisabledRigidBodySize   hkbnpragdollinterface.cpp:585
namespace f4m_141737450 {
// src: PC_PDB_2019 0x141737450  virtual int hkbnpRagdollInterface::getDisabledRigidBodySize() const
struct hkbnpRagdollInterface_getDisabledRigidBodySize
{
    uint8_t pad0[0x50];   // 0x00
    int value;                // 0x50
    int get() const;
};

int hkbnpRagdollInterface_getDisabledRigidBodySize::get() const
{
    return value;
}
}   // namespace f4m_141737450

// @f4 0x141737450
// hkbnpRagdollInterface::getOriginalMassOfBody   hkbnpragdollinterface.cpp:650
namespace f4m_141737460 {
// src: reasoned 0x141737460
struct Body96_x { char pad[0xc]; int motionId; char pad2[0x60 - 0x10]; };
struct Motion112_x { float pad0; float invMass; char pad2[0x70 - 8]; };
struct World_x {
    char pad[0x30];
    Motion112_x* motions;
    char pad1[0x40 - 0x38];
    Body96_x* bodies;
    int numBodies;
};
struct Ids_x {
    char pad[0x10];
    World_x* world;
    char pad1[0x20 - 0x18];
    int* ids;
    int numIds;
};
struct Ragdoll_x { char pad[0x18]; Ids_x* ids; };
float hkbnpRagdollInterface_getOriginalMassOfBody(Ragdoll_x* self, int bodyId)
{
    float result = 0.0f;
    Ids_x* d = self->ids;
    if (d) {
        int idx = 0;
        long long n = d->numIds;
        long long j = 0;
        bool hit = false;
        if (n > 0) {
            int* p = d->ids;
            for (; j < n; ++j, ++idx, ++p) {
                if (*p == bodyId) {
                    hit = true;
                    break;
                }
            }
        }
        if (!hit)
            idx = -1;
        World_x* w = d->world;
        if (w && idx < w->numBodies) {
            float m = w->motions[w->bodies[idx].motionId].invMass;
            if (m > 0.0f)
                result = 1.0f / m;
        }
    }
    return result;
}
}   // namespace f4m_141737460

// @f4 0x1417374d0
// hkbnpRagdollInterface::setAddedToWorld   hkbnpragdollinterface.cpp:665
namespace f4m_1417374e0 {
// src: PC_PDB_2019 0x1417374e0  hkbnpRagdollInterface::setAddedToWorld
struct hkbnpRagdollInterface
{
    uint8_t pad0[0x58];       // 0x00
    bool addedToWorld;        // 0x58
    void setAddedToWorld(bool addedToWorld);
};

void hkbnpRagdollInterface::setAddedToWorld(bool addedToWorld)
{
    this->addedToWorld = addedToWorld;
}
}   // namespace f4m_1417374e0

// @f4 0x141738070
// hkbnpRagdollInterface::cacheRigidBodyHandles   hkbnpragdollinterface.cpp:538
namespace f4m_141738080 {
// src: PC_PDB_2019 0x141738080

class hkMemoryAllocator;
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult
{
    enum Enum
    {
        HK_SUCCESS = 0,
        HK_FAILURE = 1
    };
    Enum m_enum;
    inline hkResult() {}
    inline hkResult(const hkResult& other) : m_enum(other.m_enum) {}
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

struct hkContainerHeapAllocator {};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void func1();
    virtual void func2();
    virtual void deleteThisReferencedObject() const;

    union
    {
        struct
        {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        mutable volatile long m_sizeAndCount;
    };

    inline void addReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_sizeAndCount, newVal, oldVal) != oldVal);
        }
    }

    inline void removeReference() const
    {
        if (m_referenceCount != 0)
        {
            long oldVal, newVal;
            do
            {
                oldVal = m_sizeAndCount;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_sizeAndCount, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }
};

template <typename T>
class hkRefPtr
{
public:
    T* m_pntr;

    inline hkRefPtr() : m_pntr(nullptr) {}
    inline hkRefPtr(T* p) : m_pntr(p)
    {
        if (p) p->addReference();
    }
    inline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = nullptr;
    }

    inline hkRefPtr& operator=(T* p)
    {
        if (p) p->addReference();
        if (m_pntr) m_pntr->removeReference();
        m_pntr = p;
        return *this;
    }

    inline hkRefPtr& operator=(const hkRefPtr& other)
    {
        return *this = other.m_pntr;
    }

    inline T* operator->() const { return m_pntr; }
    inline operator T*() const { return m_pntr; }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline int getSize() const { return m_size; }

    __forceinline void clear()
    {
        T* data = m_data;
        for (int i = m_size - 1; i >= 0; --i)
        {
            data[i].~T();
        }
        m_size = 0;
    }

    __forceinline void reserve(int numElements)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < numElements)
        {
            int newCap = 2 * cap;
            int numToReserve = (numElements < newCap) ? newCap : numElements;
            hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, numToReserve, sizeof(T));
        }
    }

    __forceinline T& expandOne()
    {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
        {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        }
        ::new (static_cast<void*>(m_data + m_size)) T();
        return m_data[m_size++];
    }
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;

    inline hknpBodyId() {}
    inline explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    void* m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hknpWorld;

class hknpPhysicsSystem
{
public:
    virtual ~hknpPhysicsSystem();
    void* m_data1;
    void* m_data2;
    const hknpWorld* m_world;
    hkArray<hknpBodyId> m_bodyIds;
    hkArray<int> m_constraintIds;
};

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    const hkaSkeleton* m_skeleton;
    hkArray<int> m_boneToBodyMap;

    inline hknpBodyId getBodyOfBone(int boneIdx) const
    {
        int bodyIdx = m_boneToBodyMap.m_data[boneIdx];
        if (bodyIdx != -1)
        {
            return m_bodyIds.m_data[bodyIdx];
        }
        return hknpBodyId(0x7fffffff);
    }
};

template <typename T>
struct hkbnpRefCountedId : public hkReferencedObject
{
    T m_id;
};

class hkbnpPhysicsInterface
{
public:
    hkbnpRefCountedId<hknpBodyId>* createHandle(hknpBodyId bodyId) const;
};

class hkbRagdollInterface
{
public:
    virtual ~hkbRagdollInterface();
    void* m_pad;
};

class hkbnpRagdollInterface : public hkbRagdollInterface
{
protected:
    void cacheRigidBodyHandles();

public:
    hkRefPtr<hkbnpPhysicsInterface> m_physicsInterface;
    hkRefPtr<hknpRagdoll> m_ragdoll;
    hkArray<hkReferencedObject*, hkContainerHeapAllocator> m_scaledObjects;
    hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator> m_rigidBodyHandles;
    char m_disabledRigidBodies[24];
    bool m_addedToWorld;
};

void hkbnpRagdollInterface::cacheRigidBodyHandles()
{
    m_rigidBodyHandles.clear();

    m_rigidBodyHandles.reserve(m_ragdoll->m_skeleton->m_bones.m_size);

    for (int i = 0; i < m_ragdoll->m_skeleton->m_bones.m_size; ++i)
    {
        int bodyIdx = m_ragdoll->m_boneToBodyMap.m_data[i];
        hknpBodyId arg = (bodyIdx != -1) ? m_ragdoll->m_bodyIds.m_data[bodyIdx] : hknpBodyId(0x7fffffff);
        m_rigidBodyHandles.expandOne() = m_physicsInterface->createHandle(arg);
    }
}
}   // namespace f4m_141738080

// @f4 0x141738280
// hkbnpRagdollInterface::hkbnpRagdollInterface   hkbnpragdollinterface.cpp:48
namespace f4m_141738290 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    unsigned int m4c; // +0x4c
    int m50; // +0x50
    uint8_t pad54[0x4];
    unsigned char m58; // +0x58
};

extern unsigned char DAT_142dc2b88[];

Object* hkbnpRagdollInterface_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = DAT_142dc2b88;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    (&apArg1->m4c)[0] = 0x80000000;
    apArg1->m50 = 0;
    apArg1->m58 = 0;
    return apArg1;
}
}   // namespace f4m_141738290

// @f4 0x1417382e0
// hkbnpRagdollInterface::hkbnpRagdollInterface   hkbnpragdollinterface.cpp:64
namespace f4m_1417382f0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
    unsigned int m2c; // +0x2c
    void* m30; // +0x30
    int m38; // +0x38
    unsigned int m3c; // +0x3c
    void* m40; // +0x40
    int m48; // +0x48
    unsigned int m4c; // +0x4c
    int m50; // +0x50
};

extern unsigned char DAT_142dc2b88[];

Object* hkbnpRagdollInterface_ctor_2(Object* apArg1)
{
    apArg1->m0 = DAT_142dc2b88;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    (&apArg1->m2c)[0] = 0x80000000;
    apArg1->m30 = 0;
    apArg1->m38 = 0;
    (&apArg1->m3c)[0] = 0x80000000;
    apArg1->m40 = 0;
    apArg1->m48 = 0;
    apArg1->m4c = 0x80000000;
    (&apArg1->m50)[0] = 0;
    return apArg1;
}
}   // namespace f4m_1417382f0

// @f4 0x141738330
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::LoadCast<hknpShape *>   hkpointermap.h:97
namespace f4m_141738340 {
// src: PC_PDB_2019 0x141738340  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape const*>(hknpShape const* t)
struct hkPointerMap_LoadCast
{
    hkPointerMap_LoadCast();
};

hkPointerMap_LoadCast::hkPointerMap_LoadCast()
{
}
}   // namespace f4m_141738340

// @f4 0x141738340
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::StoreCast<hknpShape *>   hkpointermap.h:91
namespace f4m_141738350 {
// src: PC_PDB_2019 0x141738350  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape*>(hknpShape* t)
struct hkPointerMap_StoreCast
{
    hkPointerMap_StoreCast();
};

hkPointerMap_StoreCast::hkPointerMap_StoreCast()
{
}
}   // namespace f4m_141738350

// @f4 0x141738350
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::StoreCast<hknpShape const *>   hkpointermap.h:91
namespace f4m_141738360 {
// src: PC_PDB_2019 0x141738360  static unsigned __int64 hkPointerMap<hknpShape const*,hknpShape*,hkContainerHeapAllocator>::StoreCast<hknpShape const*>(hknpShape const* t)
struct hkPointerMap_StoreCast_2
{
    hkPointerMap_StoreCast_2();
};

hkPointerMap_StoreCast_2::hkPointerMap_StoreCast_2()
{
}
}   // namespace f4m_141738360

// @f4 0x141738360
// hkMemoryAllocator::_bufAlloc<hkReferencedObject *>   hkmemoryallocator.h:187
namespace f4m_141738370 {
struct Allocator_141738370 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* allocate(uint32_t* size);
};

void* hkMemoryAllocator_bufAlloc(Allocator_141738370* allocator, uint32_t* size)
{
    uint32_t bytes = *size << 3;
    void* result = allocator->allocate(&bytes);
    *size = (int)bytes / 8;
    return result;
}
}   // namespace f4m_141738370

// @f4 0x141738460
// hkArrayUtil::destruct<hkRefPtr<hkReferencedObject> >   hkarrayutil.inl:66
namespace f4m_141738470 {
// hkArrayUtil_destruct: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace f4m_141738470

// @f4 0x141738690
// hkArray<hkLocalFrame *,hkContainerHeapAllocator>::~hkArray<hkLocalFrame *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_1417386a0 {
// The heap every array's block comes from: an object with a virtual free entry.
class Object_1417386a0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1417386a0 hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray_1417386a0 {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_dtor(PointerArray_1417386a0* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1417386a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417386a0

// @f4 0x1417386f0
// hkArray<hkReferencedObject *,hkContainerHeapAllocator>::~hkArray<hkReferencedObject *,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141738700 {
// src: PC_PDB_2019 0x140060630 (twin 0x141738700)

struct hkMemoryAllocator_141738700 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem_141738700 {
    uint64_t f;
};

template <typename T>
struct hkArray_141738700 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141738700*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141738700<Elem_141738700>;
}   // namespace f4m_141738700

// @f4 0x141738750
// hkArray<hkRefPtr<hkReferencedObject>,hkContainerHeapAllocator>::~hkArray<hkRefPtr<hkReferencedObject>,hkContainerHeapAllocator>   hkarray.inl:533
namespace f4m_141738760 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x141738760
template <>
hkArray<hkRefPtr<hkReferencedObject>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace f4m_141738760

// @f4 0x141738850
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::~hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>   hkpointermap.h:123
namespace f4m_141738860 {
extern unsigned char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_dtor(void*);
void hkMapBase_clearAndDeallocate(void*, void*);

void hkPointerMap_dtor(void* apArg1)
{
    hkMapBase_clearAndDeallocate(apArg1, hkContainerHeapAllocator_s_alloc);
    hkMapBase_dtor(apArg1);
}
}   // namespace f4m_141738860

// @f4 0x141738880
// hkRefPtr<hkbnpPhysicsInterface>::~hkRefPtr<hkbnpPhysicsInterface>   hkrefptr.inl:61
namespace f4m_141738890 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_141738890 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_141738890();
};

hkRefPtr_141738890::~hkRefPtr_141738890() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_141738890

// @f4 0x1417388e0
// hkRefPtr<hknpRagdollData>::~hkRefPtr<hknpRagdollData>   hkrefptr.inl:61
namespace f4m_1417388f0 {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr_1417388f0 {
    hkReferencedObject* m_pntr;
    ~hkRefPtr_1417388f0();
};

hkRefPtr_1417388f0::~hkRefPtr_1417388f0() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace f4m_1417388f0

// @f4 0x141738940
// hkbnpRagdollInterface::operator new   hkbnpragdollinterface.h:30
namespace f4m_141738950 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbnpRagdollInterface_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141738950

// @f4 0x141738970
// hknpRagdoll::operator new   hknpragdoll.h:80
namespace f4m_141738980 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpRagdoll_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141738980

// @f4 0x1417389b0
// hkbnpRagdollInterface::operator delete   hkbnpragdollinterface.h:30
namespace f4m_1417389c0 {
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

void hkbnpRagdollInterface_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1417389c0

// @f4 0x141738a00
// hkArray<hkReferencedObject *,hkContainerHeapAllocator>::operator=   hkarray.inl:583
namespace f4m_141738a10 {
struct hkMemoryAllocator_141738a10 {
    virtual void f00();
    virtual void f08();
    virtual void f10();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern "C" {
    extern char hkContainerHeapAllocator_s_alloc[];
}

struct hkArray_141738a10 {
    void** m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray_141738a10& operator=(const hkArray_141738a10& a);
};

// src: PC_PDB_2019 0x141738a10
hkArray_141738a10& hkArray_141738a10::operator=(const hkArray_141738a10& a) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < a.m_size) {
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator_141738a10*)hkContainerHeapAllocator_s_alloc)->bufFree(m_data, cap * (int)sizeof(void*));
        }
        int req = a.m_size * (int)sizeof(void*);
        m_data = (void**)((hkMemoryAllocator_141738a10*)hkContainerHeapAllocator_s_alloc)->bufAlloc(req);
        m_capacityAndFlags = req / (int)sizeof(void*);
    }
    int n = a.m_size;
    m_size = n;
    void** dst = m_data;
    void** src = a.m_data;
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
    return *this;
}
}   // namespace f4m_141738a10

// @f4 0x141738ab0
// hkRefPtr<hkbnpPhysicsInterface>::operator=   hkrefptr.inl:73
namespace f4m_141738ac0 {
// src: PC_PDB_2019 0x14165cd30 (twin 0x141738ac0)

struct hkRefObj_141738ac0 {
    void* vftable;
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_refAndFlags;
    };

    void addReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal + 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
        }
    }

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal, newVal;
            do {
                oldVal = m_refAndFlags;
                newVal = (((oldVal - 1) ^ oldVal) & 0xFFFF) ^ oldVal;
            } while (_InterlockedCompareExchange(const_cast<long*>(&m_refAndFlags), newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                typedef void (*DtorFn)(const hkRefObj_141738ac0*);
                reinterpret_cast<DtorFn*>(vftable)[3](this);
            }
        }
    }
};

struct hkRefPtr_141738ac0 {
    const hkRefObj_141738ac0* m_pntr;

    void hkRefPtr_op_assign(const hkRefPtr_141738ac0& rp) {
        if (rp.m_pntr) {
            rp.m_pntr->addReference();
        }
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = rp.m_pntr;
    }
};

void call_141738ac0(hkRefPtr_141738ac0* a, const hkRefPtr_141738ac0& b) {
    a->hkRefPtr_op_assign(b);
}
}   // namespace f4m_141738ac0

// @f4 0x141738bb0
// hkRefPtr<hkReferencedObject>::`scalar deleting destructor'
namespace f4m_141738bc0 {
// src: PC_PDB_2019 0x141738bc0

struct hkRefObj_141738bc0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkRefPtr_141738bc0 {
    hkRefObj_141738bc0* m_pntr;
};

hkRefPtr_141738bc0* target_141738bc0(hkRefPtr_141738bc0* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
    return self;
}
}   // namespace f4m_141738bc0

// @f4 0x141738c20
// hkbnpRagdollInterface::`scalar deleting destructor'
namespace f4m_141738c30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbnpRagdollInterface_dtor(void* self);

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

hkObj* target_141738c30(hkObj* self, uint32_t flags) {
    hkbnpRagdollInterface_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x60 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141738c30

// @f4 0x141738cb0
// hkArrayBase<hkLocalFrame *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141738cc0 {
// The allocator that owns the array's block; slot 4 frees a block of a given byte size.
struct ArrayBlockAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* block, uint32_t bytes);
};

// An array of pointers whose block comes from an external allocator.
// The top bit of capacity marks "no block owned"; the low 30 bits are the element count.
struct ExternalPointerArray
{
    void** data;        // 00
    uint32_t size;      // 08
    uint32_t capacity;  // 0C

    void hkArrayBase_clearAndDeallocate(ArrayBlockAllocator& allocator);
};

// Empty the array and give its block back to `allocator`.
void ExternalPointerArray::hkArrayBase_clearAndDeallocate(ArrayBlockAllocator& allocator)
{
    size = 0;
    if (static_cast<int32_t>(capacity) >= 0)
    {
        allocator.Free(data, (capacity & 0x3fffffff) * sizeof(void*));
    }
    data = NULL;
    capacity = 0x80000000;
}
}   // namespace f4m_141738cc0

// @f4 0x141738d10
// hkArrayBase<hkReferencedObject *>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141738d20 {
typedef void* Element;
struct Allocator {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void ReturnMemory(void*, int);
};
struct Array {
    Element* data;
    int count;
    int capacity;
    void hkArrayBase_clearAndDeallocate_2(Allocator& allocator);
};
// src: New Vegas Havok array clear/deallocate reference; concrete original type unknown.
void Array::hkArrayBase_clearAndDeallocate_2(Allocator& allocator) {
    count = 0;
    if ((capacity & 0x80000000) == 0)
        allocator.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(Element));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace f4m_141738d20

// @f4 0x141738d70
// hkArrayBase<hkRefPtr<hkReferencedObject> >::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141738d80 {
// The same machine code as hkArrayBase<hkRefPtr<hknpAction>>::_clearAndDeallocate(hkMemoryAllocator&) (0x1414d6920); the declarations below are named after that copy's types.

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hknpAction : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item and frees the heap block (unless the array does not own it).  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::hkArrayBase_clearAndDeallocate_3(hkMemoryAllocator& allocator)
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
    if (m_capacityAndFlags >= 0) {
        allocator.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hkRefPtr<hknpAction>)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141738d80

// @f4 0x141738e40
// hkArrayBase<hkRefPtr<hkReferencedObject> >::_expandOne   hkarray.inl:361
namespace f4m_141738e50 {
struct Entry
{
    uint64_t value;
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacityAndFlags;
};

void hkArrayUtil_reserveMore(void* allocator, void* array, int entrySize);

Entry* hkArrayBase_expandOne(Array* array, void* allocator)
{
    if (array->count == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry != nullptr)
        entry->value = 0;
    return array->entries + array->count++;
}
}   // namespace f4m_141738e50

// @f4 0x141738ea0
// hkArrayBase<hkLocalFrame *>::_pushBack   hkarray.inl:274
namespace f4m_141738eb0 {
// Havok hkArray storage: element pointer, element count, and capacity with its flags.
// src: reasoned name (Havok hkArray layout; capacityAndFlags & 0x3FFFFFFF is the capacity)
struct hkArrayStorage {
    uint64_t* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct IArrayAllocator;

void hkArrayUtil_reserveMore(IArrayAllocator* allocator, hkArrayStorage* array, uint32_t itemSize);

static void CopyItem(void* destination, const void* source, int size)
{
    memcpy(destination, source, size);
}

// Appends one element, growing the storage when it is full.
// src: reasoned name (Havok hkArray push-back idiom)
void hkArrayPushBack(hkArrayStorage* array, IArrayAllocator* allocator, const uint64_t* item)
{
    if (array->size == (array->capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(allocator, array, 8);
    CopyItem(&array->data[array->size], item, 8);
    ++array->size;
}
}   // namespace f4m_141738eb0

// @f4 0x141738ef0
// hkArrayBase<hkReferencedObject *>::_pushBack   hkarray.inl:274
namespace f4m_141738f00 {
// src: New Vegas reference; FO4 target uses its address-specific name.
typedef void* Element;
template<class T> inline void ConstructWithCopy(T* destination, int count, const T& value) {
 for(int i=0; i<count; ++i) destination[i]=value;
}
struct Allocator;
extern void hkArrayUtil_reserveMore(Allocator&, void*, int);
struct Array {
 Element* data; int count; int capacity;
 void hkArrayBase_pushBack(Allocator& allocator, const Element& value);
};
void Array::hkArrayBase_pushBack(Allocator& allocator, const Element& value) {
 if(count==(capacity&0x3fffffff)) hkArrayUtil_reserveMore(allocator,this,sizeof(Element));
 ConstructWithCopy(data+count,1,value);
 ++count;
}
}   // namespace f4m_141738f00

// @f4 0x141738f40
// hkArrayBase<hkRefPtr<hkReferencedObject> >::_reserve   hkarray.inl:76
namespace f4m_141738f50 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141738f50

// @f4 0x141738f90
// hkArrayBase<hkReferencedObject *>::_reserveExactly   hkarray.inl:65
namespace f4m_141738fa0 {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141738fa0

// @f4 0x141739020
// hkArrayBase<hkRefPtr<hkReferencedObject> >::clear   hkarray.inl:90
namespace f4m_141739030 {
// The same machine code as hkArrayBase<hkRefPtr<hknpAction>>::clear(void) (0x1414d6ba0); the declarations below are named after that copy's types.

// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// src: RTTI (class key)
class hknpAction : public hkReferencedObject {
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void hkArrayBase_clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefPtr<hknpAction>>::hkArrayBase_clear()
{
    hkRefPtr<hknpAction>* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~hkRefPtr<hknpAction>();
    }
    m_size = 0;
}
}   // namespace f4m_141739030

// @f4 0x1417390d0
// hkArray<hkLocalFrame *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417390e0 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate();
};

void BufferStub::hkArray_clearAndDeallocate()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_1417390e0

// @f4 0x141739130
// hkArray<hkReferencedObject *,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141739140 {
struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Free(void *block, unsigned int bytes);
};

extern "C" char hkContainerHeapAllocator_s_alloc;

struct BufferStub
{
    void *data;
    unsigned int size;
    unsigned int capacity;

    // src: reasoned name - frees the block through the shared allocator and marks the buffer unallocated.
    void hkArray_clearAndDeallocate_2();
};

void BufferStub::hkArray_clearAndDeallocate_2()
{
    unsigned int cap = this->capacity;
    this->size = 0;

    if ((int)cap >= 0) {
        AllocatorStub *allocator = (AllocatorStub *)&hkContainerHeapAllocator_s_alloc;
        allocator->Free(this->data, (cap & 0x3fffffff) * 8);
        this->data = 0;
        this->capacity = 0x80000000;
        return;
    }

    this->data = 0;
    this->capacity = 0x80000000;
}
}   // namespace f4m_141739140

// @f4 0x141739190
// hkArray<hkRefPtr<hkReferencedObject>,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1417391a0 {
// An object whose reference count lives in the low half of the word at +8.
struct RefCountedObject_1414d61b0_1417391a0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t unk0A;
};

// The allocator that owns the array's block.
struct Allocator_1414d61b0_1417391a0 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Deallocate(void* block, uint32_t size);
};

extern Allocator_1414d61b0_1417391a0 hkContainerHeapAllocator_s_alloc;

// An array of reference-counted pointers with a capacity whose top bit marks a block it does not own.
struct PointerArray_1414d61b0_1417391a0 {
    RefCountedObject_1414d61b0_1417391a0** data;
    int32_t size;
    int32_t capacity;
};

void hkArray_clearAndDeallocate_3(PointerArray_1414d61b0_1417391a0* array)
{
    RefCountedObject_1414d61b0_1417391a0** items = array->data;
    for (int i = array->size - 1; i >= 0; --i) {
        RefCountedObject_1414d61b0_1417391a0*& slot = items[i];
        RefCountedObject_1414d61b0_1417391a0* object = slot;
        if (object && object->unk0A != 0) {
            long* word = (long*)&object->refCount;
            long oldValue;
            long newValue;
            do {
                oldValue = *word;
                newValue = (((oldValue - 1) ^ oldValue) & 0xFFFF) ^ oldValue;
            } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0) {
                object->DeleteThis();
            }
        }
        slot = 0;
    }
    array->size = 0;
    if (array->capacity >= 0) {
        Allocator_1414d61b0_1417391a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(array->data, (array->capacity & 0x3FFFFFFF) * 8);
    }
    array->data = 0;
    array->capacity = (int32_t)0x80000000;
}
}   // namespace f4m_1417391a0

// @f4 0x141739290
// hkArrayBase<hkReferencedObject *>::copyFromArray   hkarray.inl:119
namespace f4m_1417392a0 {
// Reviewed against this target independently: all instructions and virtual slots agree with local matched task-0837. Distinct address-specific target symbol retained.
// Reference: FNV hkserverprocesshandler.cpp copyFromArray; target has 8-byte elements and returns this.
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void* AllocBytes(int*);virtual void Free(void*,int);};
struct Array {unsigned __int64* data;int count,capacity;Array& hkArrayBase_copyFromArray(Allocator&,const Array&);};
Array& Array::hkArrayBase_copyFromArray(Allocator& allocator,const Array& other){if((capacity&0x3fffffff)<other.count){if(capacity>=0)allocator.Free(data,(capacity&0x3fffffff)*8);int bytes=other.count*8;data=(unsigned __int64*)allocator.AllocBytes(&bytes);capacity=bytes/8;}int n=other.count;count=n;unsigned __int64* d=data;const unsigned __int64* source=other.data;for(int i=0;i<n;++i)d[i]=source[i];return *this;}
}   // namespace f4m_1417392a0

// @f4 0x141739350
// hkArray<hkRefPtr<hkReferencedObject>,hkContainerHeapAllocator>::expandOne   hkarray.h:351
namespace f4m_141739360 {
extern "C" void hkArrayUtil_reserveMore(void* table, void* self, uint32_t stride);
extern "C" char hkContainerHeapAllocator_s_alloc[];

// One stored entry.
// src: reasoned name
struct Element {
    void* value;  // +0x00
};

// A counted array of entries.
// src: reasoned name
struct ElementArray {
    Element* data;    // +0x00
    int32_t count;    // +0x08
    int32_t capacity; // +0x0c
};

// Appends a cleared element and returns it.
// src: reasoned name
Element* AddElement(ElementArray* self)
{
    if (self->count == (self->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, self, 8);
    Element* element = &self->data[self->count];
    if (element != NULL)
        element->value = 0;
    Element* result = &self->data[self->count];
    self->count = self->count + 1;
    return result;
}
}   // namespace f4m_141739360

// @f4 0x1417393b0
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::get   hkpointermap.h:191
namespace f4m_1417393c0 {
typedef unsigned __int64 hkUlong;

enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    bool operator==(hkResultEnum e) const { return m_enum == e; }

    hkResultEnum m_enum;
};

struct hkContainerHeapAllocator;

template<typename KEY>
struct hkMapOperations
{
};

template<typename KEY, typename VAL, typename OPS = hkMapOperations<KEY> >
class hkMapBase
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    hkResult get(KEY key, VAL* out) const;

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};

template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMap : public hkMapBase<KEY, VAL, OPS>
{
};

template<typename K, typename V, typename Allocator>
class hkPointerMap
{
public:
    // Looks key up; on success stores its value in out.
    // src: PC_PDB_2019 0x1417393c0
    hkResult get(K key, V* out) const
    {
        hkUlong tmp;
        if (m_map.get(hkUlong(key), &tmp) == HK_SUCCESS)
        {
            *out = V(tmp);
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    hkMap<hkUlong, hkUlong, hkMapOperations<hkUlong>, Allocator> m_map;
};

class hknpShape;

typedef const hknpShape* ConstShapePtr;
typedef hknpShape* ShapePtr;

template hkResult hkPointerMap<ConstShapePtr, ShapePtr, hkContainerHeapAllocator>::get(ConstShapePtr key, ShapePtr* out) const;
}   // namespace f4m_1417393c0

// @f4 0x141739410
// hknpRagdoll::getBoneIndexOfBody   hknpragdoll.inl:34
namespace f4m_141739420 {
struct hknpBodyId {
	uint32_t m_serialAndIndex;
	bool operator==(const hknpBodyId& o) const { return m_serialAndIndex == o.m_serialAndIndex; }
};

template <class T> struct hkArray {
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	int indexOf(const T& t) const {
		for (int i = 0; i < m_size; ++i) {
			if (m_data[i] == t) return i;
		}
		return -1;
	}
};

class hknpRagdoll {
public:
	int getBoneIndexOfBody(hknpBodyId bodyId) const;
	uint64_t unk00[4];
	hkArray<hknpBodyId> m_bodyIds;
	uint64_t unk30[3];
	hkArray<int> m_boneToBodyMap;
};

// src: PC_PDB_2019 0x141739420
int hknpRagdoll::getBoneIndexOfBody(hknpBodyId bodyId) const
{
	const int bodyIndex = m_bodyIds.indexOf(bodyId);
	if (bodyIndex != -1) {
		for (int i = 0; i < m_boneToBodyMap.m_size; ++i) {
			if (m_boneToBodyMap.m_data[i] == bodyIndex) return i;
		}
	}
	return -1;
}
}   // namespace f4m_141739420

// @f4 0x141739560
// hkPointerMap<hknpShape const *,hknpShape *,hkContainerHeapAllocator>::hasKey   hkpointermap.h:179
namespace f4m_141739570 {
int hkMapBase_findKey(void* object, long long key);

struct Object_141739570 {
    char unk00[0xc];
    int limit;  // 0c
};

// src: reasoned; writes whether hkMapBase_findKey's value stays within the limit to *result and returns result. Name unknown.
bool* hkPointerMap_hasKey(Object_141739570* object, bool* result, long long key)
{
    *result = hkMapBase_findKey(object, key) <= object->limit;
    return result;
}
}   // namespace f4m_141739570

// @f4 0x141739630
// hkArray<hkLocalFrame *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141739640 {
// hkArray_pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack(const uint64_t& t);
}   // namespace f4m_141739640

// @f4 0x141739690
// hkArray<hkReferencedObject *,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_1417396a0 {
// hkArray_pushBack_2: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void hkArray_pushBack_2(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::hkArray_pushBack_2(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::hkArray_pushBack_2(const uint64_t& t);
}   // namespace f4m_1417396a0

// @f4 0x1417396f0
// hkArray<hkRefPtr<hkReferencedObject>,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_141739700 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray32 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserve(hkArray32* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141739700

// @f4 0x141739750
// hkArray<hkReferencedObject *,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_141739760 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray64 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArray_reserveExactly(hkArray64* self, int32_t* res, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, hkContainerHeapAllocator_s_alloc, self, numElem, 8);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace f4m_141739760

// @f4 0x1417397a0
// hkRefPtr<hknpRagdoll>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_1417397b0 {
// Object with a 16-bit reference count packed next to a 16-bit owner count in one 32-bit word.
class PackedRefObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void DeleteThis();  // slot 3

    uint16_t refCount;    // 0x08
    uint16_t ownerCount;  // 0x0a
};

// Smart pointer to a packed-count object.
struct PackedRefPointer
{
    PackedRefObject* object;

    void hkRefPtr_setAndDontIncrementRefCount(PackedRefObject* newObject);
};

// Points at newObject, first dropping one reference on the old object (deleting it on the last).
void PackedRefPointer::hkRefPtr_setAndDontIncrementRefCount(PackedRefObject* newObject)
{
    PackedRefObject* oldObject = object;
    if (oldObject && oldObject != newObject && oldObject->ownerCount)
    {
        long* word = reinterpret_cast<long*>(&oldObject->refCount);
        long oldValue;
        long newValue;
        do
        {
            oldValue = *word;
            newValue = (oldValue & 0xffff0000) | ((oldValue - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
        if ((newValue & 0xffff) == 0)
            oldObject->DeleteThis();
    }
    object = newObject;
}
}   // namespace f4m_1417397b0

// @f4 0x141739810
// hkArray<hkReferencedObject *,hkContainerHeapAllocator>::swap   hkarray.inl:590
namespace f4m_141739820 {
struct DataBlockSwap
{
    uint64_t field00;
    uint32_t field08;
    uint32_t field0c;
};

extern "C" void hkArray_swap(DataBlockSwap* dest, DataBlockSwap* src)
{
    uint64_t src_f00 = src->field00;
    uint64_t dest_f00 = dest->field00;
    dest->field00 = src_f00;
    src->field00 = dest_f00;

    uint32_t src_f08 = src->field08;
    uint32_t dest_f08 = dest->field08;
    dest->field08 = src_f08;
    src->field08 = dest_f08;

    uint32_t src_f0c = src->field0c;
    uint32_t dest_f0c = dest->field0c;
    dest->field0c = src_f0c;
    src->field0c = dest_f0c;
}
}   // namespace f4m_141739820

// @f4 0x141739840
// hkRefPtr<hkLocalFrame>::val   hkrefptr.inl:127
namespace f4m_141739850 {
struct Object_141739850
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t hkRefPtr_val(const Object_141739850* object)
{
    return object->value;
}
}   // namespace f4m_141739850

// @f4 0x141739850
// hkRefPtr<hknpRagdollData>::val   hkrefptr.inl:127
namespace f4m_141739860 {
__int64 hkRefPtr_val_2(const __int64* value)
{
    return *value;
}
}   // namespace f4m_141739860
