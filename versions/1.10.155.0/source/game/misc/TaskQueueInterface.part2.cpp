#include "f4_common.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include <string.h>
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include <emmintrin.h>
#include <windows.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "BSTArray.h"

// @f4 0x140d58e40
// TaskQueueInterface::QueueActorHitMe   taskqueueinterface.cpp:488
namespace f4m_140d58e50 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern char DAT_1438cc980[];          // cbuffer
extern unsigned int DAT_1438cce00;    // uiinitFence

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void* Allocate(size_t uiSize, unsigned int uiAlignment, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

// The game's global new: its heap, no failure check (same body as the game's own copy at 0x1400030d0).
inline void* __cdecl operator new(size_t uiSize)
{
    return MemoryManager::GetSingleton().Allocate(uiSize, 0, false);
}

// The memory contexts the game files allocations under; their names are not known here.
enum MEM_CONTEXT
{
};

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(etMemContextS))
    {
        etMemContextS = eContext;
    }
    ~AutoMemContext() { etMemContextS = eOldContext; }

    MEM_CONTEXT eOldContext;
};

class Actor;
class HandleManager;

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;   // the invalid handle

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // 0x08
    unsigned int iFormFlags;          // 0x10
    unsigned int iFormID;             // 0x14
    unsigned short sInGameFormFlags;  // 0x18
    unsigned char cFormType;          // 0x1A
};

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long uiRefCount;   // 0x08
};

class BSHandleRefObject : public NiRefObject
{
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);

    // No handle for an object that is not handle-counted (same body as the game's copy at 0x1400234e0).
    static BSPointerHandle<T> GetHandle(T* apObject)
    {
        if (apObject && !(apObject->uiRefCount & 0x3ff))
            return BSUntypedPointerHandle_hNull;
        return CreateHandle(apObject);
    }
};

class TESForm;
class TESObjectWEAP;
class TBO_InstanceData;
class BGSAttackData;
class SpellItem;
class VATSCommand;
class TESAmmo;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// Field meanings are not known here; it holds 16-byte aligned vectors, so it is 16-byte aligned.
struct __declspec(align(16)) DamageImpactData
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
};

class HitData
{
public:
    HitData(const HitData& arOther);

    DamageImpactData ImpactData;                  // +0x00
    BSPointerHandle<Actor> hAggressor;            // +0x40
    BSPointerHandle<Actor> hTarget;               // +0x44
    BSPointerHandle<TESObjectREFR> hSourceRef;    // +0x48
    NiPointer<BGSAttackData> spAttackData;        // +0x50
    BGSObjectInstanceT<TESObjectWEAP> Weapon;     // +0x58
    SpellItem* pCriticalEffect;                   // +0x68
    SpellItem* pHitEffect;                        // +0x70
    BSTSmartPointer<VATSCommand> spVATSCommand;   // +0x78
    const TESAmmo* pAmmo;                         // +0x80
    void* pDamageTypesA;                          // +0x88 BSTArray of form/value pairs, not declared here
    float fHealthDamage;                          // +0x90
    float fTotalDamage;                           // +0x94
    float fPhysicalDamage;                        // +0x98
    float fTargetedLimbDamage;                    // +0x9C
    float fPercentBlocked;                        // +0xA0
    float fResistedPhysicalDamage;                // +0xA4
    float fResistedTypedDamage;                   // +0xA8
    int eStagger;                                 // +0xAC STAGGER_MAGNITUDE
    float fSneakAttackBonus;                      // +0xB0
    float fBonusHealthDamageMult;                 // +0xB4
    float fPushBack;                              // +0xB8
    float fReflectedDamage;                       // +0xBC
    float fCriticalDamageMult;                    // +0xC0
    uint32_t uiFlags;                             // +0xC4
    uint32_t EquipIndex;                          // +0xC8 BGSEquipIndex
    uint32_t uiMaterial;                          // +0xCC
    int eDamageLimb;                              // +0xD0 BGSBodyPartDefs::LIMB_ENUM
};

// One packed argument slot: every argument takes 8 bytes (guessed layout).
union BSPackedTaskArg {
    uint32_t uiValue;
    float fValue;
    bool bValue;
    void* pValue;
};

struct BSPackedTask {
    uint32_t uiType;
    BSPackedTaskArg kArgs[15];
};

class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool Push(const BSPackedTask& arTask);
};

extern bool TaskQueueInterface_bActive;          // queueing enabled (meaning guessed)
extern uint32_t TaskQueueInterface_ThreadID;      // main thread id (meaning guessed)
extern BSSpinLock DAT_145ac6528;    // TaskQueueInterface ActiveQueueLock

class TaskQueueInterface {
public:
    void QueueActorHitMe(Actor* __restrict apTarget, HitData const& arHitData);
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    BSPackedTaskQueue* pQueue;
    BSPackedTaskQueue* pSecondaryQueue;
    BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d58e50
void TaskQueueInterface::QueueActorHitMe(Actor* __restrict apTarget, HitData const& arHitData)
{
    AutoMemContext context(static_cast<MEM_CONTEXT>(113), false, 0, 0);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.uiType = 14;
    task.kArgs[0].uiValue = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apTarget).iHandle;
    task.kArgs[1].pValue = new HitData(arHitData);

    bool bQueued = false;
    if (TaskQueueInterface_bActive) {
        uint32_t uiMainThread = TaskQueueInterface_ThreadID;
        if (uiMainThread != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bQueued = pActiveQueue->Push(task);
            DAT_145ac6528.Unlock();
        }
    }
    if (!bQueued)
        TaskUnpackFunc(task);
}
}   // namespace f4m_140d58e50

// @f4 0x140d597c0
// TaskQueueInterface::QueueActorKnockParalyze   taskqueueinterface.cpp:634
namespace f4m_140d597d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d597d0 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d597d0* object;   // +0x08
    bool flag;            // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueActorKnockParalyze(Ref1_140d597d0* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0xb with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueActorKnockParalyze(Ref1_140d597d0* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0xb;
    task.object = a_object;
    task.flag = a_flag;
    _InterlockedIncrement(&a_object->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d597d0

// @f4 0x140d599b0
// TaskQueueInterface::QueueActorClearKnock   taskqueueinterface.cpp:654
namespace f4m_140d599c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();


struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	Actor* pActor;
	bool bQueryMobilityForKnockState;
	unsigned char Data[0x80 - 0x11];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool g_1437905d8;
extern unsigned int g_145ac64e8;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = g_145ac64e8;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock g_145ac6528;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_CLEAR_KNOCK = 0x0c
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d599c0
void TaskQueueInterface::QueueActorClearKnock(Actor* apActor, bool aQueryMobilityForKnockState)
{
	if (apActor)
	{
		BSPackedTask task;
		task.eType = TASK_ACTOR_CLEAR_KNOCK;
		task.pActor = apActor;
		task.bQueryMobilityForKnockState = aQueryMobilityForKnockState;
		apActor->IncRefCount();
		if (g_1437905d8 && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(g_145ac6528);
				queued = pActiveQueue->Queue(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace f4m_140d599c0

// @f4 0x140d59a90
// TaskQueueInterface::QueueActorUpdateModel   taskqueueinterface.cpp:1030
namespace f4m_140d59aa0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern bool TaskQueueInterface_bActive;              // tasks may be queued
extern uint32_t TaskQueueInterface_ThreadID;          // main thread id
extern BSSpinLock DAT_145ac6528;        // task queue lock
class Actor {
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    volatile long m_uiRefCount;   // 28
};
struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(*this)); }
    uint32_t eType;          // 00
    uint32_t pad04;
    void* pData;             // 08
    uint32_t uiData;         // 10
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};
class BSPackedTaskQueue {
public:
    virtual ~BSPackedTaskQueue();
    virtual bool QueueTask(const BSPackedTask& arTask);   // 08
};
class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    void QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags);
    BSPackedTaskQueue* pQueue;            // 00
    BSPackedTaskQueue* pSecondaryQueue;   // 08
    BSPackedTaskQueue* pActiveQueue;      // 10
};

// src: PC_PDB_2019 0x140d59aa0
void TaskQueueInterface::QueueActorUpdateModel(Actor& arActor, unsigned short ausUpdateFlags) {
    BSPackedTask task;
    task.eType = 0x4d;
    task.pData = &arActor;
    task.uiData = ausUpdateFlags;
    arActor.IncRefCount();
    if (TaskQueueInterface_bActive) {
        const uint32_t uiMainThread = TaskQueueInterface_ThreadID;
        if (uiMainThread != GetCurrentThreadId()) {
        bool bQueued;
        {
            BSAutoLock<BSSpinLock> kLock(DAT_145ac6528);
            bQueued = pActiveQueue->QueueTask(task);
        }
        if (bQueued)
            return;
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d59aa0

// @f4 0x140d59b60
// TaskQueueInterface::QueueActorGreetPlayer   taskqueueinterface.cpp:1044
namespace f4m_140d59b70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct Form_140d59b70 {
    uint8_t unk00[0x14];
    uint32_t formID;   // +0x14
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t formID;     // +0x08
    uint32_t pad0c;
    uint32_t handle;     // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueActorGreetPlayer(TESObjectREFR* a_ref, Form_140d59b70* a_form);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x60 with the form's id (0 without one) and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueActorGreetPlayer(TESObjectREFR* a_ref, Form_140d59b70* a_form)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x60;
    const uint32_t formID = a_form ? a_form->formID : 0;
    task.formID = formID;
    task.handle = a_ref->GetHandle().handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d59b70

// @f4 0x140d59d50
// TaskQueueInterface::QueueActorStopCombat   taskqueueinterface.cpp:1071
namespace f4m_140d59d60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool g_1437905d8;
extern unsigned int g_145ac64e8;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = g_145ac64e8;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock g_145ac6528;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_ACTOR_STOP_COMBAT = 0x62
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueActorStopCombat(Actor& arActor);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d59d60
void TaskQueueInterface::QueueActorStopCombat(Actor& arActor)
{
	BSPackedTask task;
	task.eType = TASK_ACTOR_STOP_COMBAT;
	task.hRef = arActor.GetHandle();
	if (g_1437905d8 && !IsMainThread())
	{
		bool queued;
		{
			BSAutoLock<BSSpinLock> lock(g_145ac6528);
			queued = pActiveQueue->Queue(task);
		}
		if (queued)
		{
			return;
		}
	}
	TaskUnpackFunc(task);
}
}   // namespace f4m_140d59d60

// @f4 0x140d59e20
// TaskQueueInterface::QueueCombatEvent   taskqueueinterface.cpp:1083
namespace f4m_140d59e30 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueCombatEvent(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x63 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueCombatEvent(const uint32_t& a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x63;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d59e30

// @f4 0x140d5a080
// TaskQueueInterface::QueueHavokAdd   taskqueueinterface.cpp:691
namespace f4m_140d5a090 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};

struct RefCounted {
    uint64_t unk00;
    volatile long refCount;
};

struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    RefCounted* source;
    RefCounted* target;
    uint32_t value;
    uint32_t unk1c;
    uint32_t extra;
    uint8_t unk24[0x5c];
};

class EventSink {
public:
    virtual void Unk00();
    virtual bool Handle(GameEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;
void TaskQueueInterface_TaskUnpackFunc(GameEvent* event);

struct EventDispatcher {
    void TaskQueueInterface_QueueHavokAdd(RefCounted* source, RefCounted* target, uint32_t value, uint32_t extra);

    uint8_t unk00[0x10];
    EventSink* sink;
};

// Sends event 0x10 for source and target, queueing it unless the sink handles it immediately.
void EventDispatcher::TaskQueueInterface_QueueHavokAdd(RefCounted* source, RefCounted* target, uint32_t value, uint32_t extra) {
    if (!source) {
        return;
    }
    _InterlockedIncrement(&source->refCount);
    if (target) {
        _InterlockedIncrement(&target->refCount);
    }
    GameEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x10;
    event.source = source;
    event.target = target;
    event.value = value;
    event.extra = extra;
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&DAT_145ac6528);
                handled = sink->Handle(&event);
            }
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace f4m_140d5a090

// @f4 0x140d5a250
// TaskQueueInterface::QueueHavokMotionChange   taskqueueinterface.cpp:769
namespace f4m_140d5a260 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d5a260 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d5a260* object;   // +0x08
    uint32_t value;       // +0x10
    uint32_t pad14;
    bool flag;            // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueHavokMotionChange(Ref1_140d5a260* a_object, uint32_t a_value, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x1f with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueHavokMotionChange(Ref1_140d5a260* a_object, uint32_t a_value, bool a_flag)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1f;
    task.object = a_object;
    task.value = a_value;
    task.flag = a_flag;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5a260

// @f4 0x140d5a8b0
// TaskQueueInterface::QueueHavokCollisionGroupChangeForFlyActionRequest   taskqueueinterface.cpp:1677
namespace f4m_140d5a8c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d5a8c0 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d5a8c0* object;   // +0x08
    bool flag;            // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest(Ref1_140d5a8c0* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x46 with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueHavokCollisionGroupChangeForFlyActionRequest(Ref1_140d5a8c0* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x46;
    task.object = a_object;
    task.flag = a_flag;
    _InterlockedIncrement(&a_object->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5a8c0

// @f4 0x140d5ab30
// TaskQueueInterface::QueueCharConBumperState   taskqueueinterface.cpp:1652
namespace f4m_140d5ab40 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5ab40_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5ab40_1* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueCharConBumperState(RefObject_140d5ab40_1* a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x44 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueCharConBumperState(RefObject_140d5ab40_1* a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x44;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    _InterlockedIncrement(&a_arg1->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ab40

// @f4 0x140d5acc0
// TaskQueueInterface::QueueClothScaleSkinBones   taskqueueinterface.cpp:1919
namespace f4m_140d5acd0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct RefObject_140d5acd0 {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5acd0* arg1;   // +0x08
    uint32_t handle;   // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueClothScaleSkinBones(RefObject_140d5acd0* a_object, TESObjectREFR* a_ref);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x59 with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueClothScaleSkinBones(RefObject_140d5acd0* a_object, TESObjectREFR* a_ref)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x59;
    task.arg1 = a_object;
    task.handle = a_ref->GetHandle().handle.handle;
    _InterlockedIncrement(&a_object->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5acd0

// @f4 0x140d5ae60
// TaskQueueInterface::QueueAttachAnimationObject   taskqueueinterface.cpp:935
namespace f4m_140d5ae70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5ae70_1 {
    uint8_t unk00[0x30];
    volatile long refCount;   // +0x30
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5ae70_1* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueAttachAnimationObject(RefObject_140d5ae70_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x72 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueAttachAnimationObject(RefObject_140d5ae70_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x72;
    task.arg1 = a_arg1;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ae70

// @f4 0x140d5b410
// TaskQueueInterface::QueueSet3DNull   taskqueueinterface.cpp:1109
namespace f4m_140d5b420 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct EventTarget {
    uint8_t unk000[0x28];
    volatile long refCount;
    uint8_t unk02c[0xde];
    uint8_t state;
};

struct TargetEvent {
    uint32_t type;
    uint32_t unk04;
    EventTarget* target;
    uint8_t unk10[0x70];
};

class EventHandler {
public:
    virtual void Unk00();
    virtual bool Handle(TargetEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;
void TaskQueueInterface_TaskUnpackFunc(TargetEvent* event);

struct EventDispatcher {
    void TaskQueueInterface_QueueSet3DNull(EventTarget* target);

    uint8_t unk00[0x10];
    EventHandler* handler;
};

// Sends a type-0x15 event for the target (handled directly when another thread owns the queue).
void EventDispatcher::TaskQueueInterface_QueueSet3DNull(EventTarget* target) {
    if (!target) {
        return;
    }
    TargetEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x15;
    event.target = target;
    _InterlockedIncrement(&target->refCount);
    if (target->state == 2) {
        target->state = 4;
    }
    uint32_t ownerThread;
    if (TaskQueueInterface_bActive && (ownerThread = TaskQueueInterface_ThreadID, ownerThread != GetCurrentThreadId())) {
        bool handled;
        {
            BSAutoLock guard(&DAT_145ac6528);
            handled = handler->Handle(&event);
        }
        if (handled) {
            return;
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace f4m_140d5b420

// @f4 0x140d5b5e0
// TaskQueueInterface::QueueSetSwitchnodeIndex   taskqueueinterface.cpp:1152
namespace f4m_140d5b5f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class Ref_140d5b5f0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void* GetActor();   // +0x460

    uint8_t unk08[0x20];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5b5f0* object;   // +0x08
    uint32_t value;      // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueSetSwitchnodeIndex(Ref_140d5b5f0* a_object, uint32_t a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x86 for an actor reference; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueSetSwitchnodeIndex(Ref_140d5b5f0* a_object, uint32_t a_value)
{
    if (!a_object || !a_object->GetActor()) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x86;
    task.object = a_object;
    task.value = a_value;
    _InterlockedIncrement(&a_object->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5b5f0

// @f4 0x140d5b6d0
// TaskQueueInterface::QueueObstacleDoorOpenClose   taskqueueinterface.cpp:1168
namespace f4m_140d5b6e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref_140d5b6e0 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5b6e0* object;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueObstacleDoorOpenClose(Ref_140d5b6e0* a_object, bool a_first);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x17 (or 0x18) with the object; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueObstacleDoorOpenClose(Ref_140d5b6e0* a_object, bool a_first)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = a_first ? 0x17 : 0x18;
    task.object = a_object;
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5b6e0

// @f4 0x140d5b890
// TaskQueueInterface::QueueSetOpenState   taskqueueinterface.cpp:1232
namespace f4m_140d5b8a0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5b8a0_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5b8a0_1* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t pad11[0x7];
    bool arg3;   // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueSetOpenState(RefObject_140d5b8a0_1* a_arg1, bool a_arg2, bool a_arg3);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x1a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueSetOpenState(RefObject_140d5b8a0_1* a_arg1, bool a_arg2, bool a_arg3)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x1a;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    task.arg3 = a_arg3;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5b8a0

// @f4 0x140d5bba0
// TaskQueueInterface::QueueWaterSplashEffects   taskqueueinterface.cpp:1293
namespace f4m_140d5bbb0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float arg1;      // +0x08
    uint32_t pad0c;
    float x;         // +0x10
    uint32_t pad14;
    float y;         // +0x18
    uint32_t pad1c;
    float z;         // +0x20
    uint8_t rest[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueWaterSplashEffects(float a_value, const NiPoint3& a_point);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x24 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueWaterSplashEffects(float a_value, const NiPoint3& a_point)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x24;
    task.arg1 = a_value;
    task.x = a_point.x;
    task.y = a_point.y;
    task.z = a_point.z;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5bbb0

// @f4 0x140d5bc90
// TaskQueueInterface::QueueAddRipple   taskqueueinterface.cpp:1305
namespace f4m_140d5bca0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float arg1;      // +0x08
    uint32_t pad0c;
    float x;         // +0x10
    uint32_t pad14;
    float y;         // +0x18
    uint32_t pad1c;
    float z;         // +0x20
    uint8_t rest[0x5c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueAddRipple(float a_value, const NiPoint3& a_point);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x25 with the value and the point; queues it when queuing is on and this is not the owning thread,
// else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueAddRipple(float a_value, const NiPoint3& a_point)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x25;
    task.arg1 = a_value;
    task.x = a_point.x;
    task.y = a_point.y;
    task.z = a_point.z;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5bca0

// @f4 0x140d5bf30
// TaskQueueInterface::QueueActorMoveCharController   taskqueueinterface.cpp:731
namespace f4m_140d5bf40 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d5bf40 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d5bf40* object;   // +0x08
    bool flag;            // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueActorMoveCharController(Ref1_140d5bf40* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x2a with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueActorMoveCharController(Ref1_140d5bf40* a_object, bool a_flag)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2a;
    task.object = a_object;
    task.flag = a_flag;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5bf40

// @f4 0x140d5c010
// TaskQueueInterface::QueueActorSetWorldCharController   taskqueueinterface.cpp:751
namespace f4m_140d5c020 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref1_140d5c020 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct Ref2_140d5c020 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref1_140d5c020* object;   // +0x08
    Ref2_140d5c020* other;    // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueActorSetWorldCharController(Ref1_140d5c020* a_object, Ref2_140d5c020* a_other);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x2b with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueActorSetWorldCharController(Ref1_140d5c020* a_object, Ref2_140d5c020* a_other)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    if (a_other) {
        _InterlockedIncrement(&a_other->refCount);
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2b;
    task.object = a_object;
    task.other = a_other;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c020

// @f4 0x140d5c0f0
// TaskQueueInterface::QueueDeleteActiveEffect   taskqueueinterface.cpp:1343
namespace f4m_140d5c100 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

class ActiveEffect {
public:
    void ClearTarget();

    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    ActiveEffect* effect;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueDeleteActiveEffect(ActiveEffect* a_effect);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Holds a new reference to the effect, clears its target and packs task 0x2d with it; queues it unless on the owning
// thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueDeleteActiveEffect(ActiveEffect* a_effect)
{
    if (!a_effect) {
        return;
    }
    _InterlockedIncrement(&a_effect->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x2d;
    task.effect = a_effect;
    a_effect->ClearTarget();
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c100

// @f4 0x140d5c1c0
// TaskQueueInterface::QueueRemoveSpell   taskqueueinterface.cpp:1360
namespace f4m_140d5c1d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueRemoveSpell(const uint32_t& a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x55 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueRemoveSpell(const uint32_t& a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x55;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c1d0

// @f4 0x140d5c360
// TaskQueueInterface::QueueSetDisplacementSpell   taskqueueinterface.cpp:1385
namespace f4m_140d5c370 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Target_140d5c370 {
    uint8_t unk000[0x1b0];
    void* loaded;   // +0x1b0
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;           // +0x08
    uint32_t pad0c;
    Target_140d5c370* target;  // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueSetDisplacementSpell(const uint32_t& a_id, Target_140d5c370* a_target);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x71 for a loaded target; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueSetDisplacementSpell(const uint32_t& a_id, Target_140d5c370* a_target)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    if (!a_target || !a_target->loaded) {
        return;
    }
    task.type = 0x71;
    task.id = a_id;
    task.target = a_target;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c370

// @f4 0x140d5c440
// TaskQueueInterface::QueueNonActorMagicCasterUpdate   taskqueueinterface.cpp:1402
namespace f4m_140d5c450 {
extern "C" void* __cdecl memset(void* dst, int val, unsigned long long size);
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

extern bool TaskQueueInterface_bActive;
extern unsigned long TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

class BSExtraData;
class BaseExtraList {
public:
    BSExtraData* GetExtraData(unsigned char type) const;
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

struct ReadLockGuard {
    BSReadWriteLock* target;
    explicit ReadLockGuard(BSReadWriteLock* l) : target(l) { target->LockForRead(); }
    ~ReadLockGuard() { if (target) target->UnlockRead(); }
};

struct ExtraDataHolder {
    unsigned char unk0[8];
    BaseExtraList extraList;
    unsigned char unk10[0x17];
    BSReadWriteLock lock;
};

template <int A, int B>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};

template <typename T, typename U>
class BSPointerHandle {
public:
    U handle;
};

class TESObjectREFR {
public:
    unsigned char unk0[0x100];
    ExtraDataHolder* extra;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

extern bool TESObjectREFR_IsCellAttached(TESObjectREFR* r);

struct BSPackedTask {
    int type;
    unsigned int unk04;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
    unsigned int unk0C;
    float f;
    unsigned char unk14[0x6C];
};

struct TaskQueue {
    virtual void vf0();
    virtual bool Enqueue(const BSPackedTask& task);
};

struct TaskQueueInterface {
    unsigned char unk0[0x10];
    TaskQueue* queue;

    void QueueNonActorMagicCasterUpdate(TESObjectREFR* refr, float f);
    static void TaskUnpackFunc(const BSPackedTask& task);
};

// src: PC_PDB_2019 0x140d5c450
void TaskQueueInterface::QueueNonActorMagicCasterUpdate(TESObjectREFR* refr, float f) {
    BSExtraData* ed;
    {
        ExtraDataHolder* eh = refr->extra;
        ReadLockGuard guard(&eh->lock);
        ed = eh->extraList.GetExtraData(0x31);
    }
    if (!ed || !TESObjectREFR_IsCellAttached(refr)) {
        return;
    }
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x73;
    task.h = refr->GetHandle();
    task.f = f;
    if (TaskQueueInterface_bActive) {
        unsigned long tid = TaskQueueInterface_ThreadID;
        if (tid != GetCurrentThreadId()) {
            DAT_145ac6528.Lock();
            bool ok = queue->Enqueue(task);
            DAT_145ac6528.Unlock();
            if (ok) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c450

// @f4 0x140d5c6d0
// TaskQueueInterface::QueueAttachDetachCastingAudioVisuals   taskqueueinterface.cpp:1445
namespace f4m_140d5c6e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref_140d5c6e0 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5c6e0* object;   // +0x08
    uint32_t value;      // +0x10
    uint32_t pad14;
    bool first;          // +0x18
    uint8_t pad19[7];
    bool second;         // +0x20
    uint8_t rest[0x5f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueAttachDetachCastingAudioVisuals(Ref_140d5c6e0* a_object, uint32_t a_value, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x32 with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueAttachDetachCastingAudioVisuals(Ref_140d5c6e0* a_object, uint32_t a_value, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x32;
    task.object = a_object;
    task.value = a_value;
    task.second = a_second;
    task.first = a_first;
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c6e0

// @f4 0x140d5c7c0
// TaskQueueInterface::QueueClearShaderReferenceEffect   taskqueueinterface.cpp:1462
namespace f4m_140d5c7d0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted_140d5c7d0 {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

class Source_140d5c7d0 {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual Counted_140d5c7d0* GetCounted();   // +0x208

    uint8_t unk08[0x30];
    uint32_t value;      // +0x38
    uint8_t unk3c[0xf0 - 0x3c];
    void* second;        // +0xf0
    void* first;         // +0xf8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t value;      // +0x08
    uint32_t pad0c;
    void* first;         // +0x10
    void* second;        // +0x18
    Counted_140d5c7d0* counted;   // +0x20
    uint8_t rest[0x58];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueClearShaderReferenceEffect(Source_140d5c7d0* a_source);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x34 from the source (with a new reference to its counted object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueClearShaderReferenceEffect(Source_140d5c7d0* a_source)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x34;
    task.value = a_source->value;
    task.first = a_source->first;
    task.second = a_source->second;
    Counted_140d5c7d0* counted = a_source->GetCounted();
    if (counted) {
        _InterlockedIncrement(&counted->refCount);
    }
    task.counted = counted;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c7d0

// @f4 0x140d5c8b0
// TaskQueueInterface::QueueForceWeather   taskqueueinterface.cpp:1478
namespace f4m_140d5c8c0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint64_t arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueForceWeather(uint64_t a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x35 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueForceWeather(uint64_t a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x35;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c8c0

// @f4 0x140d5c980
// TaskQueueInterface::QueueKillHazard   taskqueueinterface.cpp:1492
namespace f4m_140d5c990 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueKillHazard(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x36 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueKillHazard(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x36;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5c990

// @f4 0x140d5ca70
// TaskQueueInterface::QueueInitializeHazard3D   taskqueueinterface.cpp:1505
namespace f4m_140d5ca80 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueInitializeHazard3D(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x37 with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueInitializeHazard3D(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x37;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ca80

// @f4 0x140d5cc50
// TaskQueueInterface::QueueUpdateHazardLight   taskqueueinterface.cpp:1532
namespace f4m_140d5cc60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    float value;       // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueUpdateHazardLight(Hazard* a_hazard, float a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x39 with the hazard's handle and the value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueUpdateHazardLight(Hazard* a_hazard, float a_value)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x39;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
    task.value = a_value;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5cc60

// @f4 0x140d5cd60
// TaskQueueInterface::QueueDetachHazardLight   taskqueueinterface.cpp:1546
namespace f4m_140d5cd70 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };

class Hazard {
public:
    uint8_t unk00[0x28];
    uint32_t handleRefCount;   // +0x28
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

typedef BSPointerHandle<Hazard, BSUntypedPointerHandle<21, 5> > HazardHandle;

class HandleManager;
template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    static HazardHandle CreateHandle(T* a_object);
};

extern const uint32_t BSUntypedPointerHandle_hNull;

inline HazardHandle GetHazardHandle(Hazard* a_hazard)
{
    if (a_hazard && !(a_hazard->handleRefCount & 0x3ff)) {
        HazardHandle none;
        none.handle.handle = BSUntypedPointerHandle_hNull;
        return none;
    }
    return BSPointerHandleManagerInterface<Hazard, HandleManager>::CreateHandle(a_hazard);
}

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueDetachHazardLight(Hazard* a_hazard);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x3a with the hazard's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueDetachHazardLight(Hazard* a_hazard)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3a;
    task.handle = GetHazardHandle(a_hazard).handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5cd70

// @f4 0x140d5ce50
// TaskQueueInterface::QueueActorSetFlyState   taskqueueinterface.cpp:1558
namespace f4m_140d5ce60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5ce60_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5ce60_1* arg1;   // +0x08
    uint32_t arg2;   // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueActorSetFlyState(RefObject_140d5ce60_1* a_arg1, uint32_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x3c with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueActorSetFlyState(RefObject_140d5ce60_1* a_arg1, uint32_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3c;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ce60

// @f4 0x140d5cf20
// TaskQueueInterface::QueueRemoveDecal   taskqueueinterface.cpp:1573
namespace f4m_140d5cf30 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueRemoveDecal(uint32_t a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x3d with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueRemoveDecal(uint32_t a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3d;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5cf30

// @f4 0x140d5cff0
// TaskQueueInterface::QueueRemoveAllDecals   taskqueueinterface.cpp:1585
namespace f4m_140d5d000 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    union {
        bool b;
        uint32_t u;
        void* p;
    } arg0;                  // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void QueueTask_140d5d000(bool a_arg);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x3e with its argument; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::QueueTask_140d5d000(bool a_arg)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x3e;
    task.arg0.b = a_arg;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5d000

// @f4 0x140d5d240
// TaskQueueInterface::QueueSetRagdollPhysicsWorld   taskqueueinterface.cpp:1622
namespace f4m_140d5d250 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5d250_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct RefObject_140d5d250_2 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5d250_1* arg1;   // +0x08
    RefObject_140d5d250_2* arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueSetRagdollPhysicsWorld(RefObject_140d5d250_1* a_arg1, RefObject_140d5d250_2* a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x42 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueSetRagdollPhysicsWorld(RefObject_140d5d250_1* a_arg1, RefObject_140d5d250_2* a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x42;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (a_arg2) {
        _InterlockedIncrement(&a_arg2->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5d250

// @f4 0x140d5d320
// TaskQueueInterface::QueueAddRagdollToWorld   taskqueueinterface.cpp:1638
namespace f4m_140d5d330 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5d330_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5d330_1* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueAddRagdollToWorld(RefObject_140d5d330_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x43 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueAddRagdollToWorld(RefObject_140d5d330_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x43;
    task.arg1 = a_arg1;
    if (a_arg1) {
        _InterlockedIncrement(&a_arg1->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5d330

// @f4 0x140d5d3e0
// TaskQueueInterface::QueueShow1stPerson   taskqueueinterface.cpp:1665
namespace f4m_140d5d3f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    bool arg1;   // +0x08
    uint8_t rest[0x77];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueShow1stPerson(bool a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x45 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueShow1stPerson(bool a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x45;
    task.arg1 = a_arg1;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5d3f0

// @f4 0x140d5d560
// TaskQueueInterface::QueueRemoveTempEffect   taskqueueinterface.cpp:1755
namespace f4m_140d5d570 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5d570_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5d570_1* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueRemoveTempEffect(RefObject_140d5d570_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x49 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueRemoveTempEffect(RefObject_140d5d570_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x49;
    task.arg1 = a_arg1;
    _InterlockedIncrement(&a_arg1->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5d570

// @f4 0x140d5d620
// TaskQueueInterface::QueueDetachTempEffect   taskqueueinterface.cpp:1768
namespace f4m_140d5d630 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5d630_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5d630_1* arg1;   // +0x08
    uint8_t rest[0x70];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueDetachTempEffect(RefObject_140d5d630_1* a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x4e with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueDetachTempEffect(RefObject_140d5d630_1* a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x4e;
    task.arg1 = a_arg1;
    _InterlockedIncrement(&a_arg1->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5d630

// @f4 0x140d5d950
// TaskQueueInterface::QueueRemovePerk   taskqueueinterface.cpp:1795
namespace f4m_140d5d960 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    void* object;        // +0x08
    bool flag;           // +0x10
    uint8_t pad11[7];
    uint32_t handle;     // +0x18
    uint8_t rest[0x64];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueRemovePerk(TESObjectREFR* a_ref, void* a_object, bool a_flag);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x50 with the object, the flag and the reference's handle; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueRemovePerk(TESObjectREFR* a_ref, void* a_object, bool a_flag)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x50;
    task.object = a_object;
    task.flag = a_flag;
    task.handle = a_ref->GetHandle().handle.handle;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5d960

// @f4 0x140d5dce0
// TaskQueueInterface::QueueActorDisarm   taskqueueinterface.cpp:1858
namespace f4m_140d5dcf0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t pad0c[0x4];
    uint32_t arg2;   // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueActorDisarm(const uint32_t& a_arg1, const uint32_t& a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x53 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueActorDisarm(const uint32_t& a_arg1, const uint32_t& a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x53;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5dcf0

// @f4 0x140d5ddb0
// TaskQueueInterface::QueueWeaponKillForce   taskqueueinterface.cpp:1871
namespace f4m_140d5ddc0 {
class HandleManager;
class Actor;
class Projectile;
class BGSAttackData;
class TESObjectWEAP;
class TBO_InstanceData;
class SpellItem;
class VATSCommand;
class TESAmmo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: modding-community layout (slots 01 to b5 of the primary virtual table are not used here; each carries its
// slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c();
    virtual void Virtual5d(); virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60();
    virtual void Virtual61(); virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64();
    virtual void Virtual65(); virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68();
    virtual void Virtual69(); virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c();
    virtual void Virtual6d(); virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70();
    virtual void Virtual71(); virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74();
    virtual void Virtual75(); virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78();
    virtual void Virtual79(); virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c();
    virtual void Virtual7d(); virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80();
    virtual void Virtual81(); virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84();
    virtual void Virtual85(); virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88();
    virtual void Virtual89(); virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c();
    virtual void Virtual8d(); virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90();
    virtual void Virtual91(); virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94();
    virtual void Virtual95(); virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98();
    virtual void Virtual99(); virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c();
    virtual void Virtual9d(); virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0();
    virtual void Virtuala1(); virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4();
    virtual void Virtuala5(); virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8();
    virtual void Virtuala9(); virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac();
    virtual void Virtualad(); virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0();
    virtual void Virtualb1(); virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4();
    virtual void Virtualb5();
    // src: reasoned name (slot b6: the reference itself when it is a projectile, else null; Projectile and the
    // projectile classes derived from it return this, while TESObjectREFR, Actor, Explosion and Hazard return null)
    virtual Projectile* AsProjectile();
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: reasoned name (owns the reference a handle lookup returned and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: reasoned name (looks a reference up by its handle)
// Q14: the handle is taken by value, so the lookup reads a copy of it on the stack; taken by const reference, the
// address of the handle inside the caller's object goes to the lookup and the stack copy is missing.
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> ahHandle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahHandle, spref);
    return spref;
}

extern "C" char DAT_1438cc980[];            // cbuffer: the storage of the heap
extern "C" unsigned int DAT_1438cce00;      // uiinitFence: 2 once the heap is set up

// src: PC_PDB_2019 0x141b0f450 (MemoryManager::UpdateInitState)
void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apFence);

// src: reasoned name (the heap, set up on first use)
inline MemoryManager& GetHeapManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// src: PC_PDB_2019 (DamageImpactData; 0x40 bytes at the start of HitData)
// src: modding-community layout (location, normal and velocity as 16-byte vectors, then the collision object)
class __declspec(align(16)) DamageImpactData
{
public:
    float fLocationX, fLocationY, fLocationZ, fLocationW;   // 00
    float fNormalX, fNormalY, fNormalZ, fNormalW;           // 10
    float fVelocityX, fVelocityY, fVelocityZ, fVelocityW;   // 20
    void* spCollisionObject;                                // 30  NiPointer<bhkNPCollisionObject>
};

// src: PC_PDB_2019 (BGSObjectInstanceT<TESObjectWEAP>)
// src: modding-community layout (the object, then its instance data)
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;                         // 00
    TBO_InstanceData* spInstanceData;   // 08  BSTSmartPointer<TBO_InstanceData>
};

// src: PC_PDB_2019 (HitData; 0xe0 bytes, the members with their names; enum and smart pointer members are written
// as their plain value types)
class HitData
{
public:
    // src: PC_PDB_2019 0x140fbde80
    HitData(const HitData& arHitData);

    // Hit data is allocated from the game heap.
    void* operator new(size_t aSize) { return GetHeapManager().Allocate(aSize, 0, false); }

    DamageImpactData ImpactData;                       // 00
    BSPointerHandle<Actor> hAggressor;                 // 40
    BSPointerHandle<Actor> hTarget;                    // 44
    BSPointerHandle<TESObjectREFR> hSourceRef;         // 48
    BGSAttackData* spAttackData;                       // 50  NiPointer<BGSAttackData>
    BGSObjectInstanceT<TESObjectWEAP> Weapon;          // 58
    SpellItem* pCriticalEffect;                        // 68
    SpellItem* pHitEffect;                             // 70
    VATSCommand* spVATSCommand;                        // 78  BSTSmartPointer<VATSCommand>
    const TESAmmo* pAmmo;                              // 80
    void* pDamageTypesA;                               // 88  BSTArray of damage types and their values
    float fHealthDamage;                               // 90
    float fTotalDamage;                                // 94
    float fPhysicalDamage;                             // 98
    float fTargetedLimbDamage;                         // 9c
    float fPercentBlocked;                             // a0
    float fResistedPhysicalDamage;                     // a4
    float fResistedTypedDamage;                        // a8
    int eStagger;                                      // ac  STAGGER_MAGNITUDE
    float fSneakAttackBonus;                           // b0
    float fBonusHealthDamageMult;                      // b4
    float fPushBack;                                   // b8
    float fReflectedDamage;                            // bc
    float fCriticalDamageMult;                         // c0
    unsigned int uiFlags;                              // c4
    unsigned int EquipIndex;                           // c8  BGSEquipIndex
    unsigned int uiMaterial;                           // cc
    int eDamageLimb;                                   // d0  BGSBodyPartDefs::LIMB_ENUM
};

static_assert(sizeof(HitData) == 0xe0, "HitData is 0xe0 bytes");

// src: PC_PDB_2019 (struct BSPackedTask)
// src: reasoned layout (0x80 bytes, as the clearing of a task shows: the task type at 00, then fifteen 8-byte
// argument slots)
struct BSPackedTask
{
    // src: reasoned name (task type 0x54, the force of a weapon kill)
    enum { kWeaponKillForce = 0x54 };

    union Argument
    {
        HitData* pHitData;
        bool bValue;
    };

    uint32_t eType;             // 00
    Argument Arguments[15];     // 08
};

static_assert(sizeof(BSPackedTask) == 0x80, "BSPackedTask is 0x80 bytes");

// src: PC_PDB_2019 (BSTMessageQueue<BSPackedTask>)
template <class T>
class BSTMessageQueue
{
public:
    virtual ~BSTMessageQueue();
    // src: PC_PDB_2019 0x140d51cd0 (BSTCommonMessageQueue<BSPackedTask>::Push, slot 1 of the queue tables)
    virtual bool Push(const T& arMessage);
};

// src: PC_PDB_2019 (BSPackedTaskQueue, the class of the three queues of TaskQueueInterface)
// src: reasoned layout (a message queue of packed tasks)
class BSPackedTaskQueue : public BSTMessageQueue<BSPackedTask>
{
};

// src: reasoned name (the lock policy of the queue's guard: locks through BSSpinLock::Lock and releases with the
// engine's unlock written out in place, which drops the count and clears the owner when it reaches zero)
template <class T>
struct InlineUnlockPolicy
{
    static void Lock(T& arLock) { arLock.Lock(); }
    static void Unlock(T& arLock)
    {
        const uint32_t uiCount = arLock.lockCount;
        const uint32_t uiRemaining = uiCount - 1;
        if (uiRemaining == 0)
        {
            arLock.owningThread = uiRemaining;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&arLock.lockCount,
                static_cast<long>(uiRemaining), static_cast<long>(uiCount));
        }
        else
        {
            _InterlockedDecrement((long*)&arLock.lockCount);
        }
    }
};

extern "C" bool TaskQueueInterface_bActive;              // when clear, every task runs at once instead of being queued
extern "C" unsigned int TaskQueueInterface_ThreadID;      // id of the thread on which tasks run at once instead of being queued
extern "C" BSSpinLock DAT_145ac6528;        // ActiveQueueLock: guards the active queue

// src: PC_PDB_2019 (TaskQueueInterface; 0x18 bytes)
class TaskQueueInterface
{
public:
    void QueueWeaponKillForce(const HitData& arHitData);

    // src: PC_PDB_2019 0x140d60440
    static void TaskUnpackFunc(const BSPackedTask& arTask);

    // src: reasoned name (puts a task on the active queue; the task runs at once instead when tasks are not
    // queued, on the thread with the stored id, or when the queue does not take it)
    void QueueTask(const BSPackedTask& arTask)
    {
        bool bQueued = false;
        if (TaskQueueInterface_bActive) {
            // Q14: the thread id is read into a local inside the flag test, before the call; compared in place it
            // is read after GetCurrentThreadId returns, and read into a local ahead of the flag test the register
            // that holds it is saved in the prologue instead of around the call.
            const unsigned int uiTaskThreadID = TaskQueueInterface_ThreadID;
            if (uiTaskThreadID != GetCurrentThreadId()) {
                // Hold the lock of the active queue while the task is put on it.
                BSAutoLock<BSSpinLock, InlineUnlockPolicy> lock(DAT_145ac6528);
                bQueued = pActiveQueue->Push(arTask);
            }
        }
        if (!bQueued)
            TaskUnpackFunc(arTask);
    }

    BSPackedTaskQueue* pQueue;              // 00
    BSPackedTaskQueue* pSecondaryQueue;     // 08
    BSPackedTaskQueue* pActiveQueue;        // 10
};

// src: PC_PDB_2019 0x140d5ddc0
// Queues the force of a weapon kill: the task carries a copy of the hit and whether its source is a projectile.
void TaskQueueInterface::QueueWeaponKillForce(const HitData& arHitData)
{
    // Start from a cleared task of the weapon kill force type.
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.eType = BSPackedTask::kWeaponKillForce;
    // The task keeps its own copy of the hit.
    task.Arguments[0].pHitData = new HitData(arHitData);
    // Look up the source of the hit and note whether it is a projectile.
    // Q14: the looked-up pointer is handed by value to a second holder that owns the release; one owning holder
    // handed straight to the lookup is re-read from the stack before the release and takes other saved registers.
    BSScopedHandleRef<TESObjectREFR> spsourceRef(LookupRefByHandle(arHitData.hSourceRef));
    task.Arguments[1].bValue = spsourceRef && spsourceRef->AsProjectile();
    QueueTask(task);
}
}   // namespace f4m_140d5ddc0

// @f4 0x140d5df50
// TaskQueueInterface::QueueSwapTextures   taskqueueinterface.cpp:1889
namespace f4m_140d5df60 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5df60_1 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5df60_1* arg1;   // +0x08
    uint64_t arg2;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueSwapTextures(RefObject_140d5df60_1* a_arg1, uint64_t a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x5a with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueSwapTextures(RefObject_140d5df60_1* a_arg1, uint64_t a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5a;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    _InterlockedIncrement(&a_arg1->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5df60

// @f4 0x140d5e020
// TaskQueueInterface::QueueCullPlayerGeometry   taskqueueinterface.cpp:1930
namespace f4m_140d5e030 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct UIMessage {
    uint32_t type;
    uint32_t unk04;
    bool first;
    uint8_t unk09[7];
    bool second;
    uint8_t unk11[0x6f];
};

extern bool TaskQueueInterface_bActive;
extern DWORD TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

class MessageQueue {
public:
    virtual void Unk00();
    virtual bool Post(UIMessage* message);
};

void TaskQueueInterface_TaskUnpackFunc(UIMessage* message);

struct UIBridge {
    void TaskQueueInterface_QueueCullPlayerGeometry(bool first, bool second);

    uint8_t unk00[0x10];
    MessageQueue* queue;
};

// Sends message 0x5b, queued from other threads.
void UIBridge::TaskQueueInterface_QueueCullPlayerGeometry(bool first, bool second) {
    UIMessage message;
    memset(&message, 0, sizeof(message));
    message.type = 0x5b;
    message.first = first;
    message.second = second;
    if (TaskQueueInterface_bActive) {
        DWORD owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
        bool posted;
        {
            BSAutoLock lock(&DAT_145ac6528);
            posted = queue->Post(&message);
        }
        if (posted) {
            return;
        }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&message);
}
}   // namespace f4m_140d5e030

// @f4 0x140d5e0f0
// TaskQueueInterface::QueueVATSEffectHighlight   taskqueueinterface.cpp:1944
namespace f4m_140d5e100 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Counted0_140d5e100 { volatile long refCount; };
struct Counted8_140d5e100 { uint64_t unk00; volatile long refCount; };

template <class T>
struct Ptr_140d5e100 {
    Ptr_140d5e100(const Ptr_140d5e100& a_other) : ptr(a_other.ptr) {}
    T* ptr;
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Counted0_140d5e100* first;    // +0x08
    Counted8_140d5e100* second;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueVATSEffectHighlight(Counted0_140d5e100* const& a_first, Counted8_140d5e100* const& a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x5c with new references to both objects; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueVATSEffectHighlight(Counted0_140d5e100* const& a_first, Counted8_140d5e100* const& a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5c;
    if (a_first) {
        _InterlockedIncrement(&a_first->refCount);
    }
    task.first = a_first;
    if (a_second) {
        _InterlockedIncrement(&a_second->refCount);
    }
    task.second = a_second;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e100

// @f4 0x140d5e370
// TaskQueueInterface::QueueTintScenegraph   taskqueueinterface.cpp:1989
namespace f4m_140d5e380 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5e380 {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5e380* arg1;   // +0x08
    float f0;        // +0x10
    uint32_t pad14;
    float f1;        // +0x18
    uint32_t pad1c;
    float f2;        // +0x20
    uint32_t pad24;
    float f3;        // +0x28
    uint8_t rest[0x54];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueTintScenegraph(RefObject_140d5e380* a_object, const float* a_values);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x5f with the object and four values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueTintScenegraph(RefObject_140d5e380* a_object, const float* a_values)
{
    if (!a_object) {
        return;
    }
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x5f;
    task.arg1 = a_object;
    task.f0 = a_values[0];
    task.f1 = a_values[1];
    task.f2 = a_values[2];
    task.f3 = a_values[3];
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e380

// @f4 0x140d5e540
// TaskQueueInterface::QueueShowPipboy   taskqueueinterface.cpp:2022
namespace f4m_140d5e550 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint8_t rest[0x74];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueShowPipboy(uint32_t a_arg1);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x65 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueShowPipboy(uint32_t a_arg1)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x65;
    task.arg1 = a_arg1;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e550

// @f4 0x140d5e780
// TaskQueueInterface::QueueSetTimeSlowdown   taskqueueinterface.cpp:2049
namespace f4m_140d5e790 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    float first;     // +0x08
    uint32_t pad0c;
    float second;    // +0x10
    uint8_t rest[0x6c];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueSetTimeSlowdown(float a_first, float a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x68 with two values; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueSetTimeSlowdown(float a_first, float a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x68;
    task.first = a_first;
    task.second = a_second;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e790

// @f4 0x140d5e920
// TaskQueueInterface::QueueSyncPowerArmorFurnitureVisuals   taskqueueinterface.cpp:2089
namespace f4m_140d5e930 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct Ref_140d5e930 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5e930* object;   // +0x08
    bool first;          // +0x10
    uint8_t pad11[7];
    void* other;         // +0x18
    bool second;         // +0x20
    uint8_t pad21[7];
    bool third;          // +0x28
    uint8_t rest[0x57];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(Ref_140d5e930* a_object, bool a_first, void* a_other, bool a_second, bool a_third);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x6a with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueSyncPowerArmorFurnitureVisuals(Ref_140d5e930* a_object, bool a_first, void* a_other, bool a_second, bool a_third)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6a;
    task.object = a_object;
    task.first = a_first;
    task.other = a_other;
    task.second = a_second;
    task.third = a_third;
    if (a_object) {
        _InterlockedIncrement(&a_object->refCount);
    }
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5e930

// @f4 0x140d5ea20
// TaskQueueInterface::QueueAddFollower   taskqueueinterface.cpp:2109
namespace f4m_140d5ea30 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t arg1;   // +0x08
    uint32_t pad0c;
    uint32_t arg2;   // +0x10
    uint32_t pad14;
    float arg3;      // +0x18
    uint8_t rest[0x64];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueAddFollower(const uint32_t& a_first, const uint32_t& a_second, float a_value);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x6b with two ids and a value; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueAddFollower(const uint32_t& a_first, const uint32_t& a_second, float a_value)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6b;
    task.arg1 = a_first;
    task.arg2 = a_second;
    task.arg3 = a_value;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ea30

// @f4 0x140d5ebc0
// TaskQueueInterface::QueueCallForHelp   taskqueueinterface.cpp:2137
namespace f4m_140d5ebd0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    void* arg2;        // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueCallForHelp(TESObjectREFR* a_ref, void* a_arg);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x6d with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueCallForHelp(TESObjectREFR* a_ref, void* a_arg)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6d;
    task.handle = a_ref->GetHandle().handle.handle;
    task.arg2 = a_arg;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ebd0

// @f4 0x140d5eca0
// TaskQueueInterface::QueueAddActiveEffect   taskqueueinterface.cpp:2152
namespace f4m_140d5ecb0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref2_140d5ecb0 {
    uint8_t unk00[0x8];
    volatile long refCount;   // +0x8
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;          // +0x08
    uint32_t pad0c;
    Ref2_140d5ecb0* other;    // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueAddActiveEffect(const uint32_t& a_id, Ref2_140d5ecb0* a_other);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x6e with its arguments (new references held for the pointers); queues it unless on the owning thread,
// else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueAddActiveEffect(const uint32_t& a_id, Ref2_140d5ecb0* a_other)
{
    _InterlockedIncrement(&a_other->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6e;
    task.id = a_id;
    task.other = a_other;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ecb0

// @f4 0x140d5ed70
// TaskQueueInterface::QueueRemoveActiveEffect   taskqueueinterface.cpp:2169
namespace f4m_140d5ed80 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref_140d5ed80 {
    bool TestFlag(uint32_t a_bit) const { return ((flags >> a_bit) & 1) != 0; }

    uint64_t unk00;
    volatile long refCount;   // +0x08
    uint8_t unk0c[0x84 - 0x0c];
    uint32_t flags;           // +0x84
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;         // +0x08
    uint32_t pad0c;
    Ref_140d5ed80* object;   // +0x10
    uint8_t rest[0x68];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueRemoveActiveEffect(const uint32_t& a_id, Ref_140d5ed80* a_object);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Marks the object queued (flag bit 30) and packs task 0x6f once; queues it unless on the owning thread, else runs it.
void TaskQueueInterface::TaskQueueInterface_QueueRemoveActiveEffect(const uint32_t& a_id, Ref_140d5ed80* a_object)
{
    if (a_object->TestFlag(30)) {
        return;
    }
    a_object->flags |= 0x40000000;
    _InterlockedIncrement(&a_object->refCount);
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x6f;
    task.id = a_id;
    task.object = a_object;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5ed80

// @f4 0x140d5f030
// TaskQueueInterface::QueueReplaceHeadPart   taskqueueinterface.cpp:2232
namespace f4m_140d5f040 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t id;       // +0x08
    uint32_t pad0c;
    void* first;       // +0x10
    void* second;      // +0x18
    uint8_t rest[0x60];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueReplaceHeadPart(const uint32_t& a_id, void* a_first, void* a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x75 with the id and two pointers; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueReplaceHeadPart(const uint32_t& a_id, void* a_first, void* a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x75;
    task.id = a_id;
    task.first = a_first;
    task.second = a_second;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5f040

// @f4 0x140d5f810
// TaskQueueInterface::QueueSetLightState   taskqueueinterface.cpp:2377
namespace f4m_140d5f820 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct RefObject_140d5f820_1 {
    uint8_t unk00[0x28];
    volatile long refCount;   // +0x28
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    RefObject_140d5f820_1* arg1;   // +0x08
    bool arg2;   // +0x10
    uint8_t rest[0x6f];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueSetLightState(RefObject_140d5f820_1* a_arg1, bool a_arg2);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x79 with its arguments; queues it when queuing is on and this is not the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueSetLightState(RefObject_140d5f820_1* a_arg1, bool a_arg2)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x79;
    task.arg1 = a_arg1;
    task.arg2 = a_arg2;
    _InterlockedIncrement(&a_arg1->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5f820

// @f4 0x140d5f8e0
// TaskQueueInterface::QueueAddOrRemoveLight   taskqueueinterface.cpp:2396
namespace f4m_140d5f8f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <class T> class BSUntypedPointerHandle_ {};
template <unsigned A, unsigned B> class BSUntypedPointerHandle { public: uint32_t handle; };
template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& a_other) : handle(a_other.handle) {}
    H handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    uint32_t handle;   // +0x08
    uint32_t pad0c;
    bool arg2;         // +0x10
    uint8_t pad11[7];
    bool arg3;         // +0x18
    uint8_t rest[0x67];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueAddOrRemoveLight(TESObjectREFR* a_ref, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x7a with its arguments; queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueAddOrRemoveLight(TESObjectREFR* a_ref, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7a;
    task.handle = a_ref->GetHandle().handle.handle;
    task.arg2 = a_first;
    task.arg3 = a_second;
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5f8f0

// @f4 0x140d5f9d0
// TaskQueueInterface::QueueProjectileCombatHit   taskqueueinterface.cpp:2410
namespace f4m_140d5f9e0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Locks a spin lock for the scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() {
        lock->Unlock();
    }

    BSSpinLock* lock;
};

struct HandleObject {
    uint8_t unk00[0x28];
    volatile long refCount;
};

struct GameEvent {
    uint32_t type;
    uint32_t unk04;
    HandleObject* source;
    HandleObject* target;
    uint8_t unk18[0x68];
};

class EventSink {
public:
    virtual void Unk00();
    virtual bool Handle(GameEvent* event);
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;
void TaskQueueInterface_TaskUnpackFunc(GameEvent* event);

struct EventDispatcher {
    void TaskQueueInterface_QueueProjectileCombatHit(HandleObject* source, HandleObject* target);

    uint8_t unk00[0x10];
    EventSink* sink;
};

// Sends event 0x7b for source and target, queueing it unless the sink handles it immediately.
void EventDispatcher::TaskQueueInterface_QueueProjectileCombatHit(HandleObject* source, HandleObject* target) {
    GameEvent event;
    memset(&event, 0, sizeof(event));
    event.type = 0x7b;
    event.source = source;
    event.target = target;
    _InterlockedIncrement(&source->refCount);
    if (target) {
        _InterlockedIncrement(&target->refCount);
    }
    if (TaskQueueInterface_bActive) {
        uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool handled;
            {
                BSAutoLock guard(&DAT_145ac6528);
                handled = sink->Handle(&event);
            }
            if (handled) {
                return;
            }
        }
    }
    TaskQueueInterface_TaskUnpackFunc(&event);
}
}   // namespace f4m_140d5f9e0

// @f4 0x140d5fab0
// TaskQueueInterface::QueueApplyMaterialSwap   taskqueueinterface.cpp:2430
namespace f4m_140d5fac0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

struct Ref_140d5fac0 {
    uint64_t unk00;
    volatile long refCount;   // +0x08
};

struct BSPackedTask {
    uint32_t type;
    uint32_t pad04;
    Ref_140d5fac0* object;   // +0x08
    void* other;         // +0x10
    float value;         // +0x18
    uint32_t pad1c;
    bool first;          // +0x20
    uint8_t pad21[7];
    bool second;         // +0x28
    uint8_t rest[0x57];
};

class BSPackedTaskQueue {
public:
    virtual void Unk_00();
    virtual bool Push(const BSPackedTask& a_task);
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& a_task);
    void TaskQueueInterface_QueueApplyMaterialSwap(Ref_140d5fac0* a_object, void* a_other, float a_value, bool a_first, bool a_second);

    uint64_t unk00;
    uint64_t unk08;
    BSPackedTaskQueue* queue;   // +0x10
};

extern bool TaskQueueInterface_bActive;
extern uint32_t TaskQueueInterface_ThreadID;
extern BSSpinLock DAT_145ac6528;

// Packs task 0x7c with its arguments (a new reference to the object); queues it unless on the owning thread, else runs it now.
void TaskQueueInterface::TaskQueueInterface_QueueApplyMaterialSwap(Ref_140d5fac0* a_object, void* a_other, float a_value, bool a_first, bool a_second)
{
    BSPackedTask task;
    memset(&task, 0, sizeof(task));
    task.type = 0x7c;
    task.object = a_object;
    task.other = a_other;
    task.value = a_value;
    task.first = a_first;
    task.second = a_second;
    _InterlockedIncrement(&a_object->refCount);
    if (TaskQueueInterface_bActive) {
        const uint32_t owner = TaskQueueInterface_ThreadID;
        if (owner != GetCurrentThreadId()) {
            bool queued;
            {
                BSAutoLock<BSSpinLock> guard(DAT_145ac6528);
                queued = queue->Push(task);
            }
            if (queued) {
                return;
            }
        }
    }
    TaskUnpackFunc(task);
}
}   // namespace f4m_140d5fac0

// @f4 0x140d60030
// TaskQueueInterface::QueueProjectile3DLoaded   taskqueueinterface.cpp:2522
namespace f4m_140d60040 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	unsigned int iHandle;
};

template <class T, class HANDLE = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle() {}

	HANDLE Handle;
};

class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	BSPointerHandle<TESObjectREFR> GetHandle();
};

class Projectile : public TESObjectREFR
{
};

struct BSPackedTask
{
	BSPackedTask() { memset(this, 0, sizeof(*this)); }

	unsigned int eType;
	unsigned int pad04;
	BSPointerHandle<TESObjectREFR> hRef;
	unsigned char Data[0x80 - 0x0c];
};

class BSPackedTaskQueue
{
public:
	virtual ~BSPackedTaskQueue();
	virtual bool Queue(const BSPackedTask& arTask);
};

// Task-queue globals (no symbols yet): queueing is enabled, the main thread's id, and the lock the queues share.
extern bool g_1437905d8;
extern unsigned int g_145ac64e8;

// Whether the calling thread is the main thread.
inline bool IsMainThread()
{
	const unsigned int mainThreadID = g_145ac64e8;
	return mainThreadID == GetCurrentThreadId();
}
extern BSSpinLock g_145ac6528;

class TaskQueueInterface
{
public:
	enum TASK_TYPE
	{
		TASK_PROJECTILE_3D_LOADED = 0x87
	};

	static void TaskUnpackFunc(const BSPackedTask& arTask);
	void QueueProjectile3DLoaded(Projectile* apProjectileRef);

	BSPackedTaskQueue* pQueue;
	BSPackedTaskQueue* pSecondaryQueue;
	BSPackedTaskQueue* pActiveQueue;
};

// src: PC_PDB_2019 0x140d60040
void TaskQueueInterface::QueueProjectile3DLoaded(Projectile* apProjectileRef)
{
	if (apProjectileRef)
	{
		BSPackedTask task;
		task.eType = TASK_PROJECTILE_3D_LOADED;
		task.hRef = apProjectileRef->GetHandle();
		if (g_1437905d8 && !IsMainThread())
		{
			bool queued;
			{
				BSAutoLock<BSSpinLock> lock(g_145ac6528);
				queued = pActiveQueue->Queue(task);
			}
			if (queued)
			{
				return;
			}
		}
		TaskUnpackFunc(task);
	}
}
}   // namespace f4m_140d60040

// @f4 0x140d602b0
// TaskQueueInterface::Shutdown   taskqueueinterface.cpp:2557
namespace f4m_140d602c0 {
// src: PC_PDB_2019 TaskQueueInterface::Shutdown

namespace BSJobs {
class JobList {
public:
    ~JobList();
};
}

class TaskQueueInterface {
public:
    static void Shutdown();
};

struct TaskQueueEntry {
    NiRefObject* ptr;
    TaskQueueEntry* next;
};

struct TaskQueueMap {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    uint64_t pad18;
    TaskQueueEntry* entries;
};

extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
extern TaskQueueMap DAT_143790648;
extern BSJobs::JobList* pSJobList;
extern void* TaskQueueInterface_pInstance;
void BSTScatterTableKernel_NoOpFunctor(void* a, void* b);
}

struct AutoMemContext {
    uint32_t prev;
    AutoMemContext(uint32_t ctx) : prev(etMemContextS) { etMemContextS = ctx; }
    ~AutoMemContext() { etMemContextS = prev; }
};

static inline void FreeMemory(void* p)
{
    MemoryManager::Instance().Deallocate(p, false);
}

void TaskQueueInterface::Shutdown()
{
    AutoMemContext ctx(0x57);

    if (DAT_143790648.entries) {
        uint32_t count = DAT_143790648.capacity;
        TaskQueueEntry* entry = DAT_143790648.entries;
        while (count--) {
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor(entry, entry);
                NiRefObject* obj = entry->ptr;
                entry->next = 0;
                if (obj) {
                    obj->DecRefCount();
                }
            }
            ++entry;
        }
        FreeMemory(DAT_143790648.entries);
        DAT_143790648.entries = 0;
        DAT_143790648.capacity = 0;
    } else {
        DAT_143790648.capacity = 0;
    }
    DAT_143790648.freeCount = 0;
    DAT_143790648.lastFree = 0;

    BSJobs::JobList* jobList = pSJobList;
    if (jobList) {
        jobList->~JobList();
        FreeMemory(jobList);
        pSJobList = 0;
    }

    void* aux = TaskQueueInterface_pInstance;
    if (aux) {
        FreeMemory(aux);
    }
    TaskQueueInterface_pInstance = 0;
}
}   // namespace f4m_140d602c0

// @f4 0x140d64270
// BSAnimationGraphManager::ForEachAnimationGraph<RagdollSystemUtils::AddRagdollToWorldFunctor>   bsanimationgraphmanager.h:157
namespace f4m_140d64280 {
struct Element { void* item; };

struct ElementList {
    uint32_t capacityFlags;
    Element* heapData;
    BSTArrayBase base;

    Element* begin() { return (capacityFlags & 0x80000000) ? reinterpret_cast<Element*>(&heapData) : heapData; }
};

struct Container {
    char field_00[0x40];
    ElementList list;
    char field_58[0x70];
    BSSpinLock lock;
};

extern __declspec(thread) uint32_t etMemContextS;

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spins);
uint32_t RagdollSystemUtils_AddRagdollToWorldFunctor_op_call(void* context, Element* element);

struct AutoLock {
    BSSpinLock* lock;

    AutoLock(BSSpinLock* target) : lock(target) { BSSpinLock_Lock(lock, 0); }
    ~AutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

struct TagScope {
    uint32_t previous;
    TagScope(uint32_t value) { previous = etMemContextS; etMemContextS = value; }
    ~TagScope() { etMemContextS = previous; }
};

// Visits each element of a locked list until a visit reports failure.
void BSAnimationGraphManager_ForEachAnimationGraph(Container* container, void* context)
{
    TagScope tag(0x73);
    {
        AutoLock guard(&container->lock);
        uint32_t result = 1;
        for (uint32_t index = 0; index < container->list.base.size && result == 1; ++index)
            result = RagdollSystemUtils_AddRagdollToWorldFunctor_op_call(context, &container->list.begin()[index]);
    }
}
}   // namespace f4m_140d64280
