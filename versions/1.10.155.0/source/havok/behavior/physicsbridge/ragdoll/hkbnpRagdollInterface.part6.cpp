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
