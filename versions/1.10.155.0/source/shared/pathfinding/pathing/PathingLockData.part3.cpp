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
