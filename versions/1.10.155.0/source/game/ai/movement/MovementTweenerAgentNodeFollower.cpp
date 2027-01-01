#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140f3edc0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140f3edd0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_140f3edd0

// @f4 0x140f3ede0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140f3edf0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140f3edf0

// @f4 0x140f3ee20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140f3ee30 {
// lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3ee30 { int value; };
Self140f3ee30* lambda_3917b636_ctor(Self140f3ee30* self, Self140f3ee30* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3ee30

// @f4 0x140f3ee30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3ee40 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3ee40

// @f4 0x140f3ee80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3ee90 {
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
}   // namespace f4m_140f3ee90

// @f4 0x140f3ef30
// MovementTweenerAgentNodeFollower::~MovementTweenerAgentNodeFollower   movementtweeneragentnodefollower.cpp:47
namespace f4m_140f3ef40 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    Object2* m28; // +0x28
    uint8_t pad30[0x8];
    Object3* m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d48c48[];
extern unsigned char DAT_142d48c68[];
extern unsigned char DAT_142d48ce0[];
extern unsigned char DAT_142d48d00[];
extern unsigned char ITweenerNodeFollowerSetup_TypeString[];
void IMovementInterface_dtor(void*);
void MovementTweenerAgent_dtor(void*);

void MovementTweenerAgentNodeFollower_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d48c68;
    apArg1->m18 = DAT_142d48ce0;
    apArg1->m20 = DAT_142d48d00;
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf4(ITweenerNodeFollowerSetup_TypeString);
        apArg1->m28 = 0;
    }
    if (apArg1->m38 != 0)
    {
        Object3* value2 = apArg1->m38;
        long count0 = _InterlockedDecrement((long*)&apArg1->m38->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    apArg1->m20 = DAT_142d48c48;
    IMovementInterface_dtor(&apArg1->m20);
    MovementTweenerAgent_dtor(apArg1);
}
}   // namespace f4m_140f3ef40

// @f4 0x140f3efc0
// MovementTweenerAgentNodeFollower::Activate   movementtweeneragentnodefollower.cpp:55
namespace f4m_140f3efd0 {
struct Form
{
    void* dispatch;
    uint64_t formMetadata;
    uint32_t flags;
    uint32_t formId;
    uint16_t fileIndex;
    uint8_t type;
    uint8_t recordState[5];
};

struct ReferenceCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long count;

    void AddReference() { _InterlockedIncrement(&count); }

    void Release()
    {
        if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Actor : Form
{
    ReferenceCount references;
};

struct FormSource
{
    virtual void Release() = 0;
    virtual uint32_t GetFormId() = 0;
};

struct ActorHandle
{
    uint32_t value;
};

struct ActorBinding
{
    void* dispatch;
    void* bindingOwner;
    FormSource* source;
    uint8_t sourceState[0x18];
    uint32_t formId;
    uint32_t handle;
};

Form* TESForm_GetFormByNumericID(uint32_t formId);
ActorHandle* Actor_GetActorHandle(Actor* actor, ActorHandle* handle);

void MovementTweenerAgentNodeFollower_Activate(ActorBinding* binding)
{
    binding->formId = binding->source->GetFormId();
    Form* form = TESForm_GetFormByNumericID(binding->formId);
    if (form && form->type == 0x41)
    {
        Actor* actor = static_cast<Actor*>(form);
        actor->references.AddReference();
        ActorHandle handle;
        binding->handle = Actor_GetActorHandle(actor, &handle)->value;
        actor->references.Release();
    }
}
}   // namespace f4m_140f3efd0

// @f4 0x140f3f040
// MovementTweenerAgentNodeFollower::RegisterWithController   movementtweeneragentnodefollower.cpp:74
namespace f4m_140f3f050 {
struct Holder
{
    uint8_t unknown000[0x20];
    uint8_t unknown020;
    uint8_t unknown021[0x7];
    void* unknown028;
};

class Listener
{
public:
    virtual void unknown000();
    virtual void unknown008(const unsigned char* global, uint8_t* field);
};

extern unsigned char ITweenerNodeFollowerSetup_TypeString[];

void MovementTweenerAgentNodeFollower_RegisterWithController(Holder* holder, Listener* listener)
{
    holder->unknown028 = listener;
    listener->unknown008(ITweenerNodeFollowerSetup_TypeString, &holder->unknown020);
}
}   // namespace f4m_140f3f050

// @f4 0x140f3f070
// MovementTweenerAgentNodeFollower::UnregisterWithController   movementtweeneragentnodefollower.cpp:85
namespace f4m_140f3f080 {
// src: reasoned layout from this function: the held object (slot 4 takes a key)
class KeyedReleaseTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(const void* key);
};

// src: reasoned layout from this function: the owner (the held object at +0x28)
struct KeyedReleaseOwner {
    uint8_t unk00[0x28];
    KeyedReleaseTarget* target;   // 28
};

extern uint8_t ITweenerNodeFollowerSetup_TypeString;   // the key

// src: the function's name is not known. Passes ITweenerNodeFollowerSetup_TypeString to the held object's slot 4 and forgets the object.
void MovementTweenerAgentNodeFollower_UnregisterWithController(KeyedReleaseOwner* owner)
{
    if (owner->target) {
        owner->target->v04(&ITweenerNodeFollowerSetup_TypeString);
        owner->target = 0;
    }
}
}   // namespace f4m_140f3f080

// @f4 0x140f3f0b0
// MovementTweenerAgentNodeFollower::GetAgentType   movementtweeneragentnodefollower.cpp:100
namespace f4m_140f3f0c0 {
extern int DAT_145ad3bf8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementTweenerAgentNodeFollower_GetAgentType()
{
    if ((DAT_145ad3bf8 & 1) == 0)
    {
        DAT_145ad3bf8 = DAT_145ad3bf8 | 1;
        BSFixedString_ctor(typeString_f, "Node Follower");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f3f0c0

// @f4 0x140f3f110
// MovementTweenerAgentNodeFollower::QClassAgentType   movementtweeneragentnodefollower.cpp:108
namespace f4m_140f3f120 {
extern int DAT_145ad3bf8;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementTweenerAgentNodeFollower_QClassAgentType()
{
    if ((DAT_145ad3bf8 & 1) == 0)
    {
        DAT_145ad3bf8 = DAT_145ad3bf8 | 1;
        BSFixedString_ctor(typeString_f, "Node Follower");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_140f3f120

// @f4 0x140f3f170
// MovementTweenerAgentNodeFollower::GetAgentSaveType   movementtweeneragentnodefollower.cpp:117
namespace f4m_140f3f180 {
unsigned char MovementTweenerAgentNodeFollower_GetAgentSaveType()
{
    return 0x8d;
}
}   // namespace f4m_140f3f180

// @f4 0x140f3f180
// MovementTweenerAgentNodeFollower::QClassAgentSaveType   movementtweeneragentnodefollower.cpp:125
namespace f4m_140f3f190 {
// Returns a fixed one-byte code.
unsigned char MovementTweenerAgentNodeFollower_QClassAgentSaveType()
{
    return 0x8D;
}
}   // namespace f4m_140f3f190

// @f4 0x140f3f350
// MovementTweenerAgentNodeFollower::SaveGame   movementtweeneragentnodefollower.cpp:166
namespace f4m_140f3f360 {
class MovementTweenerAgentNodeFollower;

// src: RTTI (slot 11 of MovementTweenerAgentNodeFollower's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementTweenerAgentNodeFollower_SaveGame(MovementTweenerAgentNodeFollower* object)
{
}
}   // namespace f4m_140f3f360

// @f4 0x140f3f360
// MovementTweenerAgentNodeFollower::LoadGame   movementtweeneragentnodefollower.cpp:173
namespace f4m_140f3f370 {
class MovementTweenerAgentNodeFollower;

// src: RTTI (slot 12 of MovementTweenerAgentNodeFollower's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementTweenerAgentNodeFollower_LoadGame(MovementTweenerAgentNodeFollower* object)
{
}
}   // namespace f4m_140f3f370

// @f4 0x140f3f370
// <lambda_d66c3b5294f7eaa124c79fceb1b6836d>::<lambda_d66c3b5294f7eaa124c79fceb1b6836d>   bsqueuedresourcecollection.h:216
namespace f4m_140f3f380 {
// lambda_d66c3b52_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self140f3f380 { int value; };
Self140f3f380* lambda_d66c3b52_ctor(Self140f3f380* self, Self140f3f380* other) {
    self->value = other->value;
    return self;
}
}   // namespace f4m_140f3f380

// @f4 0x140f3f380
// <lambda_d66c3b5294f7eaa124c79fceb1b6836d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3f390 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d66c3b52_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3f390

// @f4 0x140f3f400
// <lambda_11862429ef821e2da9ade936b218d8ab>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f3f410 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_11862429_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f3f410

// @f4 0x140f3f490
// <lambda_aad5453193997c6ed6d58608753bef5f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3f4a0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_aad54531_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f3f4a0

// @f4 0x140f3f4b0
// <lambda_aad5453193997c6ed6d58608753bef5f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f3f4c0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_aad54531(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f3f4c0

// @f4 0x140f3f500
// <lambda_72dab89cfd7f5266cbf4a9f66dca4904>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f3f510 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_72dab89c_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f3f510

// @f4 0x140f3f550
// <lambda_72dab89cfd7f5266cbf4a9f66dca4904>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f3f560 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_72dab89c(ManagedObject* const& object)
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
}   // namespace f4m_140f3f560

// @f4 0x140f3f5b0
// AutoRegisterCreator<MovementTweenerAgentNodeFollower,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementTweenerAgentNodeFollower,BSTCreateFactoryManager<BSFixedStri   bstcreatefactory.h:124
namespace f4m_140f3f5c0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentNodeFollower;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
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
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_140f3f5c0

// @f4 0x140f3f600
// AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAg   bstfactory.h:205
namespace f4m_140f3f610 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentNodeFollower;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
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
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_140f3f610

// @f4 0x140f3f650
// AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>   movementagent.h:166
namespace f4m_140f3f660 {
class MovementAgent;
class MovementTweenerAgentNodeFollower;
class BSFixedString;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The key-to-creator map; its layout is not known yet.
struct CreatorMap_140f3f660
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap_140f3f660 creators; // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> AgentFactory_140f3f660;

AgentFactory_140f3f660* BSTSingletonImplicit_QInstance(); // the movement message factory

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given key.
    AutoRegisterFactory(const BSFixedString& key)
    {
        AutoRegisterFactory* self = this;
        BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->creators, key, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, AgentFactory_140f3f660> FollowerRegisterFactory_140f3f660;

void BSTScatterTableBase_SetAtImpl(CreatorMap_140f3f660* creators, const BSFixedString& key, FollowerRegisterFactory_140f3f660** creator);

void MovementAgent_RegisterSaveType(bool flag, const BSFixedString& key) throw(); // records the agent's flag

// src: RTTI
template <class Agent>
class AutoRegisterMovementAgentCreator : public FollowerRegisterFactory_140f3f660
{
public:
    AutoRegisterMovementAgentCreator(const BSFixedString& key, bool flag);
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// Constructor: registers the node-follower agent creator and records its flag.
template <>
AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::AutoRegisterMovementAgentCreator(const BSFixedString& key, bool flag) :
    FollowerRegisterFactory_140f3f660(key)
{
    MovementAgent_RegisterSaveType(flag, key);
}
}   // namespace f4m_140f3f660

// @f4 0x140f3f750
// AutoRegisterCreator<MovementTweenerAgentNodeFollower,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f3f760 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementTweenerAgentNodeFollower@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f760

// @f4 0x140f3f7a0
// AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_140f3f7b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f7b0

// @f4 0x140f3f7f0
// AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::`scalar deleting destructor'
namespace f4m_140f3f800 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementTweenerAgentNodeFollower@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementTweenerAgentNodeFollower@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower> : public AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f800

// @f4 0x140f3f840
// BSTDerivedCreator<MovementTweenerAgentNodeFollower,MovementAgent>::`scalar deleting destructor'
namespace f4m_140f3f850 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f850

// @f4 0x140f3f890
// ITweenerNodeFollowerSetup::`scalar deleting destructor'
namespace f4m_140f3f8a0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (ITweenerNodeFollowerSetup, vtable slot 0 is its scalar deleting destructor)
class ITweenerNodeFollowerSetup
{
public:
	virtual ~ITweenerNodeFollowerSetup() { IMovementInterface_dtor(this); }

	void* ITweenerNodeFollowerSetup_scalar_deleting_destructor(unsigned int flags);
};

void* ITweenerNodeFollowerSetup::ITweenerNodeFollowerSetup_scalar_deleting_destructor(unsigned int flags)
{
	this->ITweenerNodeFollowerSetup::~ITweenerNodeFollowerSetup();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f3f8a0

// @f4 0x140f3f8f0
// MovementTweenerAgentNodeFollower::`scalar deleting destructor'
namespace f4m_140f3f900 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementTweenerAgentNodeFollower;

void MovementTweenerAgentNodeFollower_dtor(MovementTweenerAgentNodeFollower* object);  // MovementTweenerAgentNodeFollower's destructor

// src: RTTI (slot 0 of MovementTweenerAgentNodeFollower's vtable, .?AVMovementTweenerAgentNodeFollower@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementTweenerAgentNodeFollower* object, unsigned int flags)
{
    MovementTweenerAgentNodeFollower_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f3f900

// @f4 0x140f3f950
// BSTDerivedCreator<MovementTweenerAgentNodeFollower,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_140f3f960 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class __declspec(novtable) MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned char agentData[16];
};
class __declspec(novtable) IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};
class __declspec(novtable) ITweenerNodeFollowerSetup {
public:
    virtual ~ITweenerNodeFollowerSetup();
};
class MovementTweenerAgent;
void MovementTweenerAgent_ctor(MovementTweenerAgent*) throw();
class __declspec(novtable) MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {
public:
    MovementTweenerAgent() { MovementTweenerAgent_ctor(this); }
};
struct BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock() {}
};
BSReadWriteLock BSReadWriteLock_ctor() throw();
extern unsigned BSUntypedPointerHandle_hNull;
class IMovementControllerRegisterInterface;
class NiAVObject;
class Actor;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_hNull) {}
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};
class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup {
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned MyID;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    NiPointer<NiAVObject> spNodeToFollow;
    BSReadWriteLock Lock;
public:
    virtual ~MovementTweenerAgentNodeFollower();
    MovementTweenerAgentNodeFollower() : pRegisterInterface(0), MyID(0), Lock(BSReadWriteLock_ctor()) {}
};

template <class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};
template <class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x140f3f960
MovementAgent* BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::Create() const
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, sizeof(MovementTweenerAgentNodeFollower), 0, false);
    return new (storage) MovementTweenerAgentNodeFollower;
}
}   // namespace f4m_140f3f960

// @f4 0x140f3f9f0
// BSTDerivedCreator<MovementTweenerAgentNodeFollower,MovementAgent>::Destroy   bstcreatefactory.h:111
namespace f4m_140f3fa00 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace f4m_140f3fa00

// @f4 0x142aafde0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aafdf0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aafdf0

// @f4 0x142aafe10
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aafe20 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aafe20

// @f4 0x142aafe20
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aafe30 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aafe30

// @f4 0x142aafe30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aafe40 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aafe40

// @f4 0x142aafe40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aafe50 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aafe50

// @f4 0x142aafe50
// `dynamic initializer for 'ITweenerNodeFollowerSetup::TypeString''   movementtweeneragentnodefollower.cpp:28
namespace f4m_142aafe60 {
class BSFixedString;

extern BSFixedString ITweenerNodeFollowerSetup_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeITweenerNodeFollowerSetupFixedString()
{
    BSFixedString_ctor(&ITweenerNodeFollowerSetup_TypeString, "ITweenerNodeFollowerSetup");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142aafe60

// @f4 0x142aafe80
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aafe90 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aafe90

// @f4 0x142aafea0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aafeb0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aafeb0

// @f4 0x142aafec0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aafed0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aafed0

// @f4 0x142aafff0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ab0000 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ab0000

// @f4 0x142ab0010
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ab0020 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ab0020

// @f4 0x142ab0030
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ab0040 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ab0040

// @f4 0x142ab0050
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ab0060 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ab0060

// @f4 0x142ab0070
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ab0080 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad3be4;
extern float DAT_145ad3be8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145ad3be4 = fBS2HkScaleSC_f;
    DAT_145ad3be8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ab0080

// @f4 0x142ab00a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ab00b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad3bd4;
extern float DAT_145ad3bd8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145ad3bd4 = fHk2BSScaleSC;
    DAT_145ad3bd8 = fHk2BSScaleSC;
}
}   // namespace f4m_142ab00b0

// @f4 0x142be5710
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142be5720 {
// Dynamic atexit destructor for singleton reference counting // src: PDB 1.10.155

extern unsigned char DAT_1458cd038[];

struct SingletonEntry
{
	uint64_t *vtable;
	volatile long refCount;
};

void destroy_HandleEntries(void)
{
	int i = 0x1fffff;
	uint64_t **pSingleton = (uint64_t **)&DAT_1458cd038[-0x10];
	pSingleton += 2;
	do
	{
		pSingleton -= 2;
		SingletonEntry *pEntry = (SingletonEntry *)*pSingleton;
		if (pEntry != 0 && (_InterlockedDecrement(&pEntry->refCount) & 0x3ff) == 0)
		{
			((void(__fastcall *)(SingletonEntry *))pEntry->vtable[1])(pEntry);
		}
		--i;
	}
	while (i >= 0);
}
}   // namespace f4m_142be5720

// @f4 0x142be5770
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be5780 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be5780

// @f4 0x142be5780
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be5790 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be5790

// @f4 0x142be5790
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be57a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be57a0

// @f4 0x142be57a0
// `dynamic atexit destructor for 'ITweenerNodeFollowerSetup::TypeString''
namespace f4m_142be57b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ITweenerNodeFollowerSetup_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&ITweenerNodeFollowerSetup_TypeString); }
}   // namespace f4m_142be57b0

// @f4 0x142be57b0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementTweenerAgentNodeFollower''
namespace f4m_142be57c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_145ad3bc8;

void destroy_autoRegisterMovementTweenerAgentNodeFollower()
{
    DAT_145ad3bc8 = &DAT_142c69048;
}
}   // namespace f4m_142be57c0

// @f4 0x142be57c0
// `MovementTweenerAgentNodeFollower::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142be57d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142be57d0
