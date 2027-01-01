#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1406e2440
// BGSProcedureGuardExecState::ProcessHigh   bgsprocedureguard.cpp:483
namespace f4m_1406e2450 {
class Actor;
class BGSKeyword;
class IAIWorldLocation;
class PackageTarget;
class TESObjectREFR;
class TESQuest;

// src: field locations inferred from the reference and actor layouts.
template <size_t Words>
struct UnmappedObjectState
{
    uint64_t : 64;
    UnmappedObjectState<Words - 1> remainder;
};

template <>
struct UnmappedObjectState<1>
{
    uint64_t : 64;
};

// src: modding community, with the reference count mask inferred from its use.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    bool HasReferences() const { return (refCount & 0x3ff) != 0; }
    void IncRef() { _InterlockedIncrement(&refCount); }

    void DecRef()
    {
        const unsigned long remaining = static_cast<unsigned long>(_InterlockedExchangeAdd(&refCount, -1)) - 1;
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

// src: PC_PDB_2019 0x14000aac0.
extern unsigned int BSUntypedPointerHandle_hNull;

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : handle(BSUntypedPointerHandle_hNull) {}

private:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}


private:
    Handle handle;
};

class HandleManager;

template <class T, class Manager = HandleManager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* object);

    static BSPointerHandle<T> GetHandle(T* object);
};

template <>
BSPointerHandle<TESObjectREFR>
BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(TESObjectREFR* object);

template <class T, class Manager>
BSPointerHandle<T> BSPointerHandleManagerInterface<T, Manager>::GetHandle(T* object)
{
    if (!object->HasReferences())
        return BSPointerHandle<T>();
    return CreateHandle(object);
}

// src: checks whether the actor has the target's keyword link.
inline bool HasLinkedTarget(Actor* actor, const PackageTarget* target);

// src: PC_PDB_2019 0x14008b660 and 0x1400975b0.
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetContainerReferenceHandle() const;
    void AddGuard(Actor* guard, uint64_t guardTime, bool hostile);
};

// src: modding community. Unknown virtual slots and state retain their positions.
class TESForm
{
public:
    virtual ~TESForm();
    virtual void UnmappedFormFunction01();
    virtual void UnmappedFormFunction02();
    virtual void UnmappedFormFunction03();
    virtual void UnmappedFormFunction04();
    virtual void UnmappedFormFunction05();
    virtual void UnmappedFormFunction06();
    virtual void UnmappedFormFunction07();
    virtual void UnmappedFormFunction08();
    virtual void UnmappedFormFunction09();
    virtual void UnmappedFormFunction10();
    virtual void UnmappedFormFunction11();
    virtual void UnmappedFormFunction12();
    virtual bool AddChange(int flags);

private:
    UnmappedObjectState<3> formState;
};

// src: PC_PDB_2019 0x140481000. The extra data location follows from its use.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

private:
    UnmappedObjectState<26> referenceState;

public:
    ExtraDataList* extraList;
};

namespace GuardUtils
{
    struct FindActorToWarn;
}

// src: PC_PDB_2019 0x1406e3240, 0x140e2a2a0 and 0x140e760d0.
class AIProcess
{
public:
    template <class Visitor>
    void ForEachActorKnowledge(Visitor& visitor);

    void SetTarget(Actor* actor, BSPointerHandle<TESObjectREFR> target);
    void SetHostileGuard(bool hostile);
};

// src: PC_PDB_2019 0x140d806e0. The current process location follows from its use.
class Actor : public TESObjectREFR
{
public:
    void InitiateImmediateWarningGuardPackage(BSPointerHandle<Actor> warnedActor,
        const IAIWorldLocation* warnAndAttackArea, BSPointerHandle<TESObjectREFR> guardedRef,
        PackageTarget* suspiciousOf, const IAIWorldLocation* warnFromLoc,
        const IAIWorldLocation* warnOnlyArea, const IAIWorldLocation* attackImmediatelyArea);

private:
    UnmappedObjectState<63> actorState;

public:
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140729520 and 0x140729550. Enumerator names reflect the target checks.
enum PACK_TARG_TYPE
{
    kTargetNone = -1,
    kTargetObject = 1,
    kTargetObjectType = 2,
    kTargetLinkedReference = 3
};

enum PACKAGE_OBJECT_TYPE
{
    kObjectTypeNone
};

class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};

int Actor_GetProcessLevel(Actor* actor);
const void* PackageTarget_GetTargObject(const PackageTarget* target);
BGSKeyword* PackageTarget_GetTargLinkedRefKeyword(const PackageTarget* target);
bool AIProcess_GetHostileGuard(const AIProcess* process);

inline bool HasLinkedTarget(Actor* actor, const PackageTarget* target)
{
    return actor->GetLinkedRef(PackageTarget_GetTargLinkedRefKeyword(target)) != nullptr;
}

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = nullptr) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRef();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRef();
    }
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject) {
            T* pOld = m_pObject;
            if (arPointer.m_pObject)
                arPointer.m_pObject->IncRef();
            m_pObject = arPointer.m_pObject;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

 __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& result);
 __declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_2(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& result);

inline NiPointer<TESObjectREFR> GetRefSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spResult;
    BSPointerHandleManagerInterface_GetSmartPointer_2(arHandle, spResult);
    return spResult;
}

// src: the location tests the actor and supplies the guarded reference.
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void UnmappedLocationFunction01();
    virtual void UnmappedLocationFunction02();
    virtual bool IsRefAt(TESObjectREFR* reference) const;
    virtual void UnmappedLocationFunction04();
    virtual void UnmappedLocationFunction05();
    virtual void UnmappedLocationFunction06();
    virtual void UnmappedLocationFunction07();
    virtual void UnmappedLocationFunction08();
    virtual void UnmappedLocationFunction09();
    virtual void UnmappedLocationFunction10();
    virtual void UnmappedLocationFunction11();
    virtual void UnmappedLocationFunction12();
    virtual void UnmappedLocationFunction13();
    virtual void UnmappedLocationFunction14();
    virtual void UnmappedLocationFunction15();
    virtual void UnmappedLocationFunction16();
    virtual void UnmappedLocationFunction17();
    virtual BSPointerHandle<TESObjectREFR> GetReference() const;
};

// src: PC_PDB_2019 0x1406a2310 and 0x1406a2610.
namespace GuardUtils
{
    struct FindActorToWarn
    {
        bool CheckSuspicions(Actor* actor);

        UnmappedObjectState<3> searchState;
        Actor* actorToWarn;
        UnmappedObjectState<6> locationState;
    };
}

void GuardUtils_FindActorToWarn_ctor(GuardUtils::FindActorToWarn* functor, Actor& guard, TESQuest* quest,
    TESObjectREFR* guardedRef, PackageTarget* suspiciousOf, TESObjectREFR* warningTarget,
    const IAIWorldLocation* warnOnlyArea, const IAIWorldLocation* warnAndAttackArea,
    const IAIWorldLocation* attackImmediatelyArea);

// src: PC_PDB_2019 0x140717070. The guard and quest offsets follow from their use.
class BGSProcessParams
{
public:
    Actor& rActor;
    TESQuest* quest;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
};

// src: PC_PDB_2019 0x1406e2450.
class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureGuardExecState : public IProcedureTreeExecState
{
public:
    void ProcessHigh(BGSProcessContext& arContext) const;

    const IAIWorldLocation* pWarnOnlyArea;
    const IAIWorldLocation* pWarnAndAttackArea;
    const IAIWorldLocation* pAttackImmediatelyArea;
    const IAIWorldLocation* pWarnFromLoc;
    PackageTarget* pSuspiciousOf;
};

extern uint64_t DAT_145b5b6d8;
extern Actor* pPlayer;

// src: PC_PDB_2019 0x1406e2450.
void BGSProcedureGuardExecState::ProcessHigh(BGSProcessContext& arContext) const
{
    Actor* guard = &arContext.rParams.rActor;
    AIProcess* process = guard->currentProcess;
    if (!process || Actor_GetProcessLevel(guard) != 0 || !pWarnAndAttackArea->IsRefAt(guard))
        return;

    PackageTarget* suspiciousOf = pSuspiciousOf;
    if (suspiciousOf) {
        const PACK_TARG_TYPE type = suspiciousOf->GetTargType();
        if (type == kTargetNone ||
            (type == kTargetObject && !PackageTarget_GetTargObject(pSuspiciousOf)) ||
            (type == kTargetObjectType && pSuspiciousOf->GetTargObjectType() == kObjectTypeNone) ||
            (type == kTargetLinkedReference && !HasLinkedTarget(&arContext.rParams.rActor, pSuspiciousOf))) {
            suspiciousOf = nullptr;
        }
    }

    BSPointerHandle<TESObjectREFR> hguardedRef = pWarnAndAttackArea->GetReference();
    NiPointer<TESObjectREFR> spguardedRef;
    BSPointerHandleManagerInterface_GetSmartPointer(hguardedRef, spguardedRef);
    if (spguardedRef) {
        NiPointer<TESObjectREFR> spholder =
            GetRefSmartPointer(spguardedRef->extraList->GetContainerReferenceHandle());
        if (spholder) {
            spguardedRef = spholder;
            process->SetTarget(guard,
                BSPointerHandleManagerInterface<TESObjectREFR>::GetHandle(spguardedRef));
        }
        spguardedRef->extraList->AddGuard(guard, DAT_145b5b6d8, false);
        spguardedRef->AddChange(INT32_MIN);
    }

    GuardUtils::FindActorToWarn functor;
    GuardUtils_FindActorToWarn_ctor(&functor, *guard, arContext.rParams.quest, spguardedRef,
        suspiciousOf, nullptr, pWarnOnlyArea, pWarnAndAttackArea, pAttackImmediatelyArea);
    process->ForEachActorKnowledge(functor);
    if (!AIProcess_GetHostileGuard(process) && functor.CheckSuspicions(pPlayer))
        process->SetHostileGuard(true);

    if (functor.actorToWarn) {
        BSPointerHandle<Actor> hwarnedActor =
            BSPointerHandleManagerInterface<Actor>::GetHandle(functor.actorToWarn);
        guard->InitiateImmediateWarningGuardPackage(hwarnedActor, pWarnAndAttackArea, hguardedRef,
            suspiciousOf, pWarnFromLoc, pWarnOnlyArea, pAttackImmediatelyArea);
    }
}
}   // namespace f4m_1406e2450

// @f4 0x1406e3a90
// BSTDerivedCreator<BGSProcedureGuard,IProcedure>::Create   bstcreatefactory.h:110
namespace f4m_1406e3aa0 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray_1406e3aa0
{
    UnkArray_1406e3aa0()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406e3aa0
{
    UnkList_1406e3aa0() { unk18 = false; }

    UnkArray_1406e3aa0 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406e3aa0 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureGuard : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureGuard();
};

BGSProcedureBase* BSTDerivedCreator_Create()
{
    return new BGSProcedureGuard();
}
}   // namespace f4m_1406e3aa0

// @f4 0x1406e3b30
// BSTDerivedCreator<BGSProcedureGuardArea,IProcedure>::Create   bstcreatefactory.h:110
namespace f4m_1406e3b40 {
extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray_1406e3b40
{
    UnkArray_1406e3b40()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct UnkList_1406e3b40
{
    UnkList_1406e3b40() { unk18 = false; }

    UnkArray_1406e3b40 unk00;
    bool unk18;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    UnkList_1406e3b40 unk08;
    uint32_t unk28;
    uint64_t unk30;
};

class BGSProcedureGuardArea : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureGuardArea();
};

BGSProcedureBase* BSTDerivedCreator_Create_2()
{
    return new BGSProcedureGuardArea();
}
}   // namespace f4m_1406e3b40
