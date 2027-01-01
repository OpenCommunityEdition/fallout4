#include "f4_common.h"
#include <stdint.h>
#include "ActorState.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiObject.h"
#include <windows.h>
#include <emmintrin.h>
#include "NiPointer.h"
#include "NiPoint3.h"
#include <new>
#include <float.h>
#include "MemoryManager.h"
#include <string.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSPathingLocation.h"

// @f4 0x1411970b0
// CombatBehaviorSearchWander::Update   combatbehaviorsearch.cpp:606
namespace f4m_1411970c0 {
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
struct CombatTaskOwner1411970c0 {
    CombatTask* task;

    void CombatBehaviorSearchWander_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner1411970c0::CombatBehaviorSearchWander_Update()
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
}   // namespace f4m_1411970c0

// @f4 0x141198860
// CombatBehaviorSearchCenter::Update   combatbehaviorsearch.cpp:1020
namespace f4m_141198870 {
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
struct CombatTaskOwner141198870 {
    CombatTask* task;

    void CombatBehaviorSearchCenter_Update();
};

// Updates the task, then refreshes the thread's combat context unless it is still running.
void CombatTaskOwner141198870::CombatBehaviorSearchCenter_Update()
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
}   // namespace f4m_141198870

// @f4 0x141199d80
// CombatBehaviorSearchTakeCover::Exit   combatbehaviorsearch.cpp:1315
namespace f4m_141199d90 {
extern "C" void CombatPath_Fail(void* object);
extern "C" void CombatController_ClearStance(void* object);

// The per-thread manager slot at .tls offset 0x8f0.
// src: reasoned name
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread;

// The manager's active node.
// src: reasoned name
struct ManagerNode {
    char pad0[0x68];
    void* value;  // +0x68
};

// The per-thread manager.
// src: reasoned name
struct Manager {
    char pad0[0x158];
    ManagerNode* node;  // +0x158
};

// Releases the slot's object and forwards the manager's value.
// src: reasoned name
void ReleaseAndForward(void** slot)
{
    if (*slot != NULL)
        CombatPath_Fail(*slot);
    Manager* manager = static_cast<Manager*>(CombatBehaviorController_pCurrentThread);
    CombatController_ClearStance(manager->node->value);
}
}   // namespace f4m_141199d90

// @f4 0x14119b8f0
// CombatPathingGoalPolicySearch::LoadGame   combatbehaviorsearch.cpp:332
namespace f4m_14119b900 {
class NiPoint3 {
public:
    NiPoint3& operator=(const NiPoint3& pt) {
        x = pt.x;
        y = pt.y;
        z = pt.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t auiNewSize);
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {};

class Actor;
class BSPathingLOSGridMap;
class BSPathingLOSMap;

template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
};

class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& ahHandle);
    unsigned int LoadVariableSizedValue();
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiElementSize);
};

// A global point in uninitialized data (set at run time); GoalLocation is reset to it after a load.
extern NiPoint3 NiPoint3_ZERO;

class CombatPathingGoalPolicy {
public:
    virtual ~CombatPathingGoalPolicy();
};

class CombatPathingGoalPolicySearch : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount> spLOSGridMap;
    BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
    NiPoint3 SearchLocation;
    NiPoint3 GoalLocation;
    BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount> spLOSMap;
};

// src: PC_PDB_2019 0x14119b900
void CombatPathingGoalPolicySearch::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer) {
    apLoadGameBuffer->LoadFormID(hActor);
    const unsigned int uiCount = apLoadGameBuffer->LoadVariableSizedValue();
    IgnoreLocationArray.SetSize(uiCount);
    for (unsigned int i = 0; i < uiCount; ++i) {
        apLoadGameBuffer->LoadDataEndian(&IgnoreLocationArray[i], sizeof(NiPoint3), sizeof(float));
    }
    apLoadGameBuffer->LoadDataEndian(&SearchLocation, sizeof(NiPoint3), sizeof(float));
    GoalLocation = NiPoint3_ZERO;
}
}   // namespace f4m_14119b900

// @f4 0x14119b9c0
// CombatPathingGoalPolicySearch::operator=   combatbehaviorsearch.cpp:312
namespace f4m_14119b9d0 {
extern "C" void BSTArray_CopyTo(void* dst, void* src);
extern "C" void BSTSmartPointer_op_assign(void* dst, void* src);

struct Cls_14119b9d0 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint8_t unk18[0x18];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint8_t unk3c[0xc];
    uint8_t unk48[1];
};

struct RefCounted_14119b9d0 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" void CombatPathingGoalPolicySearch_op_assign(Cls_14119b9d0* self, Cls_14119b9d0* other)
{
    self->unk08 = other->unk08;
    void* rax = other->unk10;
    void* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_14119b9d0*>(rax)->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_14119b9d0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    BSTArray_CopyTo(&other->unk18[0], &self->unk18[0]);
    self->unk30 = other->unk30;
    self->unk34 = other->unk34;
    self->unk38 = other->unk38;
    BSTSmartPointer_op_assign(&self->unk48[0], &other->unk48[0]);
}
}   // namespace f4m_14119b9d0

// @f4 0x14119ba50
// CombatSearchLockData::CanTraverse   combatbehaviorsearch.cpp:360
namespace f4m_14119ba60 {
// src: PC_PDB_2019 0x14119ba60
// CombatSearchLockData::CanTraverse: a searching combatant only passes doors whose reference resolves to a door form
// without the 0x20 door flag; those are then judged by the plain pathing lock rules.

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESForm
{
    char pad00[0x1a];
    unsigned char formType;
};

struct TESObjectDOOR : TESForm
{
    char pad1b[0x130 - 0x1b];
    unsigned char cFlags;
};

class TESObjectREFR
{
public:
    char pad00[0x20];
    BSHandleRefObject handleRefObject;
    char pad30[0xe0 - 0x30];
    TESForm* pObjectReference;
};

struct SmartPtr_14000ac90
{
    TESObjectREFR* pObject;
};

bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPtr);

template <class T, class U>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

template <int A, int B>
class BSUntypedPointerHandle;

inline TESObjectREFR* GetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    SmartPtr_14000ac90 sp;
    sp.pObject = 0;
    ResolveHandle_14000ac90(&arHandle.uiHandle, sp);
    return sp.pObject;
}

class PathingDoor
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;
};

class BSPathingDoor : public PathingDoor
{
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class PathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                             float& arfCost) const;
};

class CombatSearchLockData : public PathingLockData
{
public:
    virtual bool CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                             float& arfCost) const;
};

bool CombatSearchLockData::CanTraverse(const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& arspDoor,
                                       float& arfCost) const
{
    bool bResult = false;
    TESObjectREFR* pDoorRef = GetRef(arspDoor->QDoor());
    if (pDoorRef)
    {
        const TESForm* pForm = pDoorRef->pObjectReference;
        if (pForm->formType == 0x20 && !(static_cast<const TESObjectDOOR*>(pForm)->cFlags & 0x20))
            bResult = PathingLockData::CanTraverse(arspDoor, arfCost);
        pDoorRef->handleRefObject.DecRefCount();
    }
    return bResult;
}
}   // namespace f4m_14119ba60

// @f4 0x14119bb00
// CombatPathingGoalPolicySearchWander::IsGoal   combatbehaviorsearch.cpp:523
namespace f4m_14119bb10 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int FreeListBits, int AgeShift>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;
};

class Actor;

// src: symbol map (BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* get() const { return m_pointer; }

    T* m_pointer;
};

// src: PC_PDB_2019 (BSNavmesh)
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    // src: reasoned name (slot 1, the ID the LOS map is keyed by)
    virtual uint32_t GetNavmeshID() const = 0;
};

// src: PC_PDB_2019 (BSFastNavmeshTriLocation)
class BSFastNavmeshTriLocation
{
public:
    BSNavmesh* pNavmesh;            // 00 (reasoned name)
    uint16_t usTriangle;            // 08 (reasoned name)
    uint8_t pad0a[0x10 - 0x0a];
    NiPoint3 Location;              // 10 (reasoned name)
};

// src: PC_PDB_2019 (CombatNavmeshSearchNode)
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;                // 20
    uint16_t usUserData;            // 24
    uint8_t ucGoalIndex;            // 26
    uint8_t Flags;                  // 27
};

// src: symbol map (BSPathingLOSMap)
class BSPathingLOSMap
{
public:
    char GetAt(uint32_t auiNavmeshID, uint16_t ausTriangle) const;
};

class BSPathingLOSGridMap;

// src: symbol map (CombatThreatMap)
class CombatThreatMap
{
public:
    bool CheckLocationForThreats(BSPointerHandle<Actor> ahActor, const NiPoint3& arLocation, float afRadius,
                                 float afTime) const;
};

extern CombatThreatMap* DAT_1458d3478;  // CombatThreatMap::pinstanceS

// src: symbol map (CombatPathingRequest)
class CombatPathingRequest
{
public:
    float GetSpeed() const;

    uint8_t pad00[0x10];
    NiPoint3 StartLocation;             // 10 (reasoned name)
    uint8_t pad1c[0xc0 - 0x1c];
    float fActorRadius;                 // c0 (reasoned name)
    uint8_t padc4[0x140 - 0xc4];
    BSPointerHandle<Actor> hActor;      // 140 (reasoned name)
};

// stand-in: the navmesh search a goal policy belongs to
class CombatNavmeshSearch
{
public:
    uint8_t pad000[0x170];
    CombatPathingRequest* pRequest;     // 170 (reasoned name)
    uint8_t pad178[0x1c0 - 0x178];
    void* pGoalNode;                    // 1c0 (reasoned name)
};

// src: PC_PDB_2019 (CombatPathingGoalPolicy)
class CombatPathingGoalPolicy
{
public:
    // src: reasoned names
    enum RESULT
    {
        RESULT_REJECT = 0,
        RESULT_CONTINUE = 1,
        RESULT_GOAL = 2,
    };

    CombatNavmeshSearch* pSearch;       // 00 (reasoned name)
};

extern float DAT_143723c18;             // minimum wander distance

// src: PC_PDB_2019 (CombatPathingGoalPolicySearchWander)
class CombatPathingGoalPolicySearchWander : public CombatPathingGoalPolicy
{
public:
    RESULT IsGoal(const CombatNavmeshSearchNode& arNode);

    BSPointerHandle<Actor> hActor;                          // 08
    BSTSmartPointer<BSPathingLOSGridMap> spLOSGridMap;      // 10
    NiPoint3 WanderLocation;                                // 18
    BSTSmartPointer<BSPathingLOSMap> spLOSMap;              // 28
};

// src: PC_PDB_2019 0x14119bb10
CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicySearchWander::IsGoal(const CombatNavmeshSearchNode& arNode)
{
    const CombatPathingRequest* request = pSearch->pRequest;
    const float dx = arNode.Location.x - request->StartLocation.x;
    const float dy = arNode.Location.y - request->StartLocation.y;
    const float dz = arNode.Location.z - request->StartLocation.z;
    if (dx * dx + dy * dy + dz * dz > DAT_143723c18 * DAT_143723c18) {
        const float distance = arNode.fDistance;
        const CombatThreatMap* threatMap = DAT_1458d3478;
        const float radius = request->fActorRadius;
        if (!threatMap->CheckLocationForThreats(request->hActor, arNode.Location, radius, distance / request->GetSpeed())) {
            if (spLOSMap.get() && spLOSMap.get()->GetAt(arNode.pNavmesh->GetNavmeshID(), arNode.usTriangle) == 0x7f) {
                if (!pSearch->pGoalNode)
                    return RESULT_GOAL;
            } else {
                return RESULT_CONTINUE;
            }
        }
        return RESULT_REJECT;
    }
    return RESULT_REJECT;
}
}   // namespace f4m_14119bb10

// @f4 0x14119c280
// <lambda_68147b7cce9d7b562cd40014d1478de9>::operator()   combatsharedpath.inl:260
namespace f4m_14119c290 {
struct Reference_140853bf0;

struct Object_14119c290 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14119c290 handleRef;
};

struct PathSource_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14119c290 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    PathSource_14119c290* source;
    uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    float radius;
};

struct Filter_14119c290 {
    Params_14119c290* params;
};

struct __declspec(align(16)) ReferenceHolder_14119c290 {
    Reference_14119c290* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_14119c290(const PathSource_14119c290* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14119c290(const Filter_14119c290* self, Reference_14119c290* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_14119c290(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14119c290
int lambda_68147b7c_op_call(Filter_14119c290* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14119c290 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_14119c290* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14119c290(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14119c290

// @f4 0x14119c350
// <lambda_e79d110193f10f444082ac567543cd23>::operator()   combatsharedpath.inl:260
namespace f4m_14119c360 {
struct Reference_140853bf0;

struct Object_14119c360 {
    virtual void unk00();
    virtual void unk08();

    void Release()
    {
        if ((_InterlockedDecrement(&packedRefCount) & 0x3ff) == 0)
            unk08();
    }

    long packedRefCount;
};

struct Reference_14119c360 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    Object_14119c360 handleRef;
};

struct PathSource_14119c360 {
    uint64_t field00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38; uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58; uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78; uint64_t unk80; uint64_t unk88;
    const void* points;
    uint64_t unk98;
    uint32_t pointCount;
};

struct Params_14119c360 {
    uint64_t field00; uint64_t field08; uint64_t field10; uint64_t field18; uint64_t field20; uint64_t field28; uint64_t field30; uint64_t field38; uint64_t field40; uint64_t field48; uint64_t field50; uint64_t field58; uint64_t field60; uint64_t field68; uint64_t field70;
    PathSource_14119c360* source;
    uint64_t field80; uint64_t field88; uint64_t field90; uint64_t field98; uint64_t fieldA0; uint64_t fieldA8; uint64_t fieldB0; uint64_t fieldB8; uint64_t fieldC0;
    float radius;
};

struct Filter_14119c360 {
    Params_14119c360* params;
};

struct __declspec(align(16)) ReferenceHolder_14119c360 {
    Reference_14119c360* pointer;
};
void BSPointerHandleManagerInterface_GetSmartPointer_2(const uint32_t*,Reference_140853bf0**);
float CombatUtilities_CalculateDistanceSquared(Reference_140853bf0*,const void*);

static inline const void* PointsOrNull_14119c360(const PathSource_14119c360* source)
{
    return source->pointCount == 0 ? 0 : source->points;
}

static inline bool IsBeyondRadius_14119c360(const Filter_14119c360* self, Reference_14119c360* reference)
{
    float distance = CombatUtilities_CalculateDistanceSquared((Reference_140853bf0*)reference, PointsOrNull_14119c360(self->params->source));
    float radius = self->params->radius;
    return distance > radius * radius;
}

// src: PC_PDB_2019 0x14119c360
int lambda_e79d1101_op_call(Filter_14119c360* self, const uint32_t* ahPartner, uint8_t* arbRemove)
{
    uint32_t isOutside = 0;
    uint32_t target = *ahPartner;
    ReferenceHolder_14119c360 sppartner;
    sppartner.pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(&target, (Reference_140853bf0**)&sppartner.pointer);

    Reference_14119c360* reference = sppartner.pointer;
    if (!reference || IsBeyondRadius_14119c360(self, reference))
        isOutside = 1;
    *arbRemove = (uint8_t)isOutside;

    if (reference)
        reference->handleRef.Release();
    return 1;
}
}   // namespace f4m_14119c360

// @f4 0x14119d180
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_68147b7cce9d7b562cd40014d1478de9> >   bstarray.h:614
namespace f4m_14119d190 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(const unsigned &handle, Actor *&reference);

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
struct ProximityQuery {
  char request[0x40];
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
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
    actor = retained;
  }
  Actor *get() const { return actor; }
};
struct ProximityVisitor {
  ProximityQuery *query;
  bool outside(Actor *actor) const {
    float distance = CombatUtilities_CalculateDistanceSquared(actor, query->region->begin());
    return distance > query->radius * query->radius;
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
void BSTArray_ConditionalRemove(HandleList &list, const ProximityVisitor &visit,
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
}   // namespace f4m_14119d190

// @f4 0x14119d390
// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_e79d110193f10f444082ac567543cd23> >   bstarray.h:614
namespace f4m_14119d3a0 {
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

extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned &handle, Actor *&reference);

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
    BSPointerHandleManagerInterface_GetSmartPointer_2(handle, retained);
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
void BSTArray_ConditionalRemove_2(HandleList &list, const ProximityVisitor<0x78> &visit,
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
}   // namespace f4m_14119d3a0

// @f4 0x14119e7f0
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>   combatpathutilities.h:59
namespace f4m_14119e800 {
uint64_t CombatPathUtilities_CreateGenericPath_4(uint64_t object, uint64_t source, uint64_t count, __m128* result, uint64_t value);

uint64_t CombatPathUtilities_CreateGenericPath_5(uint64_t object, uint64_t source, uint64_t count, uint64_t value)
{
    __m128 result;
    return CombatPathUtilities_CreateGenericPath_4(object, source, count, &result, value);
}
}   // namespace f4m_14119e800

// @f4 0x14119e810
// CombatPathUtilities::CreateGenericPath<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard,CombatPathDestinationNone>   combatpathutilities.inl:19
namespace f4m_14119e820 {
struct Flags_14119e820 {
    int64_t val;
};

struct RefObj_14119e820 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct SmartPtr_14119e820 {
    RefObj_14119e820* ptr;
    SmartPtr_14119e820() : ptr(0) {}
    ~SmartPtr_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->Destroy(1);
        }
    }
};

struct RefObj2_14119e820 {
    virtual void V0();
    virtual void ReleaseThis();
    long refCount;
};

struct SmartPtr2_14119e820 {
    RefObj2_14119e820* ptr;
    SmartPtr2_14119e820(const SmartPtr2_14119e820& o) : ptr(o.ptr) {
        if (ptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
    }
    ~SmartPtr2_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct RawSmartPtr2_14119e820 {
    RefObj2_14119e820* ptr;
    RawSmartPtr2_14119e820() {}
    ~RawSmartPtr2_14119e820() {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
            ptr->ReleaseThis();
        }
    }
};

struct SearchStdFlags_14119e820 {
    uint32_t f0;
    uint8_t f4;
    SearchStdFlags_14119e820() : f0(0x10000), f4(0) {}
};

struct SearchStd_14119e820 {
    uint64_t u00;
    uint64_t u08;
    SearchStdFlags_14119e820 flags;
    SearchStd_14119e820() : u00(0), u08(0), flags() {}
    SearchStd_14119e820(const SearchStd_14119e820& o) : u00(o.u00), u08(o.u08), flags(o.flags) {}
};

struct DestNone_14119e820 {
};

struct Ref80_14119e820 { uint64_t d[16]; long rc; };
struct Ref70_14119e820 { uint64_t d[14]; long rc; };
struct SP80_14119e820 {
    Ref80_14119e820* p;
    SP80_14119e820(const SP80_14119e820& o) : p(o.p) { if (p) _InterlockedIncrement(&p->rc); }
};
struct SP70_14119e820 {
    Ref70_14119e820* p;
    SP70_14119e820(const SP70_14119e820& o) : p(o.p) { if (p) _InterlockedIncrement(&p->rc); }
};
struct Goal_14119e820;
extern "C" void CombatPathingGoalPolicySearchWander_dtor(Goal_14119e820* self);
struct Goal_14119e820 {
    uint64_t u00;
    uint32_t u08;
    SP80_14119e820 p10;
    float f18, f1c, f20;
    SP70_14119e820 p28;
    Goal_14119e820(const Goal_14119e820& o) : u00(o.u00), u08(o.u08), p10(o.p10), f18(o.f18), f1c(o.f1c), f20(o.f20), p28(o.p28) {}
    ~Goal_14119e820() { CombatPathingGoalPolicySearchWander_dtor(this); }
};
struct Req_14119e820 {
    SmartPtr_14119e820 sp;
    Goal_14119e820 goal;
    SearchStd_14119e820 search;
    Req_14119e820(const Goal_14119e820& g, const SearchStd_14119e820& s) : sp(), goal(g), search(s) {}
};
extern "C" void* CombatPathUtilities_CreateCombatPath_3(void* actor, const Req_14119e820& req, const DestNone_14119e820& dest, Flags_14119e820 flags);
// src: PC_PDB_2019 0x14119e820
void* CombatPathUtilities_CreateGenericPath_4(void* actor, const Goal_14119e820& goal, const SearchStd_14119e820& search, const DestNone_14119e820& dest, Flags_14119e820 flags) {
    Req_14119e820 req(goal, search);
    return CombatPathUtilities_CreateCombatPath_3(actor, req, dest, flags);
}
}   // namespace f4m_14119e820

// @f4 0x14119f050
// Find<BSFastNavmeshEdgeHandle,<lambda_c884619e5711f6f785ad32619985ea97>,BSTArrayHeapAllocator,unsigned short>   bstarrayalg.h:197
namespace f4m_14119f060 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindWordKeyAt8Stride18FromIndex_14119f060(const BSTArrayHeapAllocator* entries, const uint16_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint16_t* data = static_cast<const uint16_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 12 + 4] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14119f060

// @f4 0x1411a1ce0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,Co   combatpathbuilder.inl:203
namespace f4m_1411a1cf0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x168];
    Object3* m170;
    uint8_t pad178[0x50];
    int m1c8;
    uint8_t pad1cc[0x4u];
    Object4* m1d0;
    void* m1d8;
    void* m1e0;
    uint8_t pad1e8[0x28];
    unsigned char m210;
};

struct Object2
{
    Object5* m0;
    void* m8;
    int m10;
    unsigned char m14;
    uint8_t pad15[0x3];
    float m18;
    unsigned char m1c;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual unsigned char vf8(void*);
};

struct Object4
{
    char pad0[0x170];
    void* m170;
};

struct Object5
{
    uint8_t pad0[0x170];
    void* m170;
};

extern "C" unsigned char DAT_142d775c8[];
float CombatTunnelPathController_CalculateTunnelCost(void*);
void* CombatCoverSearch_SetRequest(void*, void*);
void* CombatNavmeshSearch_ctor(void*);
void* CombatPathingGoalPolicyLocation_SetupGoal(void*, void*);
void* CombatPathingSearchPolicyStandard_Setup(Object2*, void*);

void* CombatNavmeshSearchT_ctor(Object* apArg1)
{
    CombatNavmeshSearch_ctor(apArg1);
    apArg1->m1d0 = 0;
    apArg1->m1d8 = 0;
    apArg1->m1e0 = 0;
    Object2* sub = (Object2*)&apArg1->m210;
    sub->m0 = 0;
    sub->m8 = 0;
    sub->m14 = 0;
    sub->m18 = 0.0f;
    sub->m1c = 0;
    sub->m10 = 0x10000;
    Object3* value3 = apArg1->m170;
    apArg1->m0 = DAT_142d775c8;
    unsigned char result2 = value3->vf8(apArg1);
    if (!result2)
    {
        apArg1->m1c8 = 2;
    }
    void* value5 = apArg1->m1d8;
    (&apArg1->m1d0)[0] = (Object4 *)(apArg1);
    CombatCoverSearch_SetRequest(value5, apArg1->m170);
    Object4* value7 = apArg1->m1d0;
    (&apArg1->m1e0)[0] = apArg1;
    CombatPathingGoalPolicyLocation_SetupGoal(&apArg1->m1e0, value7->m170);
    CombatPathingSearchPolicyStandard_Setup(sub, apArg1);
    float result6;
    auto t1 = sub->m0->m170;
    result6 = CombatTunnelPathController_CalculateTunnelCost(t1);
    (&sub->m1c)[0] = 0;
    (&sub->m18)[0] = result6;
    return apArg1;
}
}   // namespace f4m_1411a1cf0

// @f4 0x1411a25a0
// CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>
namespace f4m_1411a25b0 {
// A reference-counted object whose counter follows the vftable.
struct CountedAt8 {
    void* vftable;          // +0x00
    long refCount;          // +0x08
};

// A reference-counted object whose counter sits deep in the structure.
struct CountedAt80 {
    uint64_t header[16];    // +0x00 .. +0x7F
    long refCount;          // +0x80
};

// A reference-counted object with a shorter header before its counter.
struct CountedAt70 {
    uint64_t header[14];    // +0x00 .. +0x6F
    long refCount;          // +0x70
};

// The record this routine copies.  The three owned pointers each carry a
// separate reference that has to be retained by the destination.
struct CopyRecord {
    CountedAt8* first;      // +0x00
    void* auxiliary;        // +0x08
    uint32_t flags;         // +0x10
    CountedAt80* second;    // +0x18
    uint32_t field20;       // +0x20
    uint32_t field24;       // +0x24
    uint32_t field28;       // +0x28
    CountedAt70* third;     // +0x30
    uint64_t field38;       // +0x38
    uint64_t field40;       // +0x40
    uint64_t field48;       // +0x48
};

// Copy-assigns a record, retaining each of the referenced objects.
CopyRecord* CombatPathRequestGeneric_ctor(CopyRecord* self, const CopyRecord* source)
{
    self->first = source->first;
    CountedAt8* firstRef = source->first;
    if (firstRef)
        _InterlockedIncrement(&firstRef->refCount);

    self->auxiliary = source->auxiliary;
    self->flags = source->flags;

    self->second = source->second;
    CountedAt80* secondRef = source->second;
    if (secondRef)
        _InterlockedIncrement(&secondRef->refCount);

    self->field20 = source->field20;
    self->field24 = source->field24;
    self->field28 = source->field28;

    self->third = source->third;
    CountedAt70* thirdRef = source->third;
    if (thirdRef)
        _InterlockedIncrement(&thirdRef->refCount);

    self->field38 = source->field38;
    self->field40 = source->field40;
    self->field48 = source->field48;

    return self;
}
}   // namespace f4m_1411a25b0

// @f4 0x1411a2620
// CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::CombatPathRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>   combatpath.h:476
namespace f4m_1411a2630 {
// Objects counted at +0x80 and +0x70.
struct CountedA1411a2630 {
    char pad00[0x80];
    long refCount;  // 80
};
struct CountedB1411a2630 {
    char pad00[0x70];
    long refCount;  // 70
};

// Smart pointers (copying takes a reference).
struct PointerA1411a2630 {
    PointerA1411a2630(const PointerA1411a2630& other) : object(other.object)
    {
        if (other.object)
        {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
    CountedA1411a2630* object;
};
struct PointerB1411a2630 {
    PointerB1411a2630(const PointerB1411a2630& other) : object(other.object)
    {
        if (other.object)
        {
            _InterlockedIncrement(&other.object->refCount);
        }
    }
    CountedB1411a2630* object;
};

struct Record1411a2630 {
    uint64_t id;          // 00
    uint32_t kind;        // 08
    PointerA1411a2630 a;  // 10
    uint32_t values[3];   // 18
    PointerB1411a2630 b;  // 28
};

struct Extra1411a2630 {
    uint64_t data[3];
};

// A queued node: link, record, extra data.
struct Node1411a2630 {
    Node1411a2630(const Record1411a2630& record, const Extra1411a2630& extra);

    Node1411a2630* next;     // 00
    Record1411a2630 record;  // 08
    Extra1411a2630 extra;    // 38
};

// CombatPathRequestGeneric_ctor_7 - constructor: an unlinked node holding copies of `record` and `extra`.
Node1411a2630::Node1411a2630(const Record1411a2630& record, const Extra1411a2630& extra)
    : next(NULL), record(record), extra(extra)
{
}
}   // namespace f4m_1411a2630

// @f4 0x1411a3520
// CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::CombatPathingRequestGeneric<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>   combatpathingrequestgeneric.h:59
namespace f4m_1411a3530 {
uint64_t CombatPathingRequest_ctor();
struct InterlockedWord4At70 {
    uint8_t precedingFields[112];
    volatile long value;
};
struct InterlockedWord4At80 {
    uint8_t precedingFields[128];
    volatile long value;
};

extern unsigned char DAT_142d76128[];

uint64_t CombatPathingRequestGeneric_ctor_4(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    CombatPathingRequest_ctor();
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d76128);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x168) = value391;
    const uint32_t value491 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x170) = value491;
    const uint64_t value581 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x178) = value581;
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value691 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At80*>(value691)->value);
    }
    const uint32_t value851 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    *reinterpret_cast<uint32_t*>(arg1 + 0x180) = value851;
    const uint32_t value941 = *reinterpret_cast<const uint32_t*>(arg2 + 0x1c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x184) = value941;
    const uint32_t value1031 = *reinterpret_cast<const uint32_t*>(arg2 + 0x20);
    *reinterpret_cast<uint32_t*>(arg1 + 0x188) = value1031;
    const uint64_t value1121 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x190) = value1121;
    const uint64_t value1231 = *reinterpret_cast<const uint64_t*>(arg2 + 0x28);
    if (!(value1231 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At70*>(value1231)->value);
    }
    const uint64_t value1361 = *reinterpret_cast<const uint64_t*>(arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x198) = value1361;
    const uint64_t value1461 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1a0) = value1461;
    const uint64_t value1571 = *reinterpret_cast<const uint64_t*>(arg3 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x1a8) = value1571;
    return arg1;
}
}   // namespace f4m_1411a3530

// @f4 0x1411a3640
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch,CombatBehaviorContextBase> >::CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearc   combatblackboard.inl:580
namespace f4m_1411a3650 {
struct FieldInitializer
{
    typedef void (*InitializeMethod)(const FieldInitializer*, void*);
    const void* const* methods;
    const char* name;
    uint32_t offset;

    void Initialize(void* field) const
    {
        reinterpret_cast<InitializeMethod>(methods[3])(this, field);
    }
};

struct InitializationRegistry
{
    FieldInitializer** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
    uint32_t payloadAlignment;
    uint32_t payloadSize;
};

struct InitializableObject
{
    void* methods;
    void* owner;
    void* state;
    void* context;
    void* metadata;
    void* storage;
};

const InitializationRegistry* BSTSingletonImplicit_QInstance();

InitializableObject* CombatStaticBlackboard_ctor(InitializableObject* object)
{
    const InitializationRegistry* registry = BSTSingletonImplicit_QInstance();
    if (registry->count)
    {
        memset(object + 1, 0, registry->payloadSize);
        for (uint32_t index = 0; index < registry->count; ++index)
        {
            const FieldInitializer* initializer = registry->entries[index];
            initializer->Initialize(reinterpret_cast<uint8_t*>(object) + initializer->offset);
        }
    }
    return object;
}
}   // namespace f4m_1411a3650

// @f4 0x1411a3740
// CombatBehaviorSearch::CombatBehaviorSearch   combatbehaviorsearch.h:85
namespace f4m_1411a3750 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float af) : fTime(af) {}
    static AITimeStamp GetCurrent() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

struct CombatBehaviorContextSearch
{
    uint8_t pad00[0x28];
    AITimeStamp kTime;
    uint32_t uiPriority;
};

template <class T>
class CombatBehaviorContextAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorSearchAction(uint32_t auiPriority);
};

inline CombatBehaviorSearchAction::CombatBehaviorSearchAction(uint32_t auiPriority)
{
    CombatBehaviorContextSearch* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextSearch>();
    pContext->uiPriority = auiPriority;
    pContext->kTime = AITimeStamp::GetCurrent();
}

class CombatPath;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

class AITimer
{
public:
    AITimer() : fStartTime(-3.402823466e+38F), fTargetTime(-3.402823466e+38F) {}
    float fStartTime;
    float fTargetTime;
};

class CombatBehaviorSearch : public CombatBehaviorSearchAction
{
public:
    CombatBehaviorSearch(uint32_t auiPriority);

    NiPointer<CombatPath> spPath;
    AITimer CheckTimer;
};

// src: PC_PDB_2019 0x1411a3750
CombatBehaviorSearch::CombatBehaviorSearch(uint32_t auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
}
}   // namespace f4m_1411a3750

// @f4 0x1411a37e0
// CombatBehaviorSearchAction::CombatBehaviorSearchAction   combatbehaviorsearch.h:74
namespace f4m_1411a37f0 {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

class AITimeStamp
{
public:
    AITimeStamp() {}
    AITimeStamp(float af) : fTime(af) {}
    static AITimeStamp GetCurrent() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

struct CombatBehaviorContextSearch
{
    uint8_t pad00[0x28];
    AITimeStamp kTime;
    uint32_t uiPriority;
};

template <class T>
class CombatBehaviorContextAction
{
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch>
{
public:
    CombatBehaviorSearchAction(uint32_t auiPriority);
};

// src: PC_PDB_2019 0x1411a37f0
CombatBehaviorSearchAction::CombatBehaviorSearchAction(uint32_t auiPriority)
{
    CombatBehaviorContextSearch* pContext = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextSearch>();
    pContext->uiPriority = auiPriority;
    pContext->kTime = AITimeStamp::GetCurrent();
}
}   // namespace f4m_1411a37f0

// @f4 0x1411a3860
// CombatBehaviorSearchCenter::CombatBehaviorSearchCenter   combatbehaviorsearch.h:149
namespace f4m_1411a3870 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

class CombatBehaviorTreeNode;

// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};

class CombatController {
public:
    // CombatController::ClearStance
    void CombatController_ClearStance();
};

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68
};

class CombatBehaviorContextBase;

class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    void* pUnknown138;
    void* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

class CombatBehaviorContextSearch {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    AITimeStamp SearchTimeStamp;      // +0x28
    unsigned int uiSearchPriority;    // +0x2c
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext()
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> Context = pThread->CurrentContext;
        return reinterpret_cast<T*>(Context.Get());
    }
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        CombatBehaviorContextSearch* pContext = GetContext();
        pContext->uiSearchPriority = auiPriority;
        pContext->SearchTimeStamp = AITimeStamp::Now();
    }
};

class CombatBehaviorSearchCenter : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchCenter(unsigned int auiPriority);
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1411a3870
CombatBehaviorSearchCenter::CombatBehaviorSearchCenter(unsigned int auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
    spPath.m_pObject = 0;
}
}   // namespace f4m_1411a3870

// @f4 0x1411a3920
// CombatBehaviorSearchLocation::CombatBehaviorSearchLocation   combatbehaviorsearch.h:122
namespace f4m_1411a3930 {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

struct FrameValue
{
    FrameValue(float v) : value(v) {}
    float value;
};

struct ScrapFrame
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    FrameValue value;             // 28
    unsigned int id;              // 2C
};

struct ScrapContext
{
    unsigned long long unk000;
    unsigned long long unk008;
    unsigned long long unk010;
    unsigned long long unk018;
    unsigned long long unk020;
    unsigned long long unk028;
    unsigned long long unk030;
    unsigned long long unk038;
    unsigned long long unk040;
    unsigned long long unk048;
    unsigned long long unk050;
    unsigned long long unk058;
    unsigned long long unk060;
    unsigned long long unk068;
    unsigned long long unk070;
    unsigned long long unk078;
    unsigned long long unk080;
    unsigned long long unk088;
    unsigned long long unk090;
    unsigned long long unk098;
    unsigned long long unk0A0;
    unsigned long long unk0A8;
    unsigned long long unk0B0;
    unsigned long long unk0B8;
    unsigned long long unk0C0;
    unsigned long long unk0C8;
    unsigned long long unk0D0;
    unsigned long long unk0D8;
    unsigned long long unk0E0;
    unsigned long long unk0E8;
    unsigned long long unk0F0;
    unsigned long long unk0F8;
    unsigned long long unk100;
    unsigned long long unk108;
    unsigned long long unk110;
    unsigned long long unk118;
    unsigned long long unk120;
    ScrapStack* stack;            // 128
    unsigned int current;         // 130
};

__declspec(thread) extern ScrapContext* CombatBehaviorController_pCurrentThread;

extern float AITimer_fTimer;

// A 3-float point with member-wise copy.
struct Point_1411a3930
{
    Point_1411a3930(const Point_1411a3930& other) : x(other.x), y(other.y), z(other.z) {}
    float x;
    float y;
    float z;
};

extern Point_1411a3930 NiPoint3_ZERO;

// src: PC_PDB_2019 0x1411a3930
template <class T>
struct NiPointer
{
    NiPointer() : object(0) {}
    T* object;
};

class CombatPath;
class CombatCoverSearch;
class CombatCoverSearchResult;
class CombatCoverLocation;
class CombatAimController;
class Unknown1411a3930Object;

// src: PC_PDB_2019 0x1411a3930
struct AITimer
{
    AITimer() : start(-3.402823466e+38f), end(-3.402823466e+38f) {}
    float start;
    float end;
};

// src: PC_PDB_2019 0x1411a3930
struct CombatSearchLocation
{
    CombatSearchLocation() : location(NiPoint3_ZERO), unk48(0), unk50(-3.402823466e+38f), unk58(0) {}
    Point_1411a3930 location;     // 30
    unsigned int unk3C;           // 3C
    NiPointer<Unknown1411a3930Object> unk40; // 40
    unsigned int unk48;           // 48
    unsigned int unk4C;           // 4C
    float unk50;                  // 50
    unsigned int unk54;           // 54
    unsigned int unk58;           // 58
    unsigned int unk5C;           // 5C
};

// src: PC_PDB_2019 0x1411a3930
struct BSPathingLocation
{
    BSPathingLocation();
    char unk00;
};

// src: PC_PDB_2019 0x1411a3930
struct CombatBehaviorSearchAction
{
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        ScrapContext* context = CombatBehaviorController_pCurrentThread;
        unsigned int index = context->current;
        ScrapStack* stack = context->stack;
        ScrapFrame* frame = (ScrapFrame*)(stack->base + stack->entries[index].offset);
        frame->id = auiPriority;
        frame->value = FrameValue(AITimer_fTimer);
    }
};

// src: PC_PDB_2019 0x1411a3930
class CombatBehaviorSearchLocation : public CombatBehaviorSearchAction
{
public:
    CombatBehaviorSearchLocation(unsigned int auiPriority);

    NiPointer<CombatPath> spPath;                           // 00
    NiPointer<CombatCoverSearch> spCoverSearch;             // 08
    NiPointer<CombatCoverSearchResult> spCoverSearchResult; // 10
    NiPointer<CombatCoverLocation> spCoverLocation;         // 18
    NiPointer<CombatAimController> spAimController;         // 20
    AITimer CheckTimer;                                     // 28
    CombatSearchLocation SearchLocation;                    // 30
    BSPathingLocation SearchPathingLocation;                // 60
};

CombatBehaviorSearchLocation::CombatBehaviorSearchLocation(unsigned int auiPriority) : CombatBehaviorSearchAction(auiPriority)
{
}
}   // namespace f4m_1411a3930

// @f4 0x1411a3ab0
// CombatBehaviorSearchWander::CombatBehaviorSearchWander   combatbehaviorsearch.h:104
namespace f4m_1411a3ac0 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount() {
        if (_InterlockedDecrement(&m_uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(const NiPointer& ptr) { return operator=(ptr.m_pObject); }

    NiPointer& operator=(T* pNew) {
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew) {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

// Array storage that lives in the owner while it fits (bit 31 of the capacity word set), else on the heap.
template <unsigned int SIZE>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000) ? static_cast<void*>(cLocal) : pHeap; }

    uint32_t uiCapacity;    // +0x00
    union {
        void* pHeap;
        char cLocal[SIZE];
    };                      // +0x08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->GetBuffer())[auiIndex]; }
};

class CombatBehaviorTreeNode;

// The behavior stack: object storage plus the (node, storage offset) entry of each running node.
class CombatBehaviorStack {
public:
    char* pBuffer;              // +0x00
    uint32_t uiUnknown08;
    uint32_t uiTop;             // +0x0c, end of the used storage
    BSTArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, BSTSmallArrayHeapAllocator<0x100> > Entries;    // +0x10
};

// A node's object on a behavior stack, by entry index.
template <class T>
class CombatBehaviorStackEntryPtr {
public:
    T* Get() const { return reinterpret_cast<T*>(pStack->pBuffer + pStack->Entries[uiIndex].second); }

    CombatBehaviorStack* pStack;    // +0x00
    uint32_t uiIndex;               // +0x08
};

class CombatController {
public:
    // CombatController::ClearStance
    void CombatController_ClearStance();
};

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68
};

class CombatBehaviorContextBase;

class CombatBehaviorThread : public CombatBehaviorStack {
public:
    void* pUnknown120;
    CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> CurrentContext;    // +0x128
    void* pUnknown138;
    void* pUnknown140;
    uint32_t uiResult;          // +0x148, 0 = not failed, 1 = failed (SetFailed)
    uint32_t uiUnknown14C;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158
    CombatBehaviorThread* pParent;            // +0x160
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPath : public NiRefObject {
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}
    static AITimeStamp Now() { return AITimeStamp(AITimer_fTimer); }
    float fTime;
};

class CombatBehaviorContextSearch {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    AITimeStamp SearchTimeStamp;      // +0x28
    unsigned int uiSearchPriority;    // +0x2c
};

template <class T>
class CombatBehaviorContextAction {
public:
    static T* GetContext()
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStackEntryPtr<CombatBehaviorContextBase> Context = pThread->CurrentContext;
        return reinterpret_cast<T*>(Context.Get());
    }
};

class CombatBehaviorSearchAction : public CombatBehaviorContextAction<CombatBehaviorContextSearch> {
public:
    CombatBehaviorSearchAction(unsigned int auiPriority)
    {
        CombatBehaviorContextSearch* pContext = GetContext();
        pContext->uiSearchPriority = auiPriority;
        pContext->SearchTimeStamp = AITimeStamp::Now();
    }
};

class CombatBehaviorSearchWander : public CombatBehaviorSearchAction {
public:
    CombatBehaviorSearchWander(unsigned int auiPriority);
    NiPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x1411a3ac0
CombatBehaviorSearchWander::CombatBehaviorSearchWander(unsigned int auiPriority) :
    CombatBehaviorSearchAction(auiPriority)
{
    spPath.m_pObject = 0;
}
}   // namespace f4m_1411a3ac0

// @f4 0x1411a3c00
// CombatPathingGoalPolicySearch::CombatPathingGoalPolicySearch
namespace f4m_1411a3c10 {
uint64_t BSTArray_ctor_3(uint64_t, uint64_t);
struct InterlockedWord4At70 {
    uint8_t precedingFields[112];
    volatile long value;
};
struct InterlockedWord4At80 {
    uint8_t precedingFields[128];
    volatile long value;
};

uint64_t CombatPathingGoalPolicySearch_ctor(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value101;
    const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value221;
    const uint64_t value281 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value281;
    const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
    if (!(value361 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At80*>(value361)->value);
    }
    BSTArray_ctor_3((arg1 + 0x18), (arg2 + 0x18));
    const uint32_t value651 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value651;
    const uint32_t value711 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value711;
    const uint32_t value771 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value771;
    const uint32_t value831 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value831;
    const uint32_t value891 = *reinterpret_cast<const uint32_t*>(arg2 + 0x40);
    *reinterpret_cast<uint32_t*>(arg1 + 0x40) = value891;
    const uint32_t value951 = *reinterpret_cast<const uint32_t*>(arg2 + 0x44);
    *reinterpret_cast<uint32_t*>(arg1 + 0x44) = value951;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    *reinterpret_cast<uint64_t*>(arg1 + 0x48) = value1011;
    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2 + 0x48);
    if (!(value1091 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At70*>(value1091)->value);
    }
    return arg1;
}
}   // namespace f4m_1411a3c10

// @f4 0x1411a3e20
// CombatSearchLockData::CombatSearchLockData   combatbehaviorsearch.cpp:344
namespace f4m_1411a3e30 {
uint64_t PathingLockData_ctor(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_142d753c8[];

uint64_t CombatSearchLockData_ctor(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2);
    outputValue1 = value1;
    PathingLockData_ctor(arg1, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d753c8);
    return arg1;
}
}   // namespace f4m_1411a3e30

// @f4 0x1411a5190
// CombatPathingGoalPolicySearch::~CombatPathingGoalPolicySearch
namespace f4m_1411a51a0 {
struct OwnedObject;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);
void BSPathingLOSMap_dtor(void* object);
void BSTArrayBase_dtor(void* array);
void BSTArrayHeapAllocator_dtor(void* array);

struct RefCounted80_1411a51a0
{
    virtual void unk00(int flags);
    uint64_t unk08;
    uint64_t unk10;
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
    long refCount;              
};

struct RefCounted70_1411a51a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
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
    long refCount;              
};

struct ArrayHolder_1411a51a0
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted80_1411a51a0* unk10;
    BSTArrayHeapAllocator allocator;   
    BSTArrayBase arrayBase;            
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    RefCounted70_1411a51a0* unk48;
};

void CombatPathingGoalPolicySearch_dtor(ArrayHolder_1411a51a0* holder)
{
    RefCounted70_1411a51a0* ref70 = holder->unk48;
    if (ref70 != 0)
    {
        if (_InterlockedDecrement(&ref70->refCount) == 0)
        {
            BSPathingLOSMap_dtor(ref70);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)ref70, 0);
        }
    }

    if (holder->allocator.data != 0)
    {
        holder->allocator.Deallocate();
        holder->arrayBase.size = 0;
    }

    BSTArrayBase_dtor(&holder->arrayBase);
    BSTArrayHeapAllocator_dtor(&holder->allocator);

    RefCounted80_1411a51a0* ref80 = holder->unk10;
    if (ref80 != 0)
    {
        if (_InterlockedDecrement(&ref80->refCount) == 0)
            ref80->unk00(1);
    }
}
}   // namespace f4m_1411a51a0

// @f4 0x1411a5240
// CombatPathingGoalPolicySearchWander::~CombatPathingGoalPolicySearchWander
namespace f4m_1411a5250 {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1411a5250 {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18[0x10];
    void* unk28;
};

struct RefCounted_1411a5250 {
    uint8_t unk00[0x70];
    volatile long refCount;
};

struct RefCounted2_1411a5250 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" void CombatPathingGoalPolicySearchWander_dtor(Cls_1411a5250* self)
{
    void* rdi = self->unk28;
    if (rdi != nullptr) {
        RefCounted_1411a5250* rc = reinterpret_cast<RefCounted_1411a5250*>(rdi);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            BSPathingLOSMap_dtor(rdi);
            if (DAT_1438cce00 != 2U) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, rdi, false);
        }
    }
    void* rcx = self->unk10;
    if (rcx != nullptr) {
        RefCounted2_1411a5250* rc2 = reinterpret_cast<RefCounted2_1411a5250*>(rcx);
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
}
}   // namespace f4m_1411a5250

// @f4 0x1411a53e0
// CombatPathingGoalPolicySearchWander::operator=
namespace f4m_1411a53f0 {
extern "C" void BSTSmartPointer_op_assign(void* dst, void* src);

struct Cls_1411a53f0 {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c[4];
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint8_t unk24[4];
    uint8_t unk28[0x58];
};

struct RefCounted_1411a53f0 {
    uint8_t unk00[0x80];
    volatile long refCount;
};

extern "C" Cls_1411a53f0* CombatPathingGoalPolicySearchWander_op_assign(Cls_1411a53f0* self, Cls_1411a53f0* other)
{
    self->unk00 = other->unk00;
    self->unk08 = other->unk08;
    void* rax = other->unk10;
    void* rcx = self->unk10;
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted_1411a53f0*>(rax)->refCount);
        }
        self->unk10 = rax;
        if (rcx != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted_1411a53f0*>(rcx)->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx);
                reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
            }
        }
    }
    self->unk18 = other->unk18;
    self->unk1c = other->unk1c;
    self->unk20 = other->unk20;
    BSTSmartPointer_op_assign(&self->unk28, &other->unk28);
    return self;
}
}   // namespace f4m_1411a53f0

// @f4 0x1411abdd0
// BSTDerivedCreator<CombatSearchLockData,BSPathingLockData>::Create   bstcreatefactory.h:110
namespace f4m_1411abde0 {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d753c8[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingLockData_ctor_2(Result1*);

Result1* BSTDerivedCreator_Create_2()
{
	if (DAT_1438cce00 != 2)
	{
	MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x48, 0, false));
	if (r1)
	{
	PathingLockData_ctor_2(r1);
	r1->pVtable = DAT_142d753c8;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1411abde0

// @f4 0x1411ae130
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::EnterContext   combatbehaviortreenode.inl:332
namespace f4m_1411ae140 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class Actor;

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float CombatState_GetUnreachableTargetDistance(Actor* target);

    uint8_t pad000[0x6D];
    bool fleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void CombatInventory_ForceEquipmentUpdate();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void CombatController_ForceUpdateCombatArea();

    uint8_t pad000[0x48];
    CombatState* state;
    CombatInventory* inventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorOwner {
    uint8_t pad000[0x68];
    CombatController* controller;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorOwner* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several contexts)
extern float AITimer_fTimer;
// The value of a game setting (1.5).  src: reasoned (.data, a setting's value at +8)
extern float DAT_143723b28;

// The context CombatBehaviorContextSearch behaviors run in.  src: RTTI
class CombatBehaviorContextSearch {
public:
    // Starts the search now, for the set time.  src: reasoned
    // Starts the timer now, for length seconds.  src: reasoned
    void StartTimer(float length)
    {
        startTime = AITimer_fTimer;
        duration = length;
    }

    void Enter() { StartTimer(DAT_143723b28); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}

    uint8_t pad000[0x20];
    float startTime;
    float duration;
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextSearch>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextSearch* context = object.Get<CombatBehaviorContextSearch>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend(0);
        }
    }
}
}   // namespace f4m_1411ae140

// @f4 0x1411ae400
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::Exit   combatbehaviortreenode.inl:25
namespace f4m_1411ae410 {
class CombatController;
struct CombatBehaviorContext {
    unsigned char behaviorData[0x68];
    CombatController* controller;
};

struct CombatBehaviorThread {
    unsigned char* stack;
    unsigned int capacity;
    unsigned int size;
    unsigned char executionState[0x110];
    unsigned int currentFrame;
    unsigned char frameState[0x34];
    CombatBehaviorContext* context;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern void CombatController_ClearStance(CombatController*);

class CombatBehaviorTreeNode {
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;

public:
    virtual void Exit(CombatBehaviorThread* apThread) const = 0;
};

class CombatCoverLocation;
struct CombatBehaviorSearchTakeCover {
    CombatCoverLocation* cover;
    unsigned char state[0x28];
};
extern void CombatPath_Fail(CombatCoverLocation*);
extern void CombatBehaviorSearchTakeCover_dtor(CombatBehaviorSearchTakeCover*);

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411ae410
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSearchTakeCover>::Exit(
    CombatBehaviorThread* apThread) const
{
    CombatBehaviorSearchTakeCover* current = reinterpret_cast<CombatBehaviorSearchTakeCover*>(apThread->stack + apThread->currentFrame);
    if (current->cover)
        CombatPath_Fail(current->cover);
    CombatController_ClearStance(CombatBehaviorController_pCurrentThread->context->controller);
    CombatBehaviorSearchTakeCover* frame = reinterpret_cast<CombatBehaviorSearchTakeCover*>(
        apThread->stack + (apThread->size - static_cast<unsigned int>(sizeof(CombatBehaviorSearchTakeCover))));
    CombatBehaviorSearchTakeCover_dtor(frame);
    apThread->size -= sizeof(CombatBehaviorSearchTakeCover);
}
}   // namespace f4m_1411ae410

// @f4 0x1411ae5a0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1411ae5b0 {
struct Handler_1411ae5b0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411ae5b0 {
    char unk00[0x170];
    Handler_1411ae5b0* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch(ComponentState_1411ae5b0* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    CombatCoverSearch_FinishedSearch(state->result);
}
}   // namespace f4m_1411ae5b0

// @f4 0x1411ae5e0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::FinishSearch   combatpathbuilder.inl:378
namespace f4m_1411ae5f0 {
struct Handler_1411ae5f0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual bool check(void* state);
};

struct ComponentState_1411ae5f0 {
    char unk00[0x170];
    Handler_1411ae5f0* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch_2(ComponentState_1411ae5f0* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    CombatCoverSearch_FinishedSearch(state->result);
}
}   // namespace f4m_1411ae5f0

// @f4 0x1411afa90
// CombatSearchLockData::GetClassType   combatbehaviorsearch.cpp:349
namespace f4m_1411afaa0 {
extern unsigned int DAT_145ada054;
extern unsigned int DAT_145ada050;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatSearchLockData", cached in a function-local static)
unsigned int GetTypeCRC_CombatSearchLockData()
{
    if (!(DAT_145ada054 & 1))
    {
        DAT_145ada054 |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatSearchLockData", 0, 0);
        DAT_145ada050 = crc;
    }
    return DAT_145ada050;
}
}   // namespace f4m_1411afaa0

// @f4 0x1411affb0
// BSNavmesh::GetNeighborCount   bsnavmesh.inl:75
namespace f4m_1411affc0 {
struct Entry_1411affc0
{
    char pad00[6];
    uint16_t slots[3];      // 0x06
    char pad0c[12];
};

struct Table_1411affc0
{
    char pad00[0x28];
    Entry_1411affc0* entries;   // 0x28

    uint32_t BSNavmesh_GetNeighborCount(uint16_t index);
};

uint32_t Table_1411affc0::BSNavmesh_GetNeighborCount(uint16_t index)
{
    uint8_t count = 0;
    const uint16_t* p = entries[index].slots;
    for (uint64_t n = 3; n != 0; --n, ++p)
        if (*p != 0xffff) ++count;
    return count;
}
}   // namespace f4m_1411affc0

// @f4 0x1411b3920
// CombatSearchLockData::GetType   combatbehaviorsearch.cpp:348
namespace f4m_1411b3930 {
extern unsigned int DAT_145ada054;
extern unsigned int DAT_145ada050;
void BSCRC32_GenerateCRC(unsigned int* crc, const char* text, int mode, unsigned int seed);

// A CombatSearchLockData type object's CRC getter (it does not use the object).
struct CombatSearchLockData_1411b3930 {
    unsigned int GetTypeCRC() const;
};

// src: string (CRC32 of "CombatSearchLockData", cached in a function-local static; another copy hashes the same string, so the address is appended)
unsigned int CombatSearchLockData_1411b3930::GetTypeCRC() const
{
    if (!(DAT_145ada054 & 1))
    {
        DAT_145ada054 |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC(&crc, "CombatSearchLockData", 0, 0);
        DAT_145ada050 = crc;
    }
    return DAT_145ada050;
}
}   // namespace f4m_1411b3930

// @f4 0x1411b5d40
// CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextSearch,CombatBehaviorContextBase> >::LoadGame   combatblackboard.inl:644
namespace f4m_1411b5d50 {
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
}   // namespace f4m_1411b5d50

// @f4 0x1411b7720
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411b7730 {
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

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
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

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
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

// src: PC_PDB_2019 0x1411b7730
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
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
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace f4m_1411b7730

// @f4 0x1411b79f0
// CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411b7a00 {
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

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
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

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicyInvestigateLocation {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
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

// src: PC_PDB_2019 0x1411b7a00
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyInvestigateLocation, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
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
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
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

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace f4m_1411b7a00

// @f4 0x1411b7cc0
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411b7cd0 {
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

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x3c];
    NiPoint3 GoalLocation;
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

// src: PC_PDB_2019 0x1411b7cd0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
                NiPoint3 goalLocation = this->GoalLocation;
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
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411b7cd0

// @f4 0x1411b7f70
// CombatNavmeshSearchT<CombatPathingGoalPolicySearch,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411b7f80 {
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

extern int32_t BSTArray_ForEach_2(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_2(Shapes, fn) == 1;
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
            if (BSTArray_ForEach_2(spSearchArea->Shapes, fn) != 1) {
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

class CombatPathingGoalPolicySearch {
public:
    uint8_t unk00[0x3c];
    NiPoint3 GoalLocation;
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

// src: PC_PDB_2019 0x1411b7f80
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearch, CombatPathingSearchPolicyStandard >::Search()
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
                NiPoint3 goalLocation = this->GoalLocation;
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
        eState = state;
    }

    if (eState != STATE_SEARCHING && !spRequest->CheckSearchCompleted(this)) {
        eState = STATE_FAILED;
    }
    return eState;
}
}   // namespace f4m_1411b7f80

// @f4 0x1411b8220
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search   combatpathbuilder.inl:305
namespace f4m_1411b8230 {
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

class CombatPathingGoalPolicySearchWander {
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

// src: PC_PDB_2019 0x1411b8230
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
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
}   // namespace f4m_1411b8230

// @f4 0x1411b8390
// CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander,CombatPathingSearchPolicyStandard>::Search   combatpathbuilder.inl:305
namespace f4m_1411b83a0 {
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

class CombatPathingGoalPolicySearchWander {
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

// src: PC_PDB_2019 0x1411b83a0
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicySearchWander, CombatPathingSearchPolicyStandard >::Search()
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
}   // namespace f4m_1411b83a0

// @f4 0x1411b8c10
// CombatPathingGoalPolicyInvestigateLocation::SetData   combatbehaviorsearch.cpp:655
namespace f4m_1411b8c20 {
struct FUN_1411b8c20_Ref {
    void* vtable;
    long refCount;
};

struct FUN_1411b8c20_Obj {
    uint64_t unk00;
    FUN_1411b8c20_Ref* ref;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    float unk38;
};

extern "C" void CombatPathingGoalPolicyInvestigateLocation_SetData(FUN_1411b8c20_Obj* self, FUN_1411b8c20_Ref* ref, float value)
{
    FUN_1411b8c20_Ref* old = self->ref;
    if (old != ref) {
        if (ref != nullptr) {
            _InterlockedIncrement(&ref->refCount);
        }
        self->ref = ref;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(FUN_1411b8c20_Ref*)>(vtbl[1])(old);
            }
        }
    }
    self->unk38 = value;
}
}   // namespace f4m_1411b8c20

// @f4 0x1411b8db0
// CombatPathingGoalPolicyInvestigateLocation::Setup   combatbehaviorsearch.cpp:657
namespace f4m_1411b8dc0 {
uint64_t CombatCoverSearch_SetRequest(uint64_t, uint64_t);
uint64_t CombatPathingGoalPolicyLocation_SetupGoal(uint64_t, uint64_t);

void CombatPathingGoalPolicyInvestigateLocation_Setup(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x170);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    CombatCoverSearch_SetRequest(value3, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value5 + 0x170);
    CombatPathingGoalPolicyLocation_SetupGoal(arg1 + 0x10, value7);
    return;
}
}   // namespace f4m_1411b8dc0

// @f4 0x142abf590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142abf5a0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142abf5a0

// @f4 0x142abf8d0
// `dynamic initializer for 'registerCombatSearchLockData''   combatbehaviorsearch.cpp:353
namespace f4m_142abf8e0 {
namespace BSCRC32 {
void GenerateCRC(uint32_t& outCrc, uint32_t value, uint32_t seed);
}

struct NoOpPreviousValueFunctor {
    uint8_t dummy;
};

struct BSTScatterTable {
    uint8_t pad[0x618];
    void* entries;
};

struct BSTFactoryManager {
    uint64_t pad;
    BSTScatterTable table;
};

extern "C" {
extern uint32_t DAT_145ada054;
extern uint32_t DAT_145ada050;
extern void* registerCombatSearchLockData_f;
extern const void* DAT_142d75448;
extern const void* DAT_142d75468;
void destroy_registerCombatSearchLockData();
int atexit(void (*func)(void));
uint32_t BSCRC32_GenerateCRC(uint32_t& outCrc, const char* str, int caseMode, uint32_t seed);
BSTFactoryManager& BSTSingletonImplicit_QInstance_4();
bool BSTScatterTableKernel_SetAt_4(BSTScatterTable* table, void* entries, uint32_t hash, const uint32_t& key, void* const& value, NoOpPreviousValueFunctor& functor);
void BSTScatterTableBase_Rehash_4(BSTScatterTable* table);
}

static inline uint32_t HashUInt32(uint32_t val) {
    uint32_t crc;
    BSCRC32::GenerateCRC(crc, val, 0);
    return crc;
}

static inline void InsertEntry(BSTScatterTable* table, const uint32_t& key, void* const& value) {
    uint32_t hash = HashUInt32(key);
    NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_4(table, table->entries, hash, key, value, functor)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}

// Dynamic initializer for AutoRegisterCreator<CombatSearchLockData>.
// src: PC_PDB_2019 0x142abf8e0
int InitCombatSearchLockDataCreator_142abf8e0() {
    {
        uint32_t key;
        if ((DAT_145ada054 & 1) == 0) {
            DAT_145ada054 |= 1;
            uint32_t crc = 0;
            BSCRC32_GenerateCRC(crc, "CombatSearchLockData", 0, 0);
            DAT_145ada050 = crc;
            key = crc;
        } else {
            key = DAT_145ada050;
        }
        registerCombatSearchLockData_f = const_cast<void*>(static_cast<const void*>(&DAT_142d75448));
        void* creator = &registerCombatSearchLockData_f;
        BSTFactoryManager& mgr = BSTSingletonImplicit_QInstance_4();
        InsertEntry(&mgr.table, key, creator);
        registerCombatSearchLockData_f = const_cast<void*>(static_cast<const void*>(&DAT_142d75468));
    }
    return atexit(destroy_registerCombatSearchLockData);
}
}   // namespace f4m_142abf8e0

// @f4 0x142bed1c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bed1d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bed1d0

// @f4 0x142bed300
// `dynamic atexit destructor for 'registerCombatSearchLockData''
namespace f4m_142bed310 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142cffdc0;
extern void* registerCombatSearchLockData_f;

void destroy_registerCombatSearchLockData()
{
    registerCombatSearchLockData_f = &DAT_142cffdc0;
}
}   // namespace f4m_142bed310
