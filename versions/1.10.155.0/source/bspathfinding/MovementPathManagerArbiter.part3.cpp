#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <cstdint>
#include <new>
#include "BSSpinLock.h"
#include <atomic>
#include "MemoryManager.h"
#include "BSScrapArray.h"

// @f4 0x1424fee10
// IMovementPathManagerAgent::AddRestrictionsForRepath   movementpathmanagerarbiter.cpp:49
namespace f4m_1424fee20 {
class IMovementPathManagerAgent;

void IMovementPathManagerAgent_AddRestrictionsForRepath(IMovementPathManagerAgent*)
{
}
}   // namespace f4m_1424fee20

// @f4 0x1424fee20
// IMovementPathManagerAgent::OnPathComplete   movementpathmanagerarbiter.cpp:55
namespace f4m_1424fee30 {
class IMovementPathManagerAgent;

void IMovementPathManagerAgent_OnPathComplete(IMovementPathManagerAgent*)
{
}
}   // namespace f4m_1424fee30

// @f4 0x1424fee30
// MovementPathManagerAgent::MovementPathManagerAgent   movementpathmanagerarbiter.cpp:60
namespace f4m_1424fee40 {
extern void* DAT_14302fdc8[];
extern void* DAT_14302fe48[];
void MovementAgent_ctor(void* apThis);

void** MovementPathManagerAgent_ctor(void** apThis)
{
	MovementAgent_ctor(apThis);
	apThis[0] = DAT_14302fdc8;
	apThis[3] = DAT_14302fe48;
	return apThis;
}
}   // namespace f4m_1424fee40

// @f4 0x1424fee70
// MovementPathManagerAgent::~MovementPathManagerAgent   movementpathmanagerarbiter.cpp:65
namespace f4m_1424fee80 {
// IMovementPathManagerAgent subobject of MovementPathManagerAgent: only its vtable is touched here
struct MovementPathManagerAgent_IMovementPathManagerAgent {
    const void* const* vtable;
};

// MovementPathManagerAgent: a MovementAgent (vtable at +0) implementing IMovementPathManagerAgent (vtable at +0x18).  src: RTTI
struct MovementPathManagerAgent {
    const void* const* vtable;
    uint8_t unk08[0x10];
    MovementPathManagerAgent_IMovementPathManagerAgent iface;
};

// vtables of MovementPathManagerAgent and of its IMovementPathManagerAgent subobject (src: RTTI)
extern const void* const DAT_14302fdc8[];
extern const void* const DAT_14302fe48[];
// IMovementPathManagerAgent subobject destructor
void IPipelineStageInterface_dtor(MovementPathManagerAgent_IMovementPathManagerAgent* iface);
// MovementAgent base destructor
void MovementAgent_dtor(MovementPathManagerAgent* agent);

// src: RTTI: destructor of MovementPathManagerAgent
void DestroyMovementPathManagerAgent(MovementPathManagerAgent* agent)
{
    agent->vtable = DAT_14302fdc8;
    agent->iface.vtable = DAT_14302fe48;
    IPipelineStageInterface_dtor(&agent->iface);
    MovementAgent_dtor(agent);
}
}   // namespace f4m_1424fee80

// @f4 0x1424feeb0
// MovementPathManagerAgent::GetPathManagerAgentType   movementpathmanagerarbiter.cpp:70
namespace f4m_1424feec0 {
struct Virtual2
{
	virtual void F0();
	virtual void F1();
};

void MovementPathManagerAgent_GetPathManagerAgentType(char* apThis)
{
	reinterpret_cast<Virtual2*>(apThis - 0x18)->F1();
}
}   // namespace f4m_1424feec0

// @f4 0x1424feed0
// MovementPathManagerAgent::GetPipelineStageInterface   movementpathmanagerarbiter.cpp:78
namespace f4m_1424feee0 {
extern "C" {
    extern const void* IMovementPathManagerAgent_StageString;
}

struct TargetObject
{
    uint8_t unk00[0x18];
};

extern "C" void* MovementPathManagerAgent_GetPipelineStageInterface(TargetObject* self, void* ptr)
{
    if (*(void**)ptr == IMovementPathManagerAgent_StageString)
    {
        if (self != nullptr)
        {
            return (void*)((uint8_t*)self + 0x18);
        }
    }
    return nullptr;
}
}   // namespace f4m_1424feee0

// @f4 0x1424feef0
// MovementPathManagerArbiter::MovementPathManagerArbiter   movementpathmanagerarbiter.cpp:139
namespace f4m_1424fef00 {
extern char DAT_1438cc980[];          // the memory manager's storage
extern unsigned int DAT_1438cce00;    // its initialisation fence

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *(MemoryManager*)DAT_1438cc980;
    }

    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned) throw();

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence) throw();
};

// BSTArrayHeapAllocator / BSTArrayBase constructors (not declared by BSTArray.h yet).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* apBase) throw();

// src: PC_PDB_2019 (BSReadWriteLock)
struct BSReadWriteLock
{
    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

// BSReadWriteLock::BSReadWriteLock
BSReadWriteLock* BSReadWriteLock_ctor(BSReadWriteLock* apLock) throw();

// src: modding community (a spin lock constructed unlocked)
struct BSSpinLockConstructed
{
    BSSpinLockConstructed() { uiOwningThread = 0; uiLockCount = 0; }

    volatile uint32_t uiOwningThread;
    volatile uint32_t uiLockCount;
};


// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T, class Allocator>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    Allocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: local storage flagged by the capacity's top bit)
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0x80000000) {}

    uint32_t uiCapacity;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    };
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase
{
public:
    BSTSmallArray()
    {
        BSTArrayBase& base = *this;
        BSTArrayBase_ctor(&base);
    }
};

// src: PC_PDB_2019 (BSActorPathingMessageQueue, reduced to what its constructor sets)
class BSActorPathingMessageQueue
{
public:
    BSActorPathingMessageQueue() : uiRefCount(0) {}

    static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }

    void IncRef() { _InterlockedIncrement(&uiRefCount); }

    long uiRefCount;                   // 00
    BSTSmallArray<void*, 3> messages;  // 08
    BSSpinLockConstructed lock;        // 30
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(T* apObject) : pObject(apObject) { if (pObject) pObject->IncRef(); }

    T* pObject;
};

class BSPathingRequest;
class BSPathingSolution;
class IMovementControllerRegisterInterface;

// src: PC_PDB_2019
class MovementArbiter
{
public:
    MovementArbiter() throw();
    virtual ~MovementArbiter();

    void* pMovementController;     // 08
    uint32_t uiFlags;              // 10
};

// src: PC_PDB_2019
class IMovementSetGoal
{
public:
    virtual ~IMovementSetGoal();
};

// src: PC_PDB_2019
class IMovementQueryPathingState
{
public:
    virtual ~IMovementQueryPathingState();
};

// src: PC_PDB_2019
class IMovementPathManagerDataTracker
{
public:
    virtual ~IMovementPathManagerDataTracker();
};

// src: PC_PDB_2019
class MovementPathManagerNullTracker : public IMovementPathManagerDataTracker
{
};

// src: PC_PDB_2019
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance() throw();
};

class IMovementPathManagerAgent;

// src: PC_PDB_2019
class MovementPathManagerArbiter : public MovementArbiter, public IMovementSetGoal, public IMovementQueryPathingState
{
public:
    enum PATH_MANAGER_STATE
    {
        PMS_NONE = 0
    };

    MovementPathManagerArbiter();
    virtual ~MovementPathManagerArbiter();

    BSTArray<IMovementPathManagerAgent*, BSTArrayHeapAllocator> pAgentsA; // 28
    IMovementControllerRegisterInterface* pRegisterInterface;         // 40
    PATH_MANAGER_STATE eState;                                        // 48
    BSTSmartPointer<BSPathingRequest> spRequest;                      // 50
    BSTSmartPointer<BSPathingSolution> spPath;                        // 58
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;       // 60
    BSReadWriteLock Lock;                                             // 68
    unsigned int MyID;                                                // 70
    IMovementPathManagerDataTracker* pDataTracker;                    // 78
};

// src: PC_PDB_2019 0x1424fef00
MovementPathManagerArbiter::MovementPathManagerArbiter()
    : pRegisterInterface(0), eState(PMS_NONE), spMessageQueue(new BSActorPathingMessageQueue)
{
    *BSReadWriteLock_ctor(&Lock);
    MyID = 0;
    pDataTracker = &BSTSingletonImplicit<MovementPathManagerNullTracker>::QInstance();
}
}   // namespace f4m_1424fef00

// @f4 0x1424feff0
// MovementPathManagerArbiter::~MovementPathManagerArbiter   movementpathmanagerarbiter.cpp:145
namespace f4m_1424ff000 {
class BSReadWriteLock;
class MemoryManager;
void MovementPathManagerArbiter_dtor(uint8_t *self);
class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};
class MemoryManager {
    friend void MovementPathManagerArbiter_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_14302fe88;
extern uint8_t DAT_14302fec8;
extern uint8_t DAT_14302ff48;
extern uint8_t DAT_14302ffe8;
extern uint8_t DAT_143030028;
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern uint8_t IMovementSetGoal_TypeString;
extern uint8_t IMovementQueryPathingState_TypeString;
uint8_t * BSActorPathingMessageQueue_scalar_deleting_destructor(uint8_t *, uint32_t);

void BSTArrayBase_dtor(uint8_t *);
void BSTArrayHeapAllocator_Deallocate(uint8_t *);
void BSTArrayHeapAllocator_dtor(uint8_t *);
void BSPathingSolution_dtor(uint8_t *);
uint8_t IMovementInterface_dtor(uint8_t *);
void MovementArbiter_dtor(uint8_t *);

void MovementPathManagerArbiter_dtor(uint8_t *self)
{
    struct { uint8_t *v; } w_this_00;
    int *v1;
    int64_t *v2;
    uint8_t *this_01;
    uint8_t *this_02;
    uint64_t *v3;

    w_this_00.v = (uint8_t *)(self + 0x68);
    *(uint8_t ***)self = (uint8_t **)(&DAT_14302ff48);
    *(uint8_t ***)(self + 0x18) = (uint8_t **)(&DAT_14302ffe8);
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&DAT_143030028);
    ((BSReadWriteLock *)(w_this_00.v))->LockForWrite();
    v2 = *(int64_t **)(self + 0x40);
    if (v2 != (int64_t *)0x0) {
        (*(void (**)(int64_t *, uint8_t *))(*v2 + 0x20))(v2,&IMovementSetGoal_TypeString);
        (*(void (**)(int64_t *, uint8_t *))(**(int64_t **)(self + 0x40) + 0x20))(*(int64_t **)(self + 0x40),&IMovementQueryPathingState_TypeString);
        *(uint64_t *)(self + 0x40) = 0;
    }
    if (w_this_00.v != (uint8_t *)0x0) {
        ((BSReadWriteLock *)(w_this_00.v))->UnlockWrite();
    }
    this_01 = *(uint8_t **)(self + 0x60);
    if (this_01 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_01) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_destructor(this_01,1);
        }
    }
    this_02 = *(uint8_t **)(self + 0x58);
    if (this_02 != (uint8_t *)0x0) {
        if (_InterlockedDecrement((long *)&*(int *)this_02) == 0) {
            BSPathingSolution_dtor(this_02);
            if (DAT_1438cce00 != 2) {
                MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
            }
            ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(this_02), false);
        }
    }
    v3 = *(uint64_t **)(self + 0x50);
    if (v3 != (uint64_t *)0x0) {
        v1 = (int *)(v3 + 1);
        if (_InterlockedDecrement((long *)&*v1) == 0) {
            (*(void (**)(uint64_t *, uint64_t))*v3)(v3,1);
        }
    }
    if (*(int64_t *)(self + 0x28) != 0) {
        BSTArrayHeapAllocator_Deallocate((uint8_t *)(self + 0x28));
        *(uint32_t *)(self + 0x38) = 0;
    }
    BSTArrayBase_dtor((uint8_t *)(self + 0x38));
    BSTArrayHeapAllocator_dtor((uint8_t *)(self + 0x28));
    *(uint8_t ***)(self + 0x20) = (uint8_t **)(&DAT_14302fec8);
    IMovementInterface_dtor(self + 0x20);
    *(uint8_t ***)(self + 0x18) = (uint8_t **)(&DAT_14302fe88);
    IMovementInterface_dtor(self + 0x18);
    MovementArbiter_dtor((uint8_t *)self);
    return;
}
}   // namespace f4m_1424ff000

// @f4 0x1424ff170
// MovementPathManagerArbiter::GetPipelineStage   movementpathmanagerarbiter.cpp:155
namespace f4m_1424ff180 {
extern char IMovementPathManagerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementPathManagerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementPathManagerArbiter_GetPipelineStage() const
{
    return &IMovementPathManagerAgent_StageString;
}
}   // namespace f4m_1424ff180

// @f4 0x1424ff180
// MovementPathManagerArbiter::GetArbiterType   movementpathmanagerarbiter.cpp:165
namespace f4m_1424ff190 {
extern int DAT_146594858;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementPathManagerArbiter_GetArbiterType()
{
    if ((DAT_146594858 & 1) == 0)
    {
        DAT_146594858 = DAT_146594858 | 1;
        BSFixedString_ctor(typeString_f, "Path Manager Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1424ff190

// @f4 0x1424ff1e0
// MovementPathManagerArbiter::QClassArbiterType   movementpathmanagerarbiter.cpp:175
namespace f4m_1424ff1f0 {
extern int DAT_146594858;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassArbiterType_2_destroy_typeString();

void* MovementPathManagerArbiter_QClassArbiterType()
{
    if ((DAT_146594858 & 1) == 0)
    {
        DAT_146594858 = DAT_146594858 | 1;
        BSFixedString_ctor(typeString_f, "Path Manager Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1424ff1f0

// @f4 0x1424ff240
// MovementPathManagerArbiter::GetArbiterSaveType   movementpathmanagerarbiter.cpp:184
namespace f4m_1424ff250 {
class MovementPathManagerArbiter;

bool MovementPathManagerArbiter_GetArbiterSaveType(const MovementPathManagerArbiter*)
{
    return true;
}
}   // namespace f4m_1424ff250

// @f4 0x1424ff250
// MovementPathManagerArbiter::QClassArbiterSaveType   movementpathmanagerarbiter.cpp:192
namespace f4m_1424ff260 {
// Always true (a trivial override).
bool MovementPathManagerArbiter_QClassArbiterSaveType()
{
    return true;
}
}   // namespace f4m_1424ff260

// @f4 0x1424ff260
// MovementPathManagerArbiter::Activate   movementpathmanagerarbiter.cpp:199
namespace f4m_1424ff270 {
class MovementPathManagerArbiter;

struct Source_1424ff270 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x70.
void MovementPathManagerArbiter_Activate(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x70) = (*reinterpret_cast<Source_1424ff270**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424ff270

// @f4 0x1424ff290
// MovementPathManagerArbiter::RegisterWithController   movementpathmanagerarbiter.cpp:208
namespace f4m_1424ff2a0 {
extern "C" void* IMovementSetGoal_TypeString;
extern "C" void* IMovementQueryPathingState_TypeString;

struct VTable_1424ff2a0 {
    void* unk00;
    void (*func08)(void* self, void* key, void* out);
};

struct Object_1424ff2a0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

extern "C" void MovementPathManagerArbiter_RegisterWithController(Object_1424ff2a0* self, void* obj)
{
    self->unk40 = obj;
    VTable_1424ff2a0* vtable = *reinterpret_cast<VTable_1424ff2a0**>(obj);
    vtable->func08(obj, &IMovementSetGoal_TypeString, &self->unk18);
    VTable_1424ff2a0* vtable2 = *reinterpret_cast<VTable_1424ff2a0**>(obj);
    vtable2->func08(obj, &IMovementQueryPathingState_TypeString, &self->unk20);
}
}   // namespace f4m_1424ff2a0

// @f4 0x1424ff2e0
// MovementPathManagerArbiter::UnregisterWithController   movementpathmanagerarbiter.cpp:224
namespace f4m_1424ff2f0 {
uint64_t BSReadWriteLock_LockForWrite(uint64_t);
uint64_t BSReadWriteLock_UnlockWrite(uint64_t);
class DispatchInterface1424ff2f0_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424ff2f0_3d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char IMovementSetGoal_TypeString[];
extern unsigned char IMovementQueryPathingState_TypeString[];

uint64_t MovementPathManagerArbiter_UnregisterWithController(uint64_t arg1)
{
    const uint64_t callResult1 = BSReadWriteLock_LockForWrite(arg1 + 0x68);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    if (value2 == 0) {
        if (arg1 + 0x68 == 0) {
            return callResult1;
        }
        const uint64_t callResult2 = BSReadWriteLock_UnlockWrite(arg1 + 0x68);
        return callResult2;
    }
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1424ff2f0_2c*>(value2)->Invoke(reinterpret_cast<uintptr_t>(IMovementSetGoal_TypeString));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x40);
    const uint64_t callResult3 = reinterpret_cast<DispatchInterface1424ff2f0_3d*>(value5)->Invoke(reinterpret_cast<uintptr_t>(IMovementQueryPathingState_TypeString));
    *reinterpret_cast<uint64_t*>(arg1 + 0x40) = 0;
    if (arg1 + 0x68 == 0) {
        return callResult3;
    }
    const uint64_t callResult4 = BSReadWriteLock_UnlockWrite(arg1 + 0x68);
    return callResult4;
}
}   // namespace f4m_1424ff2f0

// @f4 0x1424ff350
// MovementPathManagerArbiter::UpdateSmallDelta   movementpathmanagerarbiter.cpp:254
namespace f4m_1424ff360 {
void MovementPathManagerArbiter_Update();

void MovementPathManagerArbiter_UpdateSmallDelta(void)
{
    MovementPathManagerArbiter_Update();
    return;
}
}   // namespace f4m_1424ff360

// @f4 0x1424ff360
// MovementPathManagerArbiter::UpdateLargeDelta   movementpathmanagerarbiter.cpp:264
namespace f4m_1424ff370 {
void MovementPathManagerArbiter_Update();

void MovementPathManagerArbiter_UpdateLargeDelta(void)
{
    MovementPathManagerArbiter_Update();
    return;
}
}   // namespace f4m_1424ff370

// @f4 0x1424ff370
// MovementPathManagerArbiter::AddAgent   movementpathmanagerarbiter.cpp:694
namespace f4m_1424ff380 {
// 0x1424ff380

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock {
    BSReadWriteLock* lock;
    BSAutoWriteLock(BSReadWriteLock& l) : lock(&l) { lock->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

struct Listener {
    virtual void v00();
    virtual void v08();
    virtual void OnState2(void* a, void* b);
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void OnStateOther();
};

struct Factory {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual Listener* Create(void* arg);
};

struct FactoryHolder {
    Factory* factory;
};

template <class T>
class ListenerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const T& item) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = AddUninitialized(functor, capacity, sizeof(T));
        if (idx != 0xffffffffu) {
            T* slot = static_cast<T*>(data) + idx;
            if (slot) {
                *slot = item;
            }
        }
    }
};

struct Manager {
    virtual void v00();
    virtual void* GetArg();
    char pad08[0x20];
    ListenerArray<Listener*> listeners;
    char pad40[0x08];
    int32_t state;
    uint32_t pad4C;
    uint64_t field50;
    uint64_t field58;
    uint64_t pad60;
    BSReadWriteLock lock;
};

extern "C" bool MovementPathManagerArbiter_AddAgent(Manager* self, const FactoryHolder* holder) {
    BSAutoWriteLock guard(self->lock);
    Factory* factory = holder->factory;
    bool ok = false;
    if (factory) {
        Listener* item = factory->Create(self->GetArg());
        ok = (item != nullptr);
        if (ok) {
            self->listeners.Add(item);
            switch (self->state) {
            case 0:
            case 1:
            case 3:
                item->OnStateOther();
                break;
            case 2:
                item->OnState2(&self->field50, &self->field58);
                break;
            }
        }
    }
    return ok;
}
}   // namespace f4m_1424ff380

// @f4 0x1424ff480
// MovementPathManagerArbiter::RemoveAgent   movementpathmanagerarbiter.cpp:739
namespace f4m_1424ff490 {
struct BSReadWriteLock {
    volatile int32_t writerThread;
    volatile int32_t lockCount;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);  // lock for write
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);  // unlock for write

struct BSWriteLocker {
    BSWriteLocker(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSWriteLocker()
    {
        if (lock)
            BSReadWriteLock_UnlockWrite(lock);
    }
    BSReadWriteLock* lock;
};

struct MovementPathAgentEntry;

struct MovementPathAgent {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual MovementPathAgentEntry* GetEntry(void* arbiterType);
};

struct MovementPathAgentArray : BSTArrayHeapAllocator, BSTArrayBase {
    MovementPathAgentEntry*& operator[](uint32_t index) { return static_cast<MovementPathAgentEntry**>(data)[index]; }
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t tail = size - index - 1;
        uint32_t moveCount = tail < count ? tail : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(MovementPathAgentEntry*));
        size -= count;
    }
};

class MovementPathManagerArbiter {
public:
    virtual void Unk00();
    virtual void* GetType();
    bool RemoveAgent(MovementPathAgent* const& agent) throw();

    char unk08[0x20];
    MovementPathAgentArray agents;
    char unk40[0x28];
    BSReadWriteLock lock;
};

// src: reasoned name (MovementPathManagerArbiter virtual slot 16; removes the agent's entry from the list)
bool MovementPathManagerArbiter::RemoveAgent(MovementPathAgent* const& agent) throw()
{
    BSWriteLocker locker(&lock);
    bool removed = false;
    MovementPathAgent* current = agent;
    if (current) {
        MovementPathAgentEntry* entry = current->GetEntry(GetType());
        removed = entry != 0;
        if (removed) {
            uint32_t index = static_cast<uint32_t>(-1);
            for (uint32_t i = 0; i < agents.size && index == static_cast<uint32_t>(-1); ++i) {
                if (agents[i] == entry)
                    index = i;
            }
            agents.RemoveFast(index, 1);
        }
    }
    return removed;
}
}   // namespace f4m_1424ff490

// @f4 0x1424ff570
// MovementPathManagerArbiter::RemoveAllAgents   movementpathmanagerarbiter.cpp:765
namespace f4m_1424ff580 {
extern "C" void BSReadWriteLock_LockForWrite(void* self);
extern "C" void BSReadWriteLock_UnlockWrite(void* self);

struct Cls_1424ff580 {
    uint8_t unk00[0x28];
    void* ptr28;
    uint8_t unk30[0x8];
    uint32_t field38;
    uint8_t unk3c[0x2c];
    uint8_t lock68[0x10];
};

extern "C" void MovementPathManagerArbiter_RemoveAllAgents(Cls_1424ff580* self)
{
    uint8_t* lock = self->lock68;
    BSReadWriteLock_LockForWrite(lock);
    if (self->ptr28 != nullptr) {
        self->field38 = 0;
    }
    if (lock != nullptr) {
        BSReadWriteLock_UnlockWrite(lock);
    }
}
}   // namespace f4m_1424ff580

// @f4 0x1424ff7c0
// MovementPathManagerArbiter::SetRequestRestrictions   movementpathmanagerarbiter.cpp:542
namespace f4m_1424ff7d0 {
// Pathing request: only the request's restriction word is read here.
class BSPathingRequest {
public:
    unsigned char reserved[0xd8];
    uint32_t restrictionFlags;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

// Agents are notified through virtual slot 4 of their interface.
class IMovementPathManagerAgent {
public:
    virtual void OnActivated() = 0;
    virtual void OnDeactivated() = 0;
    virtual void OnRequestChanged() = 0;
    virtual void OnPathUpdated() = 0;
    virtual void ApplyRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest) = 0;
};

class MovementPathManagerArbiter {
public:
    virtual void SetRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest);

private:
    unsigned char basePadding[8];
    IMovementPathManagerAgent** pAgents;
    unsigned char arrayPadding[8];
    uint32_t agentCount;
};

// src: PC_PDB_2019 0x1424ff7d0
void MovementPathManagerArbiter::SetRequestRestrictions(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest)
{
    BSPathingRequest* pRequest = arspRequest.pPtr;
    bool restricted = ((pRequest->restrictionFlags >> 9) & 1u) != 0;
    if (restricted)
        return;

    for (uint32_t i = 0; i < agentCount; ++i) {
        IMovementPathManagerAgent* pAgent = pAgents[i];
        pAgent->ApplyRequestRestrictions(arspRequest);
    }
}
}   // namespace f4m_1424ff7d0

// @f4 0x1424ffb20
// MovementPathManagerArbiter::ForcePathFailure   movementpathmanagerarbiter.cpp:649
namespace f4m_1424ffb30 {
// Reasoned: the record that holds this part at 0x18.
struct FUN_1424ffb30_Outer
{
    void MovementPathManagerArbiter_ClearPath(bool flag);
    uint8_t unk00[0x18];
};

struct FUN_1424ffb30_Inner
{
    void MovementPathManagerArbiter_ForcePathFailure();
};

// Forwards to the record with the flag set.
void FUN_1424ffb30_Inner::MovementPathManagerArbiter_ForcePathFailure()
{
    reinterpret_cast<FUN_1424ffb30_Outer*>(reinterpret_cast<char*>(this) - 0x18)->MovementPathManagerArbiter_ClearPath(true);
}
}   // namespace f4m_1424ffb30

// @f4 0x1424ffcb0
// MovementPathManagerArbiter::GetCurrentRequest   movementpathmanagerarbiter.cpp:778
namespace f4m_1424ffcc0 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (.?AVMovementPathManagerArbiter@@); fields from these functions
class MovementPathManagerArbiter {
public:
    virtual ~MovementPathManagerArbiter();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t pathState;      // 28 (0 done, 1-3 in progress)
    uint32_t unk2C;
    void* currentRequest;    // 30
    void* unk38;
    void* unk40;
    BSReadWriteLock lock;    // 48
};

// src: modding community (BSIntrusiveRefCounted object with a virtual destructor: deleted when its count reaches 0)
class ArbiterRequestObject {
public:
    virtual ~ArbiterRequestObject();

    volatile long refCount;  // 08
};

// src: modding community (BSTSmartPointer: assignment takes the new reference first, deletes the old object at zero)
struct ArbiterRequestPointer {
    ArbiterRequestObject* object;

    ArbiterRequestPointer& operator=(const ArbiterRequestPointer& other) throw()
    {
        ArbiterRequestObject* next = other.object;
        ArbiterRequestObject* old = object;
        if (next != old) {
            if (next) {
                _InterlockedIncrement(&next->refCount);
            }
            object = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }
};

// src: RTTI (slot 1 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the arbiter's read
// lock, copies the current request into the output and reports whether there is one.
bool MovementPathManagerArbiter_GetCurrentRequest(MovementPathManagerArbiter* arbiter, ArbiterRequestPointer& request)
{
    BSAutoReadLock locker(&arbiter->lock);
    ArbiterRequestPointer& current = reinterpret_cast<ArbiterRequestPointer&>(arbiter->currentRequest);
    request = current;
    return current.object != 0;
}
}   // namespace f4m_1424ffcc0

// @f4 0x1424ffda0
// MovementPathManagerArbiter::DidRequestComplete   movementpathmanagerarbiter.cpp:810
namespace f4m_1424ffdb0 {
class MovementPath;

struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

struct ReadLockScope
{
    BSReadWriteLock* lock;
};

struct MovementPathPointer
{
    MovementPath* path;
};

struct MovementPathManagerArbiter
{
    const void* const* vtable;  // 00
    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
    uint64_t unk18;             // 18
    uint64_t unk20;             // 20
    uint32_t pathState;         // 28
    uint32_t unk2C;             // 2C
    MovementPath* currentPath;  // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    BSReadWriteLock lock;       // 48

    uint32_t MovementPathManagerArbiter_DidRequestComplete(const MovementPathPointer& path);
};

// Maps the state of the current path to a result when the given path is the current one: states 0-2 give 0, state 3
// gives 1; anything else, or another path, gives 2.
uint32_t MovementPathManagerArbiter::MovementPathManagerArbiter_DidRequestComplete(const MovementPathPointer& path)
{
    ReadLockScope scope = {&lock};
    scope.lock->BSReadWriteLock_LockForRead();
    uint32_t result = 2;
    if (currentPath == path.path)
    {
        switch (pathState)
        {
        case 0:
            result = 0;
            break;
        case 1:
            result = 0;
            break;
        case 2:
            result = 0;
            break;
        case 3:
            result = 1;
            break;
        }
    }
    if (scope.lock)
        scope.lock->BSReadWriteLock_UnlockRead();
    return result;
}
}   // namespace f4m_1424ffdb0

// @f4 0x1424ffe20
// MovementPathManagerArbiter::DidRequestFail   movementpathmanagerarbiter.cpp:861
namespace f4m_1424ffe30 {
// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: reasoned layout. A path request handle (the request pointer first).
struct PathRequestHandle {
    void* request;
};

// src: RTTI (.?AVMovementPathManagerArbiter@@); fields from these functions
class MovementPathManagerArbiter {
public:
    virtual ~MovementPathManagerArbiter();

    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t pathState;      // 28 (0 done, 1-3 in progress)
    uint32_t unk2C;
    void* currentRequest;    // 30
    void* unk38;
    void* unk40;
    BSReadWriteLock lock;    // 48
};

// src: RTTI (slot 4 of MovementPathManagerArbiter's vtable) and a reasoned name. For the request the arbiter is
// working on: 1 when its path is done, 0 while it is being built; 2 for any other request.
uint32_t GetPathStatus(MovementPathManagerArbiter* arbiter, const PathRequestHandle& handle)
{
    BSAutoReadLock locker(&arbiter->lock);
    uint32_t status = 2;
    if (arbiter->currentRequest == handle.request) {
        switch (arbiter->pathState) {
        case 0:
            status = 1;
            break;
        case 1:
        case 2:
        case 3:
            status = 0;
            break;
        }
    }
    return status;
}
}   // namespace f4m_1424ffe30

// @f4 0x1424ffea0
// MovementPathManagerArbiter::IsRequestProcessing   movementpathmanagerarbiter.cpp:906
namespace f4m_1424ffeb0 {
class BSPathingRequest;

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiThreadID;
    volatile uint32_t uiLockCount;
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& aLock) { aLock.LockForRead(); }
    static void Unlock(T& aLock) { aLock.UnlockRead(); }
};

class IMovementQueryPathingState {
public:
    enum REQUEST_QUERY_RESULT {
        REQUEST_QUERY_RESULT_NONE = 0,
        REQUEST_QUERY_RESULT_PROCESSING = 1,
        REQUEST_QUERY_RESULT_COMPLETED = 2
    };
};

class MovementPathManagerArbiter {
public:
    enum PATH_MANAGER_STATE {
        STATE_NONE = 0,
        STATE_QUEUED = 1,
        STATE_PROCESSING = 2,
        STATE_COMPLETED = 3
    };

    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT IsRequestProcessing(
        const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) const;

private:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    PATH_MANAGER_STATE eState;
    uint32_t unk2C;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk38;
    uint64_t unk40;
    mutable BSReadWriteLock Lock;
};

// src: PC_PDB_2019 0x1424ffeb0
IMovementQueryPathingState::REQUEST_QUERY_RESULT MovementPathManagerArbiter::IsRequestProcessing(
    const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRequest) const
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> kLock(Lock);
    IMovementQueryPathingState::REQUEST_QUERY_RESULT eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
    if (spRequest.pPtr == aspRequest.pPtr) {
        switch (eState) {
        case STATE_NONE:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
            break;
        case STATE_QUEUED:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_PROCESSING;
            break;
        case STATE_PROCESSING:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_PROCESSING;
            break;
        case STATE_COMPLETED:
            eResult = IMovementQueryPathingState::REQUEST_QUERY_RESULT_NONE;
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1424ffeb0

// @f4 0x1424fff20
// MovementPathManagerArbiter::IsRequestBuilding   movementpathmanagerarbiter.cpp:963
namespace f4m_1424fff30 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the read side of a lock until Leave.
struct ReadLockScope1424fff30 {
    BSSpinLock* lock;

    void Enter(BSSpinLock& target)
    {
        lock = &target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Object1424fff30 {
    uint8_t unk00[0x28];
    uint32_t state;
    uint8_t unk2C[0x4];
    void* key;
    uint8_t unk38[0x10];
    BSSpinLock lock;
};

// Whether the object holds this key in state 1, checked under its lock.
uint32_t MovementPathManagerArbiter_IsRequestBuilding(Object1424fff30* object, void* const* key)
{
    ReadLockScope1424fff30 scope;
    scope.Enter(object->lock);
    uint32_t result = 0;
    if (object->key == *key && object->state == 1)
        result = 1;
    scope.Leave();
    return result;
}
}   // namespace f4m_1424fff30

// @f4 0x1424fff90
// MovementPathManagerArbiter::GetCurrentPathingState   movementpathmanagerarbiter.cpp:948
namespace f4m_1424fffa0 {
struct Record_1424fffa0
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
};
int MovementPathManagerArbiter_GetCurrentPathingState(const Record_1424fffa0* record)
{
    return record->unk28;
}
}   // namespace f4m_1424fffa0

// @f4 0x1424fffa0
// MovementPathManagerArbiter::GetRequestState   movementpathmanagerarbiter.cpp:956
namespace f4m_1424fffb0 {
class MovementPathManagerArbiter;

// src: RTTI (slot 8 of MovementPathManagerArbiter's vtable); the function's name is not known. Returns the 32-bit value
// at +0x28 when the key it is given matches the pointer at +0x30, otherwise -1.
int MovementPathManagerArbiter_GetRequestState(MovementPathManagerArbiter* object, void** key)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x30) == *key) {
        return *reinterpret_cast<int*>(bytes + 0x28);
    }
    return -1;
}
}   // namespace f4m_1424fffb0

// @f4 0x1424fffc0
// MovementPathManagerArbiter::SaveGame   movementpathmanagerarbiter.cpp:1195
namespace f4m_1424fffd0 {
class MovementPathManagerArbiter;

struct Stream_1424fffd0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void WriteUInt32(uint32_t value);
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void WriteFirst(void* value);
    virtual void WriteSecond(void* value);
};

// src: RTTI (slot 13 of MovementPathManagerArbiter's vtable); the function's name is not known. Writes the 32-bit value
// at +0x48 and the members at +0x50 and +0x58 to the stream.
void MovementPathManagerArbiter_SaveGame(MovementPathManagerArbiter* object, Stream_1424fffd0* stream)
{
    char* bytes = reinterpret_cast<char*>(object);
    stream->WriteUInt32(*reinterpret_cast<uint32_t*>(bytes + 0x48));
    stream->WriteFirst(bytes + 0x50);
    stream->WriteSecond(bytes + 0x58);
}
}   // namespace f4m_1424fffd0

// @f4 0x142500010
// MovementPathManagerArbiter::LoadGame   movementpathmanagerarbiter.cpp:1206
namespace f4m_142500020 {
struct Object4;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf12();
    virtual void vf11();
    
    virtual void vf13(void*);
    virtual void vf14(void*);
};

struct Object4
{
    int m0;
};

struct Object2
{
    uint8_t pad0[0x48];
    int m48;
    uint8_t pad4c[0x4];
    void* m50;
    void* m58;
    Object4* m60;
};

struct Object3
{
    volatile int m0;
    uint8_t pad4[0x4];
    unsigned int m8;
    uint8_t padc[0x1c];
    unsigned char m28;
    uint8_t pad29[0x7];
    volatile int m30;
    volatile int m34;
};

struct Object3q
{
    uint8_t pad0[0x30];
    volatile uint64_t m30;
};

extern int DAT_1438cce00;
extern int DAT_1458cd0c8;
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1458cd0a8[];
extern unsigned char QInstance_2_destroy_instance[];
void* BSActorPathingMessageQueue_scalar_deleting_destructor(void*, int);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_ctor(void*);
bool BSPathingSolution_IsValid(void*);
void* BSPathManager_ctor(void*);
extern "C" bool BSPathManager_BuildPath(void*, void*, void*, bool);
void* MovementPathManagerArbiter_ClearPath(void*, unsigned char);
extern "C" int __cdecl atexit(void (__cdecl*)(void));

void MovementPathManagerArbiter_LoadGame(Object2* apArg1, Object* apArg2)
{
    int state;
    apArg2->vf4(&state);
    (&apArg1->m48)[0] = state;
    apArg2->vf13(&apArg1->m50);
    apArg2->vf14(&apArg1->m58);

    if (apArg1->m58 != 0)
    {
        if (BSPathingSolution_IsValid((&apArg1->m58)[0]) == 0)
        {
            MovementPathManagerArbiter_ClearPath(apArg1, 1);
        }
    }

    if ((&apArg1->m48)[0] == 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }

        Object3* pNew = (Object3*)MemoryManager_Allocate(DAT_1438cc980, 0 + 0x38, 0, 0);

        Object3* value10;
        if (pNew != 0)
        {
            (&pNew->m0)[0] = 0;
            (&pNew->m8)[0] = 0x80000000;
            BSTArrayBase_ctor(&pNew->m28);
            (&pNew->m30)[0] = 0;
            (&pNew->m34)[0] = 0;
            (void)((Object3q*)pNew)->m30;
            value10 = pNew;
        }
        else
        {
            value10 = 0;
        }

        Object4* pOld = (&apArg1->m60)[0];
        if ((void*)value10 != (void*)pOld)
        {
            if (value10 != 0)
            {
                _InterlockedIncrement((long*)&value10->m0);
            }
            (&apArg1->m60)[0] = (Object4*)value10;
            if (pOld != 0)
            {
                if (_InterlockedDecrement((long*)&pOld->m0) == 0)
                {
                    BSActorPathingMessageQueue_scalar_deleting_destructor(pOld, 1);
                }
            }
        }

        if ((DAT_1458cd0c8 & 1) == 0)
        {
            DAT_1458cd0c8 = DAT_1458cd0c8 | 1;
            BSPathManager_ctor(DAT_1458cd0a8);
            atexit((void (__cdecl*)(void))(void*)QInstance_2_destroy_instance);
        }

        if (BSPathManager_BuildPath(DAT_1458cd0a8, &apArg1->m50, &apArg1->m60, 1) == 0)
        {
            MovementPathManagerArbiter_ClearPath(apArg1, 1);
        }
    }
}
}   // namespace f4m_142500020

// @f4 0x142500180
// MovementPathManagerArbiter::DidPathingFail   movementpathmanagerarbiter.cpp:984
namespace f4m_142500190 {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 9 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 0.
bool MovementPathManagerArbiter_DidPathingFail(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 0;
}
}   // namespace f4m_142500190

// @f4 0x1425001d0
// MovementPathManagerArbiter::IsPathingComplete   movementpathmanagerarbiter.cpp:991
namespace f4m_1425001e0 {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 10 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 3.
bool MovementPathManagerArbiter_IsPathingComplete(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 3;
}
}   // namespace f4m_1425001e0

// @f4 0x142500220
// MovementPathManagerArbiter::IsPathing   movementpathmanagerarbiter.cpp:998
namespace f4m_142500230 {
// src: PC_PDB_2019 0x142500230
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

// src: reasoned
struct AutoReadLock {
    BSReadWriteLock* pLock;
    AutoReadLock(BSReadWriteLock* l) : pLock(l) { pLock->LockForRead(); }
    ~AutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

// src: PC_PDB_2019 0x142500230 (sub-object view starting at the arbiter's secondary base)
struct ArbiterView_142500230 {
    uint8_t pad00[0x28];          // src: reasoned
    uint32_t eState;              // src: PC_PDB_2019 0x142500230
    uint32_t pad2c;               // src: reasoned
    void* spRequest;              // src: PC_PDB_2019 0x142500230
    uint8_t pad38[0x10];          // src: reasoned
    BSReadWriteLock Lock;         // src: PC_PDB_2019 0x142500230
    bool MovementPathManagerArbiter_IsPathing() const;
};

// src: PC_PDB_2019 0x142500230 (MovementPathManagerArbiter::IsPathing)
bool ArbiterView_142500230::MovementPathManagerArbiter_IsPathing() const {
    AutoReadLock guard(const_cast<BSReadWriteLock*>(&Lock));
    bool result;
    if (spRequest && (eState - 1) <= 1) {
        result = true;
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_142500230

// @f4 0x142500280
// MovementPathManagerArbiter::IsPathValid   movementpathmanagerarbiter.cpp:1005
namespace f4m_142500290 {
// Acquires the spin lock.  src: reasoned name
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);

// Releases one level of the spin lock.  src: reasoned name
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// The arbiter state the query reads.  src: RTTI (MovementPathManagerArbiter)
struct MovementPathManagerArbiter
{
    uint8_t pad000[0x28];   // 0x000
    uint32_t mode;          // 0x028
    uint8_t pad02c[0x04];   // 0x02c
    void* owner;            // 0x030
    uint8_t pad038[0x10];   // 0x038
    BSSpinLock lock;        // 0x048
};

// The lock scope, released at the end of the query.  src: reasoned name
struct Guard
{
    BSSpinLock* lock;   // 0x00
};

// Reports whether the arbiter has an owner in the ready mode.  src: RTTI
// (MovementPathManagerArbiter, virtual function slot 12)
bool MovementPathManagerArbiter_IsPathValid(MovementPathManagerArbiter* self)
{
    Guard guard;
    guard.lock = &self->lock;
    BSReadWriteLock_LockForRead(guard.lock);

    bool result = self->owner != NULL && self->mode == 2;

    if (guard.lock != NULL)
        BSReadWriteLock_UnlockRead(guard.lock);
    return result;
}
}   // namespace f4m_142500290

// @f4 0x1425002d0
// MovementPathManagerArbiter::IsWaitingOnPath   movementpathmanagerarbiter.cpp:1012
namespace f4m_1425002e0 {
class MovementPathManagerArbiter;

// src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    uint32_t threadID;
    volatile long lock;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::LockForRead
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();  // BSReadWriteLock::UnlockRead

// src: modding community (BSAutoReadLock: locks for reading for its lifetime)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock()
    {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }

    BSReadWriteLock* lock;
};

// src: RTTI (slot 13 of MovementPathManagerArbiter's vtable); the function's name is not known. Under the read lock
// at +0x48, answers whether there is a current request (+0x30) and the path state (+0x28) is 1.
bool MovementPathManagerArbiter_IsWaitingOnPath(MovementPathManagerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    BSAutoReadLock locker(reinterpret_cast<BSReadWriteLock*>(bytes + 0x48));
    return *reinterpret_cast<void**>(bytes + 0x30) && *reinterpret_cast<uint32_t*>(bytes + 0x28) == 1;
}
}   // namespace f4m_1425002e0

// @f4 0x1425003f0
// MovementPathManagerArbiter::UpdateBuildingPath   movementpathmanagerarbiter.cpp:321
namespace f4m_142500400 {
extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

void MemoryManager_Deallocate(void* buffer, void* ptr, int zero);
void MemoryManager_UpdateInitState(void* buffer, void* fence);
void BSPathingSolution_dtor(void* solution);
void BSActorPathingMessage_ctor(void* message);
bool BSActorPathingMessageQueue_TryPop(void* queue, void* message);
void MovementPathManagerArbiter_SetCurrentPath(void* self, void* solution);
void MovementPathManagerArbiter_ClearPath(void* self, char flag);
}

// BSPathingRequest  // src: PDB 1.10.155
struct BSPathingRequest
{
    virtual void dtr_BSPathingRequest(int flags) {} // +0x00 scalar deleting destructor
    volatile long refCount;                         // +0x08
    char pad[0xae];                                 // +0x0c
    unsigned char uiFlags;                          // +0xba
};

// BSPathingSolution  // src: PDB 1.10.155
struct BSPathingSolution
{
    volatile long refCount;        // +0x00
    char pad0[0x7c];               // +0x04
    unsigned int virtualNodeCount; // +0x80
    char pad1[0x28];               // +0x84
    unsigned char bIncompletePath; // +0xac
};

// BSActorPathingMessage  // src: PDB 1.10.155
struct BSActorPathingMessage
{
    int msgType;                       // +0x00
    char pad[4];                       // +0x04
    BSPathingRequest* spRequest;       // +0x08
    BSPathingSolution* spSolution;     // +0x10
};

// MovementPathManagerArbiter  // src: PDB 1.10.155
struct MovementPathManagerArbiter
{
    char pad0[0x50];
    BSPathingRequest* spRequest;       // +0x50
    void* spPath;                      // +0x58
    void* spMessageQueue;              // +0x60
};

// MovementPathManagerArbiter::UpdateBuildingPath  // src: PDB 1.10.155
extern "C" void MovementPathManagerArbiter_UpdateBuildingPath(MovementPathManagerArbiter* self, void* formal)
{
    BSActorPathingMessage message;
    BSActorPathingMessage_ctor(&message);
    if (BSActorPathingMessageQueue_TryPop(self->spMessageQueue, &message))
    {
        if (message.msgType == 0)
        {
            MovementPathManagerArbiter_SetCurrentPath(self, &message.spSolution);
        }
        else if ((self->spRequest->uiFlags & 1) != 0
                 && message.spSolution->bIncompletePath != 0
                 && message.spSolution->virtualNodeCount >= 2)
        {
            MovementPathManagerArbiter_SetCurrentPath(self, &message.spSolution);
        }
        else
        {
            MovementPathManagerArbiter_ClearPath(self, 1);
        }
    }

    BSPathingSolution* solution = message.spSolution;
    if (solution != nullptr && _InterlockedDecrement(&solution->refCount) == 0)
    {
        BSPathingSolution_dtor(solution);
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, solution, 0);
    }

    BSPathingRequest* request = message.spRequest;
    if (request != nullptr && _InterlockedDecrement(&request->refCount) == 0)
    {
        request->dtr_BSPathingRequest(1);
    }
}
}   // namespace f4m_142500400

// @f4 0x1425004e0
// MovementPathManagerArbiter::UpdateProcessingPath   movementpathmanagerarbiter.cpp:367
namespace f4m_1425004f0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3(__int64, __int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1(__int64, __int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1(__int64, float, int);
};

extern unsigned char DAT_142c496c8[];
extern unsigned char DAT_142c49db8[];
extern unsigned char DAT_1459d75b8[];
void BSTArrayBase_ctor(__int64);
__int64 BSTArrayBase_InitialReserve(__int64, __int64, int, int);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
__int64 BSPathingLocation_ctor(__int64);
void BSPathingLocation_dtor(__int64);
__int64 MovementPathManagerArbiter_ProcessAgentResult(__int64, int, __int64);

struct U_lframe_1425004f0 { __int64 q[6]; U_lframe_1425004f0() {} }; void MovementPathManagerArbiter_UpdateProcessingPath(__int64 a0, __int64 a1)
{
    U_lframe_1425004f0 lframe;
    unsigned int v1011; int v_pre108;
    __int64 v1012; int v_pre102;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    __int64 v1029;
    unsigned int v1030;
    unsigned __int64 v1031;
    unsigned int v1032;
    __int64 v1033;
    __int64 v1034;
    unsigned int v1035;
    __int64 v1040;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    __int64 v1053;
    unsigned int v1066;
    unsigned int v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1090;
    __int64 v1091;
    unsigned int v1092;
    __int64 v1093;
    int v_lh0;
    __int64 v1094;
    __int64 v1095;
    __int64 v1109;
    unsigned int v1112;
    unsigned int v1113;
    __int64 v1114;
    unsigned int v1115;
    __int64 v1116;
    __int64 v1121;
    unsigned int v1130;
    __int64 v1131;
    __int64 v1132;
    __int64 v1133;
    __int64 v1134;
    float v1135;
    __int64 v1136;
    __int64 v1137;
    unsigned int v1138;
    __int64 v1152;
    unsigned int v1155;
    __int64 v1156;
    __int64 v1157;
    __int64 v1158;
    __int64 v1172;
    __int64 v1186;
    unsigned char t22;
    unsigned char t30;
    v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
    v1012 = (unsigned int)((unsigned int)0);
    v1013 = (__int64)((__int64)(a0));
    v1014 = (__int64)((__int64)&lframe + (__int64)40);
    v1015 = (__int64)((__int64)(a1));
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1012);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1012);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1012));
    v_pre102 = *(int*)((char*)((__int64)(a0)) + 56); v_pre108 = *(int*)((char*)((__int64)(a0)) + 56); BSTArrayBase_ctor((__int64)(v1014));
    v1029 = (__int64)((__int64)DAT_142c49db8);
    v1030 = (unsigned int)(((unsigned int)(v_pre102)));
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1029);
    v1031 = (__int64)((__int64)&lframe + (__int64)16);
    v1032 = (unsigned int)((unsigned int)(v1012) + (unsigned int)64);
    v1033 = (__int64)((__int64)&lframe);
    v1034 = (__int64)((__int64)&lframe + (__int64)40);
    v1035 = (unsigned int)((((unsigned int)(v_pre108)) > v1011) ? v1011 : v1030);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1031);
    *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1012));
    v1040 = (__int64)BSTArrayBase_InitialReserve((__int64)(v1034), (__int64)(v1033), (int)((int)(v1035)), (int)((int)(v1032)));
    v1049 = (__int64)((__int64)DAT_142c496c8);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1049);
    if ((unsigned char)(v1040) != (unsigned char)0) {
        if (v1011 != (unsigned int)0) {
            v1050 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1051 = (unsigned int)(v1011);
            v1052 = (__int64)(v1050);
            do {
                v1040 = (__int64)((v1052 + (__int64)50) + (__int64)(-50));
                if (v1040 != (__int64)0) {
                    v1053 = (__int64)((v1052 + (__int64)50) + (__int64)(-42));
                    *(int*)((char*)(v1040)) = (int)((unsigned int)(v1012));
                    v1040 = (__int64)BSPathingLocation_ctor((__int64)(v1053));
                    *(int*)((char*)((v1052 + (__int64)50)) + 6) = (int)((unsigned int)(v1012));
                    std::atomic_signal_fence(std::memory_order_seq_cst); *(unsigned char*)((char*)((v1052 + (__int64)50))) |= (unsigned char)2;
                }
                v1052 = (__int64)(v1052 + (__int64)64);
                v1051 = (__int64)(v1051 - (__int64)1);
            } while (v1051 != (__int64)0);
            *(int*)((char*)((__int64)&lframe) + 40) = (int)(v1011);
        }
    }
    v1066 = (unsigned int)((unsigned int)(v1012));
    v1067 = (unsigned int)((unsigned int)(v1012));
    if ((unsigned int)*(int*)((char*)(v1013) + 56) > (unsigned int)(v1012)) {
        do {
            v1068 = (__int64)(*(__int64*)((char*)(v1013) + 40));
            v1069 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1070 = (unsigned int)(v1067);
            v1071 = (__int64)(*(__int64*)((char*)(v1068) + (v1070)*8));
            v1072 = (__int64)(v1070 << (unsigned char)6);
            v1073 = (__int64)(v1015);
            v1074 = (__int64)(*(__int64*)((char*)(v1071)));
            v1075 = (__int64)(v1069 + v1072);
            v1076 = (__int64)(v1071);
            ((vc0*)(v1076))->s3((__int64)(v1073), (__int64)(v1075));
            v1090 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
            v1091 = (__int64)((__int64)&v_lh0);
            v1092 = (unsigned int)(*(int*)((char*)(v1072) + v1090));
            v1093 = (__int64)(v1071);
            v_lh0 = (int)(v1092);
            v1094 = (__int64)(*(__int64*)((char*)(v1013) + 120));
            v1095 = (__int64)(*(__int64*)((char*)(v1094)));
            ((vc1*)(v1094))->s1((__int64)(v1093), (__int64)(v1091));
            v1066 = (unsigned int)((v_lh0 > (int)(v1066)) ? (unsigned int)(v_lh0) : v1066);
            v1067 = (unsigned int)(v1067 + (unsigned int)1);
        } while (v1067 < (unsigned int)*(int*)((char*)(v1013) + 56));
    }
    v1109 = (__int64)(*(__int64*)((char*)(v1013) + 80));
    if (v1109 != (__int64)0) {
        v1112 = (unsigned int)(*(int*)((char*)(v1109) + 216));
        v1113 = (unsigned int)(v1112 >> (unsigned char)11);
        t22 = (unsigned char)((unsigned char)(v1113) & (unsigned char)1);
        if (t22 != (unsigned char)0) goto L142500699;
    }
    v1114 = (__int64)((__int64)&v_lh0);
    v1115 = (unsigned int)(v1066);
    v1116 = (__int64)(v1013);
    *(unsigned char*)&v_lh0 = (unsigned char)((unsigned char)(v1012));
    v1121 = (__int64)MovementPathManagerArbiter_ProcessAgentResult((__int64)(v1116), (int)((int)(v1115)), (__int64)(v1114));
    if ((unsigned char)(v_lh0) != (unsigned char)(v1012)) {
        v1130 = (unsigned int)((unsigned int)(v1012));
        if ((unsigned int)*(int*)((char*)(v1013) + 56) > v1130) {
            do {
                v1131 = (unsigned int)(v1130);
                v1132 = (__int64)(v1131 << (unsigned char)6);
                v1133 = (__int64)(v1132 + (__int64)*(__int64*)((char*)((__int64)&lframe) + 24));
                if ((int)*(int*)((char*)(v1133)) == (int)4) {
                    t30 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1133) + 50) & (unsigned char)2);
                    if (t30 <= (unsigned char)0) {
                        v1134 = (__int64)((__int64)(*(__int64*)DAT_1459d75b8));
                        v1135 = (float)(*(float*)((char*)(v1133) + 56));
                        v1136 = (__int64)(v1133 + (__int64)8);
                        v1137 = (__int64)(*(__int64*)((char*)(v1134)));
                        v1138 = (unsigned int)((unsigned int)0);
                        ((vc2*)(v1134))->s1((__int64)(v1136), (float)(v1135), (int)((int)(v1138)));
                    }
                }
                v1130 = (unsigned int)(v1130 + (unsigned int)1);
            } while (v1130 < (unsigned int)*(int*)((char*)(v1013) + 56));
        }
    }
    L142500699:;
    v1152 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1152 != (__int64)0) {
        v1155 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
        if (v1155 != (unsigned int)0) {
            v1156 = (__int64)(v1152 + (__int64)8);
            v1157 = (unsigned int)(v1155);
            do {
                v1158 = (__int64)(v1156);
                BSPathingLocation_dtor((__int64)(v1158));
                v1156 = (__int64)(v1156 + (__int64)64);
                v1157 = (__int64)(v1157 - (__int64)1);
            } while (v1157 != (__int64)0);
        }
        v1172 = (__int64)((__int64)&lframe + (__int64)16);
        BSScrapArrayAllocator_Deallocate((__int64)(v1172));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1012));
    }
    v1186 = (__int64)((__int64)&lframe + (__int64)40);
    BSTArrayBase_dtor((__int64)(v1186));
    return;
}
}   // namespace f4m_1425004f0

// @f4 0x1425008e0
// MovementPathManagerArbiter::ProcessAgentResult   movementpathmanagerarbiter.cpp:1256
namespace f4m_1425008f0 {
extern char IMovementSetPathFollowing_TypeString;
extern char IMovementPlannerSetArbitration_TypeString;

class Movie_1425008f0
{
public:
    virtual void v00();
    virtual int Advance(int mode);          // 0x08
    virtual void v02();
    virtual void v03();
    virtual void Release();                 // 0x20
};

class Registry_1425008f0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual Movie_1425008f0* Find(const void* key);    // 0x18
};

struct Target_1425008f0
{
    char pad000[0xd8];
    uint32_t flags;                         // 0xd8

    bool IsBlocked() const { return (flags >> 8) & 1; }
};

class Loader_1425008f0
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual bool Load(Target_1425008f0** target);  // 0xc8
};

class Listener_1425008f0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void Notify(Target_1425008f0** target);  // 0x10
};

struct Handle_1425008f0
{
    void* ptr;
};

void BSTSmartPointer_op_assign(Handle_1425008f0* handle, void* value);
void* BSPathManager_QInstance();
bool BSPathManager_BuildPath(void* manager, Target_1425008f0** target, Handle_1425008f0* out, bool flag);

class Menu_1425008f0
{
public:
    void MovementPathManagerArbiter_ProcessAgentResult(int state, bool* handled);
    void MovementPathManagerArbiter_ClearPath(bool flag);

    void* vtable;                           // 0x00
    char pad08[0x10 - 0x08];
    Loader_1425008f0* loader;               // 0x10
    Listener_1425008f0 listener;            // 0x18
    char pad20[0x40 - 0x20];
    Registry_1425008f0* registry;           // 0x40
    uint32_t status;                        // 0x48
    char pad4c[0x50 - 0x4c];
    Target_1425008f0* target;               // 0x50
    Handle_1425008f0 pending;               // 0x58
    Handle_1425008f0 result;                // 0x60
};


void Menu_1425008f0::MovementPathManagerArbiter_ProcessAgentResult(int state, bool* handled)
{
    *handled = false;
    switch (state)
    {
    case 0:
        return;
    case 1:
    {
        Movie_1425008f0* movie = registry->Find(&IMovementSetPathFollowing_TypeString);
        if (movie)
            movie->Advance(1);
        break;
    }
    case 2:
    {
        Movie_1425008f0* movie = registry->Find(&IMovementPlannerSetArbitration_TypeString);
        if (movie)
            movie->Release();
        break;
    }
    case 3:
    {
        int progress = 0;
        Movie_1425008f0* movie = registry->Find(&IMovementSetPathFollowing_TypeString);
        if (movie)
            progress = movie->Advance(1);
        if (target->IsBlocked() || progress == 1 || status == 1)
        {
            if (target->IsBlocked() && progress == 0)
                MovementPathManagerArbiter_ProcessAgentResult(4, handled);
        }
        else
        {
        bool loaded = loader->Load(&target);
        listener.Notify(&target);
        BSTSmartPointer_op_assign(&pending, 0);
        if (loaded && BSPathManager_BuildPath(BSPathManager_QInstance(), &target, &result, true))
            status = 1;
        else
            MovementPathManagerArbiter_ClearPath(true);
        }
        break;
    }
    case 4:
    {
        Movie_1425008f0* movie = registry->Find(&IMovementSetPathFollowing_TypeString);
        if (movie && movie->Advance(0) == 2)
        {
            MovementPathManagerArbiter_ClearPath(true);
            *handled = true;
        }
        break;
    }
    }
}
}   // namespace f4m_1425008f0

// @f4 0x142500ab0
// MovementPathManagerArbiter::SetStaticPathState   movementpathmanagerarbiter.cpp:1241
namespace f4m_142500ac0 {
struct Object;
class Type1_40;
class Result3;
struct Local8;
class Type4_0;
class Result0;

struct Object
{
	char pad00[0x40];
	Type1_40* p40;
};

class Type1_40
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual Result0* V3(void*);
};

class Result3
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct Local8
{
	Type4_0* p0;
};

class Type4_0
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Result0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(void*);
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char IMovementMessageInterface_TypeString[];
void MemoryManager_UpdateInitState(void*, void*);
Result3* MovementMessageSetStaticPath_ctor(unsigned __int64, unsigned int);

void MovementPathManagerArbiter_SetStaticPathState(Object* apThis, unsigned char auiArg1)
{
	Local8 kLocal8;
	Type1_40* v0 = (Type1_40*)apThis->p40;
	if (v0)
	{
	Result0* r0 = v0->V3(IMovementMessageInterface_TypeString);
	if (r0)
	{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r2 = (unsigned __int64)DAT_1438cc980.Allocate(0x18, 0, false);
	Result3* v1;
	if (r2)
	{
	Result3* r3 = MovementMessageSetStaticPath_ctor(r2, (unsigned char)((unsigned char)auiArg1));
	if (r3)
	{
	_InterlockedIncrement(&r3->u8);
	}
	v1 = (Result3*)r3;
	}
	else
	{
	v1 = 0;
	}
	kLocal8.p0 = (Type4_0*)v1;
	if (v1)
	{
	_InterlockedIncrement(&v1->u8);
	}
	r0->V2(&kLocal8);
	Type4_0* v2 = (Type4_0*)kLocal8.p0;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
	if (v1)
	{
	if (!_InterlockedDecrement(&v1->u8))
	{
	v1->V0(1);
	}
	}
	}
	}
}
}   // namespace f4m_142500ac0

// @f4 0x142501080
// IStaticAvoidNodeManager::~IStaticAvoidNodeManager   movementpathmanagerarbiter.cpp:115
namespace f4m_142501090 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_1459d75b8;
extern void* DAT_142d49f50[];

void IStaticAvoidNodeManager_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d49f50;
	DAT_1459d75b8 = 0;
}
}   // namespace f4m_142501090

// @f4 0x1425010a0
// BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount><MovementMessageNewPath>   bstsmartpointer.h:163
namespace f4m_1425010b0 {
extern "C" void* BSTSmartPointer_ctor(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_1425010b0

// @f4 0x1425010c0
// BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount><MovementMessagePathCleared>   bstsmartpointer.h:163
namespace f4m_1425010d0 {
extern "C" void* BSTSmartPointer_ctor_2(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_1425010d0

// @f4 0x1425010e0
// BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount><MovementMessagePathComplete>   bstsmartpointer.h:163
namespace f4m_1425010f0 {
extern "C" void* BSTSmartPointer_ctor_3(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_1425010f0

// @f4 0x142501100
// BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount><MovementMessagePathFailed>   bstsmartpointer.h:163
namespace f4m_142501110 {
extern "C" void* BSTSmartPointer_ctor_4(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace f4m_142501110

// @f4 0x142501120
// BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount><MovementMessageSetStaticPath>   bstsmartpointer.h:152
namespace f4m_142501130 {
struct Counted_142501130 {
    void* vtable;
    volatile long refCount;
};

// Copies a reference-counted pointer into the target and takes one more reference on the pointee; returns the target.
Counted_142501130** BSTSmartPointer_ctor_5(Counted_142501130** target, Counted_142501130* const* source)
{
    *target = *source;
    if (*source) {
        _InterlockedIncrement(&(*source)->refCount);
    }
    return target;
}
}   // namespace f4m_142501130

// @f4 0x142501300
// AutoRegisterMovementArbiterCreator<MovementPathManagerArbiter>::AutoRegisterMovementArbiterCreator<MovementPathManagerArbiter>   movementarbiter.h:157
namespace f4m_142501310 {
struct MovementCreator
{
    const void* const* vtable;
};

struct FixedString
{
    const char* text;
};

struct CreatorTable
{
    uint32_t allocatorFlags;
    uint32_t capacity;
};

struct CreatorManager
{
    const void* vtable;
    CreatorTable table;
};

extern const void* const DAT_143030200[];
extern const void* const DAT_143030240[];

CreatorManager* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(CreatorTable* table, const FixedString& name, MovementCreator* const& creator);
void MovementArbiter_RegisterSaveType(uint8_t category, const FixedString& name);

MovementCreator* AutoRegisterMovementArbiterCreator_ctor(MovementCreator* creator, const FixedString& name, uint8_t category)
{
    MovementCreator* const entry = creator;
    creator->vtable = DAT_143030200;
    BSTScatterTableBase_SetAtImpl(&BSTSingletonImplicit_QInstance()->table, name, entry);

    creator->vtable = DAT_143030240;
    MovementArbiter_RegisterSaveType(category, name);
    return creator;
}
}   // namespace f4m_142501310

// @f4 0x142501540
// MovementMessageNewPath::MovementMessageNewPath   movementmessagenewpath.h:72
namespace f4m_142501550 {
extern "C" void MovementMessagePathEvent_ctor(void* self);
extern "C" void* DAT_1430300a8;

struct RefCounted_142501550 {
    volatile long refCount;
};

struct MovementMessageNewPath_142501550 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted_142501550* ref;
};

extern "C" MovementMessageNewPath_142501550* MovementMessageNewPath_ctor(MovementMessageNewPath_142501550* self, void* a2, RefCounted_142501550** src)
{
    MovementMessagePathEvent_ctor(self);
    self->vtable = &DAT_1430300a8;
    self->ref = *src;
    RefCounted_142501550* p = *src;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    return self;
}
}   // namespace f4m_142501550

// @f4 0x142501580
// MovementMessageUpdateRequestImmediate::MovementMessageUpdateRequestImmediate   movementmessagenewpath.h:101
namespace f4m_142501590 {
extern "C" void MovementMessagePathEvent_ctor(void* self);
extern "C" void* DAT_1430300a8;
extern "C" void* DAT_1430300e8;

struct MovementMessageNewPath_142501590 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    volatile long* ref18;
};

extern "C" MovementMessageNewPath_142501590* MovementMessageUpdateRequestImmediate_ctor(MovementMessageNewPath_142501590* self, void* a2, void** a3)
{
    MovementMessagePathEvent_ctor(self);
    self->vtable = &DAT_1430300a8;
    long* p = static_cast<long*>(*a3);
    self->ref18 = p;
    long* q = static_cast<long*>(*a3);
    if (q != nullptr) {
        _InterlockedIncrement(q);
    }
    self->vtable = &DAT_1430300e8;
    return self;
}
}   // namespace f4m_142501590

// @f4 0x1425015d0
// MovementPathManagerAgentReturnData::MovementPathManagerAgentReturnData   imovementpathmanageragent.h:66
namespace f4m_1425015e0 {
struct BSPathingLocation
{
    BSPathingLocation();
    void SetFlag() { bFlag1 = 1; }
    unsigned long long unk00;
    char unk08[0x22];
    unsigned char bFlag0 : 1;
    unsigned char bFlag1 : 1;
    unsigned char bFlagRest : 6;
    char unk2b[5];
};

struct MovementPathManagerAgentReturnData
{
    enum AGENT_RESULT { AR_0 = 0 };
    AGENT_RESULT eResult;
    BSPathingLocation FailureLocation;
    float fFailureRadius;
    MovementPathManagerAgentReturnData();
};

// src: PC_PDB_2019 0x1425015e0
MovementPathManagerAgentReturnData::MovementPathManagerAgentReturnData()
    : eResult(AR_0), FailureLocation(), fFailureRadius(0.0f)
{
    FailureLocation.SetFlag();
}
}   // namespace f4m_1425015e0

// @f4 0x142501650
// BSScrapArray<MovementPathManagerAgentReturnData>::~BSScrapArray<MovementPathManagerAgentReturnData>
namespace f4m_142501660 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSPathingLocation_dtor(void* p);

struct _142501660_Elem {
    uint8_t pad0[0x8];
    void* name;
    uint8_t tail[0x30];
};

struct _142501660_Arr {
    uint64_t pad0;
    _142501660_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _142501660_Arr::Clear() {
    _142501660_Elem* p = data;
    if (p) {
        uint32_t n = size;
        for (uint32_t i = 0; i < n; ++i) {
            BSPathingLocation_dtor(&p[i].name);
        }
        BSScrapArrayAllocator_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace f4m_142501660

// @f4 0x142501850
// MovementMessageNewPath::~MovementMessageNewPath   movementmessagenewpath.h:73
namespace f4m_142501860 {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void MovementMessagePathEvent_dtor(void* self);
extern "C" void* DAT_1430300a8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_142501860 {
    volatile long refCount;
};

struct Cls_142501860 {
    void* vtable;
    uint8_t unk08[0x10];
    RefCounted_142501860* unk18;
};

extern "C" void MovementMessageNewPath_dtor(Cls_142501860* self)
{
    RefCounted_142501860* rbx = self->unk18;
    self->vtable = &DAT_1430300a8;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->refCount) == 0) {
            BSPathingSolution_dtor(rbx);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
        }
    }
    MovementMessagePathEvent_dtor(self);
}
}   // namespace f4m_142501860

// @f4 0x1425019e0
// AutoRegisterMovementArbiterCreator<MovementPathManagerArbiter>::`scalar deleting destructor'
namespace f4m_1425019f0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1425019f0

// @f4 0x142501ad0
// IMovementPathManagerAgent::`scalar deleting destructor'
namespace f4m_142501ae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void IPipelineStageInterface_dtor(void*, int);

void* IMovementPathManagerAgent_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    IPipelineStageInterface_dtor(apArg1, apArg2);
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
}   // namespace f4m_142501ae0

// @f4 0x142501b80
// IMovementQueryPathingState::`scalar deleting destructor'
namespace f4m_142501b90 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryPathingState, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryPathingState
{
public:
	virtual ~IMovementQueryPathingState() { IMovementInterface_dtor(this); }

	void* IMovementQueryPathingState_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementQueryPathingState::IMovementQueryPathingState_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementQueryPathingState::~IMovementQueryPathingState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142501b90

// @f4 0x142501be0
// IMovementSetGoal::`scalar deleting destructor'
namespace f4m_142501bf0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetGoal, vtable slot 0 is its scalar deleting destructor)
class IMovementSetGoal
{
public:
	virtual ~IMovementSetGoal() { IMovementInterface_dtor(this); }

	void* IMovementSetGoal_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementSetGoal::IMovementSetGoal_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementSetGoal::~IMovementSetGoal();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142501bf0

// @f4 0x142501c40
// MovementMessageNewPath::`scalar deleting destructor'
namespace f4m_142501c50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementMessageNewPath_dtor(void*, int);

void* MovementMessageNewPath_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementMessageNewPath_dtor(apArg1, apArg2);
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
}   // namespace f4m_142501c50

// @f4 0x142501ca0
// MovementMessageUpdateRequestImmediate::`scalar deleting destructor'
namespace f4m_142501cb0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void MovementMessageNewPath_dtor(void* object);

// src: RTTI (MovementMessageUpdateRequestImmediate, vtable slot 0 is its scalar deleting destructor)
class MovementMessageUpdateRequestImmediate
{
public:
	virtual ~MovementMessageUpdateRequestImmediate() { MovementMessageNewPath_dtor(this); }

	void* MovementMessageUpdateRequestImmediate_scalar_deleting_destructor(unsigned int flags);
};

void* MovementMessageUpdateRequestImmediate::MovementMessageUpdateRequestImmediate_scalar_deleting_destructor(unsigned int flags)
{
	this->MovementMessageUpdateRequestImmediate::~MovementMessageUpdateRequestImmediate();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_142501cb0

// @f4 0x142501d00
// MovementPathManagerAgent::`scalar deleting destructor'
namespace f4m_142501d10 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// MovementPathManagerAgent (src: RTTI)
struct MovementPathManagerAgent {
    const void* const* vtable;
    char unknown08[0x10];
    const void* const* vtableIMovementPathManagerAgent;
};

// src: RTTI vtable ??_7MovementPathManagerAgent@@6B@
extern const void* const DAT_14302fdc8[];
// src: RTTI vtable ??_7MovementPathManagerAgent@@6BIMovementPathManagerAgent@@@
extern const void* const DAT_14302fe48[];
void IPipelineStageInterface_dtor(void* object);
void MovementAgent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the MovementPathManagerAgent vtable)
MovementPathManagerAgent* MovementPathManagerAgent_ScalarDeletingDestructor(MovementPathManagerAgent* object, uint32_t flags)
{
    object->vtable = DAT_14302fdc8;
    object->vtableIMovementPathManagerAgent = DAT_14302fe48;
    IPipelineStageInterface_dtor(&object->vtableIMovementPathManagerAgent);
    MovementAgent_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_142501d10

// @f4 0x142501de0
// MovementPathManagerArbiter::`scalar deleting destructor'
namespace f4m_142501df0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPathManagerArbiter_dtor(void*, int);

void* MovementPathManagerArbiter_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementPathManagerArbiter_dtor(apArg1, apArg2);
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
}   // namespace f4m_142501df0

// @f4 0x142502150
// MovementMessageNewPath::GetType   movementmessagenewpath.h:83
namespace f4m_142502160 {
extern int DAT_145ac67f8;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageNewPath_GetType()
{
    if (DAT_145ac67f8 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145ac67f8, "MovementMessageNewPath", 0, 0);
    }
    return DAT_145ac67f8;
}
}   // namespace f4m_142502160

// @f4 0x142502190
// MovementMessageUpdateRequestImmediate::GetType   movementmessagenewpath.h:104
namespace f4m_1425021a0 {
extern int DAT_145ac67fc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int MovementMessageUpdateRequestImmediate_GetType()
{
    if (DAT_145ac67fc == 0)
    {
        BSCRC32_GenerateCRC(&DAT_145ac67fc, "MovementMessageNewPathImmediate", 0, 0);
    }
    return DAT_145ac67fc;
}
}   // namespace f4m_1425021a0

// @f4 0x142502210
// BSTArray<MovementPathManagerAgentReturnData,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_142502220 {
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

class ScrapArray_142502220 : public BSScrapArrayAllocator
{
public:
    bool BSTArray_InitialSetup(uint32_t minCount, uint32_t count);
    void BSTArray_ConstructDefaultItems(uint32_t first, uint32_t count);

    BSTArrayBase base;      // 0x18
};

bool ScrapArray_142502220::BSTArray_InitialSetup(uint32_t minCount, uint32_t count)
{
    base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t n = minCount > count ? minCount : count;
    bool ok = BSTArrayBase_InitialReserve(&base, functor, n, 0x40);
    if (ok && count != 0) {
        BSTArray_ConstructDefaultItems(0, count);
        base.size = count;
    }
    return ok;
}
}   // namespace f4m_142502220

// @f4 0x142b3a810
// `dynamic initializer for 'IMovementPathManagerAgent::StageString''   movementpathmanagerarbiter.cpp:123
namespace f4m_142b3a820 {
class BSFixedString;

extern BSFixedString IMovementPathManagerAgent_StageString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StageString();
extern int atexit_f(void (*cleanup)());

void init_StageString()
{
    BSFixedString_ctor(&IMovementPathManagerAgent_StageString, "Path Manager Stage");
    atexit_f(destroy_StageString);
}
}   // namespace f4m_142b3a820

// @f4 0x142b3a840
// `dynamic initializer for 'IMovementQueryPathingState::TypeString''   movementpathmanagerarbiter.cpp:122
namespace f4m_142b3a850 {
class BSFixedString;

extern BSFixedString IMovementQueryPathingState_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryPathingStateFixedString()
{
    BSFixedString_ctor(&IMovementQueryPathingState_TypeString, "IMovementQueryPathingState");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3a850

// @f4 0x142b3a870
// `dynamic initializer for 'IMovementSetGoal::TypeString''   movementpathmanagerarbiter.cpp:121
namespace f4m_142b3a880 {
class BSFixedString;

extern BSFixedString IMovementSetGoal_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString_2();

// src: The initializer's string literal supplies the name.
void InitializeIMovementSetGoalFixedString()
{
    BSFixedString_ctor(&IMovementSetGoal_TypeString, "IMovementSetGoal");
    atexit_f(destroy_TypeString_2);
}
}   // namespace f4m_142b3a880

// @f4 0x142b3aa00
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3aa10 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3aa10

// @f4 0x142b3aa20
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3aa30 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3aa30

// @f4 0x142b3aa40
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3aa50 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3aa50

// @f4 0x142c02730
// `dynamic atexit destructor for 'IMovementPathManagerAgent::StageString''
namespace f4m_142c02740 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementPathManagerAgent_StageString;
void BSFixedString_dtor(void *object);

void destroy_StageString() { BSFixedString_dtor(&IMovementPathManagerAgent_StageString); }
}   // namespace f4m_142c02740

// @f4 0x142c02740
// `dynamic atexit destructor for 'IMovementQueryPathingState::TypeString''
namespace f4m_142c02750 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryPathingState_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementQueryPathingState_TypeString); }
}   // namespace f4m_142c02750

// @f4 0x142c02750
// `dynamic atexit destructor for 'IMovementSetGoal::TypeString''
namespace f4m_142c02760 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetGoal_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString_2() { BSFixedString_dtor(&IMovementSetGoal_TypeString); }
}   // namespace f4m_142c02760

// @f4 0x142c02760
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathManagerArbiter''
namespace f4m_142c02770 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ed88;
extern void* DAT_146594848;

void destroy_autoRegisterPathManagerArbiter()
{
    DAT_146594848 = &DAT_14302ed88;
}
}   // namespace f4m_142c02770

// @f4 0x142c02780
// `MovementPathManagerArbiter::QClassArbiterType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c02790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassArbiterType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c02790
