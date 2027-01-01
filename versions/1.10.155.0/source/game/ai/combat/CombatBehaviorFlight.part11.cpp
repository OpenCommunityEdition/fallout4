#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include <emmintrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <type_traits>
#include <new>
#include <float.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <atomic>
#include <string.h>

// @f4 0x14114efb0
// CombatBehaviorDiveBomb::Update   combatbehaviorflight.cpp:211
namespace f4m_14114efc0 {
// The per-thread combat context.  src: reasoned name
struct CombatContext;
extern __declspec(thread) CombatContext* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatContext* context, bool flag);
void CombatBehaviorThread_Ascend(CombatContext* context);

// A combat state machine; state 6 ends it, 1..4 are running.  src: reasoned name
class CombatTask {
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Update();

    char unknown008[0xc];
    int32_t state;

    bool IsDone() const { return state == 6; }
    bool IsRunning() const { return state >= 1 && state <= 4; }
};

// src: reasoned name
struct CombatTaskOwner {
    CombatTask* task;

    void CombatBehaviorDiveBomb_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner::CombatBehaviorDiveBomb_Update()
{
    task->Update();
    if (task->IsDone()) {
        CombatContext* context = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(context, true);
        CombatBehaviorThread_Ascend(context);
    } else if (!task->IsRunning()) {
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace f4m_14114efc0

// @f4 0x14114fe50
// CombatBehaviorHover::Exit   combatbehaviorflight.cpp:410
namespace f4m_14114fe60 {
class Actor;

struct ActorHandle
{
    uint32_t uiHandle;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

class Actor
{
public:
    uint64_t m_vtable;
    uint64_t m_kBase08;
    uint64_t m_kBase10;
    uint64_t m_kBase18;
    BSHandleRefObject m_kRefObject;
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

extern "C" float DAT_142c4b1f4;
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle* apHandle, NiPointer<Actor>* apOut);
extern "C" void Actor_RequestStopHover(Actor* apActor);

struct CachedActorRef
{
    Actor* pCached;
    ActorHandle hActor;
};

struct CombatActorSmartPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
    CachedActorRef kRef;
};

class CombatController
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    uint32_t m_hAttacker;
    uint32_t m_hTarget;
    uint64_t m_kField70; uint64_t m_kField78; uint64_t m_kField80; uint64_t m_kField88;
    uint64_t m_kField90; uint64_t m_kField98; uint64_t m_kFieldA0; uint64_t m_kFieldA8;
    uint64_t m_kFieldB0; uint64_t m_kFieldB8; uint64_t m_kFieldC0; uint64_t m_kFieldC8;
    uint64_t m_kFieldD0; uint64_t m_kFieldD8; uint64_t m_kFieldE0; uint64_t m_kFieldE8;
    uint64_t m_kFieldF0; uint64_t m_kFieldF8; uint64_t m_kField100; uint64_t m_kField108;
    uint64_t m_kField110; uint64_t m_kField118; uint64_t m_kField120; uint64_t m_kField128;
    uint64_t m_kField130; uint64_t m_kField138; uint64_t m_kField140; uint64_t m_kField148;
    uint64_t m_kField150; uint64_t m_kField158; uint64_t m_kField160; uint64_t m_kField168;
    uint64_t m_kField170;
    Actor* m_pCachedAttacker;
};

class CombatBehaviorContext
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60;
    CombatController* m_pController;
};

class CombatBehaviorThread
{
public:
    uint64_t m_kField00; uint64_t m_kField08; uint64_t m_kField10; uint64_t m_kField18;
    uint64_t m_kField20; uint64_t m_kField28; uint64_t m_kField30; uint64_t m_kField38;
    uint64_t m_kField40; uint64_t m_kField48; uint64_t m_kField50; uint64_t m_kField58;
    uint64_t m_kField60; uint64_t m_kField68; uint64_t m_kField70; uint64_t m_kField78;
    uint64_t m_kField80; uint64_t m_kField88; uint64_t m_kField90; uint64_t m_kField98;
    uint64_t m_kFieldA0; uint64_t m_kFieldA8; uint64_t m_kFieldB0; uint64_t m_kFieldB8;
    uint64_t m_kFieldC0; uint64_t m_kFieldC8; uint64_t m_kFieldD0; uint64_t m_kFieldD8;
    uint64_t m_kFieldE0; uint64_t m_kFieldE8; uint64_t m_kFieldF0; uint64_t m_kFieldF8;
    uint64_t m_kField100; uint64_t m_kField108; uint64_t m_kField110; uint64_t m_kField118;
    uint64_t m_kField120; uint64_t m_kField128; uint64_t m_kField130; uint64_t m_kField138;
    uint64_t m_kField140; uint64_t m_kField148; uint64_t m_kField150;
    CombatBehaviorContext* m_pContext;
};

extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct AITimer
{
    float fStartTime;
    float fEndTime;
};

class CombatBehaviorHover
{
public:
    void Exit();

    void* m_pPath;
    void* m_pAimController;
    AITimer m_kHoverTimer;
    AITimer m_kStrafeTimer;
};

// src: PC_PDB_2019 0x14114fe60
void CombatBehaviorHover::Exit()
{
    if (DAT_142c4b1f4 >= m_kHoverTimer.fEndTime)
        return;

    CombatController* pController = CombatBehaviorController_pCurrentThread->m_pContext->m_pController;
    uint32_t uiHandle = pController->m_hAttacker;
    Actor* pCachedAttacker = pController->m_pCachedAttacker;

    const uint32_t* pHandleSource = pCachedAttacker != 0 ? &BSUntypedPointerHandle_hNull : &uiHandle;

    CombatActorSmartPtr spattacker;
    spattacker.kRef.pCached = pCachedAttacker;
    uint32_t uiResolvedHandle = *pHandleSource;
    Actor* pSmartActor = 0;
    spattacker.spActor.m_pObject = pSmartActor;
    spattacker.kRef.hActor.uiHandle = uiResolvedHandle;

    Actor* pAttacker = pCachedAttacker;
    if (uiResolvedHandle != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(&spattacker.kRef.hActor, &spattacker.spActor);
        pSmartActor = spattacker.spActor.m_pObject;
        pAttacker = pSmartActor;
        spattacker.pActor = pSmartActor;
    }
    else
    {
        spattacker.pActor = pAttacker;
    }

    if (pAttacker != 0)
        Actor_RequestStopHover(pAttacker);

    if (pSmartActor != 0)
        pSmartActor->m_kRefObject.DecRefCount();
}
}   // namespace f4m_14114fe60

// @f4 0x141151300
// CombatBehaviorLand::CheckDistance   combatbehaviorflight.cpp:932
namespace f4m_141151310 {
struct Cls_141151310 {
    uint8_t unk00[0x10];
    float f10;
    uint8_t unk14[0xbc];
    __m128 v0d0;
};

extern "C" bool CombatBehaviorLand_CheckDistance(Cls_141151310* self, Cls_141151310* other, float* pos)
{
    float x = pos[0];
    float y = pos[1];
    float z = pos[2];
    __m128 p;
    p.m128_f32[0] = x;
    p.m128_f32[1] = y;
    p.m128_f32[2] = z;
    __m128 diff = _mm_sub_ps(other->v0d0, p);
    p.m128_f32[3] = 0.0f;
    float r2 = self->f10 * self->f10;
    float dx = diff.m128_f32[0];
    float dy = diff.m128_f32[1];
    float sum = dx * dx + dy * dy;
    return r2 > sum;
}
}   // namespace f4m_141151310

// @f4 0x141151f70
// CombatBehaviorPerchAttack::CheckTargetAngle   combatbehaviorflight.cpp:797
namespace f4m_141151f80 {
// CombatBehaviorPerchAttack_CheckTargetAngle: is the target within the allowed heading cone of the actor.

struct Vec3_141151f80
{
    float x, y, z;
};

struct Actor_141151f80
{
    char pad00[0xc8];
    float heading;          // 0xc8
    char pad0cc[4];
    __m128 position;        // 0xd0
};

float NiPoint3_GetZAngleFromVector(Vec3_141151f80* v);
float GetAngleDelta(float a, float b);

extern float DAT_143721c38;
extern float DEG_1_f;

bool CombatBehaviorPerchAttack_CheckTargetAngle(void* context, Actor_141151f80* actor, Actor_141151f80* target)
{
    __m128 d = _mm_sub_ps(target->position, actor->position);
    Vec3_141151f80 delta;
    delta.x = _mm_cvtss_f32(d);
    delta.y = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0x55));
    delta.z = _mm_cvtss_f32(_mm_shuffle_ps(d, d, 0xaa));
    float diff = GetAngleDelta(actor->heading, NiPoint3_GetZAngleFromVector(&delta));
    return (diff < 0.0f ? -diff : diff) < DEG_1_f * DAT_143721c38;
}
}   // namespace f4m_141151f80

// @f4 0x1411529c0
// CombatBehaviorOrbitDistant::Update   combatbehaviorflight.cpp:1130
namespace f4m_1411529d0 {
// The thread-local holder slot at .tls offset 0x8f0.  src: data in the executable
extern "C" { extern __declspec(thread) void* CombatBehaviorController_pCurrentThread; }

// The queue advance.  src: traced callee
extern "C" void CombatBehaviorThread_Ascend(void* p);

// The object's virtual table; slot 5 is the reset.  src: reasoned name
struct VTable {
    void* m_pad000[5];
    void (*m_pMethod5)(void* self);   // +0x28
};

// The object.  src: reasoned name
struct Obj {
    VTable* m_pVTable;    // +0x00
    uint8_t m_pad008[0xc];
    uint32_t m_uField14;  // +0x14
};

// Resets the object and advances the queue outside the fast range.  src: reasoned name
void CombatBehaviorOrbitDistant_Update(Obj** self)
{
    (*self)->m_pVTable->m_pMethod5(*self);

    uint32_t n = (*self)->m_uField14;
    if (n - 1 > 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_1411529d0

// @f4 0x1411543b0
// ShouldAttackerTakeOff   combatbehaviorflight.cpp:70
namespace f4m_1411543c0 {
extern uint32_t Actor_CanFly(void);

bool ShouldAttackerTakeOff_f(int64_t argument1)
{
  char value1;
  uint32_t value2;
  uint64_t value3;

  value1 = Actor_CanFly();
  if (value1 != '\0') {
    value2 = *(uint32_t *)(argument1 + 0x130) >> 0xe & 7;
    value3 = 0;
    if ((value2 == 0) || (value2 == 5)) goto finish;
  }
  value2 = *(uint32_t *)(argument1 + 0x130) & 0x1c000;
  value3 = (uint64_t)value2;
  if (value2 != 0xc000) {
    return 0;
  }
finish:
  return 1;
}
}   // namespace f4m_1411543c0

// @f4 0x1411544e0
// <lambda_f9eeca40b85fa6fa38bc29cb875f203f>::operator()   combatbehaviorflight.cpp:691
namespace f4m_1411544f0 {
class Actor;
class BSFixedString;
class CombatDisableActionController;
class CombatPath;
class NiAVObject;
class TESObjectREFR;

class NiAVObject {
public:
    std::aligned_storage<0xa0, 8>::type sceneObjectData;
    NiPoint3 worldTranslate;
};

class TESObjectREFR {
public:
    struct VirtualFunctions {
        std::aligned_storage<0x460, 8>::type precedingFunctions;
        NiAVObject* (*Get3D)(const TESObjectREFR* reference);
    };

    const VirtualFunctions* virtualFunctions;
    std::aligned_storage<0xc8, 8>::type referenceData;
    NiPoint3 location;
};

template <class T>
class NiPointer {
public:
    T* pointer;
};

class Actor : public TESObjectREFR {
public:
    bool ReserveFurniture(TESObjectREFR* furniture);
    void ClearFurniture();
};

// src: PC_PDB_2019 0x1411d91a0 (CombatPath::Start).
class CombatPath {
public:
    struct VirtualFunctions {
        std::aligned_storage<0x38, 8>::type precedingFunctions;
        void (*Start)(CombatPath* path);
    };

    const VirtualFunctions* virtualFunctions;
};

// src: PC_PDB_2019 0x14116f990.
class CombatDisableActionController {
public:
    explicit CombatDisableActionController(Actor* actor);

private:
    std::aligned_storage<0x18, 8>::type controllerData;
};

// src: reasoned names for the perch search result and its captured inputs.
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

struct CombatActorContext {
    void* combatController;
    Actor* actor;
};

struct PerchSearchData {
    std::aligned_storage<0x1b0, 8>::type searchData;
    float maxPerchDistance;
};

extern float AITimer_fTimer;

struct CombatTimer {
    void Start(float seconds)
    {
        const float now = AITimer_fTimer;
        duration = seconds;
        startTime = now;
    }

    float startTime;
    float duration;
};

class CombatBehaviorPerchAttack {
public:
    NiPointer<CombatPath> landingPath;
    NiPointer<CombatDisableActionController> disableActionController;
    std::aligned_storage<8, 8>::type attackState;
    CombatTimer attackTimer;
};

struct PerchSearch {
    CombatActorContext* targetContext;
    PerchSearchData** searchData;
    CombatBehaviorPerchAttack* behavior;
    CombatActorContext* flightContext;
};

class CombatUtilities {
public:
    static bool CalculateLOS(Actor* viewer, TESObjectREFR* target, const NiPoint3& from,
                             const NiPoint3& to, int collisionFilter);
};

enum LANDING_TYPE { kPerch };

template <class T>
class CombatFlagsT {
public:
    T bits;
};

class CombatPathUtilities {
public:
    static CombatPath* CreateLandingPath(Actor* actor, TESObjectREFR* perch, LANDING_TYPE type,
                                         CombatFlagsT<int64_t> flags);
};

extern const BSFixedString FixedStrings_strPerchFireNode;

void* AllocateDefaultAlignedBytes(size_t size);
extern "C" float CombatUtilities_CalculateDistanceSquared(const TESObjectREFR* target, const TESObjectREFR* perch,
                              const PerchSearchData* searchData);
extern "C" bool CombatBehaviorPerchAttack_CheckTargetAngle(const CombatBehaviorPerchAttack* behavior, TESObjectREFR* perch,
                             Actor* target);
extern "C" CombatDisableActionController* CombatDisableActionController_ctor(CombatDisableActionController* controller,
                                                      Actor* actor);
extern "C" CombatPath* CombatPathUtilities_CreateLandingPath(Actor* actor, TESObjectREFR* perch, LANDING_TYPE type,
                                   CombatFlagsT<int64_t> flags);
extern "C" NiAVObject* BSUtilities_GetObjectByName(NiAVObject* root, const BSFixedString& name,
                                    bool searchChildren, bool searchRoot);
extern "C" void NiPointer_op_assign(NiPointer<CombatPath>* destination, CombatPath* path);
extern "C" void NiPointer_op_assign_2(NiPointer<CombatDisableActionController>* destination,
                             CombatDisableActionController* controller);

// src: PC_PDB_2019 0x1411544f0
BSContainer::ForEachResult lambda_f9eeca40_op_call(const PerchSearch* search, const NiPointer<TESObjectREFR>& aspPerch)
{
    BSContainer::ForEachResult result;
    {
        if (!aspPerch.pointer->virtualFunctions->Get3D(aspPerch.pointer))
            goto nextPerch;

        PerchSearchData* searchData = *search->searchData;
        float maxDistance = searchData->maxPerchDistance;
        Actor* target = search->targetContext->actor;
        if (CombatUtilities_CalculateDistanceSquared(target, aspPerch.pointer, searchData) >= maxDistance * maxDistance)
            goto nextPerch;

        target = search->targetContext->actor;
        if (!CombatBehaviorPerchAttack_CheckTargetAngle(search->behavior, aspPerch.pointer, target))
            goto nextPerch;

        Actor* actor = search->flightContext->actor;
        if (!actor->ReserveFurniture(aspPerch.pointer))
            goto nextPerch;

        NiAVObject* root = aspPerch.pointer->virtualFunctions->Get3D(aspPerch.pointer);
        NiAVObject* marker = BSUtilities_GetObjectByName(root, FixedStrings_strPerchFireNode, true, true);
        if (!marker || !CombatUtilities::CalculateLOS(nullptr, search->targetContext->actor,
                                                       marker->worldTranslate,
                                                       search->targetContext->actor->location, -1)) {
            search->flightContext->actor->ClearFurniture();
            goto nextPerch;
        }

        actor = search->flightContext->actor;
        CombatFlagsT<int64_t> landingFlags = {5};
        CombatPath* path = CombatPathUtilities_CreateLandingPath(actor, aspPerch.pointer, kPerch, landingFlags);
        NiPointer_op_assign(&search->behavior->landingPath, path);

        CombatPath* landingPath = search->behavior->landingPath.pointer;
        landingPath->virtualFunctions->Start(landingPath);

        CombatDisableActionController* controller =
            static_cast<CombatDisableActionController*>(AllocateDefaultAlignedBytes(sizeof(CombatDisableActionController)));
        if (controller) {
            Actor* controllerActor = search->flightContext->actor;
            controller = CombatDisableActionController_ctor(controller, controllerActor);
        }
        NiPointer_op_assign_2(&search->behavior->disableActionController, controller);

        result = BSContainer::kStop;
        search->behavior->attackTimer.Start(1.0f);
        goto done;
    }
nextPerch:
    result = BSContainer::kContinue;
done:
    return result;
}
}   // namespace f4m_1411544f0

// @f4 0x141156760
// BSTArray<BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >,BSScrapArrayAllocator>::ForEach<<lambda_f9eeca40b85fa6fa38bc29cb875f203f> >   bstarray.h:700
namespace f4m_141156770 {
int lambda_f9eeca40_op_call(void* visitor, void** item);

struct ItemList_141156770
{
    void* unknown00;            // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

// Visits every item; stops at the first result other than 1 and returns it.
int BSTArray_ForEach(ItemList_141156770* list, void* visitor)
{
    void** it = list->begin();
    void** last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = lambda_f9eeca40_op_call(visitor, it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141156770

// @f4 0x1411578b0
// FindLandingAvoidActorsFunctor::FindLandingAvoidActorsFunctor   combatbehaviorflight.cpp:526
namespace f4m_1411578c0 {
struct Object;

struct Member408_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x404];
	Member408_Object k408;
};

extern unsigned __int64 DAT_1458cee98;
void BSTArrayBase_ctor(void*);
void ProcessLists_ForHighProcessArray(unsigned __int64, Object*);

Object* FindLandingAvoidActorsFunctor_ctor(Object* apThis)
{
	apThis->u0 = 0x80000000;
	BSTArrayBase_ctor(&apThis->k408);
	ProcessLists_ForHighProcessArray(DAT_1458cee98, apThis);
	return apThis;
}
}   // namespace f4m_1411578c0

// @f4 0x1411578f0
// FindPerchFunctor::FindPerchFunctor
namespace f4m_141157900 {
struct InitializedOwner141157900 { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner141157900* FindPerchFunctor_ctor(InitializedOwner141157900* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace f4m_141157900

// @f4 0x141157960
// BSScrapArray<BSPathingGoal>::~BSScrapArray<BSPathingGoal>
namespace f4m_141157970 {
extern "C" void __fastcall BSScrapArrayAllocator_Deallocate(void* arr);
extern "C" void __fastcall BSTArrayBase_dtor(void* base);

extern "C" void __fastcall BSPathingLocation_dtor(void* p);

struct _141157970_Elem {
    uint8_t pad0[0x10];
    void* name;
    uint8_t tail[0x38];
};

struct _141157970_Arr {
    uint64_t pad0;
    _141157970_Elem* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    // src: reasoned name
    void Clear();
};

void _141157970_Arr::Clear() {
    _141157970_Elem* p = data;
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
}   // namespace f4m_141157970

// @f4 0x141157a70
// BSTSmallArray<Actor *,128>::~BSTSmallArray<Actor *,128>
namespace f4m_141157a80 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x3f8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTSmallArray_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_141157a80

// @f4 0x141157f40
// DiveBombPathController::~DiveBombPathController
namespace f4m_141157f50 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x10];
    RefCounted* refCounted;
};

void CombatObjectBase_dtor(Owner* object);

void DiveBombPathController_dtor(Owner* object)
{
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown008();
    CombatObjectBase_dtor(object);
}
}   // namespace f4m_141157f50

// @f4 0x141157f70
// FindLandingAvoidActorsFunctor::~FindLandingAvoidActorsFunctor
namespace f4m_141157f80 {
// The object's first sub-object is a string-like value: the top flag bit says
// the value is stored inline at offset 8, otherwise offset 8 holds a pointer
// to it.  A no-op base sub-object sits at 0x408.
struct Object
{
    uint32_t flags;              // 0x00
    unsigned char pad04[4];
    void* value;                 // 0x08 (or inline storage)
    unsigned char pad10[0x3F8];
    uint32_t state;              // 0x408
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* self);
extern "C" void BSTArrayBase_dtor(uint32_t* state);

// Releases the stored value, marks the object unused and runs the final
// no-op base destructor.
extern "C" void FindLandingAvoidActorsFunctor_dtor(Object* self)
{
    void* stored = (self->flags & 0x80000000) ? (void*)&self->value : self->value;
    if (stored)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->state = 0;
    }
    BSTArrayBase_dtor(&self->state);
}
}   // namespace f4m_141157f80

// @f4 0x141158100
// FindPerchFunctor::operator()   combatbehaviorflight.cpp:669
namespace f4m_141158110 {
extern uint8_t DAT_142c49db8[];
void BSPointerHandleManagerInterface_GetSmartPointer_3(void*, void*);
unsigned char TESObjectREFR_IsPerch(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

struct RefObj {
    virtual void vf0();
    virtual void vf1();
    uint8_t pad8[0x20];
    uint32_t refCount;
};

struct Functor {
    void* vtbl;
    void* owner;
};

struct FindPerchFunctor {
    uint8_t pad0[0x8];
    void* data;
    uint32_t capacity;
    uint32_t size;
    uint8_t alloc;
};

struct RefHolder {
    RefObj* ptr;
};

int FindPerchFunctor_op_call(FindPerchFunctor* thisPtr, uint32_t index, RefHolder* handle)
{
    RefHolder spref;
    spref.ptr = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_3(handle, &spref);
    RefObj* sprefPtr = spref.ptr;
    if (sprefPtr != 0)
    {
        if (TESObjectREFR_IsPerch(sprefPtr) != 0)
        {
            Functor functor;
            functor.vtbl = &DAT_142c49db8[0];
            functor.owner = thisPtr;
            uint32_t newIndex = BSTArrayBase_AddUninitialized(&thisPtr->alloc, &functor, thisPtr->capacity, 8);
            if (newIndex != 0xffffffff)
            {
                uint32_t offsetIndex = newIndex;
                RefObj** dest = (RefObj**)thisPtr->data + offsetIndex;
                if (dest != 0)
                {
                    *dest = sprefPtr;
                    _InterlockedIncrement((long*)&sprefPtr->refCount);
                    sprefPtr = spref.ptr;
                    *dest = sprefPtr;
                }
            }
        }
        RefObj* ref = sprefPtr;
        RefObj* sub = (RefObj*)((uint8_t*)ref + 0x20);
        long oldCount = _InterlockedExchangeAdd((long*)((uint8_t*)sub + 8), -1);
        if (((oldCount - 1) & 0x3ff) == 0)
        {
            void** vt = *(void***)sub;
            ((void (__fastcall *)(RefObj*))vt[1])(sub);
        }
    }
    return 1;
}
}   // namespace f4m_141158110

// @f4 0x1411592f0
// DiveBombPathController::`scalar deleting destructor'
namespace f4m_141159300 {
// A reference-counted engine object: virtual table at +0x00, count at +0x08.
// src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;  // +0x08
};

// A pointer that holds one reference to its object.  src: RTTI (NiPointer)
struct NiPointer {
    NiRefObject* object;  // +0x00
};

// The combat path controller this destructor belongs to.  src: RTTI (DiveBombPathController)
struct DiveBombPathController : NiRefObject {
    NiPointer member;  // +0x10
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" int32_t DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(void* heap, int32_t* state);
extern "C" void MemoryManager_Deallocate(void* heap, void* block, int32_t mode);
extern "C" void CombatObjectBase_dtor(NiRefObject* object);

// Releases the controller's member, runs the base destructor and, when asked,
// returns the block to the engine heap.  src: RTTI (DiveBombPathController vtable)
void* ScalarDeletingDestructor(DiveBombPathController* self, unsigned int flags)
{
    NiRefObject* object = self->member.object;
    if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    CombatObjectBase_dtor(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_141159300

// @f4 0x141159780
// BSTDerivedCreator<DiveBombPathController,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_141159790 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile NiRefObject_ms_uiObjects;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() {}
    virtual ~CombatPathController();

    NiPointer<void> path;
};

// Steers a flying actor into a dive.  src: RTTI (vtable name); layout src: reasoned
class DiveBombPathController : public CombatPathController {
public:
    DiveBombPathController()
    {
    }
    ~DiveBombPathController();

    Counter state;
};

// Allocates and constructs a new DiveBombPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<DiveBombPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x20, 0, false);  // sizeof(DiveBombPathController)
    return memory ? new (memory) DiveBombPathController : 0;
}
}   // namespace f4m_141159790

// @f4 0x14115a7d0
// DiveBombPathController::GetObjectType   combatbehaviorflight.cpp:159
namespace f4m_14115a7e0 {
extern uint32_t DAT_145ad9790, DAT_145ad978c;
extern const char DAT_142d6fb40[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string DiveBombPathController; caches the registered type ID.
uint32_t DiveBombPathController_GetObjectType() {
    if (!(DAT_145ad9790 & 1)) {
        DAT_145ad9790 |= 1;
        return DAT_145ad978c = CombatObjectBase_GenerateClassType(DAT_142d6fb40);
    }
    return DAT_145ad978c;
}
}   // namespace f4m_14115a7e0

// @f4 0x14115b8b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorOrbitDistant>::Update   combatbehaviortreenode.inl:38
namespace f4m_14115b8c0 {
class CombatBehaviorPursueTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Update();

    uint8_t unknown08[0xc];
    uint32_t state;
};

// The behavior thread's node-object storage: each running node's object lives at an offset from the base.
struct CombatBehaviorThread {
    char* objectBase;
    uint8_t unknown008[0x118];
    uint32_t objectOffset;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread; // current combat behavior thread

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

class CombatBehaviorPursueTargetNode {
public:
    void UpdateObject_14115b8c0(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget> vtable slot 4); reasoned name
void CombatBehaviorPursueTargetNode::UpdateObject_14115b8c0(CombatBehaviorThread* thread)
{
    CombatBehaviorPursueTarget** slot =
        reinterpret_cast<CombatBehaviorPursueTarget**>(thread->objectBase + thread->objectOffset);
    (*slot)->Update();
    if ((*slot)->state - 1 > 3)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace f4m_14115b8c0

// @f4 0x14115b930
// DiveBombPathController::Update   combatbehaviorflight.cpp:142
namespace f4m_14115b940 {
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;  // 20
};

struct RefPointer
{
    TESObjectREFR* object;
    uint64_t unk08;
};

void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t& handle, RefPointer& out);

// src: PDB 1.10.155
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* from, const TESObjectREFR* to);
};

extern float DAT_143721998;

class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void SetState(uint32_t state);

    uint64_t unk08;
    uint32_t actorHandle;   // 10
};

// src: PDB 1.10.155
class DiveBombPathController
{
public:
    virtual ~DiveBombPathController();

    uint64_t unk08;
    uint64_t unk10;
    uint32_t targetHandle;  // 18

    virtual void Update(CombatPath* path);
};

// src: PDB 1.10.155
void DiveBombPathController::Update(CombatPath* path)
{
    uint32_t actorHandle = path->actorHandle;
    RefPointer actor;
    actor.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(actorHandle, actor);
    uint32_t target = targetHandle;
    RefPointer targetRef;
    targetRef.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(target, targetRef);
    TESObjectREFR* actorObject = actor.object;
    TESObjectREFR* targetObject = targetRef.object;
    if (actorObject && targetObject)
    {
        uint32_t state = 5;
        float distance = CombatUtilities::CalculateDistanceSquared(actorObject, targetObject);
        if (DAT_143721998 * DAT_143721998 > distance)
            state = 1;
        path->SetState(state);
    }
    if (targetObject)
    {
        targetObject->handleRefObject.DecRefHandle();
        actorObject = actor.object;
    }
    if (actorObject)
        actorObject->handleRefObject.DecRefHandle();
}
}   // namespace f4m_14115b940

// @f4 0x142abde80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142abde90 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142abde90

// @f4 0x142abde90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abdea0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_6();

void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142abdea0

// @f4 0x142bec6f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bec700 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bec700

// @f4 0x142bec700
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bec710 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bec710
