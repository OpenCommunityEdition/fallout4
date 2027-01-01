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

// @f4 0x140f3b470
// AutoRegisterCreator<MovementMessageActorCollision,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessageActorCollision,BSTSmartPointerPathingFactoryManager<Mov   bstcreatefactory.h:124
namespace f4m_140f3b480 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageActorCollision;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_140f3b480

// @f4 0x140f3b4c0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessageAc   bstfactory.h:205
namespace f4m_140f3b4d0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageActorCollision;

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
    bool BSTScatterTableBase_SetAtImpl_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl_2(key, creator);
}
}   // namespace f4m_140f3b4d0

// @f4 0x140f3b510
// AutoRegisterPathing<MovementMessageActorCollision,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessageActorCollision,BSTSmartPointerPathingFactoryManager<Mov   bstpathingfactory.h:116
namespace f4m_140f3b520 {
extern const uint8_t DAT_142d48518;
extern const uint8_t DAT_142d48558;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d48518;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d48558;
    return factory;
}
}   // namespace f4m_140f3b520

// @f4 0x140f3b6a0
// AutoRegisterCreator<MovementMessageActorCollision,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_140f3b6b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b6b0

// @f4 0x140f3b6f0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_140f3b700 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b700

// @f4 0x140f3b740
// AutoRegisterPathing<MovementMessageActorCollision,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_140f3b750 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T0, class T1> struct AutoRegisterPathing;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class T0, int T1> class BSTSmartPointerPathingFactoryManager;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterPathing@VMovementMessageActorCollision@@V?$BSTSmartPointerPathingFactoryManager@VMovementMessage@@$0EA@@@@@)
template <>
struct AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> : public AutoRegisterCreator<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>> {
public:
    virtual ~AutoRegisterPathing() {}
};

// src: RTTI (slot 0 of AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>* object, unsigned int flags)
{
    object->AutoRegisterPathing<MovementMessageActorCollision, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>::~AutoRegisterPathing();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b750

// @f4 0x140f3b790
// BSTDerivedCreator<MovementMessageActorCollision,MovementMessage>::`scalar deleting destructor'
namespace f4m_140f3b7a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

class MovementMessageActorCollision;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementMessageActorCollision@@VMovementMessage@@@@)
template <>
struct BSTDerivedCreator<MovementMessageActorCollision, MovementMessage> : public IBSTCreator<MovementMessage> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b7a0

// @f4 0x140f3b7e0
// IBSTCreator<MovementMessage>::`scalar deleting destructor'
namespace f4m_140f3b7f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessage;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementMessage@@@@)
template <>
struct IBSTCreator<MovementMessage> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (slot 0 of IBSTCreator<MovementMessage>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, unsigned int flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3b7f0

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

// @f4 0x140f3b980
// BSTDerivedCreator<MovementMessageActorCollision,MovementMessage>::Destroy   bstcreatefactory.h:111
namespace f4m_140f3b990 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementMessageActorCollision;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementMessage@@)
class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementMessageActorCollision, MovementMessage>* creator, MovementMessage* object)
{
    delete object;
}
}   // namespace f4m_140f3b990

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

// @f4 0x140f3b9b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<MovementMessage> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:236
namespace f4m_140f3b9c0 {
// BSTScatterTableEntry<uint, IBSTCreator<MovementMessage>*>: one slot of the hash table.
struct UintIBSTCreatorMovementMessageEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorMovementMessageEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<MovementMessage>*: the counts of a hash table.
struct UintIBSTCreatorMovementMessageEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorMovementMessageEntry* GetNewEntry(UintIBSTCreatorMovementMessageEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorMovementMessageEntry* UintIBSTCreatorMovementMessageEntryKernel::GetNewEntry(UintIBSTCreatorMovementMessageEntry* entries)
{
    UintIBSTCreatorMovementMessageEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140f3b9c0

// @f4 0x140f3ba50
// BSTFactoryManager<unsigned int,IBSTCreator<MovementMessage>,64,BSTSingletonImplicit>::RegisterFactory   bstfactory.h:100
namespace f4m_140f3ba60 {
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
}   // namespace f4m_140f3ba60

// @f4 0x140f3ba70
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<MovementMessage> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:916
namespace f4m_140f3ba80 {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_2(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_140f3ba80

// @f4 0x140f3bb30
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<MovementMessage> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsign   bstscattertable.h:370
namespace f4m_140f3bb40 {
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
}   // namespace f4m_140f3bb40

// @f4 0x140f3bc80
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<MovementMessage> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:1077
namespace f4m_140f3bc90 {
void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void BSTScatterTableBase_Rehash(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void BSTScatterTableBase_SetAtImpl_2(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	BSCRC32_GenerateCRC_2(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!BSTScatterTableKernel_SetAt(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		BSTScatterTableBase_Rehash(a_map);
	}
}
}   // namespace f4m_140f3bc90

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
