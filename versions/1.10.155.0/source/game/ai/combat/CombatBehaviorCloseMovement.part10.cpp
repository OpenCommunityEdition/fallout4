#include "f4_common.h"
#include <intrin.h>
#include <float.h>
#include <type_traits>
#include "BSPathingLocation.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstdint>

// @f4 0x1410f72d0
// CombatBehaviorContextCloseMovement::~CombatBehaviorContextCloseMovement   combatbehaviorclosemovement.cpp:110
namespace f4m_1410f72e0 {
struct RefObj_1410f72e0
{
    virtual void Unknown00();
    virtual void DeleteThis();
    volatile long refCount;
};

struct FieldHandler_1410f72e0
{
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Apply(void* field);
    char pad08[0x8];
    uint32_t offset;
};

struct HandlerList_1410f72e0
{
    FieldHandler_1410f72e0** data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

HandlerList_1410f72e0* BSTSingletonImplicit_QInstance();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct Holder_1410f72e0
{
    RefObj_1410f72e0* first;
    RefObj_1410f72e0* second;
};

void CombatBehaviorContextCloseMovement_dtor(Holder_1410f72e0* self)
{
    RefObj_1410f72e0* b = self->second;
    if (b && AtomicDecrement(&b->refCount) == 0) b->DeleteThis();
    RefObj_1410f72e0* a = self->first;
    if (a && AtomicDecrement(&a->refCount) == 0) a->DeleteThis();
    HandlerList_1410f72e0* handlers = BSTSingletonImplicit_QInstance();
    if (handlers->size)
    {
        for (uint32_t i = 0; i < handlers->size; ++i)
        {
            FieldHandler_1410f72e0* handler = handlers->data[i];
            handler->Apply((char*)self + handler->offset);
        }
    }
}
}   // namespace f4m_1410f72e0

// @f4 0x1410f7350
// CombatBehaviorContextCloseMovement::Enter   combatbehaviorclosemovement.cpp:103
namespace f4m_1410f7360 {
struct TimerSource;
struct RuntimeManager
{
    std::aligned_storage<0x68, 8>::type managerData;
    TimerSource* source;

    TimerSource* GetSource() const { return source; }
};

struct RuntimeContext
{
    std::aligned_storage<0x158, 8>::type contextData;
    RuntimeManager* manager;
};

extern __declspec(thread) RuntimeContext* CombatBehaviorController_pCurrentThread;

struct TimedTask
{
    virtual void Unknown0();
    virtual void DeleteThis();
    virtual void Unknown2();
    virtual void Unknown3();
    virtual void Unknown4();
    virtual void Unknown5();
    virtual void Unknown6();
    virtual void Unknown7();
    virtual void Unknown8();
    virtual void Unknown9();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Advance();

    long referenceCount;
    uint32_t unknown0c;
    uintptr_t unknown10;
    uintptr_t unknown18;
    uintptr_t unknown20;
    uintptr_t unknown28;
    uint32_t unknown30;
    uint32_t flags;
    float startedAt;
    float interval;
    uintptr_t unknown40;

    bool IsReady(float time) const
    {
        return time - startedAt >= interval &&
            (static_cast<uint8_t>(~(flags >> 1)) & 1);
    }
};

struct TaskPointer
{
    TimedTask* task;

    void Reset(TimedTask* replacement)
    {
        TimedTask* previous = task;
        if (previous != replacement)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->referenceCount);
            task = replacement;
            if (previous && _InterlockedDecrement(&previous->referenceCount) == 0)
                previous->DeleteThis();
        }
    }
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern float AITimer_fTimer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
TimedTask* CombatTrackTargetAimController_ctor(void* memory, TimerSource* source, uint32_t mode, float interval, bool enabled);

void CombatBehaviorContextCloseMovement_Enter(TaskPointer* pointer)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(TimedTask), 0, false);
    TimedTask* task = memory ? CombatTrackTargetAimController_ctor(memory, CombatBehaviorController_pCurrentThread->manager->GetSource(),
                                           2, FLT_MAX, true) : 0;
    pointer->Reset(task);

    TimedTask* active = pointer->task;
    if (active->IsReady(AITimer_fTimer))
        active->Advance();
}
}   // namespace f4m_1410f7360

// @f4 0x1410f8170
// CombatBehaviorAdvance::Update   combatbehaviorclosemovement.cpp:259
namespace f4m_1410f8180 {
class Actor;
class TESForm;
class CombatTargetLocation : public NiRefObject {};
template<class T> class NiPointer {
public:
    T* ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() { if (ptr) ptr->DecRefCount(); }
    T* operator->() const { return ptr; }
};
class BGSWorldLocation {
public:
    BGSWorldLocation(const BSPathingLocation&);
    NiPoint3 Point;
    TESForm* pSpace;
};
class CombatState {
public:
    void ModifyUnreachableTargetDistance(Actor*, const BGSWorldLocation&, float, bool);
};
class CombatController {
public:
    char controllerData[0x48];
    CombatState* pCombatState;
};
class CombatBehaviorController {
public:
    char behaviorData[0x68];
    CombatController* pCombatController;
};
class CombatBehaviorContextCloseMovement {
public:
    void* spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
    bool CheckShouldStop(float);
};
class CombatBehaviorTreeNode;
struct CombatBehaviorThread {
    struct StackFrame {
        const CombatBehaviorTreeNode* node;
        unsigned offset;
    };
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned uiStackIndex;
        CombatBehaviorContextCloseMovement* GetObject() const {
            return reinterpret_cast<CombatBehaviorContextCloseMovement*>(pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].offset);
        }
    };
    struct { char* pBuffer; unsigned uiBufferSize, uiSize; } Stack;
    struct FrameArray {
        unsigned uiCapacity : 31;
        unsigned bLocal : 1;
        union { StackFrame local[16]; StackFrame* heap; };
        unsigned uiSize;
        const StackFrame& operator[](unsigned index) const { return (bLocal ? local : heap)[index]; }
    } StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    char executionState[0x20];
    CombatBehaviorController* pController;
    ObjectPtr GetContext() const { return ContextPtr; }
    void SetFailed(bool);
    void Ascend();
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
class CombatObjectBase {
public:
    static unsigned GenerateClassType(const char*);
};
extern const char DAT_142d69ad0[]; // CombatApproachTargetPathController
extern unsigned DAT_145ad9020;
extern unsigned DAT_145ad9024;
class CombatPathController {};
class CombatApproachTargetPathController : public CombatPathController {
public:
    char controllerData[0x34];
    unsigned Flags;
    static unsigned GetClassType() {
        if (!(DAT_145ad9024 & 1)) {
            DAT_145ad9024 |= 1;
            DAT_145ad9020 = CombatObjectBase::GenerateClassType(DAT_142d69ad0);
        }
        return DAT_145ad9020;
    }
};
struct BSPathingRequest {
    char startData[0x48];
    struct { NiPoint3 TargetPoint; float fTargetAngleTolerance; BSPathingLocation Location; } Goal;
};
class CombatPath : public NiRefObject {
public:
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(class BGSSaveGameBuffer*) const;
    virtual void LoadGame(class BGSLoadGameBuffer*);
    virtual void Update();
    const BSPathingRequest* GetRequest() const {
        struct VTable {
            void* precedingMethods[17];
            const BSPathingRequest* (*GetRequest)(const CombatPath*);
        };
        return (*reinterpret_cast<const VTable* const*>(this))->GetRequest(this);
    }
    CombatPathController* GetPathController(unsigned) const;
    void Stop();
    unsigned hActor;
    unsigned eState, eLastState;
    bool IsMoving() const { return eState >= 1 && eState <= 4; }
};
class CombatTargetLocationSearch {
public:
    char searchData[0x60];
    float fDistance, fActorSize;
    unsigned eState;
};
class CombatTargetLocationSearchResult {
public:
    bool GetResult(NiPointer<CombatTargetLocation>&);
};
class CombatBehavior {
protected:
    bool CheckTargetChanged();
};
class CombatBehaviorAdvance : public CombatBehavior {
public:
    NiPointer<CombatPath> spPath;
    void* spAimController;
    CombatTargetLocationSearch* spTargetLocationSearch;
    CombatTargetLocationSearchResult* spTargetLocationSearchResult;
    void Update() throw();
};

// src: PC_PDB_2019 0x1410f8180
void CombatBehaviorAdvance::Update() throw()
{
    spPath->Update();
    NiPointer<CombatTargetLocation> sptargetLocation;
    if ((spPath->eLastState == 1 || spPath->eLastState == 7) &&
        spPath->eState != 1 && spPath->eState != 3 && spPath->eState != 7 && spPath->eState != 9 &&
        spTargetLocationSearchResult->GetResult(sptargetLocation)) {
        CombatTargetLocation* next = sptargetLocation.ptr;
        NiPointer<CombatTargetLocation>& target = CombatBehaviorController_pCurrentThread->GetContext().GetObject()->spTargetLocation;
        CombatTargetLocation* old = target.ptr;
        if (old != next) {
            if (next) next->IncRefCount();
            target.ptr = next;
            if (old) old->DecRefCount();
        }
    }
    CombatPath* path = spPath.ptr;
    if (path->IsMoving()) {
        CombatApproachTargetPathController* controller = static_cast<CombatApproachTargetPathController*>(
            path->GetPathController(CombatApproachTargetPathController::GetClassType()));
        if (controller->Flags & 1) {
            float distance = spTargetLocationSearch->fDistance;
            if (CombatBehaviorController_pCurrentThread->GetContext().GetObject()->CheckShouldStop(distance))
                spPath->Stop();
        }
    }
    if (spPath->eState == 6) {
        if (spTargetLocationSearch->eState != 2) {
            BGSWorldLocation location(spPath->GetRequest()->Goal.Location);
            CombatBehaviorController_pCurrentThread->pController->pCombatController->pCombatState->ModifyUnreachableTargetDistance(
                0, location, spTargetLocationSearch->fDistance, true);
        }
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    } else if (!spPath->IsMoving() || CheckTargetChanged()) {
        CombatBehaviorController_pCurrentThread->Ascend();
    }
}
}   // namespace f4m_1410f8180

// @f4 0x1410f83d0
// CombatBehaviorAdvance::Exit   combatbehaviorclosemovement.cpp:285
namespace f4m_1410f83e0 {
// The thread-local system pointer at TLS offset 0x8f0.  src: reasoned name
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

// The indexed table the system owns.  src: reasoned name
struct Inner {
    uint8_t* m_pBase;     // +0x00
    uint8_t m_pad008[8];
    uint32_t m_uFlags;    // +0x10 (bit 31: inline data)
    uint32_t m_pad014;
    uint8_t* m_pData;     // +0x18 (or the inline buffer)
};

// The per-thread system object.  src: reasoned name
struct Sys {
    uint8_t m_pad000[0x128];
    Inner* m_pInner;              // +0x128
    volatile uint64_t m_uIndex;   // +0x130
};

// The object whose flag is cleared.  src: reasoned name
struct Obj {
    uint8_t m_pad000[0x34];
    uint32_t m_uFlags34;   // +0x34
};

class CombatBehaviorAdvance {
public:
    void Exit();
};

// Clears the "in use" flag of the current combat path object.
void CombatBehaviorAdvance::Exit()
{
    Sys* p = (Sys*)CombatBehaviorController_pCurrentThread;
    Inner* a = p->m_pInner;
    uint32_t idx = (uint32_t)p->m_uIndex;
    char* data = (a->m_uFlags & 0x80000000) ? (char*)a + 0x18 : (char*)a->m_pData;
    uint32_t handle = *(uint32_t*)(data + (size_t)idx * 16 + 8);
    uint8_t* base = *(uint8_t**)a;
    Obj* obj = *(Obj**)(base + handle);
    obj->m_uFlags34 &= ~2u;
}
}   // namespace f4m_1410f83e0

// @f4 0x1410f8c30
// CombatBehaviorSurround::Update   combatbehaviorclosemovement.cpp:387
namespace f4m_1410f8c40 {
struct ScrapStack;

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack* stack);

class UnknownObject
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();

    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t type;   // 14
    bool IsRanged() const { return type >= 1 && type <= 4; }
};

struct UnknownHolder
{
    UnknownObject* object;   // 00
};

bool CombatBehavior_CheckTargetChanged(UnknownHolder* holder);

void CombatBehaviorSurround_Update(UnknownHolder* holder)
{
    holder->object->Unk05();
    if (holder->object->type == 6)
    {
        ScrapStack* stack = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else if (!holder->object->IsRanged() || CombatBehavior_CheckTargetChanged(holder))
    {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_1410f8c40

// @f4 0x1410f9580
// CombatBehaviorFallback::LoadGame   combatbehaviorclosemovement.cpp:540
namespace f4m_1410f9590 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and members at +8 and +0x10; CombatBehaviorFallback_LoadGame sets the members, then the pointer,
// from one source.
struct PointerAndMembers_1410f9590
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_first;    // 08
	Member08               m_second;   // 10

	void CombatBehaviorFallback_LoadGame(void* a_source);
};

void PointerAndMembers_1410f9590::CombatBehaviorFallback_LoadGame(void* a_source)
{
	AITimer_LoadGame(&m_first, a_source);
	AITimer_LoadGame(&m_second, a_source);
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1410f9590

// @f4 0x1410fa6a0
// CombatBehaviorCircle::LoadGame   combatbehaviorclosemovement.cpp:789
namespace f4m_1410fa6b0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8; CombatBehaviorCircle_LoadGame sets the member, then the pointer, from one source.
struct PointerAndMember_1410fa6b0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorCircle_LoadGame(void* a_source);
};

void PointerAndMember_1410fa6b0::CombatBehaviorCircle_LoadGame(void* a_source)
{
	AITimer_LoadGame(&m_member, a_source);
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1410fa6b0

// @f4 0x1410fad90
// CombatBehaviorBackoff::LoadGame   combatbehaviorclosemovement.cpp:890
namespace f4m_1410fada0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

struct Member08
{
	void* m_data;  // 00
};

NiRefObject* CombatObjectT_Load(void* a_source);
void AITimer_LoadGame(Member08* a_member, void* a_source);

// A reference-counted pointer at +0 and a member at +8; CombatBehaviorBackoff_LoadGame sets the member, then the pointer, from one source.
struct PointerAndMember_1410fada0
{
	NiPointer<NiRefObject> m_pointer;  // 00
	Member08               m_member;   // 08

	void CombatBehaviorBackoff_LoadGame(void* a_source);
};

void PointerAndMember_1410fada0::CombatBehaviorBackoff_LoadGame(void* a_source)
{
	AITimer_LoadGame(&m_member, a_source);
	NiRefObject* object = CombatObjectT_Load(a_source);
	NiRefObject* old = m_pointer.m_object;
	if (old != object) {
		if (object) {
			_InterlockedIncrement(&object->m_refCount);
		}
		m_pointer.m_object = object;
		if (old) {
			old->DecRefCount();
		}
	}
}
}   // namespace f4m_1410fada0

// @f4 0x1410fb1f0
// CombatBehaviorCircleDistant::Update   combatbehaviorclosemovement.cpp:958
namespace f4m_1410fb200 {
struct CombatContext;
struct CombatProcedure
{
    virtual void Initialize();
    virtual void Start();
    virtual void Stop();
    virtual void Suspend();
    virtual void Resume();
    virtual void Update();

    uint32_t procedureId;
    uint32_t flags;
    uint32_t elapsedTime;
    uint32_t status;
};

struct CombatTask
{
    CombatProcedure* procedure;
};

extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;
bool CombatBehavior_CheckTargetChanged(CombatTask* task);
void CombatBehaviorThread_SetFailed(CombatContext* context, bool reset);
void CombatBehaviorThread_Ascend(CombatContext* context);

void CombatBehaviorCircleDistant_Update(CombatTask* task)
{
    const uint32_t finished = 6;
    task->procedure->Update();
    if (!memcmp(&task->procedure->status, &finished, sizeof(finished)))
    {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        return CombatBehaviorThread_Ascend(context);
    }

    if (task->procedure->status - 1 > 3 || CombatBehavior_CheckTargetChanged(task))
        return CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1410fb200

// @f4 0x1410fc8d0
// <lambda_241d80b5f286e37e0c84bca1e5f08f42>::operator()   combatsharedpath.inl:260
namespace f4m_1410fc8e0 {
struct Reference_140853bf0;

struct Object_1410fc8e0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410fc8e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410fc8e0 handleRef;
};

struct PathSource_1410fc8e0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410fc8e0 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_1410fc8e0* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_1410fc8e0 {
    Params_1410fc8e0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410fc8e0 {
    Reference_1410fc8e0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_1410fc8e0(const PathSource_1410fc8e0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410fc8e0(const Filter_1410fc8e0* self, Reference_1410fc8e0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_1410fc8e0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410fc8e0
int lambda_241d80b5_op_call(Filter_1410fc8e0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410fc8e0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1410fc8e0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410fc8e0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410fc8e0

// @f4 0x1410fc9a0
// <lambda_84e43f44f438e8a450329621747f9b1a>::operator()   combatsharedpath.inl:260
namespace f4m_1410fc9b0 {
struct Reference_140853bf0;

struct Object_1410fc9b0 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_1410fc9b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_1410fc9b0 handleRef;
};

struct PathSource_1410fc9b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_1410fc9b0 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_1410fc9b0* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_1410fc9b0 {
    Params_1410fc9b0* params;
};

struct __declspec(align(16)) ReferenceHolder_1410fc9b0 {
    Reference_1410fc9b0* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_1410fc9b0(const PathSource_1410fc9b0* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_1410fc9b0(const Filter_1410fc9b0* self, Reference_1410fc9b0* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_1410fc9b0(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x1410fc9b0
int lambda_84e43f44_op_call(Filter_1410fc9b0* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_1410fc9b0 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_1410fc9b0* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_1410fc9b0(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_1410fc9b0

// @f4 0x1410fd030
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_241d80b5f286e37e0c84bca1e5f08f42> >   bstarray.h:614
namespace f4m_1410fd040 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor<0x78> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1410fd040

// @f4 0x1410fd240
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_84e43f44f438e8a450329621747f9b1a> >   bstarray.h:614
namespace f4m_1410fd250 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long references;
  void release() {
    if ((_InterlockedDecrement(&references) & 0x3ff) == 0)
      DeleteThis();
  }
};

struct Actor {
  char form[0x20];
  BSHandleRefObject handleRef;
};

extern bool BSPointerHandleManagerInterface_GetSmartPointer(unsigned &handle, Actor *&reference);

struct HandleList;
struct HandleIterator {
  unsigned *entry;
  HandleIterator(HandleList &list, unsigned index);
  HandleIterator(const HandleIterator &other) : entry(other.entry) {}
  ~HandleIterator() {}
  HandleIterator &operator=(const HandleIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const HandleIterator &other) const {
    return entry != other.entry;
  }
};

struct HandleList {
  BSTArrayHeapAllocator storage;
  unsigned *entries() const { return static_cast<unsigned *>(storage.data); }
  BSTArrayBase count;
};

inline HandleIterator::HandleIterator(HandleList &list, unsigned index) {
  entry = !list.count.size ? 0 : list.entries() + index;
}

enum VisitAction { Stop, Continue };

struct LocationPoint {
  float x, y, z;
};
struct SearchRegion {
  char bounds[0x90];
  BSTArrayHeapAllocator points;
  BSTArrayBase pointCount;
  LocationPoint *begin() const {
    return !pointCount.size ? 0 : static_cast<LocationPoint *>(points.data);
  }
};
template <unsigned RequestSize> struct ProximityQuery {
  char request[RequestSize];
  SearchRegion *region;
  char settings[0x48];
  float radius;
};
extern float CombatUtilities_CalculateDistanceSquared(Actor *, LocationPoint *);
// A lookup retains the actor until the visitor releases the reference.
struct ResolvedActor {
  Actor *retained;
  Actor *actor;
  explicit ResolvedActor(unsigned handle) : retained(0) {
    BSPointerHandleManagerInterface_GetSmartPointer(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
template <unsigned RequestSize> struct ProximityVisitor {
  ProximityQuery<RequestSize> *query;
  bool outside(Actor *actor) const {
    float distanceSquared = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distanceSquared > query->radius * query->radius;
  }
  VisitAction operator()(unsigned entry, bool &remove) const {
    ResolvedActor owner(entry);
    Actor *actor = owner.get();
    remove = !actor || outside(actor);
    if (actor)
      actor->handleRef.release();
    return Continue;
  }
};
// src: actor handle lookup, squared-distance test and array removal.
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x40> &visit,
                   bool unordered) {
  VisitAction action = Continue;
  HandleIterator it(list, 0u);
  while (it != HandleIterator(list, list.count.size) && action == Continue) {
    bool remove;
    action = visit(*it.entry, remove);
    if (remove) {
      if (unordered) {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        unsigned remaining = list.count.size - index - 1;
        unsigned moved = remaining < 1u ? remaining : 1u;
        unsigned source = list.count.size - moved;
        list.count.MoveItems(list.entries(), index, source, moved,
                             sizeof(unsigned));
        --list.count.size;
        it = HandleIterator(list, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - list.entries());
        if (list.count.size == 1) {
          if (list.entries())
            list.count.size = 0;
        } else {
          unsigned remaining = list.count.size - index - 1;
          list.count.MoveItems(list.entries(), index, index + 1, remaining,
                               sizeof(unsigned));
          --list.count.size;
        }
        it = HandleIterator(list, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace f4m_1410fd250

// @f4 0x1410ff420
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorConte   combatblackboard.inl:580
namespace f4m_1410ff430 {
// CombatStaticBlackboard_ctor: clears a reflected data block and lets every field descriptor of its type
// initialise its own field, then returns the block.

struct FieldDescriptor
{
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void InitField(void* a_field);

    unsigned char pad08[0x8];
    unsigned int offset;
};

struct TypeDescriptor
{
    FieldDescriptor** fields;
    unsigned char pad08[0x8];
    unsigned int fieldCount;
    unsigned char pad14[0x4];
    unsigned int dataSize;
};

TypeDescriptor* BSTSingletonImplicit_QInstance();

struct ReflectedBlock
{
    ReflectedBlock* CombatStaticBlackboard_ctor();

    unsigned char pad00[0x10];
    unsigned char data[1];
};

ReflectedBlock* ReflectedBlock::CombatStaticBlackboard_ctor()
{
    TypeDescriptor* type = BSTSingletonImplicit_QInstance();
    if (type->fieldCount != 0) {
        memset(data, 0, type->dataSize);
        for (unsigned int i = 0; i < type->fieldCount; ++i) {
            FieldDescriptor* field = type->fields[i];
            field->InitField(reinterpret_cast<char*>(this) + field->offset);
        }
    }
    return this;
}
}   // namespace f4m_1410ff430

// @f4 0x141104a00
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextCloseMovement,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_141104a10 {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_2(void*);
void BGSLoadGameBuffer_LoadStringA(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList140886780 {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner140886780 {
    char pad[0x24];
    uint32_t value;
};

struct Context140886780 {
    void CombatStaticBlackboard_LoadGame(void* arg2);
};

void Context140886780::CombatStaticBlackboard_LoadGame(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList140886780* list = (ShapeList140886780*)BSTSingletonImplicit_QInstance(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_2(&local);
        BGSLoadGameBuffer_LoadStringA(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner140886780*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner140886780*)arg2)->value < total)
            ((ShapeOwner140886780*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace f4m_141104a10

// @f4 0x1411053f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_141105400 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_3(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_3(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_3(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyRetreat {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141105400
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141105400

// @f4 0x141105560
// CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_141105570 {
extern uint8_t CombatMathUtilities_ShapeT_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_3(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_3(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_3(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyRetreat {
public:
    uint8_t unk00[8];
    bool GetGoalLocation(NiPoint3&) { return false; }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x141105570
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyRetreat, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation;
                if (this->GetGoalLocation(goalLocation)) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_141105570
