#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141d82030
// <lambda_d03840807b42757dc47c0247dac6f857>::<helper_func_cdecl>   bhknpcollisionobject.cpp:1185
namespace f4m_141d82040 {
extern "C" void* bhkNPCollisionObject_GetBody(void* self);
extern "C" void* bhkNPCollisionObject_AccessBody(void* self);

struct Inner_141d82040 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
};

struct Obj_141d82040 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" int lambda_d0384080(Obj_141d82040* self)
{
    void* p = self->unk20;
    if (p != nullptr && *(void**)((uint8_t*)p + 0x18) != nullptr) {
        if (bhkNPCollisionObject_GetBody(self) != nullptr) {
            Inner_141d82040* r = static_cast<Inner_141d82040*>(bhkNPCollisionObject_AccessBody(self));
            r->unk88 = 0;
        }
    }
    return 1;
}
}   // namespace f4m_141d82040

// @f4 0x141d820d0
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:606
namespace f4m_141d820e0 {
struct RefObj_141d820e0 {
    virtual ~RefObj_141d820e0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_141d820e0 {
    RefObj_141d820e0* ptr;

    __forceinline ~NiPtr_141d820e0() {
        RefObj_141d820e0* p = ptr;
        if (p) {
            long c = _InterlockedExchangeAdd(&p->refCount, -1) - 1;
            if (c == 0) {
                p->DeleteThis();
            }
        }
    }

};

struct ScatterEntry_141d820e0 {
    NiPtr_141d820e0 key;
    ScatterEntry_141d820e0* next;

    __forceinline ~ScatterEntry_141d820e0() {
        next = 0;
    }
};

struct AlwaysMatch_141d820e0 {};

struct ScatterTable_141d820e0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d820e0* sentinel;

    bool ConditionalRemoveAt(ScatterEntry_141d820e0* entries, uint32_t hash, const NiPtr_141d820e0* key, AlwaysMatch_141d820e0* pred);
};

// src: PC_PDB_2019 0x141d820e0
bool ScatterTable_141d820e0::ConditionalRemoveAt(ScatterEntry_141d820e0* entries, uint32_t hash, const NiPtr_141d820e0* key, AlwaysMatch_141d820e0* pred) {
    bool removed = false;
    if (entries) {
        ScatterEntry_141d820e0* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            ScatterEntry_141d820e0* prev = 0;
            do {
                if (cur->key.ptr == key->ptr) {
                    ScatterEntry_141d820e0* next = cur->next;
                    removed = true;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->~ScatterEntry_141d820e0();
                    } else {
                        cur->~ScatterEntry_141d820e0();
                        memcpy_s(cur, sizeof(ScatterEntry_141d820e0), next, sizeof(ScatterEntry_141d820e0));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141d820e0

// @f4 0x141d82260
// bhkPhysicsSystem::ForEachBody<<lambda_d03840807b42757dc47c0247dac6f857> >   bhkphysicssystem.h:124
namespace f4m_141d82270 {
// src: PC_PDB_2019 0x141d82270

class bhkNPCollisionObject;

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpBody {
public:
    char unk00[0x88];
    bhkNPCollisionObject* m_userData; // 0x88
};

class hknpBSWorld {
public:
    char unk00[0x20];
    hknpBody* m_bodies;                          // 0x20
    char unk28[0x690 - 0x28];
    mutable hknpThreadSafetyCheck m_threadCheck; // 0x690
};

class ReadScope {
    hknpThreadSafetyCheck& m_check;

public:
    ReadScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadScope() { m_check.releaseReadAccess(); }
};

class hknpBodyId {
public:
    int m_value;
};

class hknpBodyIdArray {
public:
    hknpBodyId* m_data; // 0x20
    int m_size;         // 0x28
    int m_capacityAndFlags;
};

class hknpPhysicsSystem {
public:
    char unk00[0x18];
    hknpBSWorld* m_world; // 0x18
    hknpBodyIdArray m_bodyIds;
};

class bhkPhysicsSystem {
public:
    char unk00[0x18];
    hknpPhysicsSystem* spSystemInstance; // 0x18
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* Getbhk(const hknpBSWorld* world, const hknpBodyId& id)
    {
        if (!world)
            return 0;
        if (id.m_value == 0x7fffffff)
            return 0;
        int index = id.m_value;
        hknpBody* body;
        {
            ReadScope lock(world->m_threadCheck);
            body = &world->m_bodies[index];
        }
        return body->m_userData;
    }
    bool HasInstance() const { return m_physicsSystem && m_physicsSystem->spSystemInstance; }
    const hknpBody* GetBody() const;
    hknpBody* AccessBody();
    char unk00[0x20];
    bhkPhysicsSystem* m_physicsSystem; // 0x20
    unsigned int m_bodyIndex;          // 0x28
};

struct BodyFunctor {
    void operator()(bhkNPCollisionObject* object) const
    {
        if (object && object->HasInstance())
        {
            if (object->GetBody())
                object->AccessBody()->m_userData = 0;
        }
    }
};

void bhkPhysicsSystem_ForEachBody(bhkPhysicsSystem* arSystem)
{
    hknpPhysicsSystem* system = arSystem->spSystemInstance;
    if (!system)
        return;
    BodyFunctor functor;
    for (int i = 0; i < system->m_bodyIds.m_size; i++)
    {
        const hknpBodyId& id = system->m_bodyIds.m_data[i];
        hknpBSWorld* pWorld = arSystem->spSystemInstance->m_world;
        bhkNPCollisionObject* object = pWorld ? bhkNPCollisionObject::Getbhk(pWorld, id) : 0;
        functor(object);
    }
}
}   // namespace f4m_141d82270

// @f4 0x141d823e0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollision   bstscattertable.h:962
namespace f4m_141d823f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

void BSTScatterTableBase_KillTable(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = (uint32_t)apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m8 != zero)
                {
                    ((void (*)(void*, void*))apArg2)(pTable, pTable);
                    Object3* value = pTable->m0;
                    pTable->m8 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement((long*)&value->m8);
                        if (refCount == 0)
                        {
                            value->vf1();
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x10);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, block, 0);
            apArg1->m4 = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        apArg1->m4 = 0;
    }
    int value = apArg1->m4;
    apArg1->m8 = value;
    apArg1->mc = value;
}
}   // namespace f4m_141d823f0

// @f4 0x141d82550
// BSTScatterTableKernel<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollisi   bstscattertable.h:438
namespace f4m_141d82560 {
struct NiGeom_141d82560 {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr_141d82560 {
    NiGeom_141d82560* ptr;
    NiPtr_141d82560(const NiPtr_141d82560& other) : ptr(other.ptr) {
        NiGeom_141d82560* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_141d82560 {
    NiPtr_141d82560 key;
    ScatterEntry_141d82560* next;
    ScatterEntry_141d82560(const NiPtr_141d82560& newKey, ScatterEntry_141d82560* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_141d82560;
extern ScatterEntry_141d82560* BSTScatterTableKernel_GetNewEntry(ScatterTable_141d82560* table, ScatterEntry_141d82560* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, NiGeom_141d82560* key, uint32_t seed);

struct ScatterTable_141d82560 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d82560* sentinel;
    bool SetAt(ScatterEntry_141d82560* entries, uint32_t hash, const NiPtr_141d82560* key);
};

// src: PC_PDB_2019 0x141d82560
bool ScatterTable_141d82560::SetAt(ScatterEntry_141d82560* entries, uint32_t hash, const NiPtr_141d82560* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_141d82560* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d82560(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141d82560* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141d82560* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_141d82560* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141d82560(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d82560), entry, sizeof(ScatterEntry_141d82560));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141d82560(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d82560

// @f4 0x141d826b0
// BSTScatterTableBase<BSTScatterTableTraits<NiPointer<bhkNPCollisionObjectUnlinked>,NiPointer<bhkNPCollisionObjectUnlinked>,BSTSetKeyValuePolicy,BSTScatterTableDefaultHashPolicy<NiPointer<bhkNPCollision   bstscattertable.h:1058
namespace f4m_141d826c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_141d826c0

// @f4 0x141d82740
// BSVisit::TraverseScenegraphNPCollision<<lambda_b43810d0f9ef069b711a12896134cea8> >   bsnodevisitation.h:241
namespace f4m_141d82750 {
class NiNode;

// Scene graph object; AsNode is its fifth virtual function.
class NiAVObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual NiNode* AsNode();

    uint8_t pad08[0xf8];
    struct CollisionObject* collisionObject;  // 0x100
};

// Collision object attached to a scene graph object.
struct CollisionObject
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void* GetBody();

    uint8_t pad08[0x10];
    uint16_t flags;  // 0x18
};

// Scene graph node: children array at 0x128, child count at 0x132.
class NiNode : public NiAVObject
{
public:
    uint8_t pad108[0x20];
    NiAVObject** children;  // 0x128
    uint16_t capacity;      // 0x130
    uint16_t childCount;    // 0x132
};

struct VisitContext;

// Marks every collision object with a body in the subtree (flag 0x40); stops when a visit returns 1.
int BSVisit_TraverseScenegraphNPCollision(NiAVObject* object, VisitContext* context)
{
    uint32_t i = 0;
    int result = 0;
    if (object)
    {
        CollisionObject* collision = object->collisionObject;
        if (collision && collision->GetBody())
            collision->flags |= 0x40;
        NiNode* node = object->AsNode();
        if (node)
        {
            uint32_t count = node->childCount;
            for (; i < count && result != 1; ++i)
            {
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphNPCollision(child, context);
            }
        }
    }
    return result;
}
}   // namespace f4m_141d82750

// @f4 0x141d82970
// bhkNPCollisionObjectUnlinked::LinkExtraData::LinkExtraData
namespace f4m_141d82980 {
extern void* DAT_142e3e168[]; // ??_7LinkExtraData@bhkNPCollisionObjectUnlinked@@6B@
extern uint8_t DAT_143852cf8[];

void NiExtraData_ctor(void* object); // base constructor

#pragma pack(push, 4)
// src: RTTI (bhkNPCollisionObjectUnlinked::LinkExtraData)
struct LinkExtraData_141d82980
{
    LinkExtraData_141d82980* bhkNPCollisionObjectUnlinked_LinkExtraData_ctor(); // constructor

    void**   vtable; // 0x00
    uint8_t  unk08[0x1c];
    struct Link
    {
        void Init()
        {
            unk00 = 0;
            unk0C = DAT_143852cf8;
            unk08 = 0;
            unk1C = 0;
        }

        uint64_t unk00; // 0x24
        uint32_t unk08; // 0x2c
        void*    unk0C; // 0x30
        uint8_t  unk14[8];
        uint64_t unk1C; // 0x40
    } link;
};
#pragma pack(pop)

LinkExtraData_141d82980* LinkExtraData_141d82980::bhkNPCollisionObjectUnlinked_LinkExtraData_ctor()
{
    NiExtraData_ctor(this);
    vtable = DAT_142e3e168;
    link.Init();
    return this;
}
}   // namespace f4m_141d82980

// @f4 0x141d829b0
// bhkNPCollisionObject::bhkNPCollisionObject   bhknpcollisionobject.h:154
namespace f4m_141d829c0 {
// src: PC_PDB_2019 0x141d829c0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_142e3dfd8[];

void* NiCollisionObject_ctor(void* self);

class bhkNPCollisionObject
{
public:
    bhkNPCollisionObject();

    uint8_t base00[0x18];   // NiCollisionObject (constructor 0x142971eb0)
    uint16_t unk18;   // 18
    uint8_t pad1A[0x6];
    struct { uint64_t unk00; } spSystem;   // 20 NiPointer<bhkPhysicsSystem>
    unsigned int uiSystemBodyIdx;   // 28
};

bhkNPCollisionObject::bhkNPCollisionObject()
{
    NiCollisionObject_ctor(this);
    unk18 = 0;
    ((void**)this)[0] = (void*)DAT_142e3dfd8;
    spSystem.unk00 = 0;
    uiSystemBodyIdx = (unsigned int)0xffffffff;
}
}   // namespace f4m_141d829c0

// @f4 0x141d829f0
// bhkNPCollisionObjectBase::bhkNPCollisionObjectBase   bhknpcollisionobject.h:93
namespace f4m_141d82a00 {
// Reference: saved FNV base-constructor/derived-vtable/zero-word constructor pattern; reference names are not target identities.
extern const unsigned char DAT_142e3de68[];
struct Object {const void* vtable;void* field8;void* field10;unsigned short flags;void NiCollisionObject_ctor();Object* bhkNPCollisionObjectBase_ctor();};
Object* Object::bhkNPCollisionObjectBase_ctor(){NiCollisionObject_ctor();vtable=DAT_142e3de68;flags=0;return this;}
}   // namespace f4m_141d82a00

// @f4 0x141d82d70
// bhkNPCollisionObjectUnlinked::LinkExtraData::`scalar deleting destructor'
namespace f4m_141d82d80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkNPCollisionObjectUnlinked_LinkExtraData_dtor(void*, int);

void* bhkNPCollisionObjectUnlinked_LinkExtraData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkNPCollisionObjectUnlinked_LinkExtraData_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d82d80

// @f4 0x141d82dd0
// bhkNPCollisionObject::`scalar deleting destructor'
namespace f4m_141d82de0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkNPCollisionObject_dtor(void*, int);

void* bhkNPCollisionObject_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkNPCollisionObject_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d82de0

// @f4 0x141d82e30
// bhkNPCollisionObjectBase::`scalar deleting destructor'
namespace f4m_141d82e40 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void NiCollisionObject_dtor(void*, int);

void* bhkNPCollisionObjectBase_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    NiCollisionObject_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d82e40

// @f4 0x141d82e90
// bhkNPCollisionObjectUnlinked::`scalar deleting destructor'
namespace f4m_141d82ea0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkNPCollisionObject_dtor(void*, int);

void* bhkNPCollisionObjectUnlinked_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    bhkNPCollisionObject_dtor(apArg1, apArg2);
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
}   // namespace f4m_141d82ea0

// @f4 0x141d82ef0
// bhkNPCollisionProxyObject::`scalar deleting destructor'
namespace f4m_141d82f00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void NiCollisionObject_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* bhkNPCollisionProxyObject_scalar_deleting_destructor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[4]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    NiCollisionObject_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141d82f00
