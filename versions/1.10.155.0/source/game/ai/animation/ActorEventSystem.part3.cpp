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
