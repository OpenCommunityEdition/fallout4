#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <type_traits>
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSSimpleList.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include <float.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"

// @f4 0x140e27f50
// AIProcessUtils::UnLockDoorsatLocation   aiprocess.cpp:119
namespace f4m_140e27f60 {
// Unlocks a door reference for an AI actor and, when the door has a teleport
// partner, makes the connected cells public as well.
// Real name: AIProcessUtils::UnLockDoorsatLocation  // src: PDB 1.10.155

struct BSExtraData;
struct TESObjectREFR;
struct Actor;

// src: PDB 1.10.155
struct ActorVTable
{
    unsigned char pad0[0x600];
    bool (*IsDead)(Actor* apActor, bool abKill);
};

struct Actor
{
    ActorVTable* vtable;
};

struct IKeywordFormBase;

// src: PDB 1.10.155
struct IKeywordFormBaseVTable
{
    unsigned char pad0[8];
    bool (*HasKeyword)(IKeywordFormBase* apBase, unsigned __int64 aKeyword, void* apUnk);
};

struct IKeywordFormBase
{
    IKeywordFormBaseVTable* vtable;
};

// src: PDB 1.10.155
struct ObjectReferenceData
{
    unsigned char pad0[0x1a];
    unsigned char cFormType;
};

// src: PDB 1.10.155
struct TESObjectREFR
{
    unsigned char pad0[0x50];
    IKeywordFormBase keywordFormBase;
    unsigned char pad1[0x88];
    ObjectReferenceData* data;
};

extern "C"
{
    extern unsigned __int64 DAT_1458e3bb8;

    BSExtraData* TESObjectREFR_GetTeleport(TESObjectREFR* apSelf);
    bool TESObjectREFR_IsAnOwner(TESObjectREFR* apRef, Actor* apActor, bool aIsTeleport, bool aBool);
    void* TESObjectREFR_GetLock(TESObjectREFR* apRef);
    void TESObjectREFR_UnLock(TESObjectREFR* apRef);
    void DoorTeleportData_SetConnectedCellsPublic(BSExtraData* apTeleport, TESObjectREFR* apRef, bool aBool);
}

bool AIProcessUtils_UnLockDoorsatLocation(TESObjectREFR* apRef, Actor* aiFilterData)
{
    if (aiFilterData != nullptr
        && !aiFilterData->vtable->IsDead(aiFilterData, false)
        && apRef != nullptr
        && apRef->data->cFormType == 32)
    {
        BSExtraData* teleport = TESObjectREFR_GetTeleport(apRef);
        if (TESObjectREFR_IsAnOwner(apRef, aiFilterData, teleport != nullptr, true))
        {
            void* lock = TESObjectREFR_GetLock(apRef);
            unsigned __int64 noPackageKeyword = DAT_1458e3bb8;
            if (lock != nullptr
                && (noPackageKeyword == 0
                    || !apRef->keywordFormBase.vtable->HasKeyword(
                           &apRef->keywordFormBase, noPackageKeyword, nullptr)))
            {
                TESObjectREFR_UnLock(apRef);
                if (teleport != nullptr)
                    DoorTeleportData_SetConnectedCellsPublic(teleport, apRef, true);
            }
        }
    }
    return false;
}
}   // namespace f4m_140e27f60

// @f4 0x140e28020
// AIProcessUtils::LockDoorsatLocation   aiprocess.cpp:151
namespace f4m_140e28030 {
extern "C" {
void* TESObjectREFR_GetTeleport(void* a);
bool TESObjectREFR_IsAnOwner(void* a, void* b, bool c, bool d);
void* TESObjectREFR_GetLock(void* a);
void TESObjectREFR_Lock(void* a);
void DoorTeleportData_SetConnectedCellsPublic(void* a, void* b, int c);
extern void* DAT_1458e3bb8;
}

struct A2 { void** vtbl; };

struct SubE0 { char pad[0x1a]; uint8_t flags; };

struct Sub50 { void** vtbl; };

struct A1 {
    char pad0[0x50];
    Sub50 sub50;
    char pad1[0xe0 - 0x50 - sizeof(Sub50)];
    SubE0* subE0;
};

typedef bool (*VFn0)(A2*, int);
typedef bool (*VFn1)(Sub50*, void*, int);

// Validates the object's current state before registering a deferred callback.  src: reasoned name
bool AIProcessUtils_LockDoorsatLocation(A1* a1, A2* a2)
{
    if (!a2)
        return false;
    if (((VFn0)a2->vtbl[0x600 / sizeof(void*)])(a2, 0))
        return false;
    if (!a1)
        return false;
    if (a1->subE0->flags != 0x20)
        return false;

    bool flag = false;
    void* p = TESObjectREFR_GetTeleport(a1);
    if (p)
        flag = true;
    if (!TESObjectREFR_IsAnOwner(a1, a2, flag, true))
        return false;

    void* q = TESObjectREFR_GetLock(a1);
    void* d = DAT_1458e3bb8;
    if (!q)
        return false;

    if (d) {
        if (((VFn1)a1->sub50.vtbl[1])(&a1->sub50, d, 0))
            return false;
    }

    TESObjectREFR_Lock(a1);
    void* r = TESObjectREFR_GetTeleport(a1);
    if (r)
        DoorTeleportData_SetConnectedCellsPublic(r, a1, 0);
    return false;
}
}   // namespace f4m_140e28030

// @f4 0x140e28f00
// AIProcess::GetCurrentPackageLocation   aiprocess.cpp:578
namespace f4m_140e28f10 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vector3_140e28f10
{
    float x;
    float y;
    float z;
};

struct Owner_140e28f10
{
    uint8_t unk00[0x20];
    void* target;
};

Vector3_140e28f10* TESPackage_GetLocationCoord(void* target, Vector3_140e28f10* out);

Vector3_140e28f10* AIProcess_GetCurrentPackageLocation(Owner_140e28f10* owner, Vector3_140e28f10* out)
{
    Vector3_140e28f10* source;
    Vector3_140e28f10 fallback;

    if (owner->target != 0)
    {
        source = TESPackage_GetLocationCoord(owner->target, &fallback);
    }
    else
    {
        fallback.x = NiPoint3_ZERO;
        fallback.y = DAT_145c08da4;
        fallback.z = DAT_145c08da8;
        source = &fallback;
    }

    out->x = source->x;
    out->y = source->y;
    out->z = source->z;
    return out;
}
}   // namespace f4m_140e28f10

// @f4 0x140e28f70
// AIProcess::CheckforNewPackage   aiprocess.cpp:2712
namespace f4m_140e28f80 {
class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class ActorValue {
public:
    const ActorValueInfo& GetWaitingForPlayer() const { return *waitingForPlayer; }

private:
    char beforeWaitingForPlayer[0x278];
    ActorValueInfo* waitingForPlayer;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class Actor {
public:
    bool CannotEvaluatePackages() const { return (actorFlags >> 4) & 1; }
    float GetWaitingForPlayerValue() const
    {
        return actorValueOwner.GetActorValue(BSTSingletonImplicit<ActorValue>::QInstance().GetWaitingForPlayer());
    }

private:
    char beforeActorValueOwner[0x58];
    ActorValueOwner actorValueOwner;
    char beforeActorFlags[0x440 - 0x60];
    unsigned int actorFlags;
};

class Calendar;
extern "C" Calendar* DAT_1458d0ac0;
extern "C" float Calendar_GetHour(const Calendar* calendar); // src: reasoned Calendar game hour getter
extern "C" Actor* TESObjectREFR_pPlayerRefr;

struct MiddleLowProcessData {
    int lastPackageEvaluationHour;
};
class MiddleHighProcessData;
class HighProcessData;
class TESPackage;

class AIProcess {
public:
    bool CheckforNewPackage(Actor* actor, bool force);

private:
    bool CheckforNewPackage_High(Actor* actor, bool force);
    bool CheckforNewPackage_MiddleHigh(Actor* actor, bool force);
    bool CheckforNewPackage_Priv(Actor* actor, bool force);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    char beforeCurrentPackage[sizeof(void*)];
    TESPackage* currentPackage;
};

// src: PC_PDB_2019 0x140e28f80
bool AIProcess::CheckforNewPackage(Actor* actor, bool force)
{
    bool changed = false;
    if (actor && !actor->CannotEvaluatePackages() && actor != TESObjectREFR_pPlayerRefr) {
        if (pHigh) {
            if (!(actor->GetWaitingForPlayerValue() >= 1.0f))
                changed = CheckforNewPackage_High(actor, force);
        } else if (!(actor->GetWaitingForPlayerValue() >= 1.0f)) {
            if (pMiddleHigh) {
                changed = CheckforNewPackage_MiddleHigh(actor, force);
            } else {
                bool needsEvaluation = true;
                if (pMiddleLow) {
                    const float hour = Calendar_GetHour(DAT_1458d0ac0);
                    needsEvaluation = force || !currentPackage || pMiddleLow->lastPackageEvaluationHour != static_cast<int>(hour);
                }
                changed = needsEvaluation && CheckforNewPackage_Priv(actor, force);
            }
        }
    }
    return changed;
}
}   // namespace f4m_140e28f80

// @f4 0x140e29150
// AIProcess::IsWandering   aiprocess.cpp:592
namespace f4m_140e29160 {
struct Object;
struct Type1_20;
struct Glob_143797790;
struct Elem3_0;

struct Object
{
	char pad00[0x20];
	Type1_20* p20;
	char pad28[0xc];
	unsigned int u34;
};

struct Type1_20
{
	char pad00[0xc0];
	int uc0;
};

struct Glob_143797790
{
	Elem3_0* a0[1];
};

struct Elem3_0
{
	unsigned int a0[1];
};

extern Glob_143797790 Procedure_Action;
unsigned __int64 AIProcess_GetRunOncePackage();
unsigned int AIProcess_GetRunOnceProcedureIndex(Object*);

unsigned char AIProcess_IsWandering(Object* apThis)
{
	Type1_20* v0 = (Type1_20*)apThis->p20;
	Elem3_0* v4;
	v4 = (Elem3_0*)v0;
	if (v0)
	{
	int v1 = v0->uc0;
	unsigned __int64 r0 = AIProcess_GetRunOncePackage();
	unsigned int v2;
	if (r0)
	{
	unsigned int r1 = AIProcess_GetRunOnceProcedureIndex(apThis);
	v2 = (unsigned int)r1;
	}
	else
	{
	v2 = apThis->u34;
	}
	Elem3_0* v3 = (Elem3_0*)Procedure_Action.a0[v1];
	if (v3->a0[(int)v2] == 1)
	{
	return 1;
	}
	v4 = (Elem3_0*)v3;
	}
	return 0;
}
}   // namespace f4m_140e29160

// @f4 0x140e296e0
// AIProcess::GetCurrentDestinationCoordinate   aiprocess.cpp:924
namespace f4m_140e296f0 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }

    volatile long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = 0) throw() {
        m_pObject = pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    NiPointer(const NiPointer& ptr) throw() {
        m_pObject = ptr.m_pObject;
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() throw() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int N, int M>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

class HandleManager;

template <class T, class H>
class BSPointerHandle;

template <class T, class M>
class BSPointerHandleManagerInterface {
public:
    // The lookup only fills the smart pointer it is handed; it does not keep that pointer's address.
    static __declspec(noalias) bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& out) throw();
};

template <class T, class H>
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) { handle.uiHandle = other.handle.uiHandle; }

    H handle;
};

template <class T, class M>
class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle) throw() {
        BSPointerHandleManagerInterface<T, M>::GetSmartPointer(handle, *this);
    }
};

class TESObjectREFR;
class TESPackage;
class Actor;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class ExtraDataList {
public:
    TESPackage* GetPackageExtra() const throw();
    int GetPackageExtraIndex() throw();
    ObjectRefHandle GetPackageExtraTarget() throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    void* unk30[20];
    NiPoint3 kLocation;
    uint32_t unkDC;
    void* unkE0[4];
    ExtraDataList* pExtraList;

    const NiPoint3& GetPackageStartLocationCoord() throw();
    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }
};

class Actor : public TESObjectREFR {
public:
    TESPackage* GetCurrentPackage() const throw();
};

class AIProcess;

class PackageTarget {
    friend class AIProcess;
    ObjectRefHandle GetTargReference() const throw();
};

class TESPackage {
public:
    void* unk00[4];
    uint32_t unk20;
    uint8_t cPackType;
    uint8_t unk25[5];
    uint8_t cFlags2A;
    void* unk30;
    void* pLocation;
    PackageTarget* pTarget;
    void* unk48[15];
    int eProcedureType;

    bool IsInterruptPackage() throw();
    const NiPoint3 GetLocationCoord(Actor* apActor) throw();
};

extern const NiPoint3 NiPoint3_ZERO;
extern int* Procedure_Action[];

class AIProcess {
public:
    void* pMiddleLow;
    void* pMiddleHigh;
    void* pHigh;
    void* unk18;
    TESPackage* pPackage;
    uint32_t unk28[3];
    int iProcedureIndex;
    void* unk38[16];
    uint32_t hFollowTarget;
    ObjectRefHandle hTarget;
    ObjectRefHandle hGenericLocation;

    ObjectRefHandle GetGenericLocation() const { return hGenericLocation; }
    int GetRunOnceProcedureIndex() const throw();
    NiPoint3 GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt);
};

TESPackage* AIProcess_GetRunOncePackage(AIProcess* apProcess) throw();

static_assert(offsetof(TESObjectREFR, kLocation) == 0xd0, "");
static_assert(offsetof(TESObjectREFR, pExtraList) == 0x100, "");
static_assert(offsetof(TESPackage, cPackType) == 0x24, "");
static_assert(offsetof(TESPackage, cFlags2A) == 0x2a, "");
static_assert(offsetof(TESPackage, pLocation) == 0x38, "");
static_assert(offsetof(TESPackage, eProcedureType) == 0xc0, "");
static_assert(offsetof(AIProcess, iProcedureIndex) == 0x34, "");
static_assert(offsetof(AIProcess, hTarget) == 0xbc, "");

// src: PC_PDB_2019 0x140e296f0
NiPoint3 AIProcess::GetCurrentDestinationCoordinate(Actor* apActor, bool abInterrupt)
{
    NiPoint3 result = NiPoint3_ZERO;
    TESPackage* pPkg = pPackage;

    NiPointer<TESObjectREFR> sptargref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptargref);
    NiPointer<TESObjectREFR> sptarget(sptargref);

    BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> spgenicloc(GetGenericLocation());

    int procIdx;
    if (AIProcess_GetRunOncePackage(this)) {
        procIdx = GetRunOnceProcedureIndex();
    } else {
        procIdx = iProcedureIndex;
    }

    if (!abInterrupt && pPkg && pPkg->IsInterruptPackage()) {
        pPkg = apActor->pExtraList->GetPackageExtra();
        procIdx = apActor->pExtraList->GetPackageExtraIndex();
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            apActor->pExtraList->GetPackageExtraTarget(), sptarget);
    }

    if (!pPkg) {
        return NiPoint3(result.x, result.y, result.z);
    }
    if (pPkg->eProcedureType == -1) {
        return NiPoint3(result.x, result.y, result.z);
    }
    switch (Procedure_Action[pPkg->eProcedureType][procIdx]) {
    case 26:
        result = apActor->kLocation;
        if (sptarget && sptarget->AsActor()) {
            NiPointer<Actor> spActor(static_cast<Actor*>(sptarget.m_pObject));
            TESPackage* pTargPkg = spActor->GetCurrentPackage();
            if (pTargPkg) {
                result = pTargPkg->GetLocationCoord(spActor);
            }
        }
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 12:
    case 13:
    case 14:
    case 27:
    case 29:
    case 41:
    case 43:
    case 49:
        if (pPkg->pLocation) {
            result = pPkg->GetLocationCoord(apActor);
        } else {
            result = apActor->kLocation;
        }
        break;
    case 46:
        if ((((uint8_t)~(uint8_t)(pPkg->cFlags2A >> 2)) & 1) && pPkg->pLocation) {
            result = pPkg->GetLocationCoord(apActor);
        } else if (pPkg->pTarget) {
            BSPointerHandleSmartPointer<TESObjectREFR, HandleManager> ptarg(pPkg->pTarget->GetTargReference());
            if (ptarg) {
                result = ptarg->kLocation;
            } else {
                result = apActor->kLocation;
            }
        }
        break;
    case 55:
        if (!abInterrupt && pPkg->cPackType == 6) {
            if (pPkg->pLocation) {
                result = pPkg->GetLocationCoord(apActor);
            } else {
                result = apActor->GetPackageStartLocationCoord();
            }
        } else if (sptarget) {
            result.z = sptarget->kLocation.z;
            result.y = sptarget->kLocation.y;
            result.x = sptarget->kLocation.x;
        } else {
            result.z = apActor->kLocation.z;
            result.y = apActor->kLocation.y;
            result.x = apActor->kLocation.x;
        }
        break;
    default:
        break;
    }

    return NiPoint3(result.x, result.y, result.z);
}
}   // namespace f4m_140e296f0

// @f4 0x140e29e50
// AIProcess::GetCurrentDestinationRadius   aiprocess.cpp:1182
namespace f4m_140e29e60 {
// addr: 0x140e29e60
// src: public symbol name, PC_PDB_2019 0x140e29e60 (AIProcess::GetCurrentDestinationRadius)

class Actor;

class TESPackage_140e29e60
{
public:
    float TESPackage_GetPackageRadiusActorToLocation(Actor* apActor, bool abFlag);
    float TESPackage_GetPackageRadiusActorToRefTarget(Actor* apActor, bool abFlag);

    char pad00[0x38];
    void* pLocation;
    void* pTarget;
    char pad48[0x78];
    int iType;
};

extern const float DAT_142c4cfe4;

class AIProcess_140e29e60
{
public:
    float AIProcess_GetCurrentDestinationRadius(Actor* apActor);
    void* AIProcess_GetRunOncePackage();
    int AIProcess_GetRunOnceProcedureIndex() const;

    char pad00[0x20];
    TESPackage_140e29e60* pCurrentPackage;
    char pad28[0xc];
    int iProcedureIndex;
};

extern int* Procedure_Action[];

float AIProcess_140e29e60::AIProcess_GetCurrentDestinationRadius(Actor* apActor)
{
    float fRadius = DAT_142c4cfe4;
    TESPackage_140e29e60* pPackage = pCurrentPackage;
    if (pPackage)
    {
        int iType = pPackage->iType;
        int iIndex;
        if (AIProcess_GetRunOncePackage())
            iIndex = AIProcess_GetRunOnceProcedureIndex();
        else
            iIndex = iProcedureIndex;
        switch (Procedure_Action[iType][iIndex])
        {
        case 0:
        case 49:
            if (pCurrentPackage->pLocation)
                fRadius = pCurrentPackage->TESPackage_GetPackageRadiusActorToLocation(apActor, false);
            break;
        case 1:
        case 2:
        case 3:
        case 6:
        case 7:
        case 8:
        case 12:
        case 13:
        case 14:
        case 29:
            if (pCurrentPackage->pTarget)
                fRadius = pCurrentPackage->TESPackage_GetPackageRadiusActorToRefTarget(apActor, false);
            break;
        default:
            break;
        }
    }
    return fRadius;
}
}   // namespace f4m_140e29e60

// @f4 0x140e2a220
// AIProcess::GetTarget   aiprocess.cpp:1325
namespace f4m_140e2a230 {
// AIProcess_GetTarget: returns the 32-bit handle at +0xBC by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2a230 {
    Handle_140e2a230(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2a230 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t unkB8;  // B8
    uint32_t handle;  // BC

    Handle_140e2a230 AIProcess_GetTarget();
};

Handle_140e2a230 Object_140e2a230::AIProcess_GetTarget()
{
    return Handle_140e2a230(handle);
}
}   // namespace f4m_140e2a230

// @f4 0x140e2a260
// AIProcess::GetFollowTarget   aiprocess.cpp:1335
namespace f4m_140e2a270 {
// AIProcess_GetFollowTarget: returns the 32-bit handle at +0xB8 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2a270 {
    Handle_140e2a270(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2a270 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint32_t handle;  // B8

    Handle_140e2a270 AIProcess_GetFollowTarget();
};

Handle_140e2a270 Object_140e2a270::AIProcess_GetFollowTarget()
{
    return Handle_140e2a270(handle);
}
}   // namespace f4m_140e2a270

// @f4 0x140e2a380
// AIProcess::GetBoneScaleMap   aiprocess.cpp:4645
namespace f4m_140e2a390 {
// src: PC_PDB_2019 0x140e2a390

class BSFixedString;
class NiAVObject;
struct BSTDefaultScatterTable;

class NiPoint3 {
public:
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x;
    float y;
    float z;
};

extern NiPoint3 NiPoint3_ZERO;

template <class K, class V, class T>
class BSTHashMap {
public:
    uint8_t unk00[0x0c];
    uint32_t uiSize;
    uint32_t uiFree;

    uint32_t size() const { return uiSize - uiFree; }
};

typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap140e2a390;

class ExtraDataList {
public:
    BoneScaleMap140e2a390* GetBoneScaleMap() const;
    void SetBoneScaleMap(BoneScaleMap140e2a390* apMap);
};

class TESNPC {
public:
    void FillBoneScaleMap(NiAVObject* apRoot, BoneScaleMap140e2a390*& arpMap, const NiPoint3* apWeight) const;
};

class TESObjectREFR {
public:
    virtual NiAVObject* Get3D() const;

    uint8_t unk008[0x100 - 0x008];
    ExtraDataList* pExtraList;
};

class Actor : public TESObjectREFR {
public:
    TESNPC* GetNPC() const;
    void GetWeight(NiPoint3& arWeight) const;
};

class AIProcess {
public:
    BoneScaleMap140e2a390* GetBoneScaleMap(Actor& arActor, bool abRecreate, NiAVObject* apAlternate3D) const;
};

// The actor's bone scale map; when asked, rebuilds it from the NPC's weight and stores the new map (or none).
BoneScaleMap140e2a390* AIProcess::GetBoneScaleMap(Actor& arActor, bool abRecreate, NiAVObject* apAlternate3D) const
{
    BoneScaleMap140e2a390* pMap = 0;
    BoneScaleMap140e2a390* pOld = arActor.pExtraList->GetBoneScaleMap();
    pMap = pOld;
    if (!abRecreate)
        return pOld;
    {
        TESNPC* pNPC = arActor.GetNPC();
        if (pNPC) {
            NiPoint3 kWeight(NiPoint3_ZERO.x, NiPoint3_ZERO.y, NiPoint3_ZERO.z);
            arActor.GetWeight(kWeight);
            if (!apAlternate3D)
                apAlternate3D = arActor.TESObjectREFR::Get3D();
            pNPC->FillBoneScaleMap(apAlternate3D, pMap, &kWeight);
            BoneScaleMap140e2a390* pNew = pMap;
            if (pOld != pNew) {
                if (!pNew || pNew->size() == 0)
                    pNew = 0;
                arActor.pExtraList->SetBoneScaleMap(pNew);
            } else {
                return pNew;
            }
        }
    }
    return pMap;
}
}   // namespace f4m_140e2a390

// @f4 0x140e2a510
// AIProcess::SetCombatDelayTimer   aiprocess.cpp:1483
namespace f4m_140e2a520 {
struct Object;

struct Object
{
	char pad00[0xb0];
	float fb0;
	float fb4;
};

extern float AITimer_fTimer;

void AIProcess_SetCombatDelayTimer(Object* apThis, float afArg1)
{
	float v0 = AITimer_fTimer;
	apThis->fb4 = afArg1;
	apThis->fb0 = v0;
}
}   // namespace f4m_140e2a520

// @f4 0x140e2a6d0
// AIProcess::GetPackageThatIsRunning   aiprocess.cpp:1554
namespace f4m_140e2a6e0 {
extern "C" {
    void* AIProcess_GetRunOncePackage(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    void* unk_field_3;
};

void* AIProcess_GetPackageThatIsRunning(TargetObject* self) {
    void* result = AIProcess_GetRunOncePackage(self);
    if (result == nullptr) {
        result = *(void**)((uint8_t*)self + 0x20);
    }
    return result;
}
}   // namespace f4m_140e2a6e0

// @f4 0x140e2a7f0
// AIProcess::AddToProcedureIndexRunning   aiprocess.cpp:1615
namespace f4m_140e2a800 {
class AIProcess;
class Actor;
enum PACKAGE_PROCEDURE_TYPE {};
class Procedure;
enum SCENE_ACTION_TYPE {};
class TESObjectREFR;
class TESPackage;
class AIProcess {
public:
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor * apActor, int ainumb);
    TESPackage * GetCommandPackage() const;
    void PackageDone(Actor *, TESPackage *);
private:
    void SetAnimationActiveFlag(bool);
public:
    int GetRunOnceProcedureIndex() const;
};
class Procedure {
public:
    static int GetProcedureCount(PACKAGE_PROCEDURE_TYPE);
};
class TESObjectREFR {
public:
    void SetCurrentSceneActionComplete(SCENE_ACTION_TYPE);
};
class TESPackage {
public:
    bool IsScriptPackage();
    bool IsInterruptPackage();
};

extern uint8_t* Procedure_Action;

int64_t AIProcess_GetRunOncePackage(uint8_t *);
uint64_t AIProcess_GetRunOncePackage_2(uint8_t *);

uint8_t AIProcess_AddToRunOnceProcedureIndex(uint8_t *, int);

// src: PC_PDB_2019 0x140e2a800
void AIProcess::AddToProcedureIndexRunning(Actor * apActor, int ainumb)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apActor;
    bool v1;
    int v2;
    int v3;
    uint8_t *this_00;
    int64_t v4;
    uint8_t *v5;

    this_00 = (uint8_t *)AIProcess_GetRunOncePackage_2(self);
    if (this_00 == (uint8_t *)0x0) {
        this_00 = *(uint8_t **)(self + 0x20);
    }
    if (*(int64_t *)(self + 8) != 0) {
        ((AIProcess *)(self))->SetAnimationActiveFlag(false);
    }
    v4 = AIProcess_GetRunOncePackage_2(self);
    if (v4 != 0) {
        AIProcess_AddToRunOnceProcedureIndex(self,ainumb);
    }
    else {
        *(int *)(self + 0x34) = *(int *)(self + 0x34) + ainumb;
    }
    v4 = AIProcess_GetRunOncePackage(self);
    if (v4 != 0) {
        v2 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
    }
    else {
        v2 = *(int *)(self + 0x34);
    }
    if (v2 < 0) {
        ((AIProcess *)(self))->SetProcedureIndexRunning(0);
    }
    if (this_00 != (uint8_t *)0x0) {
        v2 = Procedure::GetProcedureCount((PACKAGE_PROCEDURE_TYPE)(*(uint32_t *)(this_00 + 0xc0)));
        v4 = AIProcess_GetRunOncePackage(self);
        if (v4 != 0) {
            v3 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v3 = *(int *)(self + 0x34);
        }
        if (v3 >= v2) {
            ((AIProcess *)(self))->SetProcedureIndexRunning(v2 + -1);
        }
        v2 = *(int *)(this_00 + 0xc0);
        v4 = AIProcess_GetRunOncePackage(self);
        if (v4 != 0) {
            v3 = ((AIProcess *)(self))->GetRunOnceProcedureIndex();
        }
        else {
            v3 = *(int *)(self + 0x34);
        }
        if (*(int *)((&Procedure_Action)[v2] + (int64_t)v3 * 4) == 0x37) {
            v1 = ((TESPackage *)(this_00))->IsScriptPackage();
            if (v1) {
                ((TESObjectREFR *)((uint8_t *)a1))->SetCurrentSceneActionComplete((SCENE_ACTION_TYPE)(1));
            }
            v5 = ((uint8_t *)(((AIProcess *)(self))->GetCommandPackage()));
            if (this_00 != v5) {
                if (((uint8_t)self[0xde] & 0x20) != 0) {
                    return;
                }
                v1 = ((TESPackage *)(this_00))->IsInterruptPackage();
                if (v1) {
                    return;
                }
            }
            ((AIProcess *)(self))->PackageDone((Actor *)(a1), (TESPackage *)(this_00));
            self[0xde] = (uint8_t)((uint8_t)self[0xde] | 0x20);
        }
    }
    return;
}
}   // namespace f4m_140e2a800

// @f4 0x140e2a960
// AIProcess::GetProcedureThatIsRunning   aiprocess.cpp:1569
namespace f4m_140e2a970 {
struct Info_140e2a970 {
    char pad[0xc0];
    int row;
};

struct Obj_140e2a970 {
    char pad0[0x20];
    Info_140e2a970* info;
    char pad1[0x34 - 0x28];
    int col;
};

extern int* Procedure_Action[];

Info_140e2a970* AIProcess_GetRunOncePackage(Obj_140e2a970* self);
int AIProcess_GetRunOnceProcedureIndex(Obj_140e2a970* self);

int AIProcess_GetProcedureThatIsRunning(Obj_140e2a970* self)
{
    Info_140e2a970* info = AIProcess_GetRunOncePackage(self);
    if (!info) info = self->info;
    int result = -1;
    if (info) {
        int row = info->row;
        int col = AIProcess_GetRunOncePackage(self) ? AIProcess_GetRunOnceProcedureIndex(self) : self->col;
        result = Procedure_Action[row][col];
    }
    return result;
}
}   // namespace f4m_140e2a970

// @f4 0x140e2aa90
// AIProcess::ProcessGreet   aiprocess.cpp:1697
namespace f4m_140e2aaa0 {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class BGSLocation;
class NiPoint3;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  virtual void UpdateSoundCallBack(bool);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class HandleManager;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class TESTopicInfo;
class DialogueResponse;
class BGSSoundOutput;
class BGSSoundCategory;
class TESQuest;
class TESTopic;
enum TOPIC_INFO_RESULT_SCRIPT { BeginScript, EndScript };
class DialogueItem {
public:
  struct Responses : BSTArrayHeapAllocator, BSTArrayBase {
  } lResponses;
  TESTopicInfo *pInfo;
  TESTopic *pTopic;
  TESQuest *pQuest;
  TESObjectREFR *pSpeaker;
  unsigned CurrentResponse;
  bool bEndResponse, bCanSkip, bSubtitle;
  DialogueItem();
  DialogueItem(DialogueItem &&);
  ~DialogueItem();
  bool FirstResponse();
  DialogueResponse *GetCurrentResponse() const;
  void RunResult(TOPIC_INFO_RESULT_SCRIPT, bool);
  void RunStartSceneOnEndResult();
};
class TESTopic : public TESForm {
public:
  bool InitDialogueItem(DialogueItem &, TESObjectREFR *, TESObjectREFR *,
                        TESTopicInfo *, TESTopic *,
                        BSSimpleList<DialogueItem *> *);
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x37c - sizeof(TESObjectREFR)];
  ObjectRefHandle hDialogueItemTarget;
  char dialogueState[0x440 - 0x380];
  unsigned uiMoreFlags;
  static void SayToCallBack(void *, bool);
  static void DialogueConversationCallBack(void *, bool);
};
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  char processState[0xd0 - 0x18];
  unsigned CurrentSpeakingTopicID;
  bool IsPCapLineFired() const;
  bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                    bool) throw();

private:
  bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                         bool);
};
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  MemoryContextScope(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
extern unsigned BSUntypedPointerHandle_hNull;
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *, TESTopic *);
extern void TESObjectREFR_SetSayToTopicInfo(TESObjectREFR *, DialogueItem *, BGSSoundOutput *,
                          BGSSoundCategory *);
// src: PC_PDB_2019 0x140e2aaa0
bool AIProcess::ProcessGreet(Actor *apActor, TESTopic *apGreetTopic,
                             TESTopicInfo *apGreetTopicInfo, bool abForceSub,
                             bool abStop, bool abQue,
                             bool abSayCallBack) throw() {
  bool result = true;
  if (apGreetTopic || apGreetTopicInfo)
    apActor->uiMoreFlags &= ~0x40u;
  if (pHigh) {
    if (IsPCapLineFired())
      result = ProcessGreet_High(apActor, apGreetTopic, apGreetTopicInfo,
                                 abForceSub, abStop, abQue, abSayCallBack);
  } else {
    MemoryContextScope context(0x72);
    ObjectRefHandle targetHandle(apActor->hDialogueItemTarget);
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<
        TESObjectREFR, HandleManager>::GetSmartPointer(targetHandle, spref);
    NiPointer<Actor> spdiatarget;
    if (spref)
      spdiatarget.Set(spref->cFormType == 0x41 ? static_cast<Actor *>(spref.ptr)
                                               : 0);
    if (apGreetTopic) {
      DialogueItem voice;
      CurrentSpeakingTopicID = apGreetTopic->iFormID;
      if (apGreetTopic->InitDialogueItem(voice, apActor, spdiatarget.ptr,
                                         apGreetTopicInfo, 0, 0)) {
        voice.FirstResponse();
        if (voice.GetCurrentResponse()) {
          voice.RunResult(BeginScript, false);
          if (abSayCallBack) {
            TESObjectREFR_SetSayToTopic(apActor, apGreetTopic);
            TESObjectREFR_SetSayToTopicInfo(apActor,
                          new DialogueItem(static_cast<DialogueItem &&>(voice)),
                          0, 0);
            Actor::SayToCallBack(
                reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)),
                true);
          } else {
            voice.RunResult(EndScript, false);
            voice.RunStartSceneOnEndResult();
            apActor->hDialogueItemTarget.value = BSUntypedPointerHandle_hNull;
          }
        }
      } else
        result = false;
    }
    Actor::DialogueConversationCallBack(
        reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)), true);
    apActor->UpdateSoundCallBack(true);
  }
  return result;
}
}   // namespace f4m_140e2aaa0

// @f4 0x140e2ae00
// AIProcess::ClearAcquireList   aiprocess.cpp:2052
namespace f4m_140e2ae10 {
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  void Deallocate(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
inline void FreeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  DAT_1438cc980.Deallocate(object, false);
}
struct Record_140080790 {
  long refs;
};
void ClearEmbeddedList(Record_140080790 *);
struct ObjectstoAcquire {
  unsigned handle;
  char state[20];
  Record_140080790 *records;
  ~ObjectstoAcquire() {
    Record_140080790 *old = records;
    if (old && !_InterlockedDecrement(&old->refs)) {
      ClearEmbeddedList(old);
      FreeStorage(old);
    }
  }
  static void operator delete(void *p) { FreeStorage(p); }
};
void BSSimpleList_RemoveAll(BSSimpleList<ObjectstoAcquire *> *, void *, void *);
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  BSSimpleList_RemoveAll(node, 0, 0);
  FreeStorage(node);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
template <class T> __forceinline void RemoveItem(BSSimpleList<T> *head, const T &item) {
  BSSimpleList<T> *node = 0, *predecessor = 0;
  if (head->m_pkNext || head->m_item) {
    node = head;
    predecessor = head;
  }
  for (; node; node = node->m_pkNext) {
    if (node->m_item == item)
      break;
    predecessor = node;
  }
  if (node) {
    if (node == head) {
      RemoveHead(head);
    } else {
      predecessor->m_pkNext = node->m_pkNext;
      ReleaseNode(node);
    }
  }
}
class AIProcess {
public:
  char processState[0x68];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  void ClearAcquireList();
};
// src: PC_PDB_2019 0x140e2ae10
void AIProcess::ClearAcquireList() {
  typedef BSSimpleList<ObjectstoAcquire *> AcquireList;
  AcquireList *head = &ObjectList;
  while (head->m_pkNext || head->m_item) {
    ObjectstoAcquire *item = head->m_item;
    if (item) {
      delete item;
      RemoveItem(&ObjectList, item);
    }
  }
}
}   // namespace f4m_140e2ae10

// @f4 0x140e2b3f0
// AIProcess::ClearObjectFromAcquireList   aiprocess.cpp:2089
namespace f4m_140e2b400 {
struct MemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  void Deallocate(void *, bool);
};
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00, BSUntypedPointerHandle_hNull;
void BSPointerHandleManagerInterface_CreateHandle(unsigned *, TESObjectREFR *);
inline void FreeStorage(void *object) {
  if (DAT_1438cce00 != 2)
    DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);
  DAT_1438cc980.Deallocate(object, false);
}
struct Record_140080790 {
  long refs;
};
void ClearEmbeddedList(Record_140080790 *);
struct ObjectstoAcquire {
  unsigned handle;
  char state[20];
  Record_140080790 *records;
  ~ObjectstoAcquire() {
    Record_140080790 *old = records;
    if (old && !_InterlockedDecrement(&old->refs)) {
      ClearEmbeddedList(old);
      FreeStorage(old);
    }
  }
  static void operator delete(void *p) { FreeStorage(p); }
};
void ObjectstoAcquire_scalar_deleting_destructor(ObjectstoAcquire *, unsigned);
void BSSimpleList_RemoveAll(BSSimpleList<ObjectstoAcquire *> *, void *, void *);
void BSSimpleList_dtor(BSSimpleList<TESObjectREFR *> *);
inline void ClearNode(BSSimpleList<ObjectstoAcquire *> *node) {
  BSSimpleList_RemoveAll(node, 0, 0);
}
inline void ClearNode(BSSimpleList<TESObjectREFR *> *node) {
  BSSimpleList_dtor(node);
}
template <class T> void ReleaseNode(BSSimpleList<T> *node) {
  node->m_pkNext = 0;
  ClearNode(node);
  FreeStorage(node);
}
template <class T> void RemoveHead(BSSimpleList<T> *head) {
  BSSimpleList<T> *next = head->m_pkNext;
  if (next) {
    head->m_pkNext = next->m_pkNext;
    head->m_item = next->m_item;
    ReleaseNode(next);
  } else
    head->m_item = 0;
}
class AIProcess {
public:
  char processState[0x68];
  BSSimpleList<ObjectstoAcquire *> ObjectList;
  BSSimpleList<TESObjectREFR *> GenericLocationsList;
  ObjectstoAcquire *pAcquireObject, *pSavedAcquireObject;
  void ClearObjectFromAcquireList(TESObjectREFR *apRef);
};
// src: PC_PDB_2019 0x140e2b400
void AIProcess::ClearObjectFromAcquireList(TESObjectREFR *apRef) {
  unsigned ahRef;
  if (apRef && !(apRef->m_uiRefCount & 0x3ff))
    ahRef = BSUntypedPointerHandle_hNull;
  else
    BSPointerHandleManagerInterface_CreateHandle(&ahRef, apRef);
  if (pAcquireObject && pAcquireObject->handle == ahRef) {
    ObjectstoAcquire_scalar_deleting_destructor(pAcquireObject, 1);
    pAcquireObject = 0;
  }
  if (pSavedAcquireObject && pSavedAcquireObject->handle == ahRef) {
    ObjectstoAcquire_scalar_deleting_destructor(pSavedAcquireObject, 1);
    pSavedAcquireObject = 0;
  }
  typedef BSSimpleList<ObjectstoAcquire *> AcquireList;
  typedef BSSimpleList<TESObjectREFR *> LocationList;
  AcquireList *it = &ObjectList;
  while (it && it->m_item) {
    ObjectstoAcquire *item = it->m_item;
    it = it->m_pkNext;
    if (item->handle == ahRef) {
      AcquireList *head = &ObjectList;

      AcquireList *node = 0, *predecessor = 0;
      if (head->m_pkNext || head->m_item) {
        node = &ObjectList;
        predecessor = head;
      }
      for (; node; node = node->m_pkNext) {
        if (node->m_item == item)
          break;
        predecessor = node;
      }
      if (node) {
        if (node == head) {
          RemoveHead(head);
        } else {
          predecessor->m_pkNext = node->m_pkNext;
          ReleaseNode(node);
        }
      }
      delete item;
    }
  }
  LocationList *node = &GenericLocationsList, *previous = 0;
  while (node && node->m_item) {
    if (node->m_item == apRef) {
      if (previous) {
        LocationList *head = previous;
        TESObjectREFR *value = node->m_item;
        if (head->m_pkNext || head->m_item) {
          LocationList *node = head;
          LocationList *predecessor = node;
          for (; node; node = node->m_pkNext) {
            if (node->m_item == value) {
              if (node == head) {
                RemoveHead(head);
              } else {
                predecessor->m_pkNext = node->m_pkNext;
                ReleaseNode(node);
              }
              break;
            }
            predecessor = node;
          }
        }
        node = previous->m_pkNext;
      } else
        RemoveHead(node);
    } else {
      previous = node;
      node = node->m_pkNext;
    }
  }
}
}   // namespace f4m_140e2b400

// @f4 0x140e2b7e0
// AIProcess::MoveRider   aiprocess.cpp:2215
namespace f4m_140e2b7f0 {
// Applies the update to the object.  src: reasoned name
extern "C" void TESObjectREFR_ForEachInteraction(void* aObject, void** aSlot);

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;  // 0x00
    void* m_p8;  // 0x08
};

// The target's flags.  src: reasoned name
struct TargetFlags
{
    unsigned int b0 : 1;
    unsigned int b1 : 1;  // bit 1
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int b11 : 1;
    unsigned int b12 : 1;
    unsigned int b13 : 1;
    unsigned int b14 : 1;
    unsigned int b15 : 1;
    unsigned int b16 : 1;
    unsigned int b17 : 1;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int b21 : 1;
    unsigned int b22 : 1;
    unsigned int b23 : 1;
    unsigned int b24 : 1;
    unsigned int b25 : 1;
    unsigned int b26 : 1;
    unsigned int b27 : 1;
    unsigned int b28 : 1;
    unsigned int b29 : 1;
    unsigned int b30 : 1;
    unsigned int b31 : 1;
};

// The target object.  src: reasoned name
struct Target
{
    char pad000[0x43c];
    TargetFlags m_flags;  // 0x43c
};

// Applies the update when the owner is free and the target is eligible.
// src: reasoned name
void AIProcess_MoveRider(Self* self, Target* a2)
{
    if (self->m_p8 != NULL)
        return;

    if (a2 == NULL)
        return;

    bool flag = a2->m_flags.b1;
    if (!flag)
        return;

    TESObjectREFR_ForEachInteraction(a2, (void**)&a2);
}
}   // namespace f4m_140e2b7f0

// @f4 0x140e2b860
// AIProcess::GetGenericLocation   aiprocess.cpp:2251
namespace f4m_140e2b870 {
// AIProcess_GetGenericLocation: returns the 32-bit handle at +0xC0 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2b870 {
    Handle_140e2b870(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2b870 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t handle;  // C0

    Handle_140e2b870 AIProcess_GetGenericLocation();
};

Handle_140e2b870 Object_140e2b870::AIProcess_GetGenericLocation()
{
    return Handle_140e2b870(handle);
}
}   // namespace f4m_140e2b870

// @f4 0x140e2b8d0
// AIProcess::GetSecondGenericLocation   aiprocess.cpp:2264
namespace f4m_140e2b8e0 {
// AIProcess_GetSecondGenericLocation: returns the 32-bit handle at +0xC4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_140e2b8e0 {
    Handle_140e2b8e0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_140e2b8e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint32_t unkC0;  // C0
    uint32_t handle;  // C4

    Handle_140e2b8e0 AIProcess_GetSecondGenericLocation();
};

Handle_140e2b8e0 Object_140e2b8e0::AIProcess_GetSecondGenericLocation()
{
    return Handle_140e2b8e0(handle);
}
}   // namespace f4m_140e2b8e0

// @f4 0x140e2b940
// AIProcess::CalculateIgnoreCombatState   aiprocess.cpp:2279
namespace f4m_140e2b950 {
// src: PC_PDB_2019 0x140e2b950

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ActorPackageData;
struct ActorValueInfo;
struct CachedValues;
struct ObjectstoAcquire;
struct TESBoundObject;
struct BGSListForm;
struct TESObjectREFR;
struct TESForm;
struct CombatController;
class TESPackage;
struct Actor;

// src: PDB 1.10.155
struct PACKAGE_DATA
{
    unsigned int iPackFlags;
    char cPackType;
    char cInterruptOverrideType;
    unsigned __int8 ucMaxSpeed;
    unsigned __int16 iFOBehaviorFlags;
    unsigned __int16 iPackageSpecificFlags;
};

// src: PDB 1.10.155
struct ActorPackage
{
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    int hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned int iModifiedPackageFlag;
    unsigned __int16 iModifiedInterruptFlag;
    unsigned __int8 ucActorPackageFlags;
    unsigned __int8 ucPreferredSpeed;
};

// src: PDB 1.10.155 (only the members this function touches)
struct ActorValue
{
    ActorValueInfo* pValues[79];
    ActorValueInfo* pWAITING_FOR_PLAYER;
};

// src: PDB 1.10.155 (only the members this function touches)
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    unsigned char pad_48[0x99];
    bool bIgnoringCombat;

    void CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPack);
};

// The value owner reached through the actor at offset 0x58.
struct ActorValueOwner
{
    virtual void Unk_00();
    virtual float GetActorValue(ActorValueInfo* apActorValue);
};

// src: PDB 1.10.155 (only the members this function touches)
struct Actor
{
    unsigned char pad_00[0x58];
    ActorValueOwner ValueOwner;
    unsigned char pad_60[0x328 - 0x60];
    CombatController* pCombatController;
};

// src: PDB 1.10.155
struct TESForm
{
    unsigned char pad_00[0x20];
};

class TESPackage : public TESForm
{
public:
    PACKAGE_DATA PackData;
};

extern ActorValue* BSTSingletonImplicit_QInstance();
extern void CombatController_PauseCombat(CombatController* apController);
extern void CombatController_UnPauseCombat(CombatController* apController);
extern bool Actor_PerformAction(Actor* apActor, unsigned int uiAction, TESObjectREFR* apTarget);
extern TESPackage* AIProcess_GetCommandPackage(AIProcess* apProcess);

void AIProcess::CalculateIgnoreCombatState(Actor* apActor, TESPackage* apPack)
{
    if (apActor == nullptr)
        return;

    bool bIgnoringCombat = this->bIgnoringCombat;
    bool bIgnoreCombat;
    ActorPackage* pCurrentPackage;
    if (this->CurrentPackage.pPackage != nullptr && (pCurrentPackage = &this->CurrentPackage) != nullptr)
    {
        bIgnoreCombat = (pCurrentPackage->iModifiedPackageFlag >> 20) & 1;
    }
    else if (apPack != nullptr)
    {
        bIgnoreCombat = (apPack->PackData.iPackFlags >> 20) & 1;
    }
    else
    {
        bIgnoreCombat = false;
    }

    if (!bIgnoreCombat && AIProcess_GetCommandPackage(this) != nullptr)
    {
        TESPackage* pPackage = this->CurrentPackage.pPackage;
        if (AIProcess_GetCommandPackage(this) == pPackage)
            bIgnoreCombat = (AIProcess_GetCommandPackage(this)->PackData.iPackFlags >> 20) & 1;
    }

    ActorValue* pActorValue = BSTSingletonImplicit_QInstance();
    if (apActor->ValueOwner.GetActorValue(pActorValue->pWAITING_FOR_PLAYER) > 0.0f || bIgnoreCombat)
    {
        if (!bIgnoringCombat)
        {
            this->bIgnoringCombat = true;
            if (apActor->pCombatController != nullptr)
            {
                CombatController_PauseCombat(apActor->pCombatController);
                Actor_PerformAction(apActor, 0x95, nullptr);
            }
        }
    }
    else if (bIgnoringCombat)
    {
        this->bIgnoringCombat = false;
        if (apActor->pCombatController != nullptr)
        {
            CombatController_UnPauseCombat(apActor->pCombatController);
            Actor_PerformAction(apActor, 0x96, nullptr);
        }
    }
}
}   // namespace f4m_140e2b950

// @f4 0x140e2bad0
// AIProcess::GetDeathTimeStamp   aiprocess.cpp:2348
namespace f4m_140e2bae0 {
class Calendar {
public:
    float GetHoursPassedExact() const;
    float GetTimeScale() const;
};
extern Calendar* DAT_1458d0ac0;
extern float AITimer_fTimer;

class AITimeStamp {
public:
    explicit AITimeStamp(float time = -FLT_MAX) : fTimeStamp(time) {}
private:
    float fTimeStamp;
};

class AIProcess {
public:
    AITimeStamp GetDeathTimeStamp() const;
private:
    char pad00[156];
    float fDeathTime;

    AITimeStamp DeathTimeToStamp() const {
        Calendar* calendar = DAT_1458d0ac0;
        float now = AITimer_fTimer;
        float seconds = (calendar->GetHoursPassedExact() - fDeathTime) * 3600.0f;
        return AITimeStamp(now - seconds / calendar->GetTimeScale());
    }
};

// src: PC_PDB_2019 0x140e2bae0
AITimeStamp AIProcess::GetDeathTimeStamp() const {
    // Q14: Construct the computed timestamp in the first arm.
    return !(fDeathTime <= 0.0f) ? DeathTimeToStamp() : AITimeStamp();
}
}   // namespace f4m_140e2bae0

// @f4 0x140e2bf10
// AIProcess::ModTrackedDamage   aiprocess.cpp:2442
namespace f4m_140e2bf20 {
extern uint64_t TESObjectREFR_pPlayerRefr;

void AIProcess_ModTrackedDamage(uint64_t arg1, uint64_t arg2, float arg3)
{
    if (arg2 == 0) {
        return;
    }
    const uint64_t value1 = TESObjectREFR_pPlayerRefr;
    if (arg2 != value1) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(arg1 + 0xa0);
    *reinterpret_cast<float*>(arg1 + 0xa0) = (arg3 + value2);
    return;
}
}   // namespace f4m_140e2bf20

// @f4 0x140e2c3d0
// AIProcess::SetEquippedItem   aiprocess.cpp:2529
namespace f4m_140e2c3e0 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
    unsigned previous;
    explicit MemoryContextScope(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
};
class BGSEquipSlot;
class BGSEquipIndex {
public:
    unsigned uiIndex;
};
class TESObjectREFR {
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot*) const;
};
class Actor : public TESObjectREFR {};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance() {
        TBO_InstanceData* instance = spInstanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0) delete instance;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};
template<class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class TESObjectWEAP;
class EquippedItemData : public NiRefObject {};
class EquippedWeaponData : public EquippedItemData {
public:
    char weaponState[0x98];
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    EquippedWeaponData(Actor*, const BGSObjectInstanceT<TESObjectWEAP>&, BGSEquipIndex);
};
template<class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer(T* object = 0) : m_pObject(object) { if (object) object->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(T* object) {
        if (object != m_pObject) {
            if (object) object->IncRefCount();
            if (m_pObject) m_pObject->DecRefCount();
            m_pObject = object;
        }
        return *this;
    }
};
class EquippedItem {
public:
    EquippedItem(const BGSObjectInstance& item, const BGSEquipSlot* slot, BGSEquipIndex index, EquippedItemData* data)
        : Item(item), pEquipSlot(slot), EquipIndex(index), spData(data) {}
    bool operator>(const EquippedItem& rhs) const { return EquipIndex.uiIndex > rhs.EquipIndex.uiIndex; }
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
    bool Insert(unsigned index, const T& value);
};

template<class T, class Allocator>
unsigned SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned index = ~0u;

    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

class MiddleHighProcessData {
public:
    char processData[0x288];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};
class AIProcess;
extern BSSpinLock* AIProcess_GetEquippedItemArrayLock(const AIProcess*);
class AIProcess {
public:
    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    void NotifyItemEquipped(Actor*, const EquippedItem&);
    void SetEquippedItem(Actor*, const BGSObjectInstance&, const BGSEquipSlot*) throw();
};

// src: PC_PDB_2019 0x140e2c3e0
void AIProcess::SetEquippedItem(Actor* apActor, const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot) throw() {
    MemoryContextScope context(0x70);
    if (pMiddleHigh) {
        BGSEquipIndex equipIndex = apActor->GetEquipIndex(apSlot);
        NiPointer<EquippedItemData> data;
        if (arItem.pObject->cFormType == 0x2b)
            data = new EquippedWeaponData(apActor, static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(arItem), equipIndex);
        EquippedItem insertedItem(arItem, apSlot, equipIndex, data.m_pObject);
        {
            BSAutoLock<BSSpinLock> lock(AIProcess_GetEquippedItemArrayLock(this));
            SortedInsert(pMiddleHigh->EquippedItems, insertedItem);
        }
        NotifyItemEquipped(apActor, insertedItem);
    }
}
}   // namespace f4m_140e2c3e0

// @f4 0x140e2c9f0
// AIProcess::NotifyItemEquipped   aiprocess.cpp:2593
namespace f4m_140e2ca00 {
class NiAVObject { public: char pad[0xa0]; NiPoint3 worldTranslate; };
class BSISoundDescriptor { public: struct ExtraResolutionData; virtual ~BSISoundDescriptor(); };
class TESForm { public: virtual ~TESForm(); char pad08[0x12]; unsigned char formType; };
class BGSSoundDescriptorForm : public TESForm, public BSISoundDescriptor {};
class TESAmmo;
class TESBoundObject : public TESForm {};
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); };

class BGSEquipIndex { public: unsigned int uiIndex; };

class TESObjectWEAP : public TESBoundObject {
public:
    class InstanceData : public TBO_InstanceData {
    public:
        char pad08[8];
        BGSSoundDescriptorForm* pAttackSound;      // 10
        BGSSoundDescriptorForm* pAttackSound2D;    // 18
        char pad20[8];
        BGSSoundDescriptorForm* pEquipSound;       // 28
        char pad30[0x38];
        TESAmmo* pAmmo;                             // 68
    };
    char padWeap[0x198 - 0x20];
    InstanceData weaponData;                        // 198

    TESAmmo* GetAmmo(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAmmo : weaponData.pAmmo; }
    BGSSoundDescriptorForm* GetAttackSound(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAttackSound : weaponData.pAttackSound; }
    BGSSoundDescriptorForm* GetAttackSound2D(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pAttackSound2D : weaponData.pAttackSound2D; }
    BGSSoundDescriptorForm* GetEquipSound(TBO_InstanceData* apInstance) const { return apInstance ? static_cast<InstanceData*>(apInstance)->pEquipSound : weaponData.pEquipSound; }
};

struct BGSObjectInstance {
    TESBoundObject* pObject;
    TBO_InstanceData* pInstanceData;
};

class EquippedItem {
public:
    BGSObjectInstance Item;
    const void* pEquipSlot;
    BGSEquipIndex EquipIndex;
    void* spData;
};

class Actor {
public:
    virtual void vf000();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void vf008();
    virtual void vf009();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual void vf044();
    virtual void vf045();
    virtual void vf046();
    virtual void vf047();
    virtual void vf048();
    virtual void vf049();
    virtual void vf050();
    virtual void vf051();
    virtual void vf052();
    virtual void vf053();
    virtual void vf054();
    virtual void vf055();
    virtual void vf056();
    virtual void vf057();
    virtual void vf058();
    virtual void vf059();
    virtual void vf060();
    virtual void vf061();
    virtual void vf062();
    virtual void vf063();
    virtual void vf064();
    virtual void vf065();
    virtual void vf066();
    virtual void vf067();
    virtual void vf068();
    virtual void vf069();
    virtual void vf070();
    virtual void vf071();
    virtual void vf072();
    virtual void vf073();
    virtual void vf074();
    virtual void vf075();
    virtual void vf076();
    virtual void vf077();
    virtual void vf078();
    virtual void vf079();
    virtual void vf080();
    virtual void vf081();
    virtual void vf082();
    virtual void vf083();
    virtual void vf084();
    virtual void vf085();
    virtual void vf086();
    virtual void vf087();
    virtual void vf088();
    virtual void vf089();
    virtual void vf090();
    virtual void vf091();
    virtual void vf092();
    virtual void vf093();
    virtual void vf094();
    virtual void vf095();
    virtual void vf096();
    virtual void vf097();
    virtual void vf098();
    virtual void vf099();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual NiAVObject* Get3D() const;
};

class BSAudioManager {
public:
    float GetListenerDistance(const NiPoint3& arEmitterPosition) const;
    void PrecacheDescriptor(const BSISoundDescriptor& arDescriptor, float afDistance, unsigned int auiUsageFlags, BSISoundDescriptor::ExtraResolutionData* apData);
};
class BSAudio : public BSAudioManager {};
extern BSAudio& BSAudioManager_QInstance();
static inline float GetListenerDistance(const NiPoint3& arPosition) { return BSAudioManager_QInstance().GetListenerDistance(arPosition); }

struct ActorInventoryEvent {
    unsigned int eType;
    BGSEquipIndex EquipIndex;
};

class AIProcess;
extern void AIProcess_NotifyInventoryEvent(AIProcess* self, const ActorInventoryEvent& arEvent);
class AIProcess {
public:
    void SetCurrentAmmo(BGSEquipIndex aEquipIndex, TESAmmo* apAmmo);
    void NotifyItemEquipped(Actor* apActor, const EquippedItem& arEquippedItem);
};

// src: PC_PDB_2019 0x140e2ca00
void AIProcess::NotifyItemEquipped(Actor* apActor, const EquippedItem& arEquippedItem)
{
    if (arEquippedItem.Item.pObject->formType == 0x2b) {
        SetCurrentAmmo(arEquippedItem.EquipIndex, static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAmmo(arEquippedItem.Item.pInstanceData));
        float fDistance = apActor->Get3D() ? GetListenerDistance(apActor->Get3D()->worldTranslate) : 0.0f;
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound(arEquippedItem.Item.pInstanceData), fDistance, 0x11, 0);
        }
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound2D(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetAttackSound2D(arEquippedItem.Item.pInstanceData), fDistance, 0x12, 0);
        }
        if (static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetEquipSound(arEquippedItem.Item.pInstanceData)) {
            BSAudioManager_QInstance().PrecacheDescriptor(*static_cast<TESObjectWEAP*>(arEquippedItem.Item.pObject)->GetEquipSound(arEquippedItem.Item.pInstanceData), fDistance, 0x11, 0);
        }
        ActorInventoryEvent Event;
        Event.eType = 0;
        Event.EquipIndex = arEquippedItem.EquipIndex;
        AIProcess_NotifyInventoryEvent(this, Event);
    }
}
}   // namespace f4m_140e2ca00

// @f4 0x140e2cbd0
// AIProcess::NotifyItemUnequipped   aiprocess.cpp:2618
namespace f4m_140e2cbe0 {
extern "C" void EquippedWeaponData_ReleaseSounds(void* self, int value);
extern "C" void AIProcess_NotifyInventoryEvent(void* self, void* data);

struct Cls_140e2cbe0 {
    uint8_t unk00[0x18];
    uint32_t f18;
    uint8_t unk1c[0x04];
    void* f20;
};

extern "C" void AIProcess_NotifyItemUnequipped(void* self, void* unused, Cls_140e2cbe0* obj)
{
    uint8_t* p = *reinterpret_cast<uint8_t**>(obj);
    if (p[0x1a] == 0x2b) {
        EquippedWeaponData_ReleaseSounds(obj->f20, 0);
        struct {
            uint32_t a;
            uint32_t b;
        } local;
        local.a = 0;
        local.b = obj->f18;
        AIProcess_NotifyInventoryEvent(self, &local);
    }
}
}   // namespace f4m_140e2cbe0

// @f4 0x140e2cc70
// AIProcess::CanProcessPackage   aiprocess.cpp:2674
namespace f4m_140e2cc80 {
class Actor;
class TESPackage;
class BSFixedString;
class UI;

extern void* DAT_1458d0898;
extern Actor* TESObjectREFR_pPlayerRefr;
extern float DAT_142c48d60;

bool Actor_GetCommandState(Actor* actor);
int TESPackage_QInterruptOverrideType(TESPackage* package);
const BSFixedString& InterfaceStrings_QMultiActivateMenu();
bool UI_GetMenuOpen(UI* ui, const BSFixedString& menu);
void Actor_StopMoving(Actor* actor, float value);
bool Actor_IsInActiveCombat(const Actor* actor);

struct TESPackage140e2cc80
{
    uint8_t pad00[0x24];
    int8_t kind;
};

class AIProcess
{
public:
    bool CanProcessPackage(Actor* apActor, TESPackage* apPackage) const;
};

// src: PC_PDB_2019 0x140e2cc80
bool AIProcess::CanProcessPackage(Actor* apActor, TESPackage* apPackage) const
{
    bool result = true;

    if (apActor != nullptr)
    {
        if (Actor_GetCommandState(apActor))
        {
            UI* ui = (UI*)DAT_1458d0898;
            if (UI_GetMenuOpen(ui, InterfaceStrings_QMultiActivateMenu()))
            {
                Actor_StopMoving(apActor, DAT_142c48d60);
                result = false;
            }
        }

        if (result)
        {
            if (apActor != TESObjectREFR_pPlayerRefr)
            {
                if (Actor_IsInActiveCombat(apActor))
                {
                    if (TESPackage_QInterruptOverrideType(apPackage) != 4)
                    {
                        int kind = (int)((TESPackage140e2cc80*)apPackage)->kind;
                        result = ((kind - 0x1a) == 0) || ((kind - 0x1a) == 0x10);
                    }
                }
            }
        }
    }

    return result;
}
}   // namespace f4m_140e2cc80

// @f4 0x140e2cd60
// AIProcess::ResetTarget   aiprocess.cpp:3327
namespace f4m_140e2cd70 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x10];
    void* m20;
    uint8_t pad28[0x94];
    int mbc;
};

struct Object2
{
    uint8_t pad0[0x40];
    void* m40;
};

struct Object3
{
    int m0;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned int m10;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

void BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
Object3* PackageTarget_GetTargReference(void*, void*);
int AIProcess_SetTarget_MiddleHigh(void*, void*, void*);
void* AIProcess_GetRunOncePackage_2(void*);

void AIProcess_ResetTarget(Object* apArg1, void* apArg2)
{
    unsigned char tmp[4];
    int tmp2;
    Object4* tmp3;
    int tmp4;
    void* result = AIProcess_GetRunOncePackage_2(apArg1);
    Object2* value2;
    if (result != 0)
    {
        value2 = (Object2*)result;
    }
    else
    {
        value2 = (Object2*)apArg1->m20;
    }
    void* value16 = value2;
    if (value2 != 0 && value2->m40 != 0)
    {
        Object3* result2 = (Object3*)(PackageTarget_GetTargReference(value2->m40, tmp));
        void* value15 = value2;
        if (result2->m0 != 0)
        {
            (Object3*)(PackageTarget_GetTargReference(value2->m40, &tmp2));
            tmp3 = 0;
            BSPointerHandleManagerInterface_GetSmartPointer(&tmp2, &tmp3);
            void* value14 = tmp3;
            if (tmp3 != 0)
            {
                Object5* value10 = (Object5*)tmp3;
                if ((((uint8_t)(tmp3->m10 >> 5) & 1)) == 0 && tmp2 != apArg1->mbc)
                {
                    void* value9;
                    if (apArg1->m8 != 0)
                    {
                        tmp4 = tmp2;
                        void* value6 = tmp3;
                        AIProcess_SetTarget_MiddleHigh(apArg1, apArg2, &tmp4);
                        value9 = value6;
                    }
                    else
                    {
                        apArg1->mbc = tmp2;
                        value9 = tmp3;
                    }
                    value10 = (Object5*)value9;
                }
                Object6* sub = (Object6*)&value10->m20;
                long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result6 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
                value14 = value10;
            }
            value15 = value14;
        }
        value16 = value15;
    }
}
}   // namespace f4m_140e2cd70

// @f4 0x140e2d180
// AIProcess::SetupPathFinding   aiprocess.cpp:3192
namespace f4m_140e2d190 {
class TESObjectCELL;
class TESWorldSpace;
class BSPathingAvoidNodeArray;

class TESObjectREFR
{
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void StopPathing();     // slot 249
    char pad08[0x110 - 8];
};

class MagicTarget
{
public:
    virtual void m0();
    char pad08[16];
};

class ActorState
{
public:
    virtual void s00();
    virtual void s01();
    virtual void s02();
    virtual void s03();
    virtual void s04();
    virtual void s05();
    virtual void s06();
    virtual void s07();
    virtual void s08();
    virtual void s09();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual int GetSitSleepState();     // slot 36
    char pad08[16];
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool SetPathfindingGoal(const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld, float afRadius, BSPathingAvoidNodeArray* apAvoid);
};

class AIProcess
{
public:
    bool SetupPathFinding(Actor* apActor, const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld);
};

// src: PC_PDB_2019 0x140e2d190
bool AIProcess::SetupPathFinding(Actor* apActor, const NiPoint3& aDestPoint, TESObjectCELL* apDestIntCell, TESWorldSpace* apDestWorld)
{
    bool result = false;
    int state = apActor->GetSitSleepState();
    if (state == 3 || state == 7)
        apActor->StopPathing();
    else
        result = apActor->SetPathfindingGoal(aDestPoint, apDestIntCell, apDestWorld, -1.0f, 0);
    return result;
}
}   // namespace f4m_140e2d190

// @f4 0x140e2d290
// AIProcess::SortObjectListByDistance   aiprocess.cpp:3157
namespace f4m_140e2d2a0 {
// src: PC_PDB_2019 0x140e2d2a0 (ObjectstoAcquire, field read only)
struct Acquire_140e2d2a0 {
    uint8_t pad[0x14];  // src: reasoned
    int32_t iDistance;  // src: reasoned
};

// src: PC_PDB_2019 0x140e2d2a0 (BSSimpleList<ObjectstoAcquire*>)
struct List_140e2d2a0 {
    Acquire_140e2d2a0* item;
    List_140e2d2a0* next;
};

// src: PC_PDB_2019 0x140e2d2a0 (AIProcess, ObjectList only)
struct AIProcess_140e2d2a0 {
    uint8_t pad[0x68];        // src: reasoned
    List_140e2d2a0 ObjectList;  // src: PC_PDB_2019 0x140e2d2a0
    void AIProcess_SortObjectListByDistance();
};

// src: PC_PDB_2019 0x140e2d2a0 (AIProcess::SortObjectListByDistance)
void AIProcess_140e2d2a0::AIProcess_SortObjectListByDistance() {
    List_140e2d2a0* outer = &ObjectList;
    if (outer) {
        bool swapped = true;
        while (outer && swapped) {
            swapped = false;
            List_140e2d2a0* inner = outer;
            while (inner) {
                Acquire_140e2d2a0* b = outer->item;
                Acquire_140e2d2a0* a = inner->item;
                if (b->iDistance > a->iDistance) {
                    outer->item = a;
                    swapped = true;
                    inner->item = b;
                }
                inner = inner->next;
            }
            outer = outer->next;
        }
    }
}
}   // namespace f4m_140e2d2a0

// @f4 0x140e2d650
// AIProcess::SetCurrentPackageFromSchedule   aiprocess.cpp:2966
namespace f4m_140e2d660 {
class Actor;
class BGSListForm;
class IAIWorldLocation;
class IPackageDataAIWorldLocationHandle;
class TESPackage;
class TESNPC;
extern "C" TESPackage* TESNPC_ComputePlayerOnElevatorOverridePackage(TESNPC* npc, Actor* actor);

class TESObjectREFR {
public:
    float GetDistanceFromReference(const TESObjectREFR*, bool, bool) const;
};

class Actor : public TESObjectREFR {
public:
    TESPackage* GetPackage();
    TESNPC* GetNPC() const;
    bool IsInSittingSleepingState(bool);
    bool IsFollowing(Actor*);
    TESPackage* GetCurrentEditorPackage();
    TESPackage* InitiateEscortFollowerPackage(Actor&, const IPackageDataAIWorldLocationHandle*, TESPackage*, float,
                                             float, bool, bool);
    bool IsInActiveCombat() const;
    void ClearLookAtTarget();
    void UpdatePackageStartLocation();

    uint8_t precedingActorFlags[0x2d0];
    unsigned int precedingFollowerFlag : 26;
    unsigned int followerFlags : 6;
};

class PlayerCharacter : public Actor {
public:
    uint8_t precedingScheduleFlags[0xe02 - sizeof(Actor)];
    uint8_t scheduleFlags;
};

class AIProcess;
class PlayerCamera {
    friend class AIProcess;
    bool QCameraEquals(unsigned int) const;
};

extern "C" PlayerCharacter* pPlayer;
extern "C" PlayerCamera* DAT_1458ceb28;
extern "C" const float DAT_14371b570;
extern "C" const float DAT_142c49180;
extern "C" const float DAT_14371c248;
extern "C" const float DAT_14371c260;

class AIProcess {
public:
    void SetCurrentPackage(TESPackage*, Actor*);
    void SetupNewPackage();
    void SetSandboxLocation(const IAIWorldLocation*);

private:
    bool SetCurrentPackageFromSchedule(Actor*);

    uint8_t precedingCurrentPackage[0x20];
    TESPackage* currentPackage;
    uint8_t precedingProcessLevel[0xdf - 0x28];
    uint8_t processLevel;
};

// src: PC_PDB_2019 0x140e2d660
bool AIProcess::SetCurrentPackageFromSchedule(Actor* actor)
{
    TESPackage* package = actor->GetPackage();
    if (pPlayer->scheduleFlags & 4) {
        if (TESPackage* scheduled = TESNPC_ComputePlayerOnElevatorOverridePackage(actor->GetNPC(), actor))
            package = scheduled;
    } else if (processLevel <= 1 && !actor->IsInSittingSleepingState(false)) {
        if (!actor->IsFollowing(pPlayer)) {
            if (!(static_cast<uint8_t>(actor->followerFlags) & 1))
                goto applyPackage;
            float followDistance = DAT_14371b570;
            const float distance = actor->GetDistanceFromReference(pPlayer, false, false);
            followDistance *= 2.0f;
            if (distance > followDistance)
                goto applyPackage;
        }
        if (DAT_1458ceb28->QCameraEquals(12)) {
            PlayerCharacter* player = pPlayer;
            TESPackage* editorPackage = actor->GetCurrentEditorPackage();
            package = actor->InitiateEscortFollowerPackage(*player, nullptr, editorPackage, DAT_14371c248,
                                                          DAT_14371c260, false, false);
        }
    }
applyPackage:
    if (package != currentPackage) {
        SetCurrentPackage(package, actor);
        SetupNewPackage();
        if (!actor->IsInActiveCombat())
            actor->ClearLookAtTarget();
        if (currentPackage)
            actor->UpdatePackageStartLocation();
        SetSandboxLocation(nullptr);
        return true;
    }
    return false;
}
}   // namespace f4m_140e2d660

// @f4 0x140e2f010
// AIProcess::ProcessPursue_Low   aiprocess.cpp:1821
namespace f4m_140e2f020 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    uint8_t pad18[0xa4];
    unsigned char mbc; // +0xbc
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x300];
    Object4* m300; // +0x300
};

struct Object4
{
    uint8_t pad0[0xe2];
    unsigned char me2; // +0xe2
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object6
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
float TESObjectREFR_GetDistanceSqFromReference(void*, void*, int, int, unsigned char);
int Actor_GetCurrentProcessType(Object3*);
void* Actor_StopAlarmOnActor(void*);
unsigned char Actor_IsAlarmed(void*);
void* Actor_RemoveFleeTarget(Object3*, void*);
void* AIProcess_AddToProcedureIndexRunning(void*, void*, int);
void* AIProcess_ProcessFollow_Low(void*, void*);
void* AIProcess_ProcessFollow_High(void*, void*, int, int, unsigned char);
void* AIProcess_SetTargetForPackage(void*, void*);
void* AIProcess_ProcessFollow_MiddleHigh(void*, void*, int, int);

void AIProcess_ProcessPursue_Low(Object* apArg1, void* apArg2, int apArg3)
{
    Object2* tmp;
    Object5* value22;
    void* result;
    void* value2;
    void* result2;
    void* result3;
    void* result4;
    Object3* sub;
    void* value7;
    void* result5;
    void* value9;
    int result6;
    unsigned char result7;
    void* result8;
    void* result9;
    float result10;
    void* result11;
    void* result12;
    void* result13;
    void* result14;
    Object6* sub2;
    long result15;
    void* result16;
    tmp = 0;
    result = BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->mbc, &tmp);
    if (tmp == 0)
    {
        value2 = tmp;
        result2 = AIProcess_SetTargetForPackage(apArg1, apArg2);
        result3 = BSPointerHandleManagerInterface_GetSmartPointer(&apArg1->mbc, &tmp);
        if (tmp != 0)
        {
            goto L_7d;
        }
        result4 = AIProcess_AddToProcedureIndexRunning(apArg1, apArg2, 0 + 1);
    }
    else
    {
        L_7d: ;
        sub = (Object3*)(tmp->m1a == 0x41 ? tmp : 0);
        void* value21;
        if (sub->m300 != 0 && sub->m300->me2 != 0)
        {
            value7 = tmp;
            result5 = Actor_StopAlarmOnActor(apArg2);
            value21 = value7;
        }
        else
        {
            value9 = tmp;
            result6 = Actor_GetCurrentProcessType(sub);
            if ((int)result6 < 1)
            {
                result7 = Actor_IsAlarmed(apArg2);
                if (result7 == 0)
                {
                    result8 = AIProcess_AddToProcedureIndexRunning(apArg1, apArg2, 2);
                    result9 = Actor_RemoveFleeTarget(sub, apArg2);
                }
            }
            result10 = TESObjectREFR_GetDistanceSqFromReference(apArg2, value9, 0, 0, 1);
            void* value19;
            if (result10 > 4e+04f)
            {
                if (apArg1->m10 != 0)
                {
                    result11 = AIProcess_ProcessFollow_High(apArg1, apArg2, 0, apArg3, 1);
                    value22 = (Object5*)value9;
                    goto L_140;
                }
                if (apArg1->m8 != 0)
                {
                    result12 = AIProcess_ProcessFollow_MiddleHigh(apArg1, apArg2, 0, apArg3);
                    value22 = (Object5*)value9;
                    goto L_140;
                }
                result13 = AIProcess_ProcessFollow_Low(apArg1, apArg2);
                value19 = result13;
            }
            else
            {
                result14 = AIProcess_AddToProcedureIndexRunning(apArg1, apArg2, 1);
                value19 = result14;
            }
            value21 = value9;
        }
        value22 = (Object5*)value21;
        L_140: ;
        sub2 = (Object6*)&value22->m20;
        result15 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result15 - 1) & 0x3ff) == 0)
        {
            result16 = sub2->vf1();
        }
    }
}
}   // namespace f4m_140e2f020

// @f4 0x140e30000
// AIProcess::ProcessUseItem_Low_Generic   aiprocess.cpp:4039
namespace f4m_140e30010 {
extern float DAT_142c4b1f0;

void AIProcess_AddToProcedureIndexRunning(void* self, void* arg, int mode);

struct Sub_140e30010
{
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
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual bool unk250(void* arg, int r8, float xmm3, uint8_t stackArg);
};

struct Inner_140e30010
{
    char pad00[0x20];
    uint32_t flags;
};

struct Owner_140e30010
{
    char pad00[0x20];
    Sub_140e30010* sub;
};

bool AIProcess_ProcessUseItem_Low_Generic(Owner_140e30010* self, void* arg)
{
    Sub_140e30010* sub = self->sub;
    if (sub != 0)
    {
        if (!sub->unk250(arg, 0, DAT_142c4b1f0, 0))
        {
            AIProcess_AddToProcedureIndexRunning(self, arg, -1);
            return false;
        }
    }

    if ((uint8_t)(((Inner_140e30010*)self->sub)->flags >> 2) & 1)
        AIProcess_AddToProcedureIndexRunning(self, arg, 1);

    return false;
}
}   // namespace f4m_140e30010

// @f4 0x140e30070
// AIProcess::ProcessAcquire_Low   aiprocess.cpp:4197
namespace f4m_140e30080 {
extern const unsigned BSUntypedPointerHandle_hNull;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESBoundObject {
public:
    bool TestFlag(unsigned bit) const { return ((data.flags >> bit) & 1) != 0; }
    char components[0x128];
    struct { int time; unsigned radius, color, flags; } data;
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR { NiPoint3A Angle, Location; TESBoundObject* pObjectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceComponents[0x90];
    OBJ_REFR data;
};
enum PROCESS_TYPE {};
class Actor : public TESObjectREFR { public: PROCESS_TYPE GetCurrentProcessType() const; };
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;

class PackageTarget {
    friend class AIProcess;
    ObjectHandle GetTargReference() const;
};
class TESPackage : public TESForm {
public:
    bool TestFlag(unsigned bit) const { return ((PackData.iPackFlags >> bit) & 1) != 0; }
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    struct { unsigned iPackFlags; char cPackType; } PackData;
    int GetInitialTargetCount();
    char packageData[24];
    PackageTarget* pPackTarg;
    void* pIdleCollection;
    struct { struct { char dateAndTime[8]; int iDuration; } PSData; } packSched;
    char packageActions[100];
    int ePROCEDURE_TYPE;
};
class AIProcess {
private:
    bool CheckIfHasObject_LowOrMiddleHigh(Actor*, int);
    bool ProcessActivate_Low(Actor*, bool);
    void ProcessEscort_Low(Actor*);
public:
    bool SetTargetForPackage(Actor*);
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor*, int);
private:
    void ProcessAcquire_Low(Actor* apActor) throw();
    void* processLevels[3];
    struct { unsigned lock[2]; TESPackage* pPackage; } CurrentPackage;
    char processState[0x94];
    ObjectHandle hTarget;
};
// src: PC_PDB_2019 0x140e30080
void AIProcess::ProcessAcquire_Low(Actor* apActor) throw() {
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.m_pObject) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    }
    if (sptarget.m_pObject) {
        TESPackage* package = CurrentPackage.pPackage;
        PackageTarget* target = package->pPackTarg;
        if (sptarget.m_pObject && (package->PackData.cPackType == 8 || package->PackData.cPackType == 16)) {
            TESBoundObject* base = sptarget.m_pObject->data.pObjectReference;
            switch (base->cFormType) {
            case 27: case 31: case 32: case 36: case 37: case 39: case 40:
            case 41: case 42: case 45: case 46: case 55: case 65:
                AddToProcedureIndexRunning(apActor, 1);
                return;
            case 34: {
                TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(base);
                if (light && !light->TestFlag(1))
                    AddToProcedureIndexRunning(apActor, 1);
                return;
            }
            }
        }
        if (target && target->GetTargReference().iBits)
            goto checkInventory;
    }
    if (CurrentPackage.pPackage->TestFlag(2)) {
checkInventory:
        int count = 1;
        if (CurrentPackage.pPackage->pPackTarg)
            count = CurrentPackage.pPackage->GetInitialTargetCount();
        if (CheckIfHasObject_LowOrMiddleHigh(apActor, count)) {
            if (!CurrentPackage.pPackage->IsActorAtLocation(apActor, false, -1.0f, false)
                && CurrentPackage.pPackage->PackData.cPackType == 3)
                SetProcedureIndexRunning(0);
            else if (CurrentPackage.pPackage->ePROCEDURE_TYPE == 24 && !CurrentPackage.pPackage->packSched.PSData.iDuration)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
            if (CurrentPackage.pPackage->PackData.cPackType == 2)
                ProcessEscort_Low(apActor);
        } else if (apActor->GetCurrentProcessType() >= 2)
            ProcessActivate_Low(apActor, true);
    } else {
        if (CurrentPackage.pPackage->ePROCEDURE_TYPE == 24)
            AddToProcedureIndexRunning(apActor, 2);
        else
            AddToProcedureIndexRunning(apActor, 1);
    }
}
}   // namespace f4m_140e30080

// @f4 0x140e307a0
// AIProcess::ProcessCustom   aiprocess.cpp:4544
namespace f4m_140e307b0 {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(etMemContextS) {
    etMemContextS = context;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class Actor : public TESForm, public BSHandleRefObject {};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfc - 0x30];
  unsigned char : 3;
  unsigned char bTransporting : 1;
  unsigned char otherFlags[2];
  unsigned char : 4;
  unsigned char bPositioning : 1;
};
extern PlayerCharacter *pPlayer;
extern float DAT_14371c380;
class Calendar;
extern Calendar *DAT_1458d0ac0;
extern char Calendar_GetDay(const Calendar *);
struct BSPathingGoal {
  char targetAndLocation[72];
  float fNormalizedSpeedAtGoal;
};
class PathingRequest {
public:
  virtual ~PathingRequest();
  virtual unsigned GetType() const;
  long uiRefCount;
  char start[0x48 - 0xc];
  BSPathingGoal Goal;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
      delete old;
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class TESCustomPackageData {
public:
  char parameters[58];
  bool bAlwaysRecheckConditions;
};
struct PackageSchedule {
  char start[8];
  int iDuration;
};
class TESPackage : public TESForm {
public:
  char packageData[0x30];
  PackageSchedule packSched;
  TESCustomPackageData *GetCustomPackageData() const;
  bool GetOncePerDay();
  PackageSchedule *GetSchedule() { return &packSched; }
};
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  char runtimeData[0x20];
};
class IProcedure;
class BGSProcessContext;
class IVisitProcedures {
public:
  virtual ~IVisitProcedures() {}
  virtual void Visit(IProcedure *, BGSProcessContext &) const = 0;
};
class BGSVisitProceduresProcess : public IVisitProcedures {
public:
  BGSVisitProceduresProcess() : bMaintainSpeedThroughGoal(false) {}
  virtual void Visit(IProcedure *, BGSProcessContext &) const;
  mutable bool bMaintainSpeedThroughGoal;
};
extern unsigned PathingRequestStopMoving_GetClassType();
extern unsigned PathingRequestRotate_GetClassType();
extern bool Actor_GetCurrentPathingRequest(const Actor *, BSTSmartPointer<PathingRequest> &);
extern bool Actor_GetControllingActor(Actor *, NiPointer<Actor> &);
extern float Actor_GetNormalizedSpeedFromMoveMode(const Actor *, bool, bool);
extern void Actor_SetRunOnceExtraPackage(Actor *, TESPackage *, char);
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  ActorPackage CurrentPackage;
  char processState[0xe6 - 0x48];
  bool InitializingPosition;
  void SetProcedureEvalTimer(float);
  ActorPackage *GetActorPackageThatIsRunning();
  bool VisitProcedureTree(Actor &, ActorPackage &, IVisitProcedures &, float,
                          bool, bool, bool);
  void AddToProcedureIndexRunning(Actor *, int);

private:
  void ProcessCustom(Actor *apActor, bool abNewPackage, bool abPackageDone,
                     float afSeconds) throw();
};
extern float AIProcess_GetProcedureEvalTimer(const AIProcess *);
extern TESPackage *AIProcess_GetRunOncePackage_2(AIProcess *);

// src: PC_PDB_2019 0x140e307b0
void AIProcess::ProcessCustom(Actor *apActor, bool abNewPackage,
                              bool abPackageDone, float afSeconds) throw() {
  MemoryContextScope context(0x70);
  bool evaluate;
  if (abNewPackage || !(AIProcess_GetProcedureEvalTimer(this) > 0.0f) ||
      pPlayer->bPositioning || pPlayer->bTransporting) {
    evaluate = true;
    SetProcedureEvalTimer(DAT_14371c380);
  } else {
    evaluate = false;
  }
  BGSVisitProceduresProcess processVisitor;
  ActorPackage *active = GetActorPackageThatIsRunning();
  bool done = false;
  if (pHigh && active->pPackage) {
    TESCustomPackageData *custom = active->pPackage->GetCustomPackageData();
    if (custom && custom->bAlwaysRecheckConditions)
      evaluate = true;
  }
  if (active && !InitializingPosition)
    done = VisitProcedureTree(*apActor, *active, processVisitor, afSeconds,
                              evaluate, abPackageDone, true);

  BSTSmartPointer<PathingRequest> sppathRequest;
  Actor_GetCurrentPathingRequest(apActor, sppathRequest);
  if (sppathRequest.pPtr) {
    unsigned type = sppathRequest.pPtr->GetType();
    if (processVisitor.bMaintainSpeedThroughGoal && type != PathingRequestStopMoving_GetClassType() &&
        type != PathingRequestRotate_GetClassType()) {
      NiPointer<Actor> spactor;
      Actor_GetControllingActor(apActor, spactor);
      sppathRequest.pPtr->Goal.fNormalizedSpeedAtGoal =
          Actor_GetNormalizedSpeedFromMoveMode(spactor.ptr, false, false);
    }
  }
  if (!abPackageDone && done && GetActorPackageThatIsRunning() == active) {
    TESPackage *runOnce = AIProcess_GetRunOncePackage_2(this);
    TESPackage *package = runOnce ? runOnce : CurrentPackage.pPackage;
    if (package && package->GetOncePerDay() &&
        (!package->GetSchedule() || !package->GetSchedule()->iDuration))
      Actor_SetRunOnceExtraPackage(apActor, package,
                    static_cast<char>(Calendar_GetDay(DAT_1458d0ac0)));
    AddToProcedureIndexRunning(apActor, 1);
  }
}
}   // namespace f4m_140e307b0

// @f4 0x140e31cc0
// <lambda_643ddb6fe58234b93605e161defd9e4b>::operator()   aiprocess.cpp:2219
namespace f4m_140e31cd0 {
// src: PC_PDB_2019 0x140e31cd0

class TESObjectCELL;
class TESWorldSpace;

// src: modding community (NiRefObject)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (BSHandleRefObject: the low 10 bits of the count are references)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRefObject.DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: RTTI and reference layout
class TESObjectREFR
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();

    TESWorldSpace* GetWorldspace() throw();
    const NiPoint3& GetPosition() const { return location; }
    TESObjectCELL* GetParentCell() const { return parentCell; }

    // The rest of the form data is opaque here.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    BSHandleRefObject handleRefObject;

private:
    // Opaque reference subobjects and state preceding the parent cell.
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;
    uint64_t : 64;

    TESObjectCELL* parentCell;
    NiPoint3 rotation;
    uint32_t : 32;
    NiPoint3 location;
};

// src: PC_PDB_2019 (INTERACTION_EXIT)
enum INTERACTION_EXIT
{
    INTERACTION_EXIT_NORMAL,
    INTERACTION_EXIT_FAST,
    INTERACTION_EXIT_INSTANT
};

class Actor : public TESObjectREFR
{
public:
    virtual void Unk198();
    virtual float GetHeading() const throw();

    bool Dismount(INTERACTION_EXIT eExit) throw();
    void WarpTo(const NiPoint3& rkPos, float fAngleZ, float fAngleX, TESObjectCELL* pCell, TESWorldSpace* pWorld,
                bool bResetWeapon, bool bUpdate3D, bool bResetAI) throw();
};

class PlayerCharacter;
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;   // the player

// src: PC_PDB_2019 (RefrInteraction, intrusive count after the vtable)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();

    bool GetActor(NiPointer<Actor>& rspActor) const throw();

    volatile long refCount;
};

// src: PC_PDB_2019 (BSTSmartPointer with BSTSmartPointerIntrusiveRefCount)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs);
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && _InterlockedDecrement(&pOld->refCount) == 0)
            delete pOld;
    }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop,
        kContinue
    };
}

// The lambda's closure: it captures the reference by reference.
struct WarpRiderClosure
{
    Actor*& mount;
    BSContainer::ForEachResult lambda_643ddb6f_op_call(BSTSmartPointer<RefrInteraction> aspInteraction) const throw();
};

BSContainer::ForEachResult WarpRiderClosure::lambda_643ddb6f_op_call(BSTSmartPointer<RefrInteraction> aspInteraction) const throw()
{
    NiPointer<Actor> sprider;
    if (aspInteraction != 0 && aspInteraction->GetActor(sprider))
    {
        Actor* pRider = sprider;
        if (pRider == (Actor*)TESObjectREFR_pPlayerRefr)
        {
            pRider->Dismount(INTERACTION_EXIT_INSTANT);
        }
        else
        {
            pRider->WarpTo(mount->GetPosition(), mount->GetHeading(), 0.0f, mount->GetParentCell(),
                           mount->GetWorldspace(), false, true, false);
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_140e31cd0

// @f4 0x140e31e60
// <lambda_0eda5ac67da2e42e8ae098c9020b6972>::operator()   aiprocess.cpp:2584
namespace f4m_140e31e70 {
extern "C" void EquippedWeaponData_ReleaseSounds(void* self, int value);
extern "C" void AIProcess_NotifyInventoryEvent(void* self, void* data);

struct Cls_140e31e70 {
    void* unk00;
    uint8_t unk08[0x10];
    uint32_t unk18;
    uint8_t unk1c[0x04];
    void* unk20;
};

extern "C" int lambda_0eda5ac6_op_call(void* self, Cls_140e31e70* arg)
{
    void* p = *reinterpret_cast<void**>(arg);
    void* rdi = *reinterpret_cast<void**>(self);
    if (*reinterpret_cast<uint8_t*>(static_cast<uint8_t*>(p) + 0x1a) == 0x2b) {
        EquippedWeaponData_ReleaseSounds(arg->unk20, 0);
        uint32_t v = arg->unk18;
        struct {
            uint32_t a;
            uint32_t b;
        } local;
        local.a = 0;
        local.b = v;
        AIProcess_NotifyInventoryEvent(rdi, &local);
    }
    return 1;
}
}   // namespace f4m_140e31e70

// @f4 0x140e32250
// <lambda_207bcdb486faa7dbf76e5393ec3bcc08>::operator()   tesobjectrefr.h:1015
namespace f4m_140e32260 {
class TESForm;

struct ContainerEntry {
    uint32_t count;
    TESForm* form;
};

struct InventoryStack {
    void* dispatch;
    uint64_t referenceState;
    InventoryStack* next;
    void* extraData;
    uint32_t count;
};

struct InventoryItem {
    TESForm* object;
    InventoryStack* stack;
};

struct PackageObjectQuery {
    void* location;
    uint32_t type;
};

struct PackageObjectSearch {
    const PackageObjectQuery* query;
    bool found;
};

struct SearchContainerEntry {
    InventoryItem& item;
    PackageObjectSearch& search;
};

bool BGSInventoryItem_IsEquipped(const InventoryItem* item, uint32_t stackIndex);
bool TESPackage_FormMatchesPackageObjectType(TESForm* form, uint32_t type);

uint32_t lambda_207bcdb4_op_call(SearchContainerEntry* visitor, const ContainerEntry* entry)
{
    uint32_t result = 1;
    if (entry) {
        InventoryItem& item = visitor->item;
        TESForm* form = entry->form;
        uint32_t count = entry->count;
        item.object = form;
        if (item.stack) {
            if (count < result)
                count = result;
            item.stack->count = count;
        }

        InventoryItem& current = visitor->item;
        PackageObjectSearch& search = visitor->search;
        if (!BGSInventoryItem_IsEquipped(&current, 0)) {
            uint32_t type = search.query->type;
            if (type)
                TESPackage_FormMatchesPackageObjectType(current.object, type);
        }
        result = !search.found;
    }
    return result;
}
}   // namespace f4m_140e32260

// @f4 0x140e326d0
// Find<EquippedItem,`anonymous namespace'::SearchEquippedItemsFunctor,BSTArrayHeapAllocator,BGSEquipSlot const *>   bstarrayalg.h:197
namespace f4m_140e326e0 {
extern "C" bool BGSEquipSlot_CheckForSlotConflict(void* a, void* b);

struct Cls_140e326e0 {
    void* unk00;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" uint32_t Find_f(Cls_140e326e0* self, void** key, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (i < count) {
        uint64_t offset = static_cast<uint64_t>(i) * 0x28;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* table = self->unk00;
            void* k = *key;
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(table) + offset + 0x10);
            if (BGSEquipSlot_CheckForSlotConflict(item, k)) {
                idx = i;
            }
            ++i;
            offset += 0x28;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_140e326e0

// @f4 0x140e32750
// Find<EquippedItem,`anonymous namespace'::SearchEquippedItemsFunctor,BSTArrayHeapAllocator,EquippedItem>   bstarrayalg.h:197
namespace f4m_140e32760 {
class TESBoundObject;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance {
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    EquippedItemData* spData;
};
extern bool BGSEquipSlot_CheckForSlotConflict(const BGSEquipSlot*, const BGSEquipSlot*);
namespace {
struct SearchEquippedItemsFunctor {
    bool operator()(const EquippedItem& item, const EquippedItem& value) const {
        return item.Item.object == value.Item.object &&
            (!value.pEquipSlot || BGSEquipSlot_CheckForSlotConflict(item.pEquipSlot, value.pEquipSlot));
    }
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

template<class T, class F, class Allocator, class V>
// src: PC_PDB_2019 0x140e32760
unsigned Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find<EquippedItem, SearchEquippedItemsFunctor, BSTArrayHeapAllocator, EquippedItem>(
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>&, const EquippedItem&, unsigned, const SearchEquippedItemsFunctor&);
}   // namespace f4m_140e32760

// @f4 0x140e327e0
// Find<EquippedItem,<lambda_a76ce8731bdd3bd38df990a36086b098>,BSTArrayHeapAllocator,BGSEquipIndex>   bstarrayalg.h:197
namespace f4m_140e327f0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt18Stride28FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 10 + 6] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e327f0

// @f4 0x140e32960
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_0eda5ac67da2e42e8ae098c9020b6972> >   bstarray.h:700
namespace f4m_140e32970 {
struct Node_140e32970 {
    char pad[0x1a];
    uint8_t type;
};

struct Entry_140e32970 {
    Node_140e32970* node;   // 0x00
    char pad[0x10];
    uint32_t id;            // 0x18
    uint32_t pad2;
    void* target;           // 0x20
};

struct EntryArray_140e32970 {
    Entry_140e32970* data;
    uint64_t cap;
    uint32_t size;

    Entry_140e32970* begin() { return size == 0 ? 0 : data; }
    Entry_140e32970* end() { return size == 0 ? 0 : data + size; }
};

struct Request_140e32970 {
    uint32_t kind;
    uint32_t id;
};

void EquippedWeaponData_ReleaseSounds(void* target, uint32_t flags);
void AIProcess_NotifyInventoryEvent(void* context, Request_140e32970* req);

int BSTArray_ForEach(EntryArray_140e32970* self, void** context)
{
    Entry_140e32970* it = self->begin();
    Entry_140e32970* last = self->end();
    for (; it != last; ++it) {
        void* ctx = *context;
        if (it->node->type == 0x2b) {
            EquippedWeaponData_ReleaseSounds(it->target, 0);
            Request_140e32970 req;
            req.kind = 0;
            req.id = it->id;
            AIProcess_NotifyInventoryEvent(ctx, &req);
        }
    }
    return 1;
}
}   // namespace f4m_140e32970

// @f4 0x140e32a80
// BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_643ddb6fe58234b93605e161defd9e4b> >   bstarray.h:700
namespace f4m_140e32a90 {
// BSTArray_ForEach_3: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t lambda_643ddb6f_op_call(void* visitor, NiPointer<RefCounted> entry);

uint32_t BSTArray_ForEach_3(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return lambda_643ddb6f_op_call(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140e32a90

// @f4 0x140e32b20
// ExtraInteraction::ForEach<<lambda_643ddb6fe58234b93605e161defd9e4b> >   extradataobjects.h:3379
namespace f4m_140e32b30 {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock ExtraInteraction_Lock;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void BSTArray_ForEach_3(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void ExtraInteraction_ForEach(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&ExtraInteraction_Lock);
    BSTArray_ForEach_3(owner->part, argument);
}
}   // namespace f4m_140e32b30

// @f4 0x140e32d10
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::EvaluateInventoryFunctor>   bstarray.h:688
namespace f4m_140e32d20 {
struct Form_140e32d20;

struct ItemStack_140e32d20
{
    Form_140e32d20* form;
    uint64_t state;
};

struct StackArray_140e32d20 : BSTArrayHeapAllocator, BSTArrayBase
{
    ItemStack_140e32d20* begin() { if (size == 0) return 0; return static_cast<ItemStack_140e32d20*>(data); }
    ItemStack_140e32d20* end() { if (size == 0) return 0; return static_cast<ItemStack_140e32d20*>(data) + size; }
    int BSTArray_ForEach_6(struct VisitState_140e32d20* visitor);
};

struct ItemRequirements_140e32d20
{
    char pad00[8];
    uint32_t expected;                // 0x08
};

struct VisitState_140e32d20
{
    ItemRequirements_140e32d20* required;
    bool found;                     // 0x08
};

bool BGSInventoryItem_IsEquipped(const ItemStack_140e32d20* stack, unsigned index);
bool TESPackage_FormMatchesPackageObjectType(Form_140e32d20* a, uint32_t b);

int StackArray_140e32d20::BSTArray_ForEach_6(VisitState_140e32d20* visitor)
{
    ItemStack_140e32d20* it = begin();
    ItemStack_140e32d20* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (!BGSInventoryItem_IsEquipped(it, 0) && visitor->required->expected)
            TESPackage_FormMatchesPackageObjectType(it->form, visitor->required->expected);
        result = visitor->found == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32d20

// @f4 0x140e32ed0
// TESContainer::ForEachContainerObject<<lambda_207bcdb486faa7dbf76e5393ec3bcc08> >   tescontainer.h:183
namespace f4m_140e32ee0 {
extern bool BGSInventoryItem_IsEquipped(const void* item, uint32_t stackIndex);
extern bool TESPackage_FormMatchesPackageObjectType(void* form, uint32_t packageObjectType);

struct ContainerObject
{
    uint32_t uiCount;
    void* pObject;
};

struct InventoryStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiCount;
};

struct InventoryItem
{
    void* pObject;
    InventoryStack* pStack;
};

struct PackageTarget
{
    uint64_t unk00;
    uint32_t uiObjectType;
};

struct VisitorState
{
    PackageTarget* pTarget;
    bool bFound;
};

struct ContainerVisitor
{
    InventoryItem* pItem;
    VisitorState* pState;

    uint32_t operator()(ContainerObject* pObject) const
    {
        uint32_t result = 1;
        if (pObject)
        {
            InventoryItem* item = pItem;
            uint32_t count = pObject->uiCount;
            item->pObject = pObject->pObject;
            InventoryStack* stack = item->pStack;
            if (stack)
            {
                if (count < 1)
                    count = 1;
                stack->uiCount = count;
            }

            InventoryItem* checkItem = pItem;
            VisitorState* state = pState;
            if (!BGSInventoryItem_IsEquipped(checkItem, 0))
            {
                uint32_t objectType = state->pTarget->uiObjectType;
                if (objectType != 0)
                {
                    TESPackage_FormMatchesPackageObjectType(checkItem->pObject, objectType);
                }
            }
            result = state->bFound == false ? 1 : 0;
        }
        return result;
    }
};

struct TESContainer
{
    void* pVtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    uint32_t TESContainer_ForEachContainerObject(const ContainerVisitor& arFunc);
};

// src: PC_PDB_2019 0x140e32ee0
uint32_t TESContainer::TESContainer_ForEachContainerObject(const ContainerVisitor& arFunc)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        result = arFunc(pContainerObjectsA[i]);
        if (result != 1)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_140e32ee0

// @f4 0x140e33620
// `anonymous namespace'::EvaluateGenericLocation_Results::EvaluateGenericLocation_Results   aiprocess.cpp:751
namespace f4m_140e33630 {
struct Object;

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned int u20;
	char pad24[0x4];
	Member28_Object k28;
	unsigned __int64 u30;
	unsigned __int64 u38;
};

void BSTArrayBase_ctor(void*);

Object* EvaluateGenericLocation_Results_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	apThis->u18 = 0;
	apThis->u20 = 0;
	BSTArrayBase_ctor(&apThis->k28);
	apThis->u30 = 0;
	apThis->u38 = 0;
	return apThis;
}
}   // namespace f4m_140e33630

// @f4 0x140e33820
// `anonymous namespace'::EvaluateGenericLocation_Results::~EvaluateGenericLocation_Results
namespace f4m_140e33830 {
// src: RTTI (BSTArrayAllocatorFunctor<BSScrapArrayAllocator>): the allocator of scrap-heap arrays.
class BSScrapArrayAllocator {
public:
    void* heap;         // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

// src: reasoned name. A scrap-heap array, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: reasoned name. An object with a scrap-heap array at +0x10.
struct ScrapArrayOwner10 {
    char unk00[0x10];
    ScrapArrayParts array;  // 10
};

void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);  // frees the scrap block
void BSTArrayBase_dtor(BSTArrayBase* base);                // BSTArrayBase's destructor

// src: reasoned name (the array member's destructor, written out). Frees the block, empties the array and destroys
// the base part.
void EvaluateGenericLocation_Results_dtor(ScrapArrayOwner10* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_140e33830

// @f4 0x140e33950
// AIProcessPriv::AddIfHelper::operator()   aiprocess.cpp:1888
#pragma push_macro("MemoryManager_140e33960")
namespace f4m_140e33960 {
// addr: 0x140e33960
// src: AIProcessPriv_AddIfHelper_op_call PC_PDB_2019 0x140e33960, add matching inventory item to acquire results

struct Rec_140e33960
{
    volatile long refCount;
};

struct Stack_140e33960
{
    char pad[0x18];
    Rec_140e33960* pRecord;
};

struct Item_140e33960
{
    void* pObject;
    Stack_140e33960* spStack;
};

struct Entry_140e33960
{
    uint32_t handle;       // +0x00
    char pad0[4];
    void* pObject;         // +0x08
    uint32_t count;        // +0x10
    uint32_t maxCount;     // +0x14
    Rec_140e33960* pRecord;// +0x18
    uint32_t field20;      // +0x20
    uint8_t fa;
    uint8_t fb;
};

struct Results_140e33960
{
    char pad0[0x10];
    uint32_t objectType;   // +0x10
    char pad1[4];
    void* pForm;           // +0x18
    char pad2[8];
    char objectsToAcquire[8]; // +0x28
};

struct Helper_140e33960
{
    Results_140e33960* pResults;
    uint32_t hRef;
};

#define MemoryManager_140e33960 MemoryManager
class MemoryManager_140e33960
{
    friend uint32_t AIProcessPriv_AddIfHelper_op_call(Helper_140e33960*, Item_140e33960*);
public:
    void Deallocate(void* p, bool b);
protected:
    static void UpdateInitState(char* buffer, unsigned int* fence);
};

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern "C" bool TESPackage_FormMatchesPackageObjectType(void* pForm, uint32_t type);
extern "C" uint32_t BGSInventoryItem_SumStackCounts(Item_140e33960* item);
extern "C" uint32_t BSTArray_Add_3(void* arr, Entry_140e33960* e);
extern "C" void ExtraDataList_dtor(Rec_140e33960* r);

uint32_t AIProcessPriv_AddIfHelper_op_call(Helper_140e33960* self, Item_140e33960* item)
{
    Results_140e33960* r = self->pResults;
    if (!(r->objectType && TESPackage_FormMatchesPackageObjectType(item->pObject, r->objectType)) &&
        !(self->pResults->pForm && self->pResults->pForm == item->pObject) &&
        (self->pResults->objectType || self->pResults->pForm))
        return 1;

    Entry_140e33960 e;
    e.pRecord = 0;
    e.pObject = item->pObject;
    e.fa = 0;
    e.fb = 0;
    e.maxCount = 0x7fffffff;
    e.field20 = 2;
    e.handle = self->hRef;
    e.count = BGSInventoryItem_SumStackCounts(item);
    if (Rec_140e33960* p = item->spStack->pRecord)
    {
        _InterlockedIncrement(&p->refCount);
        e.pRecord = p;
    }
    BSTArray_Add_3(self->pResults->objectsToAcquire, &e);
    if (Rec_140e33960* q = e.pRecord)
    {
        if (_InterlockedDecrement(&q->refCount) == 0)
        {
            Rec_140e33960* q2 = e.pRecord;
            ExtraDataList_dtor(q2);
            if (DAT_1438cce00 != 2)
                MemoryManager_140e33960::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            ((MemoryManager_140e33960*)DAT_1438cc980)->Deallocate(q2, false);
        }
    }
    return 1;
}
}   // namespace f4m_140e33960
#pragma pop_macro("MemoryManager_140e33960")

// @f4 0x140e33dc0
// BGSVisitProceduresInitActorAnimPose::`scalar deleting destructor'
namespace f4m_140e33dd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIVisitProcedures@@)
class IVisitProcedures {
public:
    virtual ~IVisitProcedures() {}
};

// src: RTTI (.?AVBGSVisitProceduresInitActorAnimPose@@)
class BGSVisitProceduresInitActorAnimPose : public IVisitProcedures {
public:
    virtual ~BGSVisitProceduresInitActorAnimPose() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of BGSVisitProceduresInitActorAnimPose's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* BGSVisitProceduresInitActorAnimPose::ScalarDeletingDestructor(unsigned int flags)
{
    this->BGSVisitProceduresInitActorAnimPose::~BGSVisitProceduresInitActorAnimPose();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_140e33dd0

// @f4 0x140e34600
// BSSimpleList<ObjectstoAcquire *>::Remove   bssimplelist.inl:125
namespace f4m_140e34610 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_Remove(ListNode* list, void* const* item, NodeDeleter deleter, void* context)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (deleter)
                deleter(second, context);
            else
            {
                BSSimpleList_RemoveAll(second, 0);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (deleter)
            deleter(node, context);
        else
        {
            BSSimpleList_RemoveAll(node, 0);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, node, false);
        }
    }
}
}   // namespace f4m_140e34610

// @f4 0x142aa7d00
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142aa7d10 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7d10()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa7d10

// @f4 0x142aa7d90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa7da0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa7da0

// @f4 0x142aa7da0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa7db0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa7db0

// @f4 0x142bdf440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdf450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdf450

// @f4 0x142bdf450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdf460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdf460
