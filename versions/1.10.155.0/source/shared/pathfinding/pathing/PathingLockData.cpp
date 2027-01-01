#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <windows.h>
#include <cstdint>

// @f4 0x140779c00
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140779c10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140779c10

// @f4 0x140779c50
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140779c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140779c60

// @f4 0x140779ca0
// PathingLockData::PathingLockData   pathinglockdata.cpp:31
namespace f4m_140779cb0 {
struct Member18
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned int u10;
	char pad14[0x4];
	Member18 k18;
	volatile unsigned char u40;
};
extern void* DAT_142cffd78[];
void ActorLockData_ctor(void* apThis);

Object* PathingLockData_ctor(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142cffd78;
	apThis->u10 = 0;
	ActorLockData_ctor(&apThis->k18);
	apThis->u40 = 1;
	return apThis;
}
}   // namespace f4m_140779cb0

// @f4 0x140779ce0
// PathingLockData::PathingLockData   pathinglockdata.cpp:38
namespace f4m_140779cf0 {
uint8_t* InitializeFields0And8And10And18And20(uint8_t* fields) throw();

struct RefHolder_140779cf0
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

struct Found_140779cf0
{
    uint8_t pad[0x20];
    RefHolder_140779cf0 holder;     // 0x20
};

struct Temp_FUN_14030afc0
{
    ~Temp_FUN_14030afc0() throw();
    uint8_t data[0x30];
};

Temp_FUN_14030afc0* ActorLockData_ctor_2(Temp_FUN_14030afc0* self, Found_140779cf0* found) throw();
void ActorLockData_op_assign(void* dest, Temp_FUN_14030afc0* src) throw();
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* id, Found_140779cf0** out) throw();

struct Head_140779cf0
{
    Head_140779cf0() throw() : field08(0) {}
    uint32_t field08;               // 0x08
};

class PathingLockData : public Head_140779cf0
{
public:
    PathingLockData(const uint32_t* id, bool locked) throw();
    virtual void Dummy0();

    uint32_t pad0c;
    uint32_t field10;               // 0x10
    uint32_t pad14;
    uint8_t fields18[0x28];         // 0x18
    bool locked;                    // 0x40
};

PathingLockData::PathingLockData(const uint32_t* id, bool lockedFlag) throw() : field10(*id)
{
    InitializeFields0And8And10And18And20(fields18);
    locked = lockedFlag;
    Found_140779cf0* found = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(id, &found);
    Found_140779cf0* f = found;
    if (f)
    {
        {
            Temp_FUN_14030afc0 tmp;
            ActorLockData_op_assign(fields18, ActorLockData_ctor_2(&tmp, f));
        }
        RefHolder_140779cf0* h = &f->holder;
        if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
            h->Destroy();
    }
}
}   // namespace f4m_140779cf0

// @f4 0x140779da0
// PathingLockData::~PathingLockData   pathinglockdata.cpp:47
namespace f4m_140779db0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142cffd78[];
void ActorLockData_dtor(void* apThis);
extern void* DAT_142cffd38[];

void PathingLockData_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142cffd78;
	ActorLockData_dtor(&apThis->k18);
	apThis->pVtable = DAT_142cffd38;
}
}   // namespace f4m_140779db0

// @f4 0x140779de0
// PathingLockData::GetType   pathinglockdata.cpp:62
namespace f4m_140779df0 {
void BSCRC32_GenerateCRC(uint32_t* id, const char* name, void* a, void* b);

// Reasoned: the id registered for "PathingLockData".
uint32_t PathingLockData_GetType(void* unused)
{
    uint32_t id;
    BSCRC32_GenerateCRC(&id, "PathingLockData", NULL, NULL);
    return id;
}
}   // namespace f4m_140779df0

// @f4 0x140779e10
// PathingLockData::GetClassType   pathinglockdata.cpp:53
namespace f4m_140779e20 {
uint64_t BSCRC32_GenerateCRC(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142cffe38[];

uint32_t PathingLockData_GetClassType()
{
    uint32_t outputValue1;
    BSCRC32_GenerateCRC(reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(DAT_142cffe38), 0, 0);
    const uint32_t value2 = outputValue1;
    return value2;
}
}   // namespace f4m_140779e20

// @f4 0x140779e40
// PathingLockData::Copy   pathinglockdata.cpp:69
namespace f4m_140779e50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142cffd78[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);
void ActorLockData_ctor(void*);
void ActorLockData_op_assign(void*, void*);

struct Source {
    uint8_t pad0[0x10];
    uint32_t value;
};

void* PathingLockData_Copy(Source* src)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    uint8_t* mem = (uint8_t*)MemoryManager_Allocate(DAT_1438cc980, 0x48, 0, false);
    uint8_t* obj;
    if (mem)
    {
        *(uint32_t*)(mem + 8) = 0;
        ((void**)mem)[0] = (void*)DAT_142cffd78;
        *(uint32_t*)(mem + 0x10) = 0;
        ActorLockData_ctor(mem + 0x18);
        mem[0x40] = 1;
        obj = mem;
    }
    else
    {
        obj = nullptr;
    }
    *(uint32_t*)(obj + 0x10) = src->value;
    ActorLockData_op_assign(obj + 0x18, (uint8_t*)src + 0x18);
    return obj;
}
}   // namespace f4m_140779e50

// @f4 0x140779ee0
// PathingLockData::CanTraverse   pathinglockdata.cpp:81
namespace f4m_140779ef0 {
// Reasoned: calls the fourth virtual with a zero value.
class FUN_140779ef0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Apply(void* arg, float* value); // 0x18

    void PathingLockData_CanTraverse(void* arg);
};

void FUN_140779ef0_Object::PathingLockData_CanTraverse(void* arg)
{
    float value = 0.0f;
    Apply(arg, &value);
}
}   // namespace f4m_140779ef0

// @f4 0x140779f10
// PathingLockData::CanTraverse   pathinglockdata.cpp:91
namespace f4m_140779f20 {
// Reasoned: virtual 0x10 with an output flag that starts false.
class FUN_140779f20_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void* Query(void* a, void* b, bool* found); // 0x10

    void* PathingLockData_CanTraverse_2(void* a, void* b);
};

void* FUN_140779f20_Object::PathingLockData_CanTraverse_2(void* a, void* b)
{
    bool found = false;
    return Query(a, b, &found);
}
}   // namespace f4m_140779f20

// @f4 0x14077a1f0
// PathingLockData::Read   pathinglockdata.cpp:170
namespace f4m_14077a200 {
extern uint32_t BSUntypedPointerHandle_hNull;

struct Handle_14077a200
{
    uint32_t value;                     
};

struct Object_14077a200
{
    uint64_t unk00;                     
};

struct Record_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint16_t unk18;                     
    uint8_t formType;                   
};

struct Block_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint64_t unk10;                     
    uint64_t unk18;                     
    uint64_t unk20;                     
};

struct Stream_14077a200
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50(bool& value);
    virtual void unk58();
    virtual void unk60(uint32_t& value);
};

struct Part_14077a200
{
    uint64_t unk00;                     
    uint64_t unk08;                     
    uint32_t hActor;                    
    uint32_t unk14;                     
    Block_14077a200 LockData;   
    bool bRespectMinUse;                

// src: PC_PDB_2019 0x14077a200
    void PathingLockData_Read(Stream_14077a200* arStream);
};

Record_14077a200* TESForm_GetFormByNumericID(uint32_t id);
Handle_14077a200* Actor_GetActorHandle(Object_14077a200* actor, Handle_14077a200* handle);
Block_14077a200* ActorLockData_ctor(Block_14077a200* p);
void ActorLockData_op_assign(void* dest, const void* src);
void ActorLockData_dtor(void* p);

void Part_14077a200::PathingLockData_Read(Stream_14077a200* arStream)
{
    hActor = BSUntypedPointerHandle_hNull;
    ((Part_14077a200*)this)[0].bRespectMinUse = true;

    bool bhasActor = false;
    arStream->unk50(bhasActor);
    if (bhasActor)
    {
        uint32_t uiactorID = 0;
        arStream->unk60(uiactorID);

        Record_14077a200* form = TESForm_GetFormByNumericID(uiactorID);
        if (form != 0)
        {
            Object_14077a200* actor = (form->formType == 0x41) ? (Object_14077a200*)form : 0;
            if (actor != 0)
            {
                Handle_14077a200 handle;
                hActor = Actor_GetActorHandle(actor, &handle)->value;

                Block_14077a200 lockData;
                Block_14077a200* lockDataPtr = ActorLockData_ctor(&lockData);
                ActorLockData_op_assign(&LockData, lockDataPtr);
                ActorLockData_dtor(&lockData);
            }
        }
        arStream->unk50(bRespectMinUse);
    }
}
}   // namespace f4m_14077a200

// @f4 0x14077a2d0
// <lambda_e07504755619e65f92929c9c8636be25>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14077a2e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e0750475_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077a2e0

// @f4 0x14077a350
// <lambda_c80716561122c04fb234618c4b949bbd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14077a360 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_c8071656_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14077a360

// @f4 0x14077a400
// <lambda_c93e1adae2a07a1a0684198a07b8bf03>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14077a410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c93e1ada_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14077a410

// @f4 0x14077a450
// <lambda_c93e1adae2a07a1a0684198a07b8bf03>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14077a460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c93e1ada(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14077a460

// @f4 0x14077a4d0
// <lambda_b8eaf45be5dfc516deed936b43205f50>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14077a4e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_b8eaf45b_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14077a4e0

// @f4 0x14077a4f0
// <lambda_b8eaf45be5dfc516deed936b43205f50>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14077a500 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b8eaf45b(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14077a500

// @f4 0x14077a520
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:962
namespace f4m_14077a530 {
typedef void (*VisitFn)(void* key, void* val);

void BSTScatterTableBase_KillTable(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_14077a530

// @f4 0x14077a5b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:438
namespace f4m_14077a5c0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_14077a5c0

// @f4 0x14077a720
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:1058
namespace f4m_14077a730 {
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);
bool BSTScatterTableKernel_SetAt(char* map, void* entries, unsigned int hash, unsigned int* key, void* value, bool* inserted);
void BSTScatterTableBase_Rehash(char* map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl(char* map, unsigned int* key, void* value, bool* inserted)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_2(&hashOut, *key, 0);
    const unsigned int hash = hashOut;
    while (!BSTScatterTableKernel_SetAt(map, *(void**)(map + 0x618), hash, key, value, inserted))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_14077a730

// @f4 0x14077a7d0
// AutoRegisterCreator<PathingLockData,BSTSmartPointerPathingFactoryManager<BSPathingLockData,64> >::AutoRegisterCreator<PathingLockData,BSTSmartPointerPathingFactoryManager<BSPathingLockData,64> >   bstcreatefactory.h:124
namespace f4m_14077a7e0 {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingLockData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > : public BSTDerivedCreator<PathingLockData, BSPathingLockData > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingLockData>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingLockData, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >(key)
{
}
}   // namespace f4m_14077a7e0

// @f4 0x14077a820
// AutoRegisterFactory<BSTDerivedCreator<PathingLockData,BSPathingLockData>,BSTSmartPointerPathingFactoryManager<BSPathingLockData,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingLockData,BSPathingLo   bstfactory.h:205
namespace f4m_14077a830 {
class BSPathingLockData;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingLockData;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<BSPathingLockData>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingLockData, BSPathingLockData >, BSTSmartPointerPathingFactoryManager<BSPathingLockData, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingLockData>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_14077a830

// @f4 0x14077aa60
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:1024
namespace f4m_14077aa70 {
void BSTScatterTableKernel_NoOpFunctor(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void BSTScatterTableBase_dtor(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                BSTScatterTableKernel_NoOpFunctor(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_14077aa70

// @f4 0x14077aba0
// AutoRegisterCreator<PathingLockData,BSTSmartPointerPathingFactoryManager<BSPathingLockData,64> >::`scalar deleting destructor'
namespace f4m_14077abb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffdc0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffdc0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14077abb0

// @f4 0x14077abf0
// AutoRegisterFactory<BSTDerivedCreator<PathingLockData,BSPathingLockData>,BSTSmartPointerPathingFactoryManager<BSPathingLockData,64> >::`scalar deleting destructor'
namespace f4m_14077ac00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffdc0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffdc0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14077ac00

// @f4 0x14077ac40
// BSTDerivedCreator<PathingLockData,BSPathingLockData>::`scalar deleting destructor'
namespace f4m_14077ac50 {
class BSPathingLockData;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingLockData, BSPathingLockData>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingLockData>* BSTDerivedCreator_PathingLockData_BSPathingLockData_ScalarDeletingDestructor(IBSTCreator<BSPathingLockData>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingLockData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_14077ac50

// @f4 0x14077ac90
// BSTScatterTableEntry<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_14077aca0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14077aca0

// @f4 0x14077ace0
// IBSTCreator<BSPathingLockData>::`scalar deleting destructor'
namespace f4m_14077acf0 {
class BSPathingLockData;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI (IBSTCreator<BSPathingLockData> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingLockData>* IBSTCreator_BSPathingLockData_ScalarDeletingDestructor(IBSTCreator<BSPathingLockData>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingLockData>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14077acf0

// @f4 0x14077ad30
// BSPathingLockData::`scalar deleting destructor'
namespace f4m_14077ad40 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffd38;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSPathingLockData_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffd38;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14077ad40

// @f4 0x14077ad80
// PathingLockData::`scalar deleting destructor'
namespace f4m_14077ad90 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct PathingLockList;

void ActorLockData_dtor(PathingLockList* list) throw();

// Container of lock entries released by its destructor.
struct PathingLockList
{
    uint8_t data[0x10];

    ~PathingLockList() { ActorLockData_dtor(this); }
};

// Base of pathing lock data.
class BSPathingLockData
{
public:
    virtual ~BSPathingLockData() {}

    uint8_t pad08[0x10];
};

// Pathing lock data owning a list of locks.
class PathingLockData : public BSPathingLockData
{
public:
    ~PathingLockData() throw() {}

    PathingLockData* PathingLockData_scalar_deleting_destructor(uint32_t flags);

    PathingLockList locks;  // 0x18
};

// Deleting destructor: destroys the object and frees it when asked to.
PathingLockData* PathingLockData::PathingLockData_scalar_deleting_destructor(uint32_t flags)
{
    this->PathingLockData::~PathingLockData();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_14077ad90

// @f4 0x14077ae20
// BSTDerivedCreator<PathingLockData,BSPathingLockData>::Create   bstcreatefactory.h:110
namespace f4m_14077ae30 {
struct MemoryManager;
struct PathingLockStorage;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void ActorLockData_ctor(PathingLockStorage* storage) throw();

struct PathingLockStorage
{
    void* entries;
    uint64_t capacity;
    void* pendingEntries;
    uint64_t pendingCapacity;
    uint32_t count;

    PathingLockStorage() throw() { ActorLockData_ctor(this); }
};

struct RefCountedPathingData
{
    virtual void DeleteThis();
    uint32_t referenceCount;

    RefCountedPathingData() throw() : referenceCount(0) {}
};

struct PathingLockData : RefCountedPathingData
{
    virtual void DeleteThis();
    uint32_t ownerThread;
    PathingLockStorage storage;
    bool enabled;

    PathingLockData() throw() : ownerThread(0), enabled(true) {}
};

PathingLockData* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(PathingLockData), 0, false);
    return new (memory) PathingLockData;
}
}   // namespace f4m_14077ae30

// @f4 0x14077aeb0
// BSTDerivedCreator<PathingLockData,BSPathingLockData>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingLockData_DESTRUCTOR_DECLARED")
namespace f4m_14077aec0 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingLockData_DESTRUCTOR_DECLARED
#define BSPathingLockData_DESTRUCTOR_DECLARED
class BSPathingLockData {
public:
    virtual ~BSPathingLockData();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSPathingLockData* product)
{
    delete product;
}
}   // namespace f4m_14077aec0
#pragma pop_macro("BSPathingLockData_DESTRUCTOR_DECLARED")

// @f4 0x14077aed0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:211
namespace f4m_14077aee0 {
void BSTScatterTableKernel_DestructEntry(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14077aee0

// @f4 0x14077aee0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:236
namespace f4m_14077aef0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14077aef0

// @f4 0x14077af90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:148
namespace f4m_14077afa0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14077afa0

// @f4 0x14077afa0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingLockData>,64,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_14077afb0 {
// src: PC_PDB_2019 0x14077afb0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingLockData>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingLockData;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143744f78;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143744f78), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingLockData>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a06e00;
extern uint32_t DAT_145a07438;
extern FactoryInstance DAT_145a06e10;
void QInstance_10_destroy_instance();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a06e00;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a06e00, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a06e00;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a07438 & 1))
    {
        DAT_145a07438 |= 1;
        new (&DAT_145a06e10) FactoryInstance;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a06e00 = 2;
    }
    return DAT_145a06e10;
}
}   // namespace f4m_14077afb0

// @f4 0x14077b0d0
// BSTFactoryManager<unsigned int,IBSTCreator<BSPathingLockData>,64,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_14077b0e0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_2(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_2(&member, first, &second);
    return true;
}
}   // namespace f4m_14077b0e0

// @f4 0x14077b0f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:916
namespace f4m_14077b100 {
struct Entry_14077b100
{
    uint32_t key;       // 0x00
    uint32_t pad04;
    uint64_t value;     // 0x08
    void* next;         // 0x10
};

struct Table_14077b100
{
    uint32_t pad00;
    uint32_t capacity;      // 0x04
    uint32_t freeCount;     // 0x08
    uint32_t lastFree;      // 0x0c
    uint64_t pad10;
    Entry_14077b100 inlineEntries[0x40];    // 0x18
    Entry_14077b100* entries;               // 0x618

    void BSTScatterTableBase_Rehash();
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed) throw();
void BSTScatterTableKernel_SetAt_2(Table_14077b100* table, Entry_14077b100* entries, uint32_t hash, Entry_14077b100* entry) throw();

// Doubles the capacity (0x40 initially), switches back to the inline storage and re-inserts the old entries.
void Table_14077b100::BSTScatterTableBase_Rehash()
{
    uint32_t oldCapacity = capacity;
    Entry_14077b100* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 0x40;
    entries = inlineEntries;
    capacity = newCapacity;
    freeCount = newCapacity;
    lastFree = newCapacity;
    if (entries && newCapacity)
    {
        Entry_14077b100* entry = entries;
        for (uint32_t i = newCapacity; i > 0; --i, ++entry)
            entry->next = 0;
    }
    if (oldEntries && oldCapacity)
    {
        uint32_t remaining = oldCapacity;
        do
        {
            --remaining;
            if (oldEntries->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, oldEntries->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, oldEntries);
            }
            ++oldEntries;
        } while (remaining);
    }
}
}   // namespace f4m_14077b100

// @f4 0x14077b1b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsi   bstscattertable.h:370
namespace f4m_14077b1c0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_14077b1c0

// @f4 0x14077b300
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingLockData> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:1077
namespace f4m_14077b310 {
struct BSTScatterTableEntry;
struct IBSTCreatorBase;

// Tag type telling the insert step that the replaced value is discarded.
struct NoOpPreviousValueFunctor
{
};

// BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BSPathingLockData> const*,
//   BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
//   BSTStaticHashMapBase<...>::Allocator, 64> >   // src: PDB 1.10.155
class BSTScatterTableBase
{
public:
    // src: PDB 1.10.155
    bool SetAtImpl(uint32_t* a_key, IBSTCreatorBase* const* a_value);

private:
    // the insert kernel (size, free count, last-free slot, terminator) and the inline 64-entry storage
    uint8_t m_kernelAndStorage[0x618];
    BSTScatterTableEntry* pTable;  // 0x618, the entry array the kernel inserts into
};

extern void BSCRC32_GenerateCRC_2(uint32_t* a_crc, uint32_t a_data, uint32_t a_seed);  // BSCRC32::GenerateCRC
extern bool BSTScatterTableKernel_SetAt(BSTScatterTableBase* a_table, BSTScatterTableEntry* a_entries, uint32_t a_hash,
                          uint32_t* a_key, IBSTCreatorBase* const* a_value,
                          NoOpPreviousValueFunctor& a_prevValueFunctor);
extern void BSTScatterTableBase_Rehash(BSTScatterTableBase* a_table);

bool BSTScatterTableBase::SetAtImpl(uint32_t* a_key, IBSTCreatorBase* const* a_value)
{
    // the CRC goes through an out-parameter; the hash kept for the retry survives the calls
    uint32_t hash;
    {
        uint32_t crc;
        BSCRC32_GenerateCRC_2(&crc, *a_key, 0);
        hash = crc;
    }

    NoOpPreviousValueFunctor prevValueFunctor;
    bool result = BSTScatterTableKernel_SetAt(this, this->pTable, hash, a_key, a_value, prevValueFunctor);
    while (!result) {
        BSTScatterTableBase_Rehash(this);
        result = BSTScatterTableKernel_SetAt(this, this->pTable, hash, a_key, a_value, prevValueFunctor);
    }
    return result;
}
}   // namespace f4m_14077b310

// @f4 0x142a65850
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a65860 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a65860

// @f4 0x142a65870
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a65880 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a65880

// @f4 0x142a65890
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a658a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a658a0

// @f4 0x142a658a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a658b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a658b0

// @f4 0x142a658c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a658d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a658d0

// @f4 0x142a658e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a658f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a658f0

// @f4 0x142a65900
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a65910 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a65910

// @f4 0x142a65920
// `dynamic initializer for 'registerPathingLockData''   pathinglockdata.cpp:25
namespace f4m_142a65930 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x618];
    void* m618; // +0x618
};

extern unsigned char DAT_142cffe00[];
extern unsigned char DAT_142cffe20[];
extern void* registerPathingLockData_f;
unsigned char BSTScatterTableKernel_SetAt(Object2*, void*, int, void*, void*, void*);
Object* BSTSingletonImplicit_QInstance();
void* BSTScatterTableBase_Rehash(Object2*);
void* BSCRC32_GenerateCRC(void*, const char*, int, int);
void* BSCRC32_GenerateCRC_2(void*, int, int);
void atexit_f(void (*)());
void destroy_registerPathingLockData();

void init_registerPathingLockData()
{
    {
        int tmp;
        int tmp2;
        void* tmp3;
        int tmp4;
        BSCRC32_GenerateCRC(&tmp, "PathingLockData", 0, 0);
        tmp2 = tmp;
        registerPathingLockData_f = DAT_142cffe00;
        tmp3 = &registerPathingLockData_f;
        Object* result2 = (Object*)BSTSingletonImplicit_QInstance();
        Object2* __restrict sub = (Object2*)&result2->m8;
        BSCRC32_GenerateCRC_2(&tmp4, tmp2, 0);
        int value5 = tmp4;
        unsigned char result4 = BSTScatterTableKernel_SetAt(sub, (&sub->m618)[0], tmp4, &tmp2, &tmp3, &tmp);
        if (result4 == 0)
        {
            unsigned char result6;
            do
            {
                BSTScatterTableBase_Rehash(sub);
                result6 = BSTScatterTableKernel_SetAt(sub, sub->m618, value5, &tmp2, &tmp3, &tmp);
            } while (result6 == 0);
        }
    }
    registerPathingLockData_f = DAT_142cffe20;
    atexit_f(destroy_registerPathingLockData);
}
}   // namespace f4m_142a65930

// @f4 0x142a65a10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a65a20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a06df4;
extern float DAT_145a06df8;

void bhkConvert_init_vBS2HkScaleSC()
{
    const float defaultValue = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = defaultValue;
    DAT_145a06df4 = defaultValue;
    DAT_145a06df8 = defaultValue;
}
}   // namespace f4m_142a65a20

// @f4 0x142a65a40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a65a50 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a06de4;
extern float DAT_145a06de8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a06de4 = fHk2BSScaleSC;
    DAT_145a06de8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a65a50

// @f4 0x142bbe160
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbe170 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bbe170() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbe170

// @f4 0x142bbe200
// `BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingLockData>,64,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142bbe210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a06e18;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145a06e18); }
}   // namespace f4m_142bbe210

// @f4 0x142bbe210
// `dynamic atexit destructor for 'registerPathingLockData''
namespace f4m_142bbe220 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cffdc0;
extern void* registerPathingLockData_f;

void destroy_registerPathingLockData()
{
    registerPathingLockData_f = &DAT_142cffdc0;
}
}   // namespace f4m_142bbe220
