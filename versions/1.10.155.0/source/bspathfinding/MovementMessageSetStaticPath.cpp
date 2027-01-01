#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1425384f0
// MovementMessageSetStaticPath::MovementMessageSetStaticPath   movementmessagesetstaticpath.cpp:31
namespace f4m_142538500 {
extern void* DAT_143033118[];

void** MovementMessageSetStaticPath_ctor(void** apThis)
{
	*reinterpret_cast<unsigned int*>(apThis + 1) = 0;
	*apThis = DAT_143033118;
	return apThis;
}
}   // namespace f4m_142538500

// @f4 0x142538510
// MovementMessageSetStaticPath::MovementMessageSetStaticPath   movementmessagesetstaticpath.cpp:40
namespace f4m_142538520 {
struct Object;

struct Object
{
	void** pVtable;
	unsigned int u8;
	char pad0c[0x4];
	unsigned char u10;
};

extern void* DAT_143033118[];

Object* MovementMessageSetStaticPath_ctor_2(Object* apThis, unsigned char auiArg1)
{
	apThis->u8 = 0;
	apThis->u10 = (unsigned char)auiArg1;
	apThis->pVtable = DAT_143033118;
	return apThis;
}
}   // namespace f4m_142538520

// @f4 0x142538530
// MovementMessageSetStaticPath::~MovementMessageSetStaticPath   movementmessagesetstaticpath.cpp:46
namespace f4m_142538540 {
struct DispatchObject142538540 { const void* dispatch; };
extern const char DAT_143033118[];
void MovementMessage_dtor(DispatchObject142538540* self);

void MovementMessageSetStaticPath_dtor(DispatchObject142538540* self)
{
    self->dispatch = DAT_143033118;
    MovementMessage_dtor(self);
}
}   // namespace f4m_142538540

// @f4 0x142538550
// MovementMessageSetStaticPath::GetType   movementmessagesetstaticpath.cpp:53
namespace f4m_142538560 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageSetStaticPath_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageSetStaticPath", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142538560

// @f4 0x142538590
// MovementMessageSetStaticPath::GetClassType   movementmessagesetstaticpath.cpp:61
namespace f4m_1425385a0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageSetStaticPath_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageSetStaticPath", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1425385a0

// @f4 0x1425385d0
// MovementMessageSetStaticPath::Write   movementmessagesetstaticpath.cpp:72
namespace f4m_1425385e0 {
// The first argument: a byte flag sits at offset 0x10.
class FlagHolder
{
public:
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned char flag;
};

// The second argument: a virtual object with the setter in slot 10 (0x50).
class VirtualTarget
{
public:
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
    virtual void Slot10(unsigned char value);
};

// src: reasoned name (forwards the holder's flag to the target's virtual setter).
void MovementMessageSetStaticPath_Write(FlagHolder* self, VirtualTarget* target)
{
    target->Slot10(self->flag);
}
}   // namespace f4m_1425385e0

// @f4 0x1425385f0
// MovementMessageSetStaticPath::Read   movementmessagesetstaticpath.cpp:80
namespace f4m_142538600 {
class MovementMessageSetStaticPath;

struct Receiver_142538600 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Receive(void* path);
};

// src: RTTI (slot 4 of MovementMessageSetStaticPath's vtable); the function's name is not known. Hands the message's
// path (at +0x10) to the receiver it is given (the receiver's eleventh virtual function).
void MovementMessageSetStaticPath_Read(MovementMessageSetStaticPath* object, Receiver_142538600* receiver)
{
    receiver->Receive(reinterpret_cast<char*>(object) + 0x10);
}
}   // namespace f4m_142538600

// @f4 0x142538610
// AutoRegisterCreator<MovementMessageSetStaticPath,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessageSetStaticPath,BSTSmartPointerPathingFactoryManager<Movem   bstcreatefactory.h:124
namespace f4m_142538620 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageSetStaticPath;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage > {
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
class AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementMessageSetStaticPath, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >(key)
{
}
}   // namespace f4m_142538620

// @f4 0x142538660
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessageSet   bstfactory.h:205
namespace f4m_142538670 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageSetStaticPath;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_142538670

// @f4 0x1425386b0
// AutoRegisterPathing<MovementMessageSetStaticPath,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessageSetStaticPath,BSTSmartPointerPathingFactoryManager<Movem   bstpathingfactory.h:116
namespace f4m_1425386c0 {
extern const uint8_t DAT_143033178;
extern const uint8_t DAT_1430331b8;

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
    factory->vtable = &DAT_143033178;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_1430331b8;
    return factory;
}
}   // namespace f4m_1425386c0

// @f4 0x1425387c0
// AutoRegisterCreator<MovementMessageSetStaticPath,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_1425387d0 {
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

	void* AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425387d0

// @f4 0x142538810
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageSetStaticPath,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142538820 {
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
}   // namespace f4m_142538820

// @f4 0x142538860
// AutoRegisterPathing<MovementMessageSetStaticPath,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142538870 {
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

class MovementMessage;

// Creator interface for objects of type T.  src: RTTI
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Auto-registered creator of a movement message type.
class MovementMessageCreator : public IBSTCreator<MovementMessage>
{
public:
    MovementMessageCreator* AutoRegisterPathing_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor: tears down to the creator interface and frees the object when asked to.
MovementMessageCreator* MovementMessageCreator::AutoRegisterPathing_scalar_deleting_destructor(uint32_t flags)
{
    this->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_142538870

// @f4 0x1425388b0
// BSTDerivedCreator<MovementMessageSetStaticPath,MovementMessage>::`scalar deleting destructor'
namespace f4m_1425388c0 {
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
//   BSTDerivedCreator<MovementMessageSetStaticPath, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageSetStaticPath_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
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
}   // namespace f4m_1425388c0

// @f4 0x142538900
// MovementMessageSetStaticPath::`scalar deleting destructor'
namespace f4m_142538910 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessage_dtor(void* object);

// src: RTTI (MovementMessageSetStaticPath, vtable slot 0 is its scalar deleting destructor)
class MovementMessageSetStaticPath
{
public:
	virtual ~MovementMessageSetStaticPath() { MovementMessage_dtor(this); }

	void* MovementMessageSetStaticPath_scalar_deleting_destructor(unsigned int flags);
};

void* MovementMessageSetStaticPath::MovementMessageSetStaticPath_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementMessageSetStaticPath::~MovementMessageSetStaticPath();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142538910

// @f4 0x142538960
// BSTDerivedCreator<MovementMessageSetStaticPath,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142538970 {
struct MovementMessageSetStaticPath {
    void* vtable;
    uint32_t field08;
    uint8_t pad0C[12];
};

extern uint8_t DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern char DAT_143033118;

void MemoryManager_UpdateInitState(void* heap, int32_t* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, uint32_t flags);

MovementMessageSetStaticPath* BSTDerivedCreator_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MovementMessageSetStaticPath* message =
        (MovementMessageSetStaticPath*)MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
    if (message != nullptr) {
        message->field08 = 0;
        message->vtable = &DAT_143033118;
        return message;
    }
    return nullptr;
}
}   // namespace f4m_142538970

// @f4 0x1425389c0
// BSTDerivedCreator<MovementMessageSetStaticPath,MovementMessage>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425389d0 {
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
}   // namespace f4m_1425389d0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c6f0
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageSetStaticPath''   movementmessagesetstaticpath.cpp:25
namespace f4m_142b3c700 {
extern int icrc;
extern unsigned char DAT_146594ac0[];
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void AutoRegisterPathing_ctor(void*, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageSetStaticPath();

void init_autoRegisterMovementMessageSetStaticPath()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "MovementMessageSetStaticPath", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594ac0, icrc);
    atexit_f(destroy_autoRegisterMovementMessageSetStaticPath);
}
}   // namespace f4m_142b3c700

// @f4 0x142c031e0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageSetStaticPath''
namespace f4m_142c031f0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594ac0;

void destroy_autoRegisterMovementMessageSetStaticPath()
{
    DAT_146594ac0 = &DAT_142d484d8;
}
}   // namespace f4m_142c031f0
