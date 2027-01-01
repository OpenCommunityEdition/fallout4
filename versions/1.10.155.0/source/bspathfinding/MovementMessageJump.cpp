#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include <type_traits>

// @f4 0x1425389e0
// MovementMessageJump::MovementMessageJump   movementmessagejump.cpp:36
namespace f4m_1425389f0 {
// src: RTTI (MovementMessage subclasses; the word at +08 is a reference count)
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
class IPathFollowerAction
{
public:
    virtual ~IPathFollowerAction();
};

// src: RTTI
class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    MovementMessageJump();
    explicit MovementMessageJump(float height);

    float height;   // 18
};

MovementMessageJump::MovementMessageJump() : height(0)
{
}
}   // namespace f4m_1425389f0

// @f4 0x142538a10
// MovementMessageJump::MovementMessageJump   movementmessagejump.cpp:43
namespace f4m_142538a20 {
// src: RTTI (MovementMessage subclasses; the word at +08 is a reference count)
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
class IPathFollowerAction
{
public:
    virtual ~IPathFollowerAction();
};

// src: RTTI
class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    MovementMessageJump();
    explicit MovementMessageJump(float height);

    float height;   // 18
};

MovementMessageJump::MovementMessageJump(float height) : height(height)
{
}
}   // namespace f4m_142538a20

// @f4 0x142538a40
// MovementMessageJump::MovementMessageJump   movementmessagejump.cpp:49
namespace f4m_142538a50 {
// src: RTTI. MovementMessageJump is a MovementMessage with an IPathFollowerAction
// base; the constructor stores the movement message vftables and the jump's float
// and byte parameters. The plain-data Base sets the shared field8 first; the
// vtable class (MovementMessage) then gets its vptr, and the derived constructor
// layers the second base and the jump fields on top.
//   ??_7MovementMessageJump@@6BMovementMessage@@@  (MovementMessage base vftable)
//   ??_7MovementMessageJump@@6BIPathFollowerAction@@@  (IPathFollowerAction base vftable)
class Base
{
public:
    int field8;  // 0x08
    Base()
    {
        field8 = 0;
    }
};

class MovementMessage : public Base
{
public:
    int pad0C;  // 0x0C
    virtual void Placeholder();
    MovementMessage();
};

MovementMessage::MovementMessage() : Base()
{
}

class IPathFollowerAction
{
public:
    virtual void Placeholder();
};

class MovementMessageJump : public MovementMessage, public IPathFollowerAction
{
public:
    float jumpHeight;      // 0x18
    unsigned char flags;   // 0x1C

    MovementMessageJump(float jumpHeight, unsigned char flags);
};

MovementMessageJump::MovementMessageJump(float jumpHeight, unsigned char flags)
    : MovementMessage()
{
    this->jumpHeight = jumpHeight;
    this->flags = flags;
}
}   // namespace f4m_142538a50

// @f4 0x142538a70
// MovementMessageJump::~MovementMessageJump   movementmessagejump.cpp:55
namespace f4m_142538a80 {
struct Object
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
};
extern void* DAT_143033218[];
extern void* DAT_143033258[];
void IPathFollowerAction_dtor(void* apThis);
void MovementMessage_dtor(Object* apThis);

void MovementMessageJump_dtor(Object* apThis)
{
	apThis->pVtable = DAT_143033218;
	apThis->pVtable10 = DAT_143033258;
	IPathFollowerAction_dtor(&apThis->pVtable10);
	MovementMessage_dtor(apThis);
}
}   // namespace f4m_142538a80

// @f4 0x142538ab0
// MovementMessageJump::GetType   movementmessagejump.cpp:62
namespace f4m_142538ac0 {
extern uint32_t icrc;
extern uint32_t DAT_146594af4;

uint32_t BSCRC32_GenerateCRC(uint32_t* id, const char* name, uint32_t flags, void* context);

uint32_t MovementMessageJump_GetType()
{
    uint32_t initializationFlags = DAT_146594af4;
    if ((initializationFlags & 1) == 0)
    {
        DAT_146594af4 = initializationFlags | 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageJump", 0, 0);
        return icrc;
    }
    return icrc;
}
}   // namespace f4m_142538ac0

// @f4 0x142538b00
// MovementMessageJump::GetClassType   movementmessagejump.cpp:70
namespace f4m_142538b10 {
extern uint32_t icrc;
extern uint32_t DAT_146594af4;

uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);

uint32_t MovementMessageJump_GetClassType()
{
    if ((DAT_146594af4 & 1) == 0) {
        DAT_146594af4 |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageJump", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_142538b10

// @f4 0x142538b50
// MovementMessageJump::Write   movementmessagejump.cpp:79
namespace f4m_142538b60 {
// Virtual interface so Slot1 sits at vtable+8 and Slot10 at +0x50 (Q5 flagged).
class V142538b60 {
public:
    virtual void Slot0();
    virtual void Slot1(float);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10(uint32_t);
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls142538b60 {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float f18;
    uint8_t f1c;

    void MovementMessageJump_Write(V142538b60* p2);
};

void Cls142538b60::MovementMessageJump_Write(V142538b60* p2)
{
    p2->Slot1(f18);
    p2->Slot10((uint32_t)f1c);
}
}   // namespace f4m_142538b60

// @f4 0x142538b90
// MovementMessageJump::Read   movementmessagejump.cpp:88
namespace f4m_142538ba0 {
// The object whose virtual slots are driven here.  src: reasoned name
struct Target {
    virtual void s0();
    virtual void s1(void* data);
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10(void* data);   // +0x50
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual uint32_t s19();         // +0x98
};

// The owner whose two state blocks are registered.  src: reasoned name
struct Owner {
    char pad00[0x18];
    char state18;      // +0x18
    char pad19[3];
    char state1c;      // +0x1c
};

// Registers the owner's state blocks with the target.  src: reasoned name
void MovementMessageJump_Read(Owner* self, Target* target)
{
    target->s1((char*)self + 0x18);

    if (target->s19() >= 0x13)
        target->s10((char*)self + 0x1c);
}
}   // namespace f4m_142538ba0

// @f4 0x142538be0
// MovementMessageJump::GetPathFollowerActionInterface   movementmessagejump.cpp:97
namespace f4m_142538bf0 {
struct Obj {
    char m_pad[1];
};
Obj* MovementMessageJump_GetPathFollowerActionInterface(Obj* self) { return self ? (Obj*)((char*)self + 0x10) : 0; }
}   // namespace f4m_142538bf0

// @f4 0x142538c00
// MovementMessageJump::Prepare   movementmessagejump.cpp:107
namespace f4m_142538c10 {
// The object reached through the message's path data; its second virtual
// returns the current float value.  src: reasoned name
struct IMovementValue {
    virtual void Unused0();
    virtual float GetValue();        // slot 1, offset 0x08
};

// The holder at message+0x20, with the value source at +0x100.
// src: reasoned name
struct MovementPathData {
    unsigned char pad00[0x100];
    IMovementValue* source;          // 0x100
};

// The message object this virtual is called on.  src: reasoned name
struct MovementMessageJumpData {
    unsigned char pad00[0x20];
    MovementPathData* pathData;      // 0x20
    void* field28;                   // 0x28
    void* actor;                     // 0x30
};

extern "C" float IMovementState_DenormalizeSpeed(void* apActor, float aValue);

// Returns the jump's current value through the result pointer.
// src: reasoned name (MovementMessageJump virtual, vtable slot 10)
bool MovementMessageJump_Prepare(void* self, MovementMessageJumpData* msg, float* result)
{
    (void)self;

    IMovementValue* valueSource = *(IMovementValue**)((char*)msg->pathData + 0x100);
    float value = valueSource->GetValue();
    *result = IMovementState_DenormalizeSpeed(msg->actor, value);
    return true;
}
}   // namespace f4m_142538c10

// @f4 0x142538db0
// AutoRegisterCreator<MovementMessageJump,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator<MovementMessageJump,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >   bstcreatefactory.h:124
namespace f4m_142538dc0 {
// BSTFactoryManager<unsigned int, IBSTCreator<MovementMessage>, 64, BSTSingletonImplicit>  // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage,64> >  // src: PDB 1.10.155
struct Creator
{
    const void* vftable;     // +0
};

extern const unsigned char DAT_1430332a0[];  // AutoRegisterFactory vftable  // src: PDB 1.10.155
extern const unsigned char DAT_1430332c0[];  // AutoRegisterCreator vftable  // src: PDB 1.10.155

extern "C" FactoryManager* BSTSingletonImplicit_QInstance();  // QInstance  // src: PDB 1.10.155
extern "C" void BSTScatterTableBase_SetAtImpl(void* table, unsigned int* id, Creator** outCreator);  // SetAtImpl  // src: PDB 1.10.155

// AutoRegisterCreator<MovementMessageJump, BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterCreator  // src: PDB 1.10.155
Creator* AutoRegisterCreator_ctor(Creator* thisObj, unsigned int* arIdentifier)
{
    thisObj->vftable = DAT_1430332a0;
    Creator* registeredCreator = thisObj;
    FactoryManager* instance = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(&instance->factories, arIdentifier, &registeredCreator);
    thisObj->vftable = DAT_1430332c0;
    return thisObj;
}
}   // namespace f4m_142538dc0

// @f4 0x142538e00
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump,Movemen   bstfactory.h:205
namespace f4m_142538e10 {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageJump;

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
AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_142538e10

// @f4 0x142538e50
// AutoRegisterPathing<MovementMessageJump,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::AutoRegisterPathing<MovementMessageJump,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >   bstpathingfactory.h:116
namespace f4m_142538e60 {
extern const uint8_t DAT_1430332a0;
extern const uint8_t DAT_1430332e0;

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
    factory->vtable = &DAT_1430332a0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_1430332e0;
    return factory;
}
}   // namespace f4m_142538e60

// @f4 0x142538f70
// AutoRegisterCreator<MovementMessageJump,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142538f80 {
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
}   // namespace f4m_142538f80

// @f4 0x142538fc0
// AutoRegisterFactory<BSTDerivedCreator<MovementMessageJump,MovementMessage>,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142538fd0 {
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
}   // namespace f4m_142538fd0

// @f4 0x142539010
// AutoRegisterPathing<MovementMessageJump,BSTSmartPointerPathingFactoryManager<MovementMessage,64> >::`scalar deleting destructor'
namespace f4m_142539020 {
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

	void* AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142539020

// @f4 0x142539060
// BSTDerivedCreator<MovementMessageJump,MovementMessage>::`scalar deleting destructor'
namespace f4m_142539070 {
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
//   BSTDerivedCreator<MovementMessageJump, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageJump_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* creator, uint32_t flags)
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
}   // namespace f4m_142539070

// @f4 0x1425390b0
// MovementMessageJump::`scalar deleting destructor'
namespace f4m_1425390c0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementMessageJump (src: RTTI)
struct MovementMessageJump {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtableIPathFollowerAction;
};

// src: RTTI vtable ??_7MovementMessageJump@@6B@
extern const void* const DAT_143033218[];
// src: RTTI vtable ??_7MovementMessageJump@@6BIPathFollowerAction@@@
extern const void* const DAT_143033258[];
void IPathFollowerAction_dtor(void* object);
void MovementMessage_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementMessageJump vtable)
MovementMessageJump* MovementMessageJump_ScalarDeletingDestructor(MovementMessageJump* object, uint32_t flags)
{
    object->vtable = DAT_143033218;
    object->vtableIPathFollowerAction = DAT_143033258;
    IPathFollowerAction_dtor(&object->vtableIPathFollowerAction);
    MovementMessage_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1425390c0

// @f4 0x142539130
// BSTDerivedCreator<MovementMessageJump,MovementMessage>::Create   bstcreatefactory.h:110
namespace f4m_142539140 {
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

struct IPathFollowerAction {
    virtual ~IPathFollowerAction();
};

class MovementMessageJump : public MovementMessage, public IPathFollowerAction {
public:
    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    MovementMessageJump() : jumpState(0) {}
    virtual ~MovementMessageJump();
    unsigned jumpState;
};

template<class Base>
class IBSTCreator {
public:
    virtual Base* Create() const = 0;
};

template <class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x142539140
MovementMessage* BSTDerivedCreator<MovementMessageJump, MovementMessage>::Create() const
{
    return new MovementMessageJump;
}
}   // namespace f4m_142539140

// @f4 0x1425391a0
// BSTDerivedCreator<MovementMessageJump,MovementMessage>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace f4m_1425391b0 {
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
}   // namespace f4m_1425391b0
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142b3c740
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3c750 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3c750

// @f4 0x142b3c760
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3c770 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3c770

// @f4 0x142b3c780
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementMessageJump''   movementmessagejump.cpp:27
namespace f4m_142b3c790 {
extern unsigned char DAT_146594ae8[];
extern uint32_t icrc;
extern uint32_t DAT_146594af4;

void AutoRegisterPathing_ctor(void*, uint32_t);
uint32_t BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterMovementMessageJump();

void init_autoRegisterMovementMessageJump()
{
    if ((DAT_146594af4 & 1) == 0) {
        DAT_146594af4 |= 1;
        icrc = BSCRC32_GenerateCRC(&icrc, "MovementMessageJump", 0, 0);
    }
    AutoRegisterPathing_ctor(DAT_146594ae8, icrc);
    atexit_f(destroy_autoRegisterMovementMessageJump);
}
}   // namespace f4m_142b3c790

// @f4 0x142b3c850
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3c860 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3c860

// @f4 0x142b3c870
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3c880 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3c880

// @f4 0x142b3c890
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3c8a0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3c8a0

// @f4 0x142c031f0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementMessageJump''
namespace f4m_142c03200 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142d484d8;
extern void* DAT_146594ae8;

void destroy_autoRegisterMovementMessageJump()
{
    DAT_146594ae8 = &DAT_142d484d8;
}
}   // namespace f4m_142c03200

// @f4 0x142c03200
// `anonymous namespace'::`dynamic atexit destructor for 'fDropDownLedgeMaxXYJumpDistance''
namespace f4m_142c03210 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* DAT_1438a8d98;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDropDownLedgeMaxXYJumpDistance:Pathfinding" (the key of the setting at DAT_1438a8d98)
void DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding()
{
	DAT_1438a8d98 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a8d98));
	Setting_dtor(&DAT_1438a8d98);
}
}   // namespace f4m_142c03210
