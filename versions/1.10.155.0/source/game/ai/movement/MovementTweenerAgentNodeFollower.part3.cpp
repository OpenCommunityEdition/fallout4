#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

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
