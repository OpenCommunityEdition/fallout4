#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f3b130
// MovementMessageActorCollision::MovementMessageActorCollision   movementmessageactorcollision.cpp:30
namespace f4m_140f3b140 {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessageActorCollision : RC { virtual ~MovementMessageActorCollision(); unsigned int pad0c; W<unsigned int> m10; MovementMessageActorCollision(); };
// src: RTTI
MovementMessageActorCollision::MovementMessageActorCollision() : m10(0) {}
}   // namespace f4m_140f3b140

// @f4 0x140f3b150
// MovementMessageActorCollision::MovementMessageActorCollision   movementmessageactorcollision.cpp:39
namespace f4m_140f3b160 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
};

struct Arg1
{
	unsigned int u0;
};

extern void* DAT_142d48498[];

Object* MovementMessageActorCollision_ctor(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142d48498;
	apThis->u10 = apArg1->u0;
	return apThis;
}
}   // namespace f4m_140f3b160

// @f4 0x140f3b170
// MovementMessageActorCollision::~MovementMessageActorCollision   movementmessageactorcollision.cpp:45
namespace f4m_140f3b180 {
struct DispatchObject140f3b180 { const void* dispatch; };
extern const char DAT_142d48498[];
void MovementMessage_dtor(DispatchObject140f3b180* self);

void MovementMessageActorCollision_dtor(DispatchObject140f3b180* self)
{
    self->dispatch = DAT_142d48498;
    MovementMessage_dtor(self);
}
}   // namespace f4m_140f3b180

// @f4 0x140f3b190
// MovementMessageActorCollision::GetType   movementmessageactorcollision.cpp:52
namespace f4m_140f3b1a0 {
extern uint32_t icrc;
extern uint32_t DAT_145ad3b0c;

uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);

uint32_t MovementMessageActorCollision_GetType()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageActorCollision", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140f3b1a0

// @f4 0x140f3b1e0
// MovementMessageActorCollision::GetClassType   movementmessageactorcollision.cpp:60
namespace f4m_140f3b1f0 {
extern uint32_t icrc;
extern uint32_t DAT_145ad3b0c;

uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);

uint32_t MovementMessageActorCollision_GetClassType()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageActorCollision", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140f3b1f0

// @f4 0x140f3b230
// MovementMessageActorCollision::Write   movementmessageactorcollision.cpp:69
namespace f4m_140f3b240 {
class MovementMessageActorCollision;

// src: RTTI (slot 3 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessageActorCollision_Write(MovementMessageActorCollision* object)
{
}
}   // namespace f4m_140f3b240

// @f4 0x140f3b240
// MovementMessageActorCollision::Read   movementmessageactorcollision.cpp:77
namespace f4m_140f3b250 {
class MovementMessageActorCollision;

// src: RTTI (slot 4 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessageActorCollision_Read(MovementMessageActorCollision* object)
{
}
}   // namespace f4m_140f3b250

// @f4 0x140f3b250
// MovementMessageActorCollision::FixupNumericID   movementmessageactorcollision.cpp:85
namespace f4m_140f3b260 {
class MovementMessageActorCollision;

// src: RTTI (slot 5 of MovementMessageActorCollision's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementMessageActorCollision_FixupNumericID(MovementMessageActorCollision* object)
{
}
}   // namespace f4m_140f3b260

// @f4 0x140f3b260
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<MovementMessage> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:438
namespace f4m_140f3b270 {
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
}   // namespace f4m_140f3b270

// @f4 0x140f3b3d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<MovementMessage> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:1058
namespace f4m_140f3b3e0 {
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
}   // namespace f4m_140f3b3e0

// @f4 0x140f3b830
// MovementMessage::`scalar deleting destructor'
namespace f4m_140f3b840 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

void MovementMessage_dtor(MovementMessage* object);  // MovementMessage's destructor

// src: RTTI (slot 0 of MovementMessage's vtable, .?AVMovementMessage@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementMessage* object, unsigned int flags)
{
    MovementMessage_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b840

// @f4 0x140f3b890
// MovementMessageActorCollision::`scalar deleting destructor'
namespace f4m_140f3b8a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageActorCollision, vtable slot 0 is its scalar deleting destructor)
class MovementMessageActorCollision
{
public:
	virtual ~MovementMessageActorCollision() { MovementMessage_dtor(this); }

	void* MovementMessageActorCollision_scalar_deleting_destructor(unsigned int flags);
};

void* MovementMessageActorCollision::MovementMessageActorCollision_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementMessageActorCollision::~MovementMessageActorCollision();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3b8a0

// @f4 0x140f3b920
// BSTDerivedCreator<MovementMessageActorCollision,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_140f3b930 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct MessageHeader {
    MessageHeader() : type(0) {}

    uint32_t type;
};

struct ActorRef {
    ActorRef() : handle(0) {}

    uint32_t handle;
};

class MovementMessageActorCollision : public MessageHeader {
public:
    MovementMessageActorCollision() {}
    virtual ~MovementMessageActorCollision();

    static void* operator new(size_t size) { return GetMemoryManager()->Allocate(size, 0, false); }
    static void operator delete(void* memory);

    uint32_t unk0c;
    ActorRef actor;
};

// Creates an actor-collision movement message.
MovementMessageActorCollision* BSTDerivedCreator_Create() {
    return new MovementMessageActorCollision();
}
}   // namespace f4m_140f3b930

// @f4 0x140f3b9a0
// MovementMessage::GetMessageType   movementmessage.h:53
namespace f4m_140f3b9b0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
};


void MovementMessage_GetMessageType(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s2();
    return;
}
}   // namespace f4m_140f3b9b0

// @f4 0x142aaf650
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageActorCollision''   movementmessageactorcollision.cpp:24
namespace f4m_142aaf660 {
extern unsigned char DAT_145ad3b00[];
extern uint32_t icrc;
extern uint32_t DAT_145ad3b0c;

void AutoRegisterPathing_ctor(void*, uint32_t);
uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageActorCollision();

void init_autoRegisterMovementMessageActorCollision()
{
    if ((DAT_145ad3b0c & 1) == 0) {
        DAT_145ad3b0c |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageActorCollision", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_145ad3b00, icrc);
    atexit_f(destroy_autoRegisterMovementMessageActorCollision);
}
}   // namespace f4m_142aaf660

// @f4 0x142be54a0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageActorCollision''
namespace f4m_142be54b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_145ad3b00;

void destroy_autoRegisterMovementMessageActorCollision()
{
    DAT_145ad3b00 = &DAT_142d484d8;
}
}   // namespace f4m_142be54b0
