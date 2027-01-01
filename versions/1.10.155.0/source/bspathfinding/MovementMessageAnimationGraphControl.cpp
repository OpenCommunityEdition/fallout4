#include "f4_common.h"
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>

// @f4 0x1424f5f20
// MovementMessageFreezeDirection::MovementMessageFreezeDirection   movementmessageanimationgraphcontrol.cpp:39
namespace f4m_1424f5f30 {
// src: RTTI (MovementMessageFreezeDirection derives from MovementMessage; the word at +08 is a reference count)
struct BSIntrusiveRefCounted
{
    uint32_t refCount;   // 08

    BSIntrusiveRefCounted() : refCount(0) {}
};

// src: RTTI
class MovementMessage : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementMessage();
};

// src: RTTI
class MovementMessageFreezeDirection : public MovementMessage
{
public:
    MovementMessageFreezeDirection(uint32_t direction, float duration);

    uint32_t direction;   // 10
    float duration;       // 14
};

MovementMessageFreezeDirection::MovementMessageFreezeDirection(uint32_t direction, float duration)
    : direction(direction), duration(duration)
{
}
}   // namespace f4m_1424f5f30

// @f4 0x1424f5f50
// MovementMessageFreezeDirection::~MovementMessageFreezeDirection   movementmessageanimationgraphcontrol.cpp:45
namespace f4m_1424f5f60 {
struct DispatchObject1424f5f60 { const void* dispatch; };
extern const char DAT_14302f468[];
void MovementMessage_dtor(DispatchObject1424f5f60* self);

void MovementMessageFreezeDirection_dtor(DispatchObject1424f5f60* self)
{
    self->dispatch = DAT_14302f468;
    MovementMessage_dtor(self);
}
}   // namespace f4m_1424f5f60

// @f4 0x1424f5f70
// MovementMessageFreezeDirection::GetType   movementmessageanimationgraphcontrol.cpp:52
namespace f4m_1424f5f80 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageFreezeDirection_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageFreezeDirection", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1424f5f80

// @f4 0x1424f5fb0
// MovementMessageFreezeDirection::GetClassType   movementmessageanimationgraphcontrol.cpp:60
namespace f4m_1424f5fc0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageFreezeDirection_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageFreezeDirection", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1424f5fc0

// @f4 0x1424f5ff0
// MovementMessageFreezeDirection::Write   movementmessageanimationgraphcontrol.cpp:71
namespace f4m_1424f6000 {
struct Target_1424f6000
{
    virtual void v0();
    virtual void SetSpeed(float f);
    virtual void v2(); virtual void v3();
    virtual void SetValue(int v);
};

struct MovementMessageFreezeDirection_FUN_1424f6000
{
    char pad[0x10];
    int value;
    float speed;
    void MovementMessageFreezeDirection_Write(Target_1424f6000* t)
    {
        t->SetValue(value);
        t->SetSpeed(speed);
    }
};

void Use_1424f6000(MovementMessageFreezeDirection_FUN_1424f6000* m, Target_1424f6000* t) { m->MovementMessageFreezeDirection_Write(t); }
}   // namespace f4m_1424f6000

// @f4 0x1424f6030
// MovementMessageFreezeDirection::Read   movementmessageanimationgraphcontrol.cpp:80
namespace f4m_1424f6040 {
class DispatchInterface1424f6040_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f6040_43 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint64_t MovementMessageFreezeDirection_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface1424f6040_23*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value381 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = value381;
    if (!(value381 != 3)) {
        *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0;
    }
    const uint64_t callResult671 = reinterpret_cast<DispatchInterface1424f6040_43*>(arg2)->Invoke(arg1 + 0x14);
    return callResult671;
}
}   // namespace f4m_1424f6040

// @f4 0x1424f6090
// AutoRegisterCreator<MovementMessageFreezeDirection,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessageFreezeDirection,BSTSmartPointerPathingFactoryManager<M   bstcreatefactory.h:124
namespace f4m_1424f60a0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageFreezeDirection;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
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
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<MovementMessage>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_1424f60a0

// @f4 0x1424f60e0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessageF   bstfactory.h:205
namespace f4m_1424f60f0 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageFreezeDirection;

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
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1424f60f0

// @f4 0x1424f6130
// AutoRegisterPathing<MovementMessageFreezeDirection,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessageFreezeDirection,BSTSmartPointerPathingFactoryManager<M   bstpathingfactory.h:116
namespace f4m_1424f6140 {
extern const uint8_t DAT_14302f4c8;
extern const uint8_t DAT_14302f508;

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
    factory->vtable = &DAT_14302f4c8;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_14302f508;
    return factory;
}
}   // namespace f4m_1424f6140

// @f4 0x1424f6240
// AutoRegisterCreator<MovementMessageFreezeDirection,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_1424f6250 {
class MovementMessage;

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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<MovementMessageFreezeDirection, BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* AutoRegisterCreator_MovementMessageFreezeDirection_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424f6250

// @f4 0x1424f6290
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageFreezeDirection,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_1424f62a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f62a0

// @f4 0x1424f62e0
// AutoRegisterPathing<MovementMessageFreezeDirection,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_1424f62f0 {
struct MemoryManager;
class MovementMessage;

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

// Factory interface that creates objects of type T.  src: RTTI (struct key)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

// The registered creator for the freeze-direction movement message.
struct FreezeDirectionCreator : IBSTCreator<MovementMessage>
{
    FreezeDirectionCreator* AutoRegisterPathing_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
FreezeDirectionCreator* FreezeDirectionCreator::AutoRegisterPathing_scalar_deleting_destructor(uint32_t flags)
{
    this->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_1424f62f0

// @f4 0x1424f6330
// BSTDerivedCreator<MovementMessageFreezeDirection,MovementMessage>::`scalar deleting destructor'
namespace f4m_1424f6340 {
class MovementMessage;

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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageFreezeDirection_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1424f6340

// @f4 0x1424f6380
// MovementMessageFreezeDirection::`scalar deleting destructor'
namespace f4m_1424f6390 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageFreezeDirection, vtable slot 0 is its scalar deleting destructor)
class MovementMessageFreezeDirection
{
public:
	virtual ~MovementMessageFreezeDirection() { MovementMessage_dtor(this); }

	void* MovementMessageFreezeDirection_scalar_deleting_destructor(unsigned int flags);
};

void* MovementMessageFreezeDirection::MovementMessageFreezeDirection_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementMessageFreezeDirection::~MovementMessageFreezeDirection();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f6390

// @f4 0x1424f63e0
// BSTDerivedCreator<MovementMessageFreezeDirection,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_1424f63f0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class MovementMessageFreezeDirection : public MovementMessage {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    MovementMessageFreezeDirection() : direction(1), duration(0.0f) {}
    virtual ~MovementMessageFreezeDirection();
    int direction;
    float duration;
};

template <class Derived, class Base>
class BSTDerivedCreator {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x1424f63f0
MovementMessage* BSTDerivedCreator<MovementMessageFreezeDirection, MovementMessage>::Create() const
{
    return new MovementMessageFreezeDirection;
}
}   // namespace f4m_1424f63f0

// @f4 0x1424f6440
// BSTDerivedCreator<MovementMessageFreezeDirection,MovementMessage>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1424f6450 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace f4m_1424f6450
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3a000
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageFreezeDirection''   movementmessageanimationgraphcontrol.cpp:23
namespace f4m_142b3a010 {
struct MovementMessageRegistration;

extern MovementMessageRegistration DAT_146594718;
extern uint32_t icrc;

void BSCRC32_GenerateCRC(uint32_t* type, const char* name, uint32_t seed, bool reserved);
void AutoRegisterPathing_ctor(MovementMessageRegistration* registration, uint32_t type);
int atexit_f(void (*cleanup)());
void destroy_autoRegisterMovementMessageFreezeDirection();

void init_autoRegisterMovementMessageFreezeDirection()
{
    uint32_t type = icrc;
    if (!type)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageFreezeDirection", 0, false);
        type = icrc;
    }
    AutoRegisterPathing_ctor(&DAT_146594718, type);
    atexit_f(destroy_autoRegisterMovementMessageFreezeDirection);
}
}   // namespace f4m_142b3a010

// @f4 0x142c02590
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageFreezeDirection''
namespace f4m_142c025a0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594718;

void destroy_autoRegisterMovementMessageFreezeDirection_2()
{
    DAT_146594718 = &DAT_142d484d8;
}
}   // namespace f4m_142c025a0
