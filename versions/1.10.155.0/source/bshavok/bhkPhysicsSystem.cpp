#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "MemoryManager.h"
#include <cstdint>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include "Setting.h"
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x141d83720
// bhkPhysicsSystem::LoadBinary   bhkphysicssystem.cpp:329
namespace f4m_141d83730 {
struct NiStream;
struct hknpPhysicsSystemData;
struct hknpPhysicsSystem;
struct hkReferencedObject;

struct NiObject
{

};

struct bhkPhysicsSystem : NiObject
{
    uint64_t basePadding0;
    uint64_t basePadding8;
    void* spSystemData;
    void* spSystemInstance;
    bool ActivateOnAdd;
};

struct hkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

extern "C" void* hknpPhysicsSystemData_staticClass(void);
extern "C" unsigned int bhkStream_LoadBinary(NiStream& arStream, void*& psystemData, void* hkClass);

static inline void HkRemoveReference(void* p)
{
    hkReferencedObject* o = (hkReferencedObject*)p;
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

void bhkPhysicsSystem_LoadBinary(bhkPhysicsSystem* apThis, NiStream& arStream)
{
    void* psystemData = 0;
    void* hkClass = hknpPhysicsSystemData_staticClass();
    bhkStream_LoadBinary(arStream, psystemData, hkClass);
    void* oldData = apThis->spSystemData;
    void* newData = psystemData;
    if (oldData != nullptr && oldData != newData)
    {
        HkRemoveReference(oldData);
    }
    apThis->spSystemData = newData;
}
}   // namespace f4m_141d83730

// @f4 0x141d837b0
// bhkPhysicsSystem::LinkObject   bhkphysicssystem.cpp:316
namespace f4m_141d837c0 {
void NiObject_LinkObject();

void bhkPhysicsSystem_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141d837c0

// @f4 0x141d837c0
// bhkPhysicsSystem::RegisterStreamables   bhkphysicssystem.cpp:323
namespace f4m_141d837d0 {
void NiObject_RegisterStreamables();

void bhkPhysicsSystem_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141d837d0

// @f4 0x141d837d0
// bhkPhysicsSystem::SaveBinary   bhkphysicssystem.cpp:338
namespace f4m_141d837e0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 hknpPhysicsSystemData_staticClass();
void bhkStream_SaveBinary(unsigned __int64, unsigned __int64, unsigned __int64);

void bhkPhysicsSystem_SaveBinary(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	unsigned __int64 r0 = hknpPhysicsSystemData_staticClass();
	bhkStream_SaveBinary(auiArg1, v0, r0);
}
}   // namespace f4m_141d837e0

// @f4 0x141d83810
// bhkPhysicsSystem::IsEqual   bhkphysicssystem.cpp:353
namespace f4m_141d83820 {
void NiObject_IsEqual();

void bhkPhysicsSystem_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace f4m_141d83820

// @f4 0x141d83b50
// bhkPhysicsSystem::bhkPhysicsSystem   bhkphysicssystem.cpp:202
namespace f4m_141d83b60 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    unsigned char m20; // +0x20
};


extern unsigned char DAT_142e3e648[];
void NiObject_ctor(void*, void*);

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

void* bhkPhysicsSystem_ctor(Object* apArg1, void* apArg2)
{
    NiObject_ctor(apArg1, apArg2);
    apArg1->m0 = DAT_142e3e648;
    if (apArg2 != 0)
    {
        HkAddReference(apArg2);
    }
    apArg1->m10 = apArg2;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace f4m_141d83b60

// @f4 0x141d83c50
// bhkPhysicsSystem::ReleaseInstance   bhkphysicssystem.cpp:231
namespace f4m_141d83c60 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x18.  src: reasoned
struct HavokReferenceOwner_141d83c60 {
    bool ReleaseReference();

    uint8_t unk000[0x18];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer; true when there was one)
bool HavokReferenceOwner_141d83c60::ReleaseReference()
{
    bool had = object != 0;
    if (object)
        object->removeReference();
    object = 0;
    return had;
}
}   // namespace f4m_141d83c60

// @f4 0x141d83cd0
// bhkPhysicsSystem::HasInstanceInWorld   bhkphysicssystem.cpp:240
namespace f4m_141d83ce0 {
struct CollisionShape;
struct ShapeOwner
{
    unsigned char ownerState[0x18];
    const CollisionShape* shape;
};

struct CollisionBody
{
    unsigned char bodyState[0x60];
    const CollisionShape* shape;
};

struct ShapeFilter
{
    unsigned char filterState[0x18];
    const ShapeOwner* owner;

    bool bhkPhysicsSystem_HasInstanceInWorld(const CollisionBody* body) const;
};

bool ShapeFilter::bhkPhysicsSystem_HasInstanceInWorld(const CollisionBody* body) const
{
    return owner && owner->shape == body->shape;
}
}   // namespace f4m_141d83ce0

// @f4 0x141d83cf0
// bhkPhysicsSystem::IsSameInstance   bhkphysicssystem.cpp:655
namespace f4m_141d83d00 {
// src: REASONED compares an unsigned field with the requested or fixed value.
bool QwordAt18Equals(const uint64_t* fields, uint64_t expected) {
    return fields[3] == expected;
}
}   // namespace f4m_141d83d00

// @f4 0x141d83d00
// bhkPhysicsSystem::GetBodyId   bhkphysicssystem.cpp:455
namespace f4m_141d83d10 {
struct Int_141d83d10 {
    int value;
    Int_141d83d10(int v) : value(v) {}
};

struct Owner_141d83d10 {
    char unused0[0x20];
    int* values;
};

struct View_141d83d10 {
    char unused0[0x18];
    Owner_141d83d10* owner;
    Int_141d83d10 bhkPhysicsSystem_GetBodyId(int index) const;
};

// Returns value `index` of the owner's table (+0x20) as a 32-bit value by value, or 0x7FFFFFFF without an owner.
Int_141d83d10 View_141d83d10::bhkPhysicsSystem_GetBodyId(int index) const
{
    Int_141d83d10 result(0x7FFFFFFF);
    if (owner) {
        result.value = owner->values[index];
    }
    return result;
}
}   // namespace f4m_141d83d10

// @f4 0x141d83d30
// bhkPhysicsSystem::ContainsBodyId   bhkphysicssystem.cpp:469
namespace f4m_141d83d40 {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class hknpWorld;
class hknpPhysicsSystemData;
struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    hkRefPtr<const hknpPhysicsSystemData> data;
    hkRefPtr<hknpWorld> world;
    hkArray<hknpBodyId> bodyIds;
};

class bhkWorld {
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);
    void RemovePhysicsSystem(hknpPhysicsSystem& system);
};

class bhkPhysicsSystem : public NiObject {
public:
    hkRefPtr<hknpPhysicsSystemData> data;
    hkRefPtr<hknpPhysicsSystem> instance;
    bool activate;

    bool ContainsBodyId(hknpBodyId id) const;
    bool AddToWorld();
    bool RemoveFromWorld();
};

// src: PC_PDB_2019 0x141d83d40
bool bhkPhysicsSystem::ContainsBodyId(hknpBodyId id) const
{
    bool contains = false;
    if (instance)
        contains = instance->bodyIds.indexOf(id) != -1;
    return contains;
}
}   // namespace f4m_141d83d40

// @f4 0x141d83d80
// bhkPhysicsSystem::accessWorld   bhkphysicssystem.cpp:292
namespace f4m_141d83d90 {
// Private stand-in for bhkPhysicsSystem_accessWorld (Q5 debt): a linked node with the next
// pointer at 0x18.
struct LinkNode {
    char pad0000[0x18];
    LinkNode* next;      // 0x18
};

// One hop further along the chain, when there is one.
LinkNode* bhkPhysicsSystem_accessWorld(LinkNode* self)
{
    LinkNode* o = self->next;
    return o ? o->next : NULL;
}
}   // namespace f4m_141d83d90

// @f4 0x141d83da0
// bhkPhysicsSystem::accessBhkWorld   bhkphysicssystem.cpp:304
namespace f4m_141d83db0 {
// Returns the pointer at +0x6D0 of the object's owner's owner (both at +0x18), or null when either is missing.
void* bhkPhysicsSystem_accessBhkWorld(const char* object)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x18);
    if (owner) {
        const char* root = *reinterpret_cast<const char* const*>(owner + 0x18);
        if (root) {
            return *reinterpret_cast<void* const*>(root + 0x6D0);
        }
    }
    return 0;
}
}   // namespace f4m_141d83db0

// @f4 0x141d83dd0
// bhkPhysicsSystem::getWorld   bhkphysicssystem.cpp:298
namespace f4m_141d83de0 {
struct Obj {
    char m_pad_0x0[0x18];
    char* m_value;
};

void* bhkPhysicsSystem_getWorld(Obj* self) { return self->m_value ? *(void**)(self->m_value + 0x18) : 0; }
}   // namespace f4m_141d83de0

// @f4 0x141d83df0
// bhkPhysicsSystem::getBhkWorld   bhkphysicssystem.cpp:310
namespace f4m_141d83e00 {
// Returns the pointer at +0x6D0 of the owner of the object's owner (each at +0x18), or null without them.
void* bhkPhysicsSystem_getBhkWorld(const char* object)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x18);
    if (owner) {
        const char* root = *reinterpret_cast<const char* const*>(owner + 0x18);
        if (root) {
            return *reinterpret_cast<void* const*>(root + 0x6D0);
        }
    }
    return 0;
}
}   // namespace f4m_141d83e00

// @f4 0x141d83e20
// bhkPhysicsSystem::AddToWorld   bhkphysicssystem.cpp:265
namespace f4m_141d83e30 {
struct NiRTTI;

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI* GetRTTI() const;
};

class hknpWorld;
class hknpPhysicsSystemData;
struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdDiscriminant> {};

class hknpPhysicsSystem : public hkReferencedObject {
public:
    hkRefPtr<const hknpPhysicsSystemData> data;
    hkRefPtr<hknpWorld> world;
    hkArray<hknpBodyId> bodyIds;
};

class bhkWorld {
public:
    void AddPhysicsSystem(hknpPhysicsSystem& system, bool activate);
    void RemovePhysicsSystem(hknpPhysicsSystem& system);
};

class bhkPhysicsSystem : public NiObject {
public:
    hkRefPtr<hknpPhysicsSystemData> data;
    hkRefPtr<hknpPhysicsSystem> instance;
    bool activate;

    bool ContainsBodyId(hknpBodyId id) const;
    bool AddToWorld();
    bool RemoveFromWorld();

    bhkWorld* accessBhkWorld()
    {
        hknpWorld* world = instance ? instance->world.val() : 0;
        return world ? *reinterpret_cast<bhkWorld**>(reinterpret_cast<char*>(world) + 0x6d0) : 0;
    }
};

// src: PC_PDB_2019 0x141d83e30
bool bhkPhysicsSystem::AddToWorld()
{
    if (instance) {
        accessBhkWorld()->AddPhysicsSystem(*instance, activate);
        return true;
    }
    return false;
}
}   // namespace f4m_141d83e30

// @f4 0x141d83e80
// bhkPhysicsSystem::RemoveFromWorld   bhkphysicssystem.cpp:278
namespace f4m_141d83e90 {
// src: PC_PDB_2019 0x141d83e90 (declaration types; members are read and written at byte offsets)

void bhkWorld_RemovePhysicsSystem(uint8_t*, uint8_t*);

struct Acc6d0_uint64_t_141d83e90 {
    uint8_t pad[0x6d0];
    uint64_t f;
    uint64_t Get() const { return f; }
};

bool bhkPhysicsSystem_RemoveFromWorld(uint8_t* self)
{
    uint64_t v0;
    if ((*(uint64_t*)(self + 0x18) != (uint64_t)0)) {
            v0 = (*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x18) != (uint64_t)0) ? ((const Acc6d0_uint64_t_141d83e90*)(*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(self + 0x18) + 0x18)))->Get() : (uint64_t)0;
        if ((v0 != (uint64_t)0)) {
            bhkWorld_RemovePhysicsSystem((uint8_t*)v0, (uint8_t*)*(uint64_t*)(self + 0x18));
            return true;
        } else {
            return false;
        }
    } else {
        return false;
    }
}
}   // namespace f4m_141d83e90

// @f4 0x141d83fa0
// bhkPhysicsSystem::GetBodyCinfo   bhkphysicssystem.cpp:428
namespace f4m_141d83fb0 {
struct Inner
{
    uint8_t pad0[0x40];
    uint8_t* items;
};

struct Outer
{
    uint8_t pad0[0x10];
    Inner* inner;
    uint8_t* bhkPhysicsSystem_GetBodyCinfo(int32_t index);
};

uint8_t* Outer::bhkPhysicsSystem_GetBodyCinfo(int32_t index)
{
    Inner* inner = this->inner;
    return inner->items + (int64_t)index * 3 * 32;
}
}   // namespace f4m_141d83fb0

// @f4 0x141d83fc0
// bhkPhysicsSystem::GetMotionCinfo   bhkphysicssystem.cpp:437
namespace f4m_141d83fd0 {
struct Item_141d83fd0 {
    char bytes[0x70];
};

// Returns the address of 0x70-byte item `index` of the table at +0x30 of the object's owner (+0x10).
Item_141d83fd0* bhkPhysicsSystem_GetMotionCinfo(const char* object, int index)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x10);
    return *reinterpret_cast<Item_141d83fd0* const*>(owner + 0x30) + index;
}
}   // namespace f4m_141d83fd0

// @f4 0x141d83fe0
// bhkPhysicsSystem::GetMaterialCinfo   bhkphysicssystem.cpp:446
namespace f4m_141d83ff0 {
struct Element_141d83ff0
{
    char data[0x50];
};

struct Block_141d83ff0
{
    char pad00[0x10];
    Element_141d83ff0* elements;    // 0x10
};

struct Owner_141d83ff0
{
    char pad00[0x10];
    Block_141d83ff0* block;         // 0x10

    Element_141d83ff0* bhkPhysicsSystem_GetMaterialCinfo(int index);
};

Element_141d83ff0* Owner_141d83ff0::bhkPhysicsSystem_GetMaterialCinfo(int index)
{
    return &block->elements[index];
}
}   // namespace f4m_141d83ff0

// @f4 0x141d84000
// bhkPhysicsSystem::GetConstraintCinfo   bhkphysicssystem.cpp:615
namespace f4m_141d84010 {
struct Item_141d84010 {
    char bytes[0x18];
};

// Returns the address of 0x18-byte item `index` of the table at +0x50 of the object's owner (+0x10).
Item_141d84010* bhkPhysicsSystem_GetConstraintCinfo(const char* object, int index)
{
    const char* owner = *reinterpret_cast<const char* const*>(object + 0x10);
    return *reinterpret_cast<Item_141d84010* const*>(owner + 0x50) + index;
}
}   // namespace f4m_141d84010

// @f4 0x141d84020
// bhkPhysicsSystem::GetNumBodies   bhkphysicssystem.cpp:594
namespace f4m_141d84030 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int bhkPhysicsSystem_GetNumBodies(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x48) : 0; }
}   // namespace f4m_141d84030

// @f4 0x141d84040
// bhkPhysicsSystem::GetNumConstraintCinfo   bhkphysicssystem.cpp:600
namespace f4m_141d84050 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int bhkPhysicsSystem_GetNumConstraintCinfo(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x58) : 0; }
}   // namespace f4m_141d84050

// @f4 0x141d84060
// bhkPhysicsSystem::GetNumMotionCinfo   bhkphysicssystem.cpp:608
namespace f4m_141d84070 {
struct Obj {
    char m_pad_0x0[0x10];
    char* m_value;
};

int bhkPhysicsSystem_GetNumMotionCinfo(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x38) : 0; }
}   // namespace f4m_141d84070

// @f4 0x141d84ee0
// bhkPhysicsSystem::AccessSystemData   bhkphysicssystem.cpp:650
namespace f4m_141d84ef0 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* bhkPhysicsSystem_AccessSystemData(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_141d84ef0

// @f4 0x141d84ef0
// bhkPhysicsSystem::CreateInstanceImpl   bhkphysicssystem.cpp:208
namespace f4m_141d84f00 {
struct Obj {
    char m_pad_0[0x10];
    void* m_v;
};

extern "C" void bhkWorld_CreatePhysicsSystemInstance(unsigned __int64, void*);
void bhkPhysicsSystem_CreateInstanceImpl(Obj* self, unsigned __int64 a) { bhkWorld_CreatePhysicsSystemInstance(a, self->m_v); }
}   // namespace f4m_141d84f00

// @f4 0x141d84f10
// bhkRagdollSystem::LoadBinary   bhkphysicssystem.cpp:663
namespace f4m_141d84f20 {
// src: PC_PDB_2019 0x141d84f20
// bhkRagdollSystem::LoadBinary -- virtual slot 27

class NiStream {};
class hkClass {};

extern "C" hkClass const& hknpRagdollData_staticClass();

namespace bhkStream {
    unsigned int LoadBinary(NiStream& stream, void*& out, hkClass const& klass);
}

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unknown1();
    virtual void unknown2();
    virtual void deleteThisReferencedObject() const;

    union {
        struct {
            unsigned short m_memSizeAndFlags;
            short m_referenceCount;
        };
        mutable volatile long m_sizeAndCount;
    };

    void removeReference() const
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
                deleteThisReferencedObject();
        }
    }
};

class bhkRagdollSystem {
public:
    virtual void LoadBinary(NiStream& arStream);
    char pad[8];
    hkReferencedObject* m_pkSystemData;  // offset 0x10
};

void bhkRagdollSystem::LoadBinary(NiStream& arStream)
{
    void* psystemData = nullptr;
    bhkStream::LoadBinary(arStream, psystemData, hknpRagdollData_staticClass());
    hkReferencedObject* old = static_cast<hkReferencedObject*>(m_pkSystemData);
    hkReferencedObject* fresh = static_cast<hkReferencedObject*>(psystemData);
    if (old && old != fresh)
        old->removeReference();
    m_pkSystemData = fresh;
}
}   // namespace f4m_141d84f20

// @f4 0x141d84fa0
// bhkRagdollSystem::LinkObject   bhkphysicssystem.cpp:686
namespace f4m_141d84fb0 {
void NiObject_LinkObject();

void bhkRagdollSystem_LinkObject(void)
{
    NiObject_LinkObject();
    return;
}
}   // namespace f4m_141d84fb0

// @f4 0x141d84fb0
// bhkRagdollSystem::RegisterStreamables   bhkphysicssystem.cpp:693
namespace f4m_141d84fc0 {
void NiObject_RegisterStreamables();

void bhkRagdollSystem_RegisterStreamables(void)
{
    NiObject_RegisterStreamables();
    return;
}
}   // namespace f4m_141d84fc0

// @f4 0x141d84fc0
// bhkRagdollSystem::SaveBinary   bhkphysicssystem.cpp:672
namespace f4m_141d84fd0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

unsigned __int64 hknpRagdollData_staticClass();
void bhkStream_SaveBinary(unsigned __int64, unsigned __int64, unsigned __int64);

void bhkRagdollSystem_SaveBinary(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned __int64 v0 = apThis->u10;
	unsigned __int64 r0 = hknpRagdollData_staticClass();
	bhkStream_SaveBinary(auiArg1, v0, r0);
}
}   // namespace f4m_141d84fd0

// @f4 0x141d85000
// bhkRagdollSystem::IsEqual   bhkphysicssystem.cpp:700
namespace f4m_141d85010 {
void NiObject_IsEqual();

void bhkRagdollSystem_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace f4m_141d85010

// @f4 0x141d85010
// bhkRagdollSystem::CreateObject   bhkphysicssystem.cpp:679
namespace f4m_141d85020 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the base class of bhkRagdollSystem; its constructor is NiObject_ctor.
class RagdollSystemBase_FUN_141b94ee0
{
public:
    RagdollSystemBase_FUN_141b94ee0() throw();
    virtual ~RagdollSystemBase_FUN_141b94ee0();

    char pad08[0x10 - 0x8];
};

struct RefPtr_141d85020
{
    RefPtr_141d85020() : ptr(0) {}
    void* ptr;
};
struct RagdollLinks_141d85020
{
    RefPtr_141d85020 first;    // 0x10
    RefPtr_141d85020 second;   // 0x18
};

// src: RTTI (class name)
class bhkRagdollSystem : public RagdollSystemBase_FUN_141b94ee0, public RagdollLinks_141d85020
{
public:
    bhkRagdollSystem() throw() : flag(false) {}
    virtual ~bhkRagdollSystem();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return ((MemoryManager*)&DAT_1438cc980)->Allocate(size, 0, false);
    }

    bool flag;      // 0x20
};

bhkRagdollSystem* bhkRagdollSystem_CreateObject()
{
    return new bhkRagdollSystem;
}
}   // namespace f4m_141d85020

// @f4 0x141d85c90
// bhkRagdollSystem::bhkRagdollSystem   bhkphysicssystem.cpp:659
namespace f4m_141d85ca0 {
// src: Havok (hkReferencedObject, reduced: 16-bit reference count in the low half of the word at +8, memory size
// and flags in the high half; a size of 0 marks an object that is never freed)
class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_countAndSize;
                newValue = ((oldValue + 1) ^ oldValue) & 0xffff ^ oldValue;
            } while (_InterlockedCompareExchange(&m_countAndSize, newValue, oldValue) != oldValue);
        }
    }

    union
    {
        mutable volatile long m_countAndSize;   // 08
        struct
        {
            short m_referenceCount;             // 08
            unsigned short m_memSizeAndFlags;   // 0a
        };
    };
};

// src: Havok (hkRefPtr<T>)
template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(T* e)
    {
        if (e)
            e->addReference();
        m_pntr = e;
    }

    T* m_pntr;
};

// src: Havok (hknpPhysicsSystemData / hknpRagdollData, layout only)
class hknpPhysicsSystemData : public hkReferencedObject
{
};

class hknpRagdollData : public hknpPhysicsSystemData
{
};

class hknpPhysicsSystem;

// src: PC_PDB_2019 (NiObject, reduced)
class NiObject
{
public:
    virtual ~NiObject();

protected:
    NiObject();

    unsigned int m_uiRefCount;   // 08
};

// src: PC_PDB_2019 (bhkPhysicsSystem, reduced)
class bhkPhysicsSystem : public NiObject
{
public:
    bhkPhysicsSystem(hknpPhysicsSystemData* apSystemData)
        : spSystemData(apSystemData)
    {
    }
    virtual ~bhkPhysicsSystem();

    hkRefPtr<hknpPhysicsSystemData> spSystemData;   // 10
    hkRefPtr<hknpPhysicsSystem> spSystem;           // 18
};

// src: PC_PDB_2019 (bhkRagdollSystem)
class bhkRagdollSystem : public bhkPhysicsSystem
{
public:
    bhkRagdollSystem(hknpRagdollData& arSystemData);
    virtual ~bhkRagdollSystem();

    bool bAdded;   // 20
};

// src: PC_PDB_2019 0x141d85ca0
bhkRagdollSystem::bhkRagdollSystem(hknpRagdollData& arSystemData)
    : bhkPhysicsSystem(&arSystemData), bAdded(false)
{
}
}   // namespace f4m_141d85ca0

// @f4 0x141d85d90
// bhkRagdollSystem::GetSkeleton   bhkphysicssystem.cpp:791
namespace f4m_141d85da0 {
// Returns the pointer at +0x40 of the object's primary owner (+0x18) or else the one at +0x78 of its secondary owner
// (+0x10); null without either.
void* bhkRagdollSystem_GetSkeleton(const char* object)
{
    const char* primary = *reinterpret_cast<const char* const*>(object + 0x18);
    if (primary) {
        return *reinterpret_cast<void* const*>(primary + 0x40);
    }
    const char* secondary = *reinterpret_cast<const char* const*>(object + 0x10);
    if (secondary) {
        return *reinterpret_cast<void* const*>(secondary + 0x78);
    }
    return 0;
}
}   // namespace f4m_141d85da0

// @f4 0x141d85dc0
// bhkRagdollSystem::GetPoseWorldSpace   bhkphysicssystem.cpp:804
namespace f4m_141d85dd0 {
void** hkaPose_accessUnsyncedPoseModelSpace(void* source);
void hknpRagdoll_getPoseWorldSpace(void* target, void* value);

// Hands the value hkaPose_accessUnsyncedPoseModelSpace finds for the source to the object's owner (+0x18) with hknpRagdoll_getPoseWorldSpace; answers whether
// there was an owner.
bool bhkRagdollSystem_GetPoseWorldSpace(const char* object, void* source)
{
    void* owner = *reinterpret_cast<void* const*>(object + 0x18);
    if (owner) {
        hknpRagdoll_getPoseWorldSpace(owner, *hkaPose_accessUnsyncedPoseModelSpace(source));
        return true;
    }
    return false;
}
}   // namespace f4m_141d85dd0

// @f4 0x141d85e00
// bhkRagdollSystem::CreateUniqueSystem   bhkphysicssystem.cpp:764
namespace f4m_141d85e10 {
void bhkPhysicsSystem_CreateUniqueSystem();

void bhkRagdollSystem_CreateUniqueSystem(void)
{
    bhkPhysicsSystem_CreateUniqueSystem();
    return;
}
}   // namespace f4m_141d85e10

// @f4 0x141d85e10
// bhkRagdollSystem::RemoveSubSystemFromWorld   bhkphysicssystem.cpp:772
namespace f4m_141d85e20 {
void bhkPhysicsSystem_RemoveSubSystemFromWorld();

void bhkRagdollSystem_RemoveSubSystemFromWorld(void)
{
    bhkPhysicsSystem_RemoveSubSystemFromWorld();
    return;
}
}   // namespace f4m_141d85e20

// @f4 0x141d85e20
// bhkRagdollSystem::CreateInstanceImpl   bhkphysicssystem.cpp:756
namespace f4m_141d85e30 {
struct Obj {
    char m_pad_0[0x10];
    void* m_v;
};

extern "C" void bhkWorld_CreateRagdollInstance(unsigned __int64, void*);
void bhkRagdollSystem_CreateInstanceImpl(Obj* self, unsigned __int64 a) { bhkWorld_CreateRagdollInstance(a, self->m_v); }
}   // namespace f4m_141d85e30

// @f4 0x141d87250
// CreateNS_bhkPhysicsSystem::Create   bhkphysicssystem.cpp:348
namespace f4m_141d87260 {
// Same code as 0x14019c020 (matched). Original name unknown.
void bhkPhysicsSystem_CreateObject();

void CreateNS_bhkPhysicsSystem_Create(void)
{
    bhkPhysicsSystem_CreateObject();
    return;
}
}   // namespace f4m_141d87260

// @f4 0x141d87260
// CreateNS_bhkRagdollSystem::Create   bhkphysicssystem.cpp:682
namespace f4m_141d87270 {
// Same code as 0x14019c020 (matched). Original name unknown.
void bhkRagdollSystem_CreateObject();

void CreateNS_bhkRagdollSystem_Create(void)
{
    bhkRagdollSystem_CreateObject();
    return;
}
}   // namespace f4m_141d87270

// @f4 0x141d87300
// Find<hknpMaterialId,ArrayEqualFunctor<hknpMaterialId,hknpMaterialId>,BSScrapArrayAllocator,hknpMaterialId>   bstarrayalg.h:197
namespace f4m_141d87310 {
struct FUN_141d87310_Struct {
    uint64_t unk00;
    uint16_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" uint32_t Find_f(FUN_141d87310_Struct* self, const uint16_t* value, uint32_t start)
{
    uint32_t count = self->size;
    uint32_t index = 0xFFFFFFFF;
    uint32_t i = start;
    if (start < count) {
        do {
            if (index != 0xFFFFFFFF) {
                break;
            }
            if (self->data[i] == *value) {
                index = i;
            }
            ++i;
        } while (i < count);
    }
    return index;
}
}   // namespace f4m_141d87310

// @f4 0x141d87350
// Find<hknpMaterialId,BSScrapArrayAllocator,hknpMaterialId>   bstarrayalg.h:220
namespace f4m_141d87360 {
uint32_t Find_2(uint8_t* arr, const uint16_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint16_t* buf = *reinterpret_cast<const uint16_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_141d87360

// @f4 0x141d873a0
// Find<hknpMotionId,ArrayEqualFunctor<hknpMotionId,hknpMotionId>,BSScrapArrayAllocator,hknpMotionId>   bstarrayalg.h:197
namespace f4m_141d873b0 {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// The array sits after one leading pointer-sized member of the owning class.
// src: reasoned name (shape found on 530 template instantiations)

struct Prefix141d873b0 {
    uint64_t unknown0;
};

struct Arr141d873b0 : Prefix141d873b0, BSTArrayHeapAllocator, BSTArrayBase {};

int Find_3(const Arr141d873b0* self, const uint32_t* key, uint32_t start)
{
    int index = -1;
    for (uint32_t i = start; i < self->size && index == -1; ++i) {
        if (((const uint32_t*)self->data)[i] == *key)
            index = i;
    }
    return index;
}
}   // namespace f4m_141d873b0

// @f4 0x141d873f0
// Find<hknpMotionId,BSScrapArrayAllocator,hknpMotionId>   bstarrayalg.h:220
namespace f4m_141d87400 {
uint32_t Find_4(uint8_t* arr, const uint32_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint32_t* buf = *reinterpret_cast<const uint32_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_141d87400

// @f4 0x141d87440
// Find<hknpMotionPropertiesId,ArrayEqualFunctor<hknpMotionPropertiesId,hknpMotionPropertiesId>,BSScrapArrayAllocator,hknpMotionPropertiesId>   bstarrayalg.h:197
namespace f4m_141d87450 {
struct FUN_141d87310_Struct {
    uint64_t unk00;
    uint16_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" uint32_t Find_5(FUN_141d87310_Struct* self, const uint16_t* value, uint32_t start)
{
    uint32_t count = self->size;
    uint32_t index = 0xFFFFFFFF;
    uint32_t i = start;
    if (start < count) {
        do {
            if (index != 0xFFFFFFFF) {
                break;
            }
            if (self->data[i] == *value) {
                index = i;
            }
            ++i;
        } while (i < count);
    }
    return index;
}
}   // namespace f4m_141d87450

// @f4 0x141d87490
// Find<hknpMotionPropertiesId,BSScrapArrayAllocator,hknpMotionPropertiesId>   bstarrayalg.h:220
namespace f4m_141d874a0 {
uint32_t Find_6(uint8_t* arr, const uint16_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 24);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint16_t* buf = *reinterpret_cast<const uint16_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace f4m_141d874a0

// @f4 0x141d87580
// hkArrayUtil::destruct<hknpShapeScalingUtil::ShapePair>   hkarrayutil.inl:66
namespace f4m_141d87590 {
namespace hkTrait
{
    template <int Value>
    struct TraitBool {};
}

class hknpShape;

template <class Type>
class hkRefPtr
{
    Type* m_pntr;
};

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
        ~ShapePair();

        hkRefPtr<const hknpShape> m_originalShape;
        hkRefPtr<hknpShape> m_newShape;
    };
};

class hkArrayUtil
{
public:
    template <class Type>
    static void destruct(Type* t, int n, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141d87590
template <>
void hkArrayUtil::destruct<hknpShapeScalingUtil::ShapePair>(
    hknpShapeScalingUtil::ShapePair* t, int n, hkTrait::TraitBool<0>)
{
    for (int index = n - 1; index >= 0; --index)
        t[index].~ShapePair();
}
}   // namespace f4m_141d87590

// @f4 0x141d875d0
// hkAllocateStack<hknpShapeScalingUtil::ShapePair>   hkmemoryrouter.h:372
namespace f4m_141d875e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[2]; };

Elem* hkAllocateStack_f(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace f4m_141d875e0

// @f4 0x141d87620
// hkDeallocateStack<hknpShapeScalingUtil::ShapePair>   hkmemoryrouter.h:385
namespace f4m_141d87630 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// The TLS slot holding this thread's scrap heap.  src: reasoned name
extern unsigned long hkMemoryRouter_s_memoryRouter;

// A per-thread bump allocator: blocks grow up from base; top is the next free byte.  src: reasoned name
struct ScrapHeap {
    char pad0[0x10];
    int limit;
    char pad14[0x4];
    char* top;
    char pad20[0x8];
    char* base;
};

void hkLifoAllocator_slowBlockFree(ScrapHeap* heap, void* block, int size);

// An entry of 0x10 bytes.  src: reasoned name
struct Entry10 {
    char data[0x10];
};

// Frees a block of count entries: pops it off the scrap heap when it is the last block, else hands it back.
void hkDeallocateStack_f(Entry10* block, int count)
{
    int size = (count * (int)sizeof(Entry10) + 0x7f) & ~0x7f;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int aligned = (size + 0xf) & ~0xf;
    if (size <= heap->limit && (char*)block + aligned == heap->top && heap->base != (char*)block)
        heap->top = (char*)block;
    else
        hkLifoAllocator_slowBlockFree(heap, block, aligned);
}
}   // namespace f4m_141d87630

// @f4 0x141d87690
// BSScrapArray<hknpMaterialId>::BSScrapArray<hknpMaterialId>   bsscraparray.inl:35
namespace f4m_141d876a0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hknpMaterialId>: a BSTArray<hknpMaterialId, BSScrapArrayAllocator>.
class HknpMaterialIdScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMaterialIdScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMaterialIdScrapArray* HknpMaterialIdScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMaterialId) */);
    return this;
}
}   // namespace f4m_141d876a0

// @f4 0x141d87700
// BSScrapArray<hknpMotionId>::BSScrapArray<hknpMotionId>   bsscraparray.inl:35
namespace f4m_141d87710 {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t count, uint32_t itemSize);

// An array of 32-bit items taken from a scrap heap.
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for count items and returns it.
UintScrapBSTArray* BSScrapArray_ctor(UintScrapBSTArray* array, uint32_t count)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(static_cast<BSTArrayBase*>(array));
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(static_cast<BSTArrayBase*>(array), &functor, count, sizeof(uint32_t));
    return array;
}
}   // namespace f4m_141d87710

// @f4 0x141d87770
// BSScrapArray<hknpMotionPropertiesId>::BSScrapArray<hknpMotionPropertiesId>   bsscraparray.inl:35
namespace f4m_141d87780 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<hknpMotionPropertiesId>: a BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>.
class HknpMotionPropertiesIdScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionPropertiesIdScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionPropertiesIdScrapArray* HknpMotionPropertiesIdScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMotionPropertiesId) */);
    return this;
}
}   // namespace f4m_141d87780

// @f4 0x141d877e0
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::BSTArray<hknpMaterialId,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141d877f0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMaterialId, BSScrapArrayAllocator>
class HknpMaterialIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMaterialIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMaterialIdScrapBSTArray* HknpMaterialIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMaterialId) */);
    return this;
}
}   // namespace f4m_141d877f0

// @f4 0x141d87850
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::BSTArray<hknpMotionId,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141d87860 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMotionId, BSScrapArrayAllocator>
class HknpMotionIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionIdScrapBSTArray* HknpMotionIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 4  /* sizeof(hknpMotionId) */);
    return this;
}
}   // namespace f4m_141d87860

// @f4 0x141d878c0
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_141d878d0 {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
class HknpMotionPropertiesIdScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    HknpMotionPropertiesIdScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
HknpMotionPropertiesIdScrapBSTArray* HknpMotionPropertiesIdScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 2  /* sizeof(hknpMotionPropertiesId) */);
    return this;
}
}   // namespace f4m_141d878d0

// @f4 0x141d87970
// hkLocalArray<hknpShapeScalingUtil::ShapePair>::hkLocalArray<hknpShapeScalingUtil::ShapePair>   hklocalarray.h:35
namespace f4m_141d87980 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// class key unknown (no RTTI)
class hknpShapeScalingUtil {
public:
    // class key unknown (no RTTI)
    struct ShapePair {
        uint8_t data[0x10];  // src: reasoned (the size the code uses)
    };
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<hknpShapeScalingUtil::ShapePair>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpShapeScalingUtil::ShapePair>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141d87980

// @f4 0x141d87ab0
// bhkPhysicsSystem::bhkPhysicsSystem   bhkphysicssystem.h:62
namespace f4m_141d87ac0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};
extern void* DAT_142e3e648[];
void NiObject_ctor(Object* apThis);

Object* bhkPhysicsSystem_ctor_2(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->pVtable = DAT_142e3e648;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_141d87ac0

// @f4 0x141d87ae0
// bhkRagdollSystem::bhkRagdollSystem   bhkphysicssystem.h:175
namespace f4m_141d87af0 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned char u20;
};
void NiObject_ctor(Object* apThis);
extern void* DAT_142e3e7a8[];

Object* bhkRagdollSystem_ctor(Object* apThis)
{
	NiObject_ctor(apThis);
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->pVtable = DAT_142e3e7a8;
	return apThis;
}
}   // namespace f4m_141d87af0

// @f4 0x141d87b70
// BSScrapArray<hknpMaterialId>::~BSScrapArray<hknpMaterialId>
namespace f4m_141d87b80 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87b80

// @f4 0x141d87ba0
// BSScrapArray<hknpMotionId>::~BSScrapArray<hknpMotionId>
namespace f4m_141d87bb0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87bb0

// @f4 0x141d87bd0
// BSScrapArray<hknpMotionPropertiesId>::~BSScrapArray<hknpMotionPropertiesId>
namespace f4m_141d87be0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87be0

// @f4 0x141d87c00
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::~BSTArray<hknpMaterialId,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141d87c10 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87c10

// @f4 0x141d87c30
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::~BSTArray<hknpMotionId,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141d87c40 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87c40

// @f4 0x141d87c60
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::~BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141d87c70 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_3();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_3()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141d87c70

// @f4 0x141d87e20
// hkRefPtr<hknpPhysicsSystem>::~hkRefPtr<hknpPhysicsSystem>   hkrefptr.inl:61
namespace f4m_141d87e30 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace f4m_141d87e30

// @f4 0x141d87e80
// hknpShapeScalingUtil::ShapePair::~ShapePair
namespace f4m_141d87e90 {
// src: RTTI
class hkReferencedObject
{
public:
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void DeleteThisReferencedObject(); // slot 3

    // Drops a reference: the count is the low 16 bits, decremented atomically; objects with no memory size are not counted.
    void RemoveReference()
    {
        if (memSize != 0)
        {
            long previous;
            long next;
            do
            {
                previous = countAndSize;
                next = (((previous - 1) ^ previous) & 0xFFFF) ^ previous;
            } while (_InterlockedCompareExchange(&countAndSize, next, previous) != previous);
            if (static_cast<uint16_t>(next) == 0)
            {
                DeleteThisReferencedObject();
            }
        }
    }

    union
    {
        volatile long countAndSize; // 0x08
        struct
        {
            uint16_t count;   // 0x08
            uint16_t memSize; // 0x0A
        };
    };
};

// src: modding community (Havok hkRefPtr)
struct hkRefPtr_141d87e90
{
    void Release()
    {
        if (object)
        {
            object->RemoveReference();
        }
        object = NULL;
    }

    hkReferencedObject* object;
};

struct Pair_141d87e90
{
    void hknpShapeScalingUtil_ShapePair_dtor();

    hkRefPtr_141d87e90 first;  // 0x00
    hkRefPtr_141d87e90 second; // 0x08
};

// Releases both references and clears them.
void Pair_141d87e90::hknpShapeScalingUtil_ShapePair_dtor()
{
    second.Release();
    first.Release();
}
}   // namespace f4m_141d87e90

// @f4 0x141d87f20
// bhkPhysicsSystem::~bhkPhysicsSystem
namespace f4m_141d87f30 {
struct Object;

struct Object
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

extern long NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8;
};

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

void bhkPhysicsSystem_dtor(Object* apArg1)
{
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    (&apArg1->m18)[0] = 0;
    if (apArg1->m10 != 0)
    {
        HkRemoveReference(apArg1->m10);
    }
    (&apArg1->m10)[0] = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedDecrement(&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141d87f30

// @f4 0x141d87ff0
// hknpRagdollData::operator new   hknpragdoll.h:34
namespace f4m_141d88000 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpRagdollData_op_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace f4m_141d88000

// @f4 0x141d88020
// hknpShapeScalingUtil::ShapePair::operator delete   hknpshapescalingutil.h:27
namespace f4m_141d88030 {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hknpShapeScalingUtil_ShapePair_op_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace f4m_141d88030

// @f4 0x141d88060
// hkRefPtr<hkReferencedObject const >::operator=   hkrefptr.inl:109
namespace f4m_141d88070 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_op_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_141d88070

// @f4 0x141d880f0
// hkRefPtr<hknpPhysicsSystem>::operator=   hkrefptr.inl:109
namespace f4m_141d88100 {
class AtomicPair {
public:
    virtual ~AtomicPair();
    virtual void reserveSlot();
    virtual void growSlot();
    virtual void release();

    union {
        struct {
            unsigned short references;   // 0x08
            unsigned short capacity;     // 0x0A
        };
        volatile long counter;           // 0x08
    };
};

// CandV: mask step forces the 32-bit flip materialization before narrowing.
void hkRefPtr_op_assign_2(AtomicPair** slot, AtomicPair* next)
{
    if (next != NULL && next->capacity != 0) {
        auto counter = &next->counter;
        for (;;) {
            long current = *counter;
            long flipped = (current + 1) ^ current;
            if (_InterlockedCompareExchange(counter, (unsigned short)flipped ^ current, current) == current) {
                break;
            }
        }
    }

    AtomicPair* previous = *slot;
    if (previous != NULL && previous->capacity != 0) {
        auto counter = &previous->counter;
        long updated = 0;
        for (;;) {
            long current = *counter;
            long flipped = (current - 1) ^ current;
            updated = flipped & 0xFFFF;
            updated ^= current;
            if (_InterlockedCompareExchange(counter, updated, current) == current) {
                break;
            }
        }
        if ((unsigned short)updated == 0) {
            previous->release();
        }
    }

    *slot = next;
}
}   // namespace f4m_141d88100

// @f4 0x141d88180
// hkRefPtr<hknpPhysicsSystemData>::operator=   hkrefptr.inl:73
namespace f4m_141d88190 {
struct RefCountedObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void DeleteThis();

    uint16_t refCount;
    uint16_t flags;
};

static inline void IncRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue + 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
}

static inline uint16_t DecRef(RefCountedObject* obj)
{
    long* word = (long*)&obj->refCount;
    long oldValue;
    long newValue;
    do {
        oldValue = *word;
        newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
    } while (_InterlockedCompareExchange(word, newValue, oldValue) != oldValue);
    return (uint16_t)newValue;
}

struct RefPtr_141d88190 {
    RefCountedObject* object;
};

void hkRefPtr_op_assign_3(RefPtr_141d88190* self, RefPtr_141d88190* other)
{
    RefCountedObject* incoming = other->object;
    if (incoming && incoming->flags) {
        IncRef(incoming);
    }
    RefCountedObject* old = self->object;
    if (old && old->flags) {
        if (DecRef(old) == 0) {
            old->DeleteThis();
        }
    }
    self->object = other->object;
}
}   // namespace f4m_141d88190

// @f4 0x141d882d0
// hknpShapeScalingUtil::ShapePair::`scalar deleting destructor'
namespace f4m_141d882e0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShapeScalingUtil_ShapePair_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hknpShapeScalingUtil_ShapePair_scalar_deleting_destructor(void* p, uint32_t flags) {
    hknpShapeScalingUtil_ShapePair_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x10);
    }
    return p;
}
}   // namespace f4m_141d882e0

// @f4 0x141d88320
// bhkPhysicsSystem::`scalar deleting destructor'
namespace f4m_141d88330 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkPhysicsSystem_dtor(void*, int);

void* bhkPhysicsSystem_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkPhysicsSystem_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d88330

// @f4 0x141d88380
// bhkRagdollSystem::`scalar deleting destructor'
namespace f4m_141d88390 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkPhysicsSystem_dtor(void*, int);

void* bhkRagdollSystem_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkPhysicsSystem_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141d88390

// @f4 0x141d883e0
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141d883f0 {
class BSScrapArrayAllocator {
public:
    void* reserved;
    uint16_t* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;

    uint32_t BSTArray_Add(const uint16_t& value);
};

uint32_t BSScrapArrayAllocator::BSTArray_Add(const uint16_t& value) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(uint16_t));
    if (idx != static_cast<uint32_t>(-1)) {
        uint16_t* p = data + idx;
        if (p) *p = value;
    }
    return idx;
}
}   // namespace f4m_141d883f0

// @f4 0x141d88440
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141d88450 {
// The same machine code as BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>,BSScrapArrayAllocator>::Add(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>&) (0x14023eec0); the declarations below are named after that copy's types.

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215 {
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& other)
    {
        value0 = other.value0;
    }

    uint32_t value0;
};
class ScrapHeap;

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSScrapArrayAllocator>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArrayScrap::BSTArray_Add_2(const BSPointerHandleTESObjectREFRBSUntypedPointerHandle215& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPointerHandleTESObjectREFRBSUntypedPointerHandle215*>(data)[index]) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215(item);
    }
    return index;
}
}   // namespace f4m_141d88450

// @f4 0x141d884a0
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141d884b0 {
// hknpMotionPropertiesId
struct HknpMotionPropertiesId {
    HknpMotionPropertiesId(const HknpMotionPropertiesId& other)
    {
        value0 = other.value0;
    }

    uint16_t value0;
};
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const HknpMotionPropertiesId& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HknpMotionPropertiesIdArrayScrap::Add(const HknpMotionPropertiesId& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpMotionPropertiesId));
    if (index != (uint32_t)-1) {
        new (&static_cast<HknpMotionPropertiesId*>(data)[index]) HknpMotionPropertiesId(item);
    }
    return index;
}
}   // namespace f4m_141d884b0

// @f4 0x141d88500
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d88510 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 2);
}
}   // namespace f4m_141d88510

// @f4 0x141d88540
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d88550 {
struct HknpMotionId;  // hknpMotionId
class ScrapHeap;

// BSTArray<hknpMotionId, BSScrapArrayAllocator>
struct HknpMotionIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpMotionIdArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(hknpMotionId) */);
}
}   // namespace f4m_141d88550

// @f4 0x141d88580
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141d88590 {
struct HknpMotionPropertiesId;  // hknpMotionPropertiesId
class ScrapHeap;

// BSTArray<hknpMotionPropertiesId, BSScrapArrayAllocator>
struct HknpMotionPropertiesIdArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpMotionPropertiesIdArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 2  /* sizeof(hknpMotionPropertiesId) */);
}
}   // namespace f4m_141d88590

// @f4 0x141d885c0
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d885d0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d885d0

// @f4 0x141d885f0
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d88600 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d88600

// @f4 0x141d88620
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141d88630 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_3(bool enable);
};

void NiCamera::BSTArray_Clear_3(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141d88630

// @f4 0x141d88680
// bhkPhysicsSystem::GetRTTI   bhkphysicssystem.h:55
namespace f4m_141d88690 {
class NiRTTI;
class bhkPhysicsSystem;
extern const NiRTTI bhkPhysicsSystem_ms_RTTI;

// src: RTTI identifies the receiver of bhkPhysicsSystem_GetRTTI_f. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkPhysicsSystem_GetRTTI(const bhkPhysicsSystem*)
{
    return &bhkPhysicsSystem_ms_RTTI;
}
}   // namespace f4m_141d88690

// @f4 0x141d88690
// bhkRagdollSystem::GetRTTI   bhkphysicssystem.h:169
namespace f4m_141d886a0 {
struct NiRTTI;
extern const NiRTTI bhkRagdollSystem_ms_RTTI;

class bhkRagdollSystem {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkRagdollSystem::GetRTTI() const
{
    return &bhkRagdollSystem_ms_RTTI;
}
}   // namespace f4m_141d886a0

// @f4 0x141d886a0
// bhkWorld::Getbhk   bhkworld.h:417
namespace f4m_141d886b0 {
// Returns the pointer at offset 0x6D0 of the object, or null without an object.
void* bhkWorld_Getbhk(const char* object)
{
    if (object) {
        return *reinterpret_cast<void* const*>(object + 0x6D0);
    }
    return 0;
}
}   // namespace f4m_141d886b0

// @f4 0x141d886b0
// BSTArray<hknpMaterialId,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d886c0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 2);
}
}   // namespace f4m_141d886c0

// @f4 0x141d886f0
// BSTArray<hknpMotionId,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d88700 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace f4m_141d88700

// @f4 0x141d88730
// BSTArray<hknpMotionPropertiesId,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141d88740 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 2);
}
}   // namespace f4m_141d88740

// @f4 0x141d88770
// hkArrayBase<hknpShapeScalingUtil::ShapePair>::_clearAndDeallocate   hkarray.inl:169
namespace f4m_141d88780 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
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

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
    public:
        ~ShapePair();

        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141d88780
template <>
void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hknpShapeScalingUtil::ShapePair>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141d88780

// @f4 0x141d88800
// hkArrayBase<hknpShapeScalingUtil::ShapePair>::_pushBack   hkarray.inl:274
namespace f4m_141d88810 {
class hkMemoryAllocator;

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void virtualSlot1();
    virtual void virtualSlot2();

    void addReference() const
    {
        if (m_flags == 0)
        {
            return;
        }
        for (;;)
        {
            unsigned int oldWord = m_word;
            unsigned int newWord = (oldWord & 0xffff0000u) | ((oldWord + 1u) & 0xffffu);
            if (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<unsigned int*>(&m_word)), newWord, oldWord) == oldWord)
            {
                break;
            }
        }
    }

private:
    union
    {
        struct
        {
            unsigned short m_referenceCount;
            unsigned short m_flags;
        };
        unsigned int m_word;
    };
};

class hknpShape : public hkReferencedObject
{
};

template <class T>
class hkRefPtr
{
public:
    T* m_object;

    hkRefPtr() {}

    __forceinline hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_object != 0)
        {
            other.m_object->addReference();
        }
        m_object = other.m_object;
    }
};

namespace hknpShapeScalingUtil
{
struct ShapePair
{
    hkRefPtr<const hknpShape> m_originalShape;
    hkRefPtr<hknpShape> m_newShape;

    __forceinline ShapePair(const ShapePair& other)
        : m_originalShape(other.m_originalShape), m_newShape(other.m_newShape)
    {
    }
};
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& alloc, const Element& t);
};

// src: PC_PDB_2019 0x141d88810
template <>
void hkArrayBase<hknpShapeScalingUtil::ShapePair>::_pushBack(hkMemoryAllocator& alloc, const hknpShapeScalingUtil::ShapePair& t)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(alloc, this, sizeof(hknpShapeScalingUtil::ShapePair));
    }
    new (m_data + m_size) hknpShapeScalingUtil::ShapePair(t);
    ++m_size;
}
}   // namespace f4m_141d88810

// @f4 0x141d889d0
// hkArrayBase<hknpShapeScalingUtil::ShapePair>::clear   hkarray.inl:90
namespace f4m_141d889e0 {
namespace hknpShapeScalingUtil_ShapePair_dtor
{
// Element destroyed by hkArrayBase::clear(); the namespace fixes the destructor's
// symbol to the address of hknpShapeScalingUtil::ShapePair::~ShapePair.
struct ShapePair
{
    char m_storage[16];
    ~ShapePair();
};
}

template <class T>
struct hkArrayBase
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

// src: PC_PDB_2019 0x141d889e0
template <>
void hkArrayBase<hknpShapeScalingUtil_ShapePair_dtor::ShapePair>::clear()
{
    hknpShapeScalingUtil_ShapePair_dtor::ShapePair* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~ShapePair();
    m_size = 0;
}
}   // namespace f4m_141d889e0

// @f4 0x141d88a20
// hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_141d88a30 {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

class hknpShapeScalingUtil
{
public:
    struct ShapePair
    {
    public:
        ~ShapePair();

        void* unk00;
        void* unk08;
    };
};

// src: PC_PDB_2019 0x141d88a30
template <>
void hkArray<hknpShapeScalingUtil::ShapePair, hkContainerHeapAllocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(hkContainerHeapAllocator::get());
}
}   // namespace f4m_141d88a30

// @f4 0x141d88ab0
// hkArray<hknpShapeScalingUtil::ShapePair,hkContainerHeapAllocator>::pushBack   hkarray.h:345
namespace f4m_141d88ac0 {
extern char hkContainerHeapAllocator_s_alloc[];

extern "C" void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

class hkReferencedObject_d88ac0
{
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();

    void addReference()
    {
        if (((m_memSizeAndRefCount >> 16) & 0xffff) != 0)
        {
            long* word = (long*)&m_memSizeAndRefCount;
            long oldVal, newVal;
            do
            {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        }
    }

    unsigned int m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr& operator=(T* value)
    {
        if (value != 0)
        {
            value->addReference();
        }
        m_pntr = value;
        return *this;
    }

    T* m_pntr;
};

namespace hknpShapeScalingUtil
{
    struct ShapePair
    {
        hkRefPtr<const hkReferencedObject_d88ac0> m_originalShape;
        hkRefPtr<hkReferencedObject_d88ac0> m_newShape;
    };
}

class hkArrayBase_hknpShapeScalingUtil_ShapePair
{
public:
    hknpShapeScalingUtil::ShapePair* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator : public hkArrayBase_hknpShapeScalingUtil_ShapePair
{
public:
    void pushBack(const hknpShapeScalingUtil::ShapePair& e);
};

// src: PC_PDB_2019 0x141d88ac0
void hkArray_hknpShapeScalingUtil_ShapePair_hkContainerHeapAllocator::pushBack(const hknpShapeScalingUtil::ShapePair& e)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (m_size == capacity)
    {
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, this, 16);
    }

    hknpShapeScalingUtil::ShapePair* dest = m_data + (int64_t)m_size;
    if (dest != 0)
    {
        const hkReferencedObject_d88ac0* original = e.m_originalShape.m_pntr;
        if (original != 0)
        {
            if (((original->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&original->m_memSizeAndRefCount;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            }
        }
        const hkReferencedObject_d88ac0* storedOriginal = e.m_originalShape.m_pntr;
        dest->m_originalShape.m_pntr = storedOriginal;

        hkReferencedObject_d88ac0* newShape = e.m_newShape.m_pntr;
        if (newShape != 0)
        {
            if (((newShape->m_memSizeAndRefCount >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&newShape->m_memSizeAndRefCount;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            }
        }
        hkReferencedObject_d88ac0* storedNewShape = e.m_newShape.m_pntr;
        dest->m_newShape.m_pntr = storedNewShape;
    }
    ++m_size;
}
}   // namespace f4m_141d88ac0

// @f4 0x141d88b70
// hkRefPtr<hknpPhysicsSystem>::setAndDontIncrementRefCount   hkrefptr.inl:139
namespace f4m_141d88b80 {
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    virtual void Unk_08();
    virtual void Unk_10();
    virtual void DeleteThis();

    union
    {
        long refCountAndFlags;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_setAndDontIncrementRefCount(RefCountedObject** slot, RefCountedObject* object)
{
    RefCountedObject* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->refCountAndFlags;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->refCountAndFlags, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}
}   // namespace f4m_141d88b80

// @f4 0x142af7a00
// `dynamic initializer for 'bhkPhysicsSystem::ms_RTTI''   bhkphysicssystem.cpp:35
namespace f4m_142af7a10 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkPhysicsSystem_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkPhysicsSystem type by name.  src: STRING "bhkPhysicsSystem"
void init_ms_RTTI()
{
    NiRTTI_ctor(&bhkPhysicsSystem_ms_RTTI, "bhkPhysicsSystem", &NiObject_ms_RTTI);
}
}   // namespace f4m_142af7a10

// @f4 0x142af7a20
// `dynamic initializer for 'bhkRagdollSystem::ms_RTTI''   bhkphysicssystem.cpp:36
namespace f4m_142af7a30 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkRagdollSystem_ms_RTTI;
extern TypeInfo bhkPhysicsSystem_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkRagdollSystem type by name.  src: STRING "bhkRagdollSystem"
void init_ms_RTTI_2()
{
    NiRTTI_ctor(&bhkRagdollSystem_ms_RTTI, "bhkRagdollSystem", &bhkPhysicsSystem_ms_RTTI);
}
}   // namespace f4m_142af7a30

// @f4 0x142af7a40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142af7a50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142af7a50

// @f4 0x142af7a60
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142af7a70 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_146543da4;
extern float DAT_146543da8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_146543da4 = fBS2HkScaleSC_f;
	DAT_146543da8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142af7a70
