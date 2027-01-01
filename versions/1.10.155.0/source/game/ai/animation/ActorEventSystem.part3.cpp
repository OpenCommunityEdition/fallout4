#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>
#include <atomic>
#include <stdlib.h>
#include "BSSpinLock.h"

// @f4 0x140f646e0
// ResponseDefinitionMissPolicy<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString>::OnMiss   actoreventsystem.cpp:116
namespace f4m_140f646f0 {
extern "C" void LoadResponseDefinition(__int64, __int64);

void ResponseDefinitionMissPolicy_OnMiss(__int64 a0, __int64 a1, __int64 a2)
{
    
    {
      __int64 v1002;
    
      {
        __int64 v_lh3;
        v1002 = (__int64)((__int64)&v_lh3);
      }
      LoadResponseDefinition((__int64)((((__int64)(a1)))), (__int64)(v1002));
    }
    return;
}
}   // namespace f4m_140f646f0

// @f4 0x140f64700
// PreloadResponsesInitializationPolicy<BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>,BSFixedString>::Initialize   actoreventsystem.cpp:125
namespace f4m_140f64710 {
struct Response_140f64710
{
    virtual ~Response_140f64710();
    volatile long refCount;
    long DecRefCount() throw()
    {
        return _InterlockedDecrement(&refCount);
    }
};

struct ResponsePtr_140f64710
{
    ResponsePtr_140f64710() throw() : ptr(0) {}
    ~ResponsePtr_140f64710() throw()
    {
        if (ptr && ptr->DecRefCount() == 0)
            delete ptr;
    }
    Response_140f64710* ptr;
};

struct NoOpFunctor_140f64710
{
    NoOpFunctor_140f64710() throw() {}
};

void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t initial) throw();

inline uint32_t HashKey_140f64710(const uint64_t& key) throw()
{
    uint32_t crc;
    BSCRC32_GenerateCRC(crc, key, 0);
    return crc;
}

struct ScatterTable_140f64710
{
    uint8_t data[0x20];
    void* entries;

    __declspec(noalias) bool BSTScatterTableKernel_SetAt(void* apEntries, uint32_t hash, const uint64_t& key, const ResponsePtr_140f64710& value, NoOpFunctor_140f64710& functor) throw();
    void BSTScatterTableBase_Rehash() throw();

    bool Insert(const uint64_t& key, const ResponsePtr_140f64710& value) throw()
    {
        uint32_t hash = HashKey_140f64710(key);
        NoOpFunctor_140f64710 functor;
        while (!BSTScatterTableKernel_SetAt(entries, hash, key, value, functor))
            BSTScatterTableBase_Rehash();
        return true;
    }
};

struct MapBase_140f64710
{
    virtual ~MapBase_140f64710();
};

struct MapObject_140f64710 : MapBase_140f64710, ScatterTable_140f64710
{
};

struct MapLookup_140f64710
{
    MapObject_140f64710* map;
};

extern uint64_t FixedStrings_strActorResponse;
extern uint64_t FixedStrings_strPlayerResponse;

__declspec(noalias) bool LoadResponseDefinition_2(const uint64_t& name, const MapLookup_140f64710& lookup, ResponsePtr_140f64710& response) throw();

struct Policy_140f64710
{
    void Initialize(MapObject_140f64710& arMapToInitialize) throw();
};

// src: PC_PDB_2019 0x140f64710
void Policy_140f64710::Initialize(MapObject_140f64710& arMapToInitialize) throw()
{
    MapLookup_140f64710 mapLookup;
    mapLookup.map = &arMapToInitialize;
    ResponsePtr_140f64710 sploadedResponse;

    if (LoadResponseDefinition_2(FixedStrings_strActorResponse, mapLookup, sploadedResponse))
        arMapToInitialize.Insert(FixedStrings_strActorResponse, sploadedResponse);

    if (LoadResponseDefinition_2(FixedStrings_strPlayerResponse, mapLookup, sploadedResponse))
        arMapToInitialize.Insert(FixedStrings_strPlayerResponse, sploadedResponse);
}
}   // namespace f4m_140f64710

// @f4 0x140f648b0
// HandlerCreationMissPolicy<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString>::OnMiss   actoreventsystem.cpp:141
namespace f4m_140f648c0 {
// HandlerCreationMissPolicy_OnMiss: creates an object of the given kind through its registered creator and
// stores it in the output pointer; returns whether an object was produced.

struct CreatedObject
{
    virtual void DeleteThis(unsigned int a_flags);

    long refCount;
};

struct CreatedPtr
{
    CreatedPtr& operator=(CreatedObject* a_rhs)
    {
        CreatedObject* old = ptr;
        if (a_rhs != old) {
            if (a_rhs) {
                _InterlockedIncrement(&a_rhs->refCount);
            }
            ptr = a_rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis(1);
            }
        }
        return *this;
    }

    CreatedObject* ptr;
};

class ObjectCreator
{
public:
    virtual void Unk_00();
    virtual CreatedObject* Create();
};

struct CreatorRegistry
{
    ObjectCreator* BSTFactoryManager_GetFactory(void* a_kind);
};

struct ObjectFactory
{
    bool HandlerCreationMissPolicy_OnMiss(void* a_kind, CreatedPtr* a_out);
    CreatorRegistry* BSTSingletonImplicit_QInstance();
};

bool ObjectFactory::HandlerCreationMissPolicy_OnMiss(void* a_kind, CreatedPtr* a_out)
{
    CreatedObject* created = 0;
    ObjectCreator* creator = BSTSingletonImplicit_QInstance()->BSTFactoryManager_GetFactory(a_kind);
    if (creator) {
        created = creator->Create();
    }
    *a_out = created;
    return a_out->ptr != 0;
}
}   // namespace f4m_140f648c0

// @f4 0x140f64950
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1505
namespace f4m_140f64960 {
struct HashKey {
    uint32_t value;
};

struct HashEntry {
    uint64_t key;
    uint64_t value;
    uint64_t link;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    HashEntry* entries;
};

struct VisitState {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    void* field_20;
};

struct VisitOwner {
    uint64_t field_00;
    VisitState state;
};

void BSCRC32_GenerateCRC(HashKey* hash, uint64_t key, uint32_t flags);
bool BSTScatterTableKernel_SetAt_2(VisitState* state, void* context, uint32_t hash, HashEntry* entry, uint64_t* value, void* out);
void BSTScatterTableBase_Rehash_2(VisitState* state);

static inline bool IsEmpty(const HashEntry* current, const HashEntry* end) {
    return current < end && current->link == 0;
}

static inline void VisitEntry(VisitState* state, HashEntry* current, uint64_t* value) {
    HashKey hash;
    BSCRC32_GenerateCRC(&hash, current->key, 0);
    uint32_t hashValue = hash.value;
    uint8_t discarded;
    if (!BSTScatterTableKernel_SetAt_2(state, state->field_20, hashValue, current, value, &discarded)) {
        do {
            BSTScatterTableBase_Rehash_2(state);
        } while (!BSTScatterTableKernel_SetAt_2(state, state->field_20, hashValue, current, value, &discarded));
    }
}

// Walks the occupied entries of a table, visiting each one.
void BSTScatterTableBase_ForEachImpl(HashTable* table, VisitOwner** ownerRef) {
    HashEntry* last = 0;
    HashEntry* current = 0;
    HashEntry* end = 0;
    if (table->entries != 0) {
        current = table->entries;
        end = table->entries + table->capacity;
        while (IsEmpty(current, end)) {
            ++current;
        }
    }
    if (table->entries != 0) {
        last = table->entries + table->capacity;
    }
    while (current != last) {
        VisitEntry(&(*ownerRef)->state, current, &current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
}
}   // namespace f4m_140f64960

// @f4 0x140f65d20
// BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>::BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>   bsresponse.h:51
namespace f4m_140f65d30 {
extern char DAT_142d4bc60;

struct RefCounted_140f65d30 {
    void* vtable;
    long refCount;
};

struct Object_140f65d30 {
    void* vtable;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10[8];
    uint8_t unk18[0x28];
    RefCounted_140f65d30* unk40;
};

void BSTScatterTableBase_ctor(void* dest, uint32_t count);
void BSTScatterTableBase_ForEachImpl(void* source, void** out);

Object_140f65d30* BSResponse_ctor(Object_140f65d30* self, uint8_t* source, RefCounted_140f65d30** ref)
{
    uint8_t* src = source + 8;
    self->unk08 = 0;
    self->vtable = &DAT_142d4bc60;
    uint32_t count = *(uint32_t*)(src + 4) - *(uint32_t*)(src + 8);
    uint8_t* dest = (uint8_t*)self + 0x10;
    BSTScatterTableBase_ctor(dest + 8, count);
    void* local = dest;
    BSTScatterTableBase_ForEachImpl(src, &local);
    RefCounted_140f65d30* r = *ref;
    self->unk40 = r;
    r = *ref;
    if (r)
        _InterlockedIncrement(&r->refCount);
    return self;
}
}   // namespace f4m_140f65d30

// @f4 0x140f65e30
// BSTHashMap<BSFixedString,BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable>::BSTHashMap<BSFixedString,BSTSmartPointer<IHandlerFunctor<Actor,   bsthashmap.h:457
namespace f4m_140f65e40 {
struct Object {
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct SourceDetail {
    uint8_t unknown000[4];
    int32_t unknown004;
    int32_t unknown008;
};

struct Source {
    uint8_t unknown000[8];
    SourceDetail unknown008;
};

struct Context {
    Object* object;
};

void BSTScatterTableBase_ctor(void* detail, int32_t amount);
void BSTScatterTableBase_ForEachImpl(void* detail, Context* context);

Object* BSTHashMap_ctor(Object* object, Source* source)
{
    SourceDetail* detail = &source->unknown008;
    BSTScatterTableBase_ctor(&object->unknown008, detail->unknown004 - detail->unknown008);
    Context context;
    context.object = object;
    BSTScatterTableBase_ForEachImpl(detail, &context);
    return object;
}
}   // namespace f4m_140f65e40

// @f4 0x140f65eb0
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<IHandlerFuncto   bsthashmap.inl:16
namespace f4m_140f65ec0 {
// A slot of the scatter table (key + value + chain link); only its addresses
// are handled here.
struct BSTScatterTableEntry;

// Scatter table that backs a BSTHashMap, subobject at offset 8 of the map.
struct BSTScatterTableBase
{
    uint32_t m_lock;                  // +0x00
    uint32_t uiSize;                  // +0x04  slots in the table
    uint32_t uiFree;                  // +0x08  slots still unused
    uint32_t m_good;                  // +0x0C
    uint64_t m_sentinel;              // +0x10
    uint64_t m_reserved;              // +0x18
    BSTScatterTableEntry* m_entries;  // +0x20
};

// BSTHashMapBase<BSFixedString, BSTSmartPointer<IHandlerFunctor<...>>>  // src: PDB 1.10.155
struct BSTHashMapBase
{
    uint64_t m_reserved;          // +0x00
    BSTScatterTableBase m_table;  // +0x08
};

// Copy functor: the source table applies it to every stored entry, copying the
// entry into the map it points at.
struct CopyKV
{
    BSTHashMapBase* pMap;
};

// Builds the empty table for aCopy->uiSize - aCopy->uiFree slots.
void BSTScatterTableBase_ctor(BSTScatterTableBase* aTable, uint32_t aCount);
// Copies every entry of aSource into aCopy->pMap.
void BSTScatterTableBase_ForEachImpl(BSTScatterTableBase* aSource, const CopyKV* aCopy);

// BSTHashMapBase copy constructor  // src: PDB 1.10.155
BSTHashMapBase* BSTHashMapBase_ctor(BSTHashMapBase* aThis, const BSTHashMapBase* aRhs)
{
    BSTScatterTableBase* src = const_cast<BSTScatterTableBase*>(&aRhs->m_table);
    BSTScatterTableBase_ctor(&aThis->m_table, src->uiSize - src->uiFree);

    CopyKV copy;
    copy.pMap = aThis;
    BSTScatterTableBase_ForEachImpl(src, &copy);
    return aThis;
}
}   // namespace f4m_140f65ec0

// @f4 0x140f66270
// BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>::~BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>   bsresponse.h:54
namespace f4m_140f66280 {
struct ResponseAction;
struct ResponseEntry;
struct ResponseKey;

struct ActionDispatch
{
    ResponseAction* (*destroy)(ResponseAction* action, uint32_t flags);
};

struct ResponseAction
{
    const ActionDispatch* dispatch;
    volatile long references;
};

struct ResponseTable
{
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResponseEntry* chainEnd;
    void* allocator;
    ResponseEntry* entries;
};

struct ActorResponse
{
    const void* dispatch;
    void* owner;
    void* filters;
    ResponseTable responses;
    ResponseAction* defaultAction;
};

extern const char DAT_142d4bc60;
extern const char DAT_142d4bc50;

void BSTScatterTableKernel_NoOpFunctor(ResponseKey* key, ResponseAction** action);
void BSTScatterTableBase_KillTable_2(ResponseTable* table, void (*onRemove)(ResponseKey*, ResponseAction**), bool releaseStorage);

void BSResponse_dtor(ActorResponse* response)
{
    response->dispatch = &DAT_142d4bc60;
    ResponseAction* action = response->defaultAction;
    if (action && !_InterlockedDecrement(&action->references))
        action->dispatch->destroy(action, 1);

    BSTScatterTableBase_KillTable_2(&response->responses, BSTScatterTableKernel_NoOpFunctor, true);
    response->dispatch = &DAT_142d4bc50;
}
}   // namespace f4m_140f66280

// @f4 0x140f66520
// BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140f66530 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140f66530

// @f4 0x140f66560
// BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_140f66570 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_op_assign_2(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140f66570

// @f4 0x140f66600
// BSTHashMapBase<BSTHashMapTraits<BSFixedString,BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSTDefaultScatterTable<BSFixedString,BSTSmartPointer<IHandlerFuncto   bsthashmap.h:435
namespace f4m_140f66610 {
void BSTScatterTableBase_SetAtImpl_2(void*);

int BSTHashMapBase_CopyKV_op_call(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    BSTScatterTableBase_SetAtImpl_2(v1);
    return 1;
}
}   // namespace f4m_140f66610

// @f4 0x140f66630
// `anonymous namespace'::MapResponseLookup::operator()   actoreventsystem.cpp:99
namespace f4m_140f66640 {
// Hash map owner: the table header (bucket mask at +4, chain sentinel at +0x10) starts at
// +0x08 and its bucket array pointer sits at +0x20 inside the table (+0x28 in the owner).

struct HashTable
{
    char unknown[0x20];
    void* entries; // bucket array operated on by BSTScatterTableKernel_GetAt_2
};

struct HashMapOwner
{
    char unknown[8];
    HashTable table;
};

void BSCRC32_GenerateCRC(unsigned int* out, void* value, unsigned int seed);
bool BSTScatterTableKernel_GetAt_2(HashTable* table, void* entries, unsigned int hash, void** key, void** valueCell);

// Hashes the pointer stored at *key (seed 0) and forwards the pair to the table op.
inline bool InsertEntry(HashTable* table, void** key, void** valueCell)
{
    unsigned int hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    return BSTScatterTableKernel_GetAt_2(table, table->entries, hash, key, valueCell);
}

void MapResponseLookup_op_call(HashMapOwner** self, void** key, void** valueCell)
{
    HashMapOwner* owner = *self;
    InsertEntry(&owner->table, key, valueCell);
}
}   // namespace f4m_140f66640

// @f4 0x140f66690
// BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>::`scalar deleting destructor'
namespace f4m_140f666a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d4bc50[];
extern unsigned char DAT_142d4bc60[];
extern unsigned char DAT_1438cc980[];
void* BSTScatterTableBase_KillTable_2(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BSResponse_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d4bc60;
    if (apArg1->m40 != 0)
    {
        Object2* value = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m8) == 0)
        {
            value->vf0(1);
        }
    }
    BSTScatterTableBase_KillTable_2(&apArg1->m18, BSTScatterTableKernel_NoOpFunctor, 1);
    apArg1->m0 = DAT_142d4bc50;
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
}   // namespace f4m_140f666a0

// @f4 0x140f66810
// DoNothingUnhandledPolicy<BSFixedString>::`scalar deleting destructor'
namespace f4m_140f66820 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

template <class T> class DoNothingUnhandledPolicy;

// src: RTTI (.?AV?$DoNothingUnhandledPolicy@VBSFixedString@@@@)
template <>
class DoNothingUnhandledPolicy<BSFixedString> {
public:
    virtual ~DoNothingUnhandledPolicy() {}
};

// src: RTTI (slot 0 of DoNothingUnhandledPolicy<BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DoNothingUnhandledPolicy<BSFixedString>* object, unsigned int flags)
{
    object->DoNothingUnhandledPolicy<BSFixedString>::~DoNothingUnhandledPolicy();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f66820

// @f4 0x140f66940
// BSTCreateFactoryManager<BSFixedString,IHandlerFunctor<Actor,BSFixedString>,256>::Create   bstcreatefactory.h:79
namespace f4m_140f66950 {
class BSFixedString;
class FactoryManager_140f66950;

class FactoryCreator_140f66950
{
public:
    virtual ~FactoryCreator_140f66950();
    virtual void* Create();
};

FactoryManager_140f66950* BSTSingletonImplicit_QInstance();
FactoryCreator_140f66950* BSTFactoryManager_GetFactory(FactoryManager_140f66950* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140f66950(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140f66950* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140f66950

// @f4 0x140f66ac0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,IBSTCreator<IHandlerFunctor<Actor,BSFixedString> > const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTSt   bstscattertable.h:1133
namespace f4m_140f66ad0 {
// BSTScatterTableBase_GetAtImpl: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* entries;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_140f66ad0

// @f4 0x140f66b60
// BSTFactoryManager<BSFixedString,IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >,256,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_140f66b70 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140f66b70 { uint64_t key; void* value; Entry_140f66b70* next; };

struct Table_140f66b70 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140f66b70* sentinel;
    uint8_t pad18[0x1800];
    Entry_140f66b70* entries;

    __forceinline Entry_140f66b70* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140f66b70* result = 0;
        if (entries) {
            Entry_140f66b70* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140f66b70 {
    uint8_t pad0[0x8];
    Table_140f66b70 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140f66b70(Owner_140f66b70* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140f66b70* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140f66b70

// @f4 0x140f66d00
// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >,256,BSTSingletonImplicit> >::QInstance   bstsingleton.h:412
namespace f4m_140f66d10 {
// src: PC_PDB_2019 0x140f66d10
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class Actor; template<class Owner,class Name> class IHandlerFunctor;
class BSFixedString { const char* m_data; };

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
extern char DAT_14379b728;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14379b728), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >, 256, BSTSingletonImplicit> HandlerFactory;

extern unsigned int DAT_145ad49d8;
extern uint32_t DAT_145ad6208;
extern HandlerFactory DAT_145ad49e0;
void QInstance_10_destroy_instance();

template <>
HandlerFactory& BSTSingletonImplicit<HandlerFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145ad49d8;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145ad49d8, 1, 0);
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
                uiBarrier = DAT_145ad49d8;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145ad6208 & 1))
    {
        DAT_145ad6208 |= 1;
        new (&DAT_145ad49e0) HandlerFactory;
        atexit(QInstance_10_destroy_instance);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145ad49d8 = 2;
    }
    return DAT_145ad49e0;
}
}   // namespace f4m_140f66d10

// @f4 0x140f67130
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHas   bstscattertable.h:1077
namespace f4m_140f67140 {
struct HashMap_140f67140
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_2(HashMap_140f67140* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_2(HashMap_140f67140* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140f67140* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_2(map);
}
}   // namespace f4m_140f67140

// @f4 0x140f67250
// BSTObjectDictionary<BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>,BSFixedString,HandlerCreationMissPolicy,NoInitializationPolicy>::getObjectDefinition   bstobjectdictionary.h:79
namespace f4m_140f67260 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);     // BSSpinLock::Lock

// Holds the spin lock for its scope.
struct BSAutoLock_140f67260
{
    explicit BSAutoLock_140f67260(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock_140f67260() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t data, uint32_t seed) throw();    // CRC32 of a 64-bit value

class Registry_140f67260
{
public:
    bool BSTObjectDictionary_getObjectDefinition(const uint64_t* key, void* value);
    bool HandlerCreationMissPolicy_OnMiss(const uint64_t* key, void* value) throw();

    char pad00[0x20];
    struct Map
    {
        bool BSTScatterTableKernel_GetAt_4(void* entries, uint32_t hash, const uint64_t* key, void* value) throw();
        void BSTScatterTableBase_SetAtImpl_2(const uint64_t* key, void* value) throw();

        char pad00[0x20];
        void* entries;      // 0x20
    } map;                  // 0x20
    BSSpinLock lock;        // 0x48
};

// Adds the key's value under the lock: an existing entry is updated in place; otherwise HandlerCreationMissPolicy_OnMiss decides whether to insert.
bool Registry_140f67260::BSTObjectDictionary_getObjectDefinition(const uint64_t* key, void* value)
{
    bool result = true;
    BSAutoLock_140f67260 guard(&lock);
    uint32_t hash;
    BSCRC32_GenerateCRC(hash, *key, 0);
    Map& table = map;
    if (!table.BSTScatterTableKernel_GetAt_4(table.entries, hash, key, value))
    {
        if (HandlerCreationMissPolicy_OnMiss(key, value))
            table.BSTScatterTableBase_SetAtImpl_2(key, value);
        else
            result = false;
    }
    return result;
}
}   // namespace f4m_140f67260

// @f4 0x142ab3350
// `anonymous namespace'::`dynamic initializer for 'ResponseDefinitionRootDirSC''   actoreventsystem.cpp:24
namespace f4m_142ab3360 {
struct BSFixedString;
extern BSFixedString ResponseDefinitionRootDirSC_f;
void BSFixedString_ctor_2(BSFixedString* string, const char* text);
void destroy_ResponseDefinitionRootDirSC();
int atexit_f(void (*function)());

// Builds the global "Meshes/Responses/" string and schedules its release.  src: STRING "Meshes/Responses/"
int init_ResponseDefinitionRootDirSC()
{
    BSFixedString_ctor_2(&ResponseDefinitionRootDirSC_f, "Meshes/Responses/");
    return atexit_f(destroy_ResponseDefinitionRootDirSC);
}
}   // namespace f4m_142ab3360

// @f4 0x142be72d0
// `anonymous namespace'::`dynamic atexit destructor for 'ResponseDefinitionRootDirSC''
namespace f4m_142be72e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ResponseDefinitionRootDirSC_f;
void BSFixedString_dtor(void *object);

void destroy_ResponseDefinitionRootDirSC() { BSFixedString_dtor(&ResponseDefinitionRootDirSC_f); }
}   // namespace f4m_142be72e0

// @f4 0x142be72e0
// `BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >,256,BSTSingletonImplicit> >::QInstance'::`10'::`dynamic atexit destructor for 'instance''
namespace f4m_142be72f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145ad49e8;
void BSTScatterTableBase_dtor(void *object);

void QInstance_10_destroy_instance() { BSTScatterTableBase_dtor(&DAT_145ad49e8); }
}   // namespace f4m_142be72f0
