#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "AITimer.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiRefObject.h"
#include <new>
#include <float.h>
#include <string.h>
#include "BSPathingLocation.h"
#include "BSSpinLock.h"

// @f4 0x1408460c0
// CombatProblematicTargets::Update   combatbehaviorchargingmovement.cpp:328
namespace f4m_1408460d0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (CombatProblematicTargets: the targets at 0)
class CombatProblematicTargets
{
public:
    class Target
    {
    public:
        unsigned int hTarget;
        float fExpireTime;
    };

    void Update();

    BSTArray<Target> Targets;
};

extern float AITimer_fTimer;   // the current combat time

// Drops the targets whose time ran out.
// src: PC_PDB_2019 0x1408460d0
void CombatProblematicTargets::Update()
{
    Targets.ConditionalRemove([](const Target& arTarget, bool& rbRemove) -> BSContainer::ForEachResult
    {
        if (!(arTarget.fExpireTime - AITimer_fTimer > 0.0f))
            rbRemove = true;
        return BSContainer::Continue;
    }, false);
}
}   // namespace f4m_1408460d0

// @f4 0x1408461c0
// CombatProblematicTargets::SaveGame   combatbehaviorchargingmovement.cpp:339
namespace f4m_1408461d0 {
class HandleManager;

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

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BGSSaveGameBuffer; its members are not used here)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09c70
    void SaveVariableSizedValue(unsigned int auiValue);
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// src: PC_PDB_2019 (BGSSaveFormBuffer: its BGSSaveGameBuffer base is at 0; its own members are not used here)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PC_PDB_2019 (AITimeStamp; 4 bytes, as CombatProblematicTargets::Target is 8 bytes with the stamp at 04)
// src: reasoned layout (the time it was stamped at)
class AITimeStamp
{
public:
    // src: PC_PDB_2019 0x140e8f180
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

    float fTime;                // 00
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatProblematicTargets, 0x18 bytes: the targets array at 00)
class CombatProblematicTargets
{
public:
    // src: PC_PDB_2019 (CombatProblematicTargets::Target, 8 bytes)
    // src: reasoned names (the reference handle at 00, when it became problematic at 04)
    struct Target
    {
        BSPointerHandle<TESObjectREFR> hTarget;     // 00
        AITimeStamp Timestamp;                      // 04
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    BSTArray<Target> Targets;                       // 00
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 0x1408461d0
void CombatProblematicTargets::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    // Save the number of problematic targets.
    // Q14: the count is read behind a test of the array's address; reading Targets.GetSize() directly compiles
    // to different code (no test, other saved registers).
    const BSTArray<Target>* pTargets = &Targets;
    uint32_t uiCount = pTargets ? Targets.GetSize() : 0;
    apSaveGameBuffer->SaveVariableSizedValue(uiCount);
    // Save each target as the form ID of the reference its handle refers to, then the time it was stamped.
    for (uint32_t i = 0; i < uiCount; ++i) {
        // Q14: the element is bound to a reference first; handing Targets[i].hTarget straight to the lookup
        // compiles to different code (other saved registers and a longer loop body).
        const Target& rTarget = (*pTargets)[i];
        {
            // The reference is dropped before the time stamp is saved.
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(rTarget.hTarget));
            apSaveGameBuffer->SaveFormID(spref, 0);
        }
        rTarget.Timestamp.SaveGame(apSaveGameBuffer);
    }
}
}   // namespace f4m_1408461d0

// @f4 0x140847020
// CombatBehaviorContextChargingMovement::CalcSideswipeChance   combatbehaviorchargingmovement.cpp:862
namespace f4m_140847030 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? BSUntypedPointerHandle_hNull : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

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

    static CombatController* GetCurrentCombatController();
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158

    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// The AI clock the timers measure against (bss, runtime-updated).
extern float AITimer_fTimer;

class AITimeStamp {
public:
    float GetTimeUntil() const { return fTime - AITimer_fTimer; }

    float fTime;
};

// CombatAIFormulas::CalcSprintChargeProbability (pack callee name); returns the attacker's combat style float at +0x90.
float CombatAIFormulas_CalcFlipThrowProbability(Actor* apActor);
// CombatAIFormulas::CalcSprintChargeProbability (pack callee name); returns the attacker's combat style float at +0x94.
float CombatAIFormulas_CalcSprintChargeProbability(Actor* apActor);
// CombatAIFormulas::CalcDisengageProbability (pack callee name); returns the attacker's combat style float at +0x98.
float CombatAIFormulas_CalcSideswipeProbability(Actor* apActor);

class CombatBehaviorContextCloseMovement {
public:
    void* pUnknown00;
    void* pUnknown08;
};

template <class T, class Event>
class CombatBehaviorEventSink {
};

class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatTargetLocation;
class CombatTargetSelectorPreferred;

class CombatProblematicTargets {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent> {
public:
    float CalcSideswipeChance() const;
    bool QCanSideswipe() const;

    NiPointer<CombatTargetLocation> spChargeTargetLocation;              // +0x18
    BSPointerHandle<Actor> hMoveTarget;                                  // +0x20
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;           // +0x28
    AITimeStamp AllowFlipDynamicObject;                                  // +0x30
    AITimeStamp AllowRecheckNearDynamicObject;                           // +0x34
    AITimeStamp AllowAOEAttack;                                          // +0x38
    AITimeStamp AllowSideswipe;                                          // +0x3c
    AITimeStamp AllowChargeRoar;                                         // +0x40
    AITimeStamp AllowDisengage;                                          // +0x44
    BSPointerHandle<TESObjectREFR> hDynamicObjectThatTargetIsNear;       // +0x48
    float fTimeInCloseProximityToTarget;                                 // +0x4c
    float fTimeNearTargetWithoutHitting;                                 // +0x50
    bool bKeepTryingToFlipThrow;                                         // +0x54
    CombatProblematicTargets ProblematicFlipThrowTargets;                // +0x58
};

// src: PC_PDB_2019 0x140847030
float CombatBehaviorContextChargingMovement::CalcSideswipeChance() const
{
    float fChance = 0.0f;
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    if (spattacker && !(AllowSideswipe.GetTimeUntil() > 0.0f) && QCanSideswipe()) {
        const float fFirst = CombatAIFormulas_CalcFlipThrowProbability(spattacker);
        const float fRemaining = 1.0f - (CombatAIFormulas_CalcSprintChargeProbability(spattacker) + fFirst);
        fChance = CombatAIFormulas_CalcSideswipeProbability(spattacker) / fRemaining;
    }
    return fChance;
}
}   // namespace f4m_140847030

// @f4 0x1408494d0
// CombatBehaviorWithdraw::Enter   combatbehaviorchargingmovement.cpp:1996
namespace f4m_1408494e0 {
// src: PC_PDB_2019 0x1408494e0
// CombatBehaviorWithdraw::Enter
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// Entering the withdraw behaviour: take the combat attacker (the controller's cached pointer when
// it has one, otherwise resolved from its actor handle into a smart pointer held for the length of
// the step) and drop any path the behaviour was following.  An actor whose movement is animation
// driven cannot be withdrawn, so the thread fails unless the behaviour is relenting; otherwise the
// withdraw is initialised.  Then the actor's actions are disabled for the length of the behaviour
// and the charging-movement context is pointed at the combat target.

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int GetRefCount() const { return m_uiRefCount & 0x3ff; }

    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    // The owner of a pointer that is still needed after the assignment re-reads it in both arms:
    // the interlocked counts are barriers, so the value cannot be carried across them.
    template <class U, class S>
    void AssignThen(T* apObject, U*& arpOut, S& arSource)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
                arpOut = arSource.pActor;
            }

            m_pObject = apObject;

            if (pOldObject)
            {
                pOldObject->DecRefCount();
                arpOut = arSource.pActor;
            }
        }
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
public:
    bool IsMovementAnimationDriven() const;
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);

    // An object that is not reference counted any more cannot be handled: it gets the null handle.
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_hNull;

template <class T, class M>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >
BSPointerHandleManagerInterface<T, M>::GetHandle(T* apObject)
{
    if (apObject != 0 && apObject->GetRefCount() == 0)
        return BSUntypedPointerHandle_hNull;

    return CreateHandle(apObject);
}

// src: PC_PDB_2019 MemoryManager  (bsmain/memorymanager.h)
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apuiInitState);
};

extern MemoryManager DAT_1438cc980;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);

    return DAT_1438cc980;
}

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatObject
{
};

// src: PC_PDB_2019 CombatDisableActionController  (game/ai/combat/combatbehaviormisc.h)
class CombatDisableActionController : public CombatObject
{
public:
    CombatDisableActionController(Actor* apActor);      // 0x14116f990

    ActorHandle hActor;                                 // +0x10
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorTreeNode;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

class CombatController;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000[12];                             // +0x000
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078[31];                             // +0x078
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// The same intrusive pointer without the release in its destructor: the target reference of a
// withdraw is let go by hand, once the context has been given its move target.
template <class T>
class NiPointerValue
{
public:
    NiPointerValue() : m_pObject(0) { }

    T* m_pObject;

private:
    NiPointerValue(NiPointerValue&);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle& arHandle, NiPointerValue<Actor>& arspOut);

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

struct CombatActorValuePtr
{
    NiPointerValue<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatTargetLocation;
class CombatTargetSelectorPreferred;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;

template <class TClass, class TEvent>
class CombatBehaviorEventSink
{
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement
{
public:
    uint64_t unk000;
    uint64_t unk008;
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatMeleeAttackEvent>
{
public:
    // src: PC_PDB_2019 0x1408482d0
    void SetMoveTarget(Actor* apTarget)
    {
        hMoveTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apTarget);
    }

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x18
    ActorHandle hMoveTarget;                                        // +0x20
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;      // +0x28
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext& GetContext() const
    {
        return *reinterpret_cast<TContext*>(
            CombatBehaviorThread::GetCurrentThread()->ContextPtr.GetObject());
    }
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatPath::SPEED  (game/ai/combat/combatpath.h)
enum CombatPathSpeed
{
    kSpeedDefault = 0
};

// src: PC_PDB_2019 CombatBehaviorWithdraw  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorWithdraw
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorWithdraw, const CombatNonSupportContactEvent>
{
public:
    void Enter();
    void Initialize();                                          // 0x1408499f0

    CombatPathSpeed eSpeed;                                     // +0x04
    CombatPathSpeed eGoalSpeed;                                 // +0x08
    NiPointer<CombatPath> spPath;                               // +0x10
    NiPointer<CombatAimController> spAimController;             // +0x18
    NiPointer<CombatDisableActionController>
        spDisableActionController;                              // +0x20
    bool bRelentMode;                                           // +0x28
};

// src: PC_PDB_2019 0x1408494e0
void CombatBehaviorWithdraw::Enter()
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_hNull : hContext;
    CombatActorPtr spattacker;
    Actor* pResolved = kRef.pActor;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
            kRef.hActor, spattacker.spActor);
        pResolved = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pResolved;

    spPath = 0;

    Actor* const pAttacker = spattacker.pActor;
    if (!pAttacker->IsMovementAnimationDriven())
    {
        if ((reinterpret_cast<uintptr_t>(pAttacker) & 1) != 0)
            Initialize();
        else
            Initialize();
    }
    else if (!bRelentMode)
    {
        CombatBehaviorAccessors::Fail();
        return;
    }

    CombatActorValuePtr sptarget;
    CombatController* const pTargetController =
        CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    const ActorHandle hTargetContext = pTargetController->hTarget;
    CombatActorRef kTargetRef;
    kTargetRef.pActor = pTargetController->spCachedTarget.m_pObject;
    kTargetRef.hActor = kTargetRef.pActor ? BSUntypedPointerHandle_hNull : hTargetContext;
    Actor* pResolvedTarget = kTargetRef.pActor;
    if (kTargetRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(kTargetRef.hActor, sptarget.spActor);
        pResolvedTarget = sptarget.spActor.m_pObject;
    }
    sptarget.pActor = pResolvedTarget;

    void* const pStorage = MemoryManager::GetSingleton().Allocate(
        sizeof(CombatDisableActionController), 0, false);

    spDisableActionController.AssignThen(pStorage != 0
        ? new (pStorage) CombatDisableActionController(pAttacker)
        : 0, pResolvedTarget, sptarget);

    CombatBehaviorContextChargingMovement& rContext = GetContext();
    const ActorHandle hMoveTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::
        GetHandle(pResolvedTarget);

    Actor* const pTargetRef = sptarget.spActor.m_pObject;
    rContext.hMoveTarget = hMoveTarget;

    if (pTargetRef)
        pTargetRef->DecRefCount();
}
}   // namespace f4m_1408494e0

// @f4 0x140849dd0
// CombatBehaviorWithdraw::ProcessEvent   combatbehaviorchargingmovement.cpp:2078
namespace f4m_140849de0 {
// src: PC_PDB_2019 0x140849de0
class Actor;
template <int BITS, int GEN>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : handle(rhs.handle) {}
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    Handle handle;

    bool IsValid() const { return handle.handle != 0; }
};

typedef BSPointerHandle<Actor> ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_hNull;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

struct BSHandleEntry {
    uint32_t handle;
    uint32_t pad04;
    BSHandleRefObject* object;
};

extern BSHandleEntry BSPointerHandleManager_HandleEntries[];

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* ptr) {
        if (m_pObject != ptr) {
            if (ptr) {
                ptr->IncRefCount();
            }
            T* old = m_pObject;
            m_pObject = ptr;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

template <class T>
struct CombatHandlePtrProxy {
    T* pObject;
    ActorHandle handle;

    CombatHandlePtrProxy(T* cached, const ActorHandle& fallback)
        : pObject(cached)
        , handle(cached ? BSUntypedPointerHandle_hNull : fallback) {}
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& out) {
        uint32_t bits = handle.handle.handle;
        if (bits != 0) {
            uint32_t index = bits & 0x1fffff;
            uint32_t gen = bits & 0x3e00000;
            BSHandleEntry& entry = BSPointerHandleManager_HandleEntries[index];
            T* ptr = static_cast<T*>(entry.object);
            out = ptr;
            uint32_t entryBits = entry.handle;
            if ((entryBits & 0x4000000) == 0 || (entryBits & 0x3e00000) != gen ||
                (static_cast<uint32_t>(out.m_pObject->uiRefCount) >> 11) != index) {
                out = 0;
            }
        } else {
            out = 0;
        }
        return out.m_pObject != 0;
    }
};

class ActorForm { public: virtual ~ActorForm(); char state[24]; };
class Actor : public ActorForm, public BSHandleRefObject {};
template <class T>
class CombatHandlePtr {
public:
    NiPointer<T> spObject;
    T* pObject;

    CombatHandlePtr(const CombatHandlePtrProxy<T>& proxy) : spObject() {
        if (proxy.handle.IsValid()) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(proxy.handle, spObject);
            pObject = spObject.m_pObject;
        } else {
            pObject = proxy.pObject;
        }
    }
    ~CombatHandlePtr() {}

    T* const& GetPtr() const { return pObject; }
    operator T*() const { return GetPtr(); }
    T* operator->() const { return GetPtr(); }
};

class CombatController {
public:
    char state[0x68];
    ActorHandle attackerHandle;
    char targetState[0x178-0x6c];
    Actor* cachedAttacker;
    ActorHandle GetAttackerHandle() const { return attackerHandle; }
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(cachedAttacker,GetAttackerHandle()); }
};
class CombatBehaviorController { public: char state[0x68]; CombatController* controller; };
class CombatBehaviorThread { public: char state[0x148]; unsigned status; char threadState[12]; CombatBehaviorController* behavior; };
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
class CombatPath { public: void Stop(); };
class CombatNonSupportContactEvent;
class CombatBehaviorAccessors { public: static void Fail(); };
bool ShouldStopForContactEvent(Actor*);
class CombatBehaviorWithdraw {
    char behaviorState[16];
    CombatPath* path;
public:
    void ProcessEvent(const CombatNonSupportContactEvent&);
};
void CombatBehaviorWithdraw::ProcessEvent(const CombatNonSupportContactEvent&) {
    CombatHandlePtr<Actor> attacker(CombatBehaviorController_pCurrentThread->behavior->controller->GetAttacker());
    if (attacker && path && ShouldStopForContactEvent(attacker)) {
        path->Stop();
        if (CombatBehaviorController_pCurrentThread->status != 1) CombatBehaviorAccessors::Fail();
    }
}
}   // namespace f4m_140849de0

// @f4 0x14084a080
// CombatBehaviorChargePast::Enter   combatbehaviorchargingmovement.cpp:2136
namespace f4m_14084a090 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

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

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    // src: reasoned name (the number of references held)
    uint32_t QRefCount() const { return m_uiRefCount & 0x3ff; }

    long m_uiRefCount;                  // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x1400229c0
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer.m_pObject->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer.m_pObject != 0;
    }
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;

// src: reasoned name (the handle of an actor; an actor nobody holds yet gets the null handle)
inline BSPointerHandle<Actor> GetActorHandle(Actor* apActor)
{
    if (apActor && apActor->QRefCount() == 0)
        return BSUntypedPointerHandle_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
}

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the target's handle at 6c and its cached pointer at 180)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights against)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtr<Actor>(pTarget, hTarget);
    }

    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint32_t unk68;                     // 68
    BSPointerHandle<Actor> hTarget;     // 6c
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t unk118;                // 118
    uint64_t unk120;                // 120
    uint64_t unk128;                // 128
    uint64_t unk130;                // 130
    uint64_t unk138;                // 138
    uint64_t unk140;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    uint64_t unk158;                // 158
    uint64_t unk160;                // 160
    uint64_t unk168;                // 168
    uint64_t unk170;                // 170
    uint64_t unk178;                // 178
    Actor* pTarget;                     // 180
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    CombatController* pCombatController;    // 68
};

// src: reasoned name (one entry of the behavior thread's context stack: where the node's data starts)
struct CombatBehaviorContextEntry
{
    uint64_t unk0;                      // 00
    uint32_t uiDataOffset;              // 08
    uint32_t unkc;                      // 0c
};

// src: reasoned name (the context memory of a behavior thread: a data buffer and a small array of entries)
struct CombatBehaviorContextMemory
{
    char* pData;                        // 00
    uint64_t unk8;                      // 08
    uint32_t uiCapacity;                // 10  the top bit is set while the entries are stored in place
    uint32_t unk14;                     // 14
    union
    {
        CombatBehaviorContextEntry* pEntries;
        CombatBehaviorContextEntry kLocalEntries[1];
    };                                  // 18

    const CombatBehaviorContextEntry* GetEntries() const
    {
        return (uiCapacity & 0x80000000) ? kLocalEntries : pEntries;
    }
};

// src: PC_PDB_2019 (CombatBehaviorContextChargingMovement)
// src: reasoned layout (the handle of the actor charged at, at 20)
struct CombatBehaviorContextChargingMovement
{
    uint64_t unk0;                      // 00
    uint64_t unk8;                      // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    BSPointerHandle<Actor> hTarget;     // 20
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its context memory at 128, the current node at 130, its behavior controller at 158)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentData() const
    {
        return (T*)(pMemory->pData + pMemory->GetEntries()[uiCurrentNode].uiDataOffset);
    }

    // src: PC_PDB_2019 0x1410c7fd0
    void SetFailed(bool abFailed);
    // src: PC_PDB_2019 0x1410c7be0
    void Ascend();

    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    uint64_t unk30;                 // 30
    uint64_t unk38;                 // 38
    uint64_t unk40;                 // 40
    uint64_t unk48;                 // 48
    uint64_t unk50;                 // 50
    uint64_t unk58;                 // 58
    uint64_t unk60;                 // 60
    uint64_t unk68;                 // 68
    uint64_t unk70;                 // 70
    uint64_t unk78;                 // 78
    uint64_t unk80;                 // 80
    uint64_t unk88;                 // 88
    uint64_t unk90;                 // 90
    uint64_t unk98;                 // 98
    uint64_t unka0;                 // a0
    uint64_t unka8;                 // a8
    uint64_t unkb0;                 // b0
    uint64_t unkb8;                 // b8
    uint64_t unkc0;                 // c0
    uint64_t unkc8;                 // c8
    uint64_t unkd0;                 // d0
    uint64_t unkd8;                 // d8
    uint64_t unke0;                 // e0
    uint64_t unke8;                 // e8
    uint64_t unkf0;                 // f0
    uint64_t unkf8;                 // f8
    uint64_t unk100;                // 100
    uint64_t unk108;                // 108
    uint64_t unk110;                // 110
    uint64_t unk118;                // 118
    uint64_t unk120;                // 120
    CombatBehaviorContextMemory* pMemory;   // 128
    uint32_t uiCurrentNode;             // 130
    uint32_t unk134;                    // 134
    uint64_t unk138;                // 138
    uint64_t unk140;                // 140
    uint64_t unk148;                // 148
    uint64_t unk150;                // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 (BSRandom)
namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12cf0
    uint32_t UnsignedInt();
}

// src: PC_PDB_2019 (CombatBehaviorChargePast; 0x40 bytes)
class CombatBehaviorChargePast
{
public:
    void Enter();
    // src: PC_PDB_2019 0x14084a500
    bool BuildPath();

    uint64_t unk0;                  // 0
    uint64_t unk8;                  // 8
    uint64_t unk10;                 // 10
    uint64_t unk18;                 // 18
    uint64_t unk20;                 // 20
    uint64_t unk28;                 // 28
    bool bSide;                         // 30
    bool bFront;                        // 31
    bool Sprint;                        // 32
};

// src: PC_PDB_2019 0x14084a090
void CombatBehaviorChargePast::Enter()
{
    // Pick the side to pass the target on at random.
    bSide = BSRandom::UnsignedInt() < 0x7fffffff;
    if (BuildPath()) {
        // Remember the target in the charging context.
        CombatHandlePtrProxy<Actor> target(CombatBehaviorController_pCurrentThread->pController->pCombatController->GetTarget());
        BSScopedHandleRef<Actor> sptarget(target.spObject);
        CombatBehaviorContextChargingMovement* pContext =
            CombatBehaviorController_pCurrentThread->GetCurrentData<CombatBehaviorContextChargingMovement>();
        pContext->hTarget = GetActorHandle(target.GetPointer());
    } else {
        // No path: the behavior fails and hands control back to its parent.
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace f4m_14084a090

// @f4 0x14084a1e0
// CombatBehaviorChargePast::Update   combatbehaviorchargingmovement.cpp:2227
namespace f4m_14084a1f0 {
// src: PC_PDB_2019 0x14084a1f0
// CombatBehaviorChargePast::Update
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// One step of the charge-past behaviour: the path is updated, a failed path fails the behaviour
// thread and a path that is no longer running ends the step.  While the path runs and the move
// target still checks out, the step keeps going only while the attacker has been near the target
// without hitting it for less than the charging go-close time; once the target has moved further
// than the two actors' widths allow, a new path is built.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low ten bits of the count are the
// count, the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int QHandleIndex() const { return m_uiRefCount >> 11; }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 Actor  (game/actors/actor.h)
class Actor : public TESObjectREFR
{
public:
    const NiPoint3& GetLocationOnActor() const;      // 0x140d704e0
};

// The actor's width, or the diameter of the reference when it is not an actor.
float Actor_GetWidth(Actor* apActor);

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// src: reasoned layout (an entry of the handle table: the handle bits, then the object)
class BSPointerHandleManagerEntry
{
public:
    unsigned int uiHandle;
    BSHandleRefObject* pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_HandleEntries[];

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut)
    {
        unsigned int uiHandle = arHandle.iBits;
        if (uiHandle) {
            unsigned int uiIndex = uiHandle & 0x1fffff;
            unsigned int uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_HandleEntries[uiIndex];
            arspOut = static_cast<T*>(static_cast<TESObjectREFR*>(entry.pObject));
            if (!(entry.uiHandle & 0x4000000) || (entry.uiHandle & 0x3e00000) != uiAge ||
                arspOut->QHandleIndex() != uiIndex) {
                arspOut = 0;
            }
        } else {
            arspOut = 0;
        }
        return arspOut != 0;
    }
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_hNull : ahObject) {}

    T* pObject;                                                     // 00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;     // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTime;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        kNotStarted = 0,
        kFirstActiveState = 1,
        kLastActiveState = 4,
        kFailed = 6
    };

    enum SPEED
    {
        kDefaultSpeed = 0
    };

    virtual void Start();

    ActorHandle hActor;                              // +0x010
    STATE eState;                                    // +0x014
    STATE eLastState;                                // +0x018
    SPEED eSpeed;                                    // +0x01c
    AITimer RetryTimer;                              // +0x020
    AITimer WaitTimer;                               // +0x028
    NiPointer<CombatPathController> spPathController; // +0x030
    CombatFlagsT<int> Flags;                         // +0x038
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatBehaviorController;

class CombatController
{
public:
    uint64_t unk000[12];
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
    uint64_t unk078[31];
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188

    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    // src: reasoned name (the actor it fights)
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

class CombatBehaviorAccessors
{
public:
    static void Fail();                 // 0x140870280

    template <class TContext>
    static TContext* GetContext()
    {
        return reinterpret_cast<TContext*>(GetCurrentThread()->ContextPtr.GetObject());
    }

    static CombatBehaviorThread* GetCurrentThread()
    {
        return CombatBehaviorThread::GetCurrentThread();
    }

    // src: reasoned name (the combat controller of the running behaviour thread)
    static CombatController* GetCombatController()
    {
        return GetCurrentThread()->pController->pCombatController;
    }
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x140872590
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

template <class TContext, class TEvent>
class CombatBehaviorEventSink
{
};

template <class TContext>
class CombatBehaviorContext
{
};

class CombatTargetLocation;
class CombatTrackTargetAimController;
class CombatTargetSelectorPreferred;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;
class CombatAimController;

// src: PC_PDB_2019 CombatProblematicTargets  (game/ai/combat/combatutilities.h)
class CombatProblematicTargets
{
public:
    uint64_t Targets000;
    uint64_t Targets008;
    uint64_t Targets010;
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement
    : public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatMeleeAttackEvent>
{
public:
    bool CheckMoveTarget() const;                                   // 0x140848320

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;      // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
        hDynamicObjectThatTargetIsNear;                             // +0x048
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// How long the attacker may stay near the target without hitting it before it closes in, and the
// share of the two actors' widths the target may move before the path is rebuilt.
extern SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime;
extern SettingT<GameSettingCollection> fCombatChargingTargetMovedRepathScale;

// src: PC_PDB_2019 CombatBehaviorChargePast  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorChargePast
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorChargePast, const CombatNonSupportContactEvent>
{
public:
    void Update();
    bool BuildPath();                                // 0x14084a500

    NiPoint3A SavedTargetPos;                        // +0x010
    NiPointer<CombatPath> spPath;                    // +0x020
    NiPointer<CombatAimController> spAimController;  // +0x028
    bool bSide;                                      // +0x030
    bool bFront;                                     // +0x031
    bool Sprint;                                     // +0x032
};

// src: PC_PDB_2019 0x14084a1f0
void CombatBehaviorChargePast::Update()
{
    spPath->Update();

    if (spPath->eState == CombatPath::kFailed) {
        CombatBehaviorThread* pThread = CombatBehaviorAccessors::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    } else {
        const CombatPath* __restrict pPath = spPath.m_pObject;
        if (static_cast<unsigned int>(pPath->eState) - CombatPath::kFirstActiveState <=
                CombatPath::kLastActiveState - CombatPath::kFirstActiveState &&
            CombatBehaviorAccessors::GetContext<CombatBehaviorContextChargingMovement>()->CheckMoveTarget()) {
            if (!(fCombatChargingGoCloseIfNotHittingTime.uValue.f > GetContext()->fTimeNearTargetWithoutHitting)) {
                CombatBehaviorAccessors::Fail();
            } else {
                CombatHandlePtr<Actor> spattacker(CombatBehaviorAccessors::GetCombatController()->GetAttacker());
                CombatHandlePtr<Actor> sptarget(CombatBehaviorAccessors::GetCombatController()->GetTarget());
                float fAttackerWidth = Actor_GetWidth(spattacker);
                float fWidths = fAttackerWidth + Actor_GetWidth(sptarget);
                float fMovedLimit = fCombatChargingTargetMovedRepathScale.uValue.f * fWidths;
                float fSavedX = SavedTargetPos.x;
                float fSavedY = SavedTargetPos.y;
                const NiPoint3& rLocation = sptarget->GetLocationOnActor();
                float fDeltaX = fSavedX - rLocation.x;
                float fDeltaY = fSavedY - rLocation.y;
                if (fDeltaX * fDeltaX + fDeltaY * fDeltaY > fMovedLimit * fMovedLimit) {
                    if (!BuildPath())
                        CombatBehaviorAccessors::Fail();
                }
            }
        } else {
            CombatBehaviorAccessors::GetCurrentThread()->Ascend();
        }
    }
}
}   // namespace f4m_14084a1f0

// @f4 0x14084bcc0
// CombatBehaviorAOEAttack::Enter   combatbehaviorchargingmovement.cpp:2602
namespace f4m_14084bcd0 {
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void reset() {
    if (ptr) {
      NiPointer previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle &handle, NiPointer<Actor> &out) {
  if (handle.iBits) {
    unsigned index = handle.iBits & 0x1fffff;
    unsigned age = handle.iBits & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
    out.Set(static_cast<Actor *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.ptr->m_uiRefCount >> 11) != index) {
      out.Set(0);
    }
  } else
    out.reset();
  return out.ptr != 0;
}
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr) {
    handle.iBits = (ptr ? BSUntypedPointerHandle_hNull : h).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatController {
public:
  char state[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
  CombatController *GetCombatController() const { return pCombatController; }
};

struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
  void Ascend();
  void SetFailed(bool);
  void Fail() {
    SetFailed(true);
    Ascend();
  }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
class ActionInput {
public:
  struct Data {
    float value;
    Data() : value(0.0f) {}
  };
};
class CombatAnimation {
public:
  enum ANIM { AOE_ATTACK = 32 };
  CombatAnimation(Actor *, ANIM, ActionInput::Data);
  ~CombatAnimation();
  bool Check();
  bool GetEventData(const BSFixedString &, float &);
  unsigned __int64 ActionData[12];
  unsigned __int64 ClipData[4];
  unsigned eState;
};

struct CommandFlag {
  unsigned flags;
  explicit CommandFlag(unsigned value) : flags(value) {}
};
struct CommandOptions {
  unsigned flags;
  CommandOptions(const CommandFlag &flag) : flags(flag.flags) {}
};

class CombatDisableAimController : public NiRefObject {
public:
  char controllerState[0x30];
  // The controller address is passed unchanged to the constructor.
  CombatDisableAimController(void *, unsigned, CommandOptions);
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
struct BSPathingGoal {
  char targetState[0x3b];
  unsigned char flags;
  char movementState[0x14];
  void SetPointToFace(const NiPoint3 &, float);
};
struct BSPathingRequest {
  char start[0x48];
  BSPathingGoal Goal;
  char restrictions[0x22];
  unsigned short searchFlags;
};
class CombatPath;
template <> class NiPointer<CombatPath> {
public:
  CombatPath *ptr;
};
class CombatPath {
public:
  virtual void UnresolvedSlot0();
  virtual void UnresolvedSlot1();
  virtual void UnresolvedSlot2();
  virtual void UnresolvedSlot3();
  virtual void UnresolvedSlot4();
  virtual void UnresolvedSlot5();
  virtual void UnresolvedSlot6();
  virtual void Start();
  virtual void UnresolvedSlot8();
  virtual void UnresolvedSlot9();
  virtual void UnresolvedSlot10();
  virtual void UnresolvedSlot11();
  virtual void UnresolvedSlot12();
  virtual void UnresolvedSlot13();
  virtual void UnresolvedSlot14();
  virtual void UnresolvedSlot15();
  virtual void UnresolvedSlot16();
  virtual BSPathingRequest *GetRequest();
};
class CombatBehaviorContextChargingMovement;
class CombatBehaviorAOEAttack;
// GetContext receives the action itself because its context base begins at
// offset zero.
extern CombatBehaviorContextChargingMovement *
CombatBehaviorContextChild_GetContext(const CombatBehaviorAOEAttack *);
extern void CombatBehaviorContextChargingMovement_SetMoveTarget(CombatBehaviorContextChargingMovement *, Actor *);
template <class T> struct CombatFlagsT {
  T flags;
  CombatFlagsT(T f) : flags(f) {}
};
extern CombatPath *CombatPathUtilities_CreatePath(Actor *, Actor *, float,
                                 CombatFlagsT<__int64>);
// The shared assignment routine takes the path member and the path returned by
// CreatePath.
extern NiPointer<CombatPath> &NiPointer_op_assign(NiPointer<CombatPath> *,
                                            CombatPath *);
extern const BSFixedString FixedStrings_strAttackStopEvent;
extern const float DAT_14371fc58, DAT_14371c2f0;
extern float DEG_1;
class CombatBehaviorAOEAttack {
public:
  NiPointer<CombatDisableAimController> spAimController;
  NiPointer<CombatPath> spPath;
  AITimer fAOEAttackTimer;
  void Enter();
};
// src: PC_PDB_2019 0x14084bcd0
void CombatBehaviorAOEAttack::Enter() {
  spAimController.Set(new CombatDisableAimController(
      CombatBehaviorController_pCurrentThread->pController->GetCombatController(), 6, CommandFlag(0)));
  ActorRef spattacker(
      CombatBehaviorController_pCurrentThread->pController->GetCombatController()->Attacker());
  ActorRef sptarget(
      CombatBehaviorController_pCurrentThread->pController->GetCombatController()->Target());
  if (spattacker.actor && sptarget.actor) {
    CombatAnimation attackAnim(spattacker.actor, CombatAnimation::AOE_ATTACK,
                               ActionInput::Data());
    float ftime = 0;
    if (attackAnim.Check() && attackAnim.GetEventData(FixedStrings_strAttackStopEvent, ftime)) {
      NiPointer_op_assign(&spPath, CombatPathUtilities_CreatePath(spattacker.actor, sptarget.actor,
                                           DAT_14371fc58, 5));
      float tolerance = DEG_1 * DAT_14371c2f0;
      const NiPoint3 &location = sptarget.actor->data.Location;
      BSPathingGoal &facing = spPath.ptr->GetRequest()->Goal;
      facing.SetPointToFace(location, tolerance);
      BSPathingGoal &goal = spPath.ptr->GetRequest()->Goal;
      goal.flags &= ~2;
      goal.flags |= 1;
      spPath.ptr->GetRequest()->searchFlags |= 1;
      spPath.ptr->Start();
      CombatBehaviorContextChargingMovement_SetMoveTarget(CombatBehaviorContextChild_GetContext(this), sptarget.actor);
    } else {
      CombatBehaviorController_pCurrentThread->Ascend();
    }
  } else {
    CombatBehaviorController_pCurrentThread->Fail();
  }
}
}   // namespace f4m_14084bcd0

// @f4 0x14084dff0
// CombatBehaviorFlipDynamicObject::CheckInProximityForFlip   combatbehaviorchargingmovement.cpp:2773
namespace f4m_14084e000 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm() throw();
  char pad08[0x18];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const throw() { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  float GetDistanceSqFromPoint(const NiPoint3 &aPt) const;
  char referenceState[0xc0 - 0x30];
};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.object));
    if (!(rEntry.state & 0x4000000) || (rEntry.state & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      spSmartPointerOut.Set(0);
    }
  } else {
    spSmartPointerOut.Set(0);
  }
  return spSmartPointerOut.ptr != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut.Set(static_cast<T *>(rEntry.object));
    if (!(rEntry.state & 0x4000000) || (rEntry.state & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex) {
      aHandle.value = 0;
      spSmartPointerOut.Set(0);
    }
  } else {
    spSmartPointerOut.Set(0);
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatController {
  char state[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorContextChargingMovement {
public:
  char movementState[0x38];
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x14];
  unsigned eState;
  char nodeState2[0xc];
  CombatBehaviorController *pController;
  CombatBehaviorContextChargingMovement *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextChargingMovement *>(
        context->data + context->Entries()[index].offset);
  }
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;


extern const float DAT_14371ff10;
class CombatBehaviorFlipDynamicObject {
public:
  bool CheckInProximityForFlip() const;

  char base[0x24];
  ObjectHandle hRefToFlip;
  int ePhase;
  char pad[4];
  NiPoint3 FlipPoint;
};

// src: PC_PDB_2019 0x14084e000
bool CombatBehaviorFlipDynamicObject::CheckInProximityForFlip() const {
  bool bInProximity = false;
  ActorRef spattacker(CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
  NiPointer<TESObjectREFR> sprefToFlip;
  ObjectManager::GetSmartPointer(hRefToFlip, sprefToFlip);
  if (spattacker.actor) {
    if (sprefToFlip) {
      float fRadius = DAT_14371ff10;
      bInProximity = spattacker.actor->GetDistanceSqFromPoint(FlipPoint) <= fRadius * fRadius;
    }
  }
  return bInProximity;
}
}   // namespace f4m_14084e000

// @f4 0x14084e150
// CombatBehaviorFlipDynamicObject::SaveGame   combatbehaviorchargingmovement.cpp:3281
namespace f4m_14084e160 {
// src: PC_PDB_2019 0x14084e160 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumeration names, bases, layouts, the save helpers'
// layering)

class TESObjectREFR;

// src: PDB 1.10.155 (IncRefCount, DecRefCount, QHandleEntryIndex): the low ten bits of the count word are the
// references, which the game's own copy of DecRefCount (0x14000aa20) tests, the bits from 11 up the object's handle entry
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }

    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155 (member, the constructor, the destructor, operator= and its parameter, the conversion and
// operator->)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // takes a reference to the new object before it lets go of the old one
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (member, IsBitwiseNull, SetBitwiseNull, QIndex, QAge): the index in the low bits, the age above it
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }
    unsigned int QIndex() const { return iBits & ((1 << IndexBits) - 1); }
    unsigned int QAge() const { return iBits & (((1 << AgeBits) - 1) << IndexBits); }

    unsigned int iBits;
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

// src: PDB 1.10.155 (Entry with its members, IsValid, IsInUse, QAge)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        // in use (bit 26) and of the handle's age
        bool IsValid(unsigned int auiAge) const { return IsInUse() && QAge() == auiAge; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3E00000; }

        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5>>::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];

class HandleManager;

// src: PDB 1.10.155 (GetSmartPointer and its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // the object a handle names, counted; a handle whose entry is free, of another age or of another object is
    // cleared
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (!aHandle.IsBitwiseNull())
        {
            unsigned int uiIndex = aHandle.QIndex();
            unsigned int uiAge = aHandle.QAge();
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_HandleEntries[uiIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
            if (!rEntry.IsValid(uiAge) || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
            {
                aHandle.SetBitwiseNull();
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base, the constructor from a handle and its parameter): the reference the handle names, or none
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Interface::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PDB 1.10.155 (members; the size, 0x10)
class __declspec(align(16)) NiPoint3A
{
public:
    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, SaveFormID and the SaveFormID
// template for a handle with its local spForm, with their parameters); the handle overload resolves the handle and
// saves the form it names, as the game's own copies of them do (SaveFormID<TESObjectREFR, BSUntypedPointerHandle<21,5>
// > 0x140009fb0)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const NiPoint3A* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg);
    void SaveFormID(const TESForm* apForm, unsigned int aiUnusuedMetaDataArg);

    template <class T, class Untyped>
    void SaveFormID(BSPointerHandle<T, Untyped> ahHandle, unsigned int aiUnusuedMetaDataArg)
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spForm(ahHandle);
        SaveFormID(spForm, aiUnusuedMetaDataArg);
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSLoadGameBuffer;
class CombatObject;
class CombatObjectSaveLoadManager;

template <class Object, class SaveLoadManager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

// src: PDB 1.10.155 (Save and its parameters)
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    static void Save(BGSSaveGameBuffer* apSaveGameBuffer, CombatObject* apCombatObject);
};

// src: PDB 1.10.155 (base)
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
};

// src: PDB 1.10.155 (base)
class CombatPath : public CombatObject
{
};

// src: PDB 1.10.155 (base: CombatAimControllerBase, itself a combat object)
class CombatAimController : public CombatObject
{
};

// src: PDB 1.10.155 (SaveGame; the size, 0x4)
class AITimeStamp
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x4];
};

// src: PDB 1.10.155 (members, the enumeration's name, SaveGame; the size, 0x40)
class CombatBehaviorFlipDynamicObject
{
public:
    enum FLIP_STATE
    {
    };

    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    uint8_t unknown000[0x8];
    NiPointer<CombatPath> spPath;
    NiPointer<CombatAimController> spAimController;
    uint8_t unknown018[0x8];
    AITimeStamp AllowRecheckPath;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefToFlip;
    FLIP_STATE ePhase;
    NiPoint3A FlipPoint;
};

// Saves the behavior's path and aim controller, the reference it flips (none when the handle is stale), when it may
// check its path again, its phase and the point it flips at. The phase, an enumeration, goes through SaveDataEndian with
// its own size, as the game's code calls it. The metadata argument is unused by these writes and the game's code shows
// no value for it: written 0.
void CombatBehaviorFlipDynamicObject::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    CombatObject::Save(apSaveGameBuffer, spPath);
    CombatObject::Save(apSaveGameBuffer, spAimController);
    apSaveGameBuffer->SaveFormID(hRefToFlip, 0);
    AllowRecheckPath.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveDataEndian(&ePhase, sizeof(ePhase), sizeof(ePhase), 0);
    apSaveGameBuffer->SaveData(&FlipPoint, sizeof(FlipPoint), 0);
}
}   // namespace f4m_14084e160

// @f4 0x1408556b0
// CombatBehaviorStack::Allocate<CombatBehaviorChargePast>   combatbehaviorstack.inl:74
namespace f4m_1408556c0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    template <class T>
    ObjectPtr Allocate();

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)
class CombatNonSupportContactEvent;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor(); }

    // CombatBehaviorEventSink<CombatBehaviorChargePast,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor();
};

// A behavior that charges past a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorChargePast : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorChargePast, CombatNonSupportContactEvent> {
public:
    CombatBehaviorChargePast() : passed(false), charging(true) {}

    // CombatBehaviorChargePast::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChargePast_Enter();
    void Enter() { CombatBehaviorChargePast_Enter(); }

    uint8_t unset02[30];  // src: reasoned (not set by the constructor)
    CombatPointer first;
    CombatPointer second;
    uint8_t unset30[1];  // src: reasoned (not set by the constructor)
    bool passed;
    bool charging;
    uint8_t unset33[0xD];  // src: reasoned (not set by the constructor)
};

// Makes room for a CombatBehaviorChargePast on top of the stack (rounded up to 4 bytes), constructs it there and returns where it is.
// src: modding community (Buffout 4 PDB)
template <>
CombatBehaviorStack::ObjectPtr CombatBehaviorStack::Allocate<CombatBehaviorChargePast>()
{
    uint32_t newSize = size + ((sizeof(CombatBehaviorChargePast) + 3) & ~3u);
    CombatBehaviorStack_CheckBuffer(newSize);
    ObjectPtr object = { this, size };
    size = newSize;
    new (buffer + object.offset) CombatBehaviorChargePast;
    return object;
}
}   // namespace f4m_1408556c0

// @f4 0x140856710
// BSTArray<CombatProblematicTargets::Target,BSTArrayHeapAllocator>::ConditionalRemove<<lambda_d091133fb807b55d699b411de508aae8> >   bstarray.h:614
namespace f4m_140856720 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T* operator->() const { return pItem; }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        for (uint32_t i = 0; i < auiCount; ++i)
            static_cast<T*>(Allocator::data)[auiIndex + i].~T();
        MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }

    BSTArrayIterator<T> RemoveFastAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the element and returns an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIter)
    {
        const uint32_t uiIndex = (uint32_t)(aIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

// src: PC_PDB_2019 (CombatProblematicTargets::Target, 8 bytes: the target's handle, then the time it stays problematic)
class CombatProblematicTargets
{
public:
    class Target
    {
    public:
        unsigned int hTarget;
        float fExpireTime;
    };
};

extern float AITimer_fTimer;   // the current combat time

// The lambda of CombatProblematicTargets::Update that marks targets whose time ran out.
class lambda_d091133fb807b55d699b411de508aae8
{
public:
    BSContainer::ForEachResult operator()(const CombatProblematicTargets::Target& arTarget, bool& rbRemove) const
    {
        if (!(arTarget.fExpireTime - AITimer_fTimer > 0.0f))
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140856720
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    BSTArrayIterator<T> it = begin();
    while (it != end() && eResult == BSContainer::Continue)
    {
        bool bRemove = false;
        eResult = aFunctor(*it, bRemove);
        if (bRemove)
        {
            if (abRemoveFast)
                it = RemoveFastAt(it);
            else
                it = RemoveAt(it);
        }
        else
            ++it;
    }
}

template void BSTArray<CombatProblematicTargets::Target>::ConditionalRemove<lambda_d091133fb807b55d699b411de508aae8>(
    const lambda_d091133fb807b55d699b411de508aae8& aFunctor, bool abRemoveFast);
}   // namespace f4m_140856720

// @f4 0x14085eb10
// CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>   combatpathbuilder.inl:203
namespace f4m_14085eb20 {
class CombatNavmeshSearch; class CombatPathBuilder; class CombatNavmeshSearchNode; class BSFastNavmeshEdgeHandle;
class NiPoint3 {
public:
    float x,y,z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
struct NiPoint2 { float x,y; };
template<class T> struct RequestPointer { T* pObject; };
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> class RequestArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    RequestArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
};
struct BSPathingStart { BSPathingLocation Location; float Tangent; };
struct BSPathingGoal {
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
class BSPathingAvoidNodeArray;
struct BSPathingSearchAreaRestrictions { NiPoint3 Center; float fRadius; };
struct BSPathingRestrictions { RequestPointer<BSPathingAvoidNodeArray> spAvoidNodeArray; BSPathingSearchAreaRestrictions AreaRestrictions; };
struct BSPathingSearchParameters { float fPreferredCostFactor, fTangentSmoothingFactor; unsigned short uiRetryCount, uiFlags; };
class BSPathingLockData;
struct BSPathingActorAttributes { float fRadius, fHeight, fFloatHeight; RequestPointer<BSPathingLockData> spLockData; unsigned int uiData; unsigned char ucTraversalFlags; };
struct RequestSmallArrayAllocator {
    union { void* pHeap; unsigned int inlineActor; } data;
    unsigned int capacity;
};
struct RequestSmallArray { RequestSmallArrayAllocator allocator; BSTArrayBase base; };
struct MovementActorAvoidanceParameters { RequestSmallArray Actors; unsigned int uiFlags; };
struct MeanderSettingsData { enum MeanderType { NONE=0 } eType; NiPoint2 AmplitudeRange, WavelengthRange; };
class IMovementParameters;
struct BSIntrusiveRefCounted { unsigned int m_refCount; };
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    RequestPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    RequestArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle, bRequiresPathStartIdle, bDisablePathEndIdle;
};

class CombatPathingRequest : public BSPathingRequest {
public:
 bool QuerySearchFlag(CombatNavmeshSearch* search) const {
  typedef bool (*Query)(const CombatPathingRequest*,CombatNavmeshSearch*);
  return reinterpret_cast<Query>((*reinterpret_cast<void* const* const*>(this))[8])(this,search);
 }
};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class P> class BSTSmartPointer { public: T* pObject; T& operator*() const { return *pObject; } T* operator->() const { return pObject; } };

extern NiPoint3 NiPoint3_ZERO;
template<class T,class E> class AStarNode;

class AStarSearchBase : public BSIntrusiveRefCounted {};
struct BSTObjectArenaHeapAlloc {};
template<class T,class Alloc,unsigned int N> class BSTObjectArena : public Alloc {
public: struct Page; Page* pHead; Page** ppTail; Page* pCurr; Page* pAvail; char* pCurrAddPos;char* pCurrHeadPos;unsigned int Size;
};
template<class T,class E,unsigned int N> class AStarNodeHeap { public: BSTObjectArena<AStarNode<T,E>,BSTObjectArenaHeapAlloc,N> Arena; };
class SearchTreePolicy : public BSTObjectArenaHeapAlloc { public: struct Node;unsigned int uiActiveEntry,uiAllocatedSize;Node* pRoot;Node* pAvailNodes; };
struct SearchTreeTraits {};
class SearchTree : public SearchTreeTraits,public SearchTreePolicy {};
template<class T,class E> class AStarQueue { public: float fMaxFitness; AStarNode<T,E>* Buckets[20]; };
class BSPrecisionTimer { public: __int64 iStartTime,iTargetTime; };
class SearchSmallArray { public: unsigned int uiCapacity; union { void* heap; AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* entries[3]; } storage; unsigned int size; };
template<class T,class E,int N> class AStarSearch : public AStarSearchBase {
public:
 virtual ~AStarSearch();
 AStarNodeHeap<T,E,512> NodeHeap;
 SearchTree AStarNodeMap;
 AStarQueue<T,E> SearchQueue;
 AStarNode<T,E>* pBestNodeSoFar;AStarNode<T,E>* pLastSearchedNode;AStarNode<T,E>* pStartAStarNode;
 BSPrecisionTimer SearchTimer;
 SearchSmallArray ConnectedNodes;
 bool bIsRunningInTasklet;
};
template<class T> class SearchArray { public: BSTArrayHeapAllocator allocator;BSTArrayBase base; };
class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle,3> {
public:
 enum STATE { STATE_DEFAULT=0 };
 CombatPathBuilder* pBuilder;
 BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount> spRequest;
 SearchArray<CombatNavmeshSearchNode> NodeArray;
 SearchArray<BSFastNavmeshEdgeHandle> LinkArray;
 SearchArray<CombatNavmeshSearchNode> WaypointArray;
 const AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle>* pAlternateGoalNode;
 STATE eState;
 CombatNavmeshSearch(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
};
class CombatPathingGoalPolicy {
public: CombatNavmeshSearch* pSearch;CombatPathingGoalPolicy():pSearch(0) {} void Setup(CombatNavmeshSearch* search) { pSearch=search; }
};
class CombatPathingGoalPolicyRetreat : public CombatPathingGoalPolicy {
public: NiPoint3 Location;float fMinDistance;CombatPathingGoalPolicyRetreat():Location(NiPoint3_ZERO),fMinDistance(0) {}
};
class CombatPathingSearchPolicy { public: CombatNavmeshSearch* pSearch;CombatPathingSearchPolicy():pSearch(0) {} };
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
 CombatPathingRequest* pRequest;
 bool bBackwardSearch,bLargeActor,bCanWalk,bCanSwim,bCanFloat;
 CombatPathingSearchPolicyStandard():pRequest(0),bBackwardSearch(false),bLargeActor(false),bCanWalk(true),bCanSwim(false),bCanFloat(false) {}
 void Setup(CombatNavmeshSearch*);
};
class BSNavmesh;
struct BSFastNavmeshTriHandle { BSNavmesh* pNavMesh;unsigned short usTriangle; };
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle { NiPoint3 Location; };
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy { public: BSFastNavmeshTriLocation Goal; };
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {};
class NiRefObject {
public: virtual ~NiRefObject();virtual void DeleteThis();long m_uiRefCount;
 void DecRefCount() { unsigned int newRefCount=_InterlockedDecrement(&m_uiRefCount);if(newRefCount==0) DeleteThis(); }
};
class CombatObject : public NiRefObject {};
class CombatTargetLocationSearch : public CombatObject {};
template<class T> class NiPointer {
public:
 T* pObject;
 NiPointer():pObject(0) {}
 ~NiPointer() { T* object=pObject;if(object) object->DecRefCount(); }
};
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
 NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
 void Setup(CombatNavmeshSearch*);
};
class CombatTunnelPathController { public: static float CalculateTunnelCost(const CombatPathingRequest&); };
template<class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
 float fTunnelCost;bool bTunneled;
 CombatPathingSearchPolicyTunnel():fTunnelCost(0),bTunneled(false) {}
 void Setup(CombatNavmeshSearch* search) { Base::Setup(search);CombatNavmeshSearch* owner=this->pSearch;
  fTunnelCost=CombatTunnelPathController::CalculateTunnelCost(*owner->spRequest);bTunneled=false; }
};class CombatChargingSearchData : public CombatObject {};
class CombatPath {
public: enum SPEED { SPEED_CHARGE=5 };static float GetNormalizedSpeed(SPEED);
};
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
 NiPointer<CombatChargingSearchData> spSearchData;
 void Setup(CombatNavmeshSearch* search) {
  CombatPathingGoalPolicyFindTargetLocation::Setup(search);
  pSearch->spRequest->Goal.Location.uiClientData &= 0xf3;
  pSearch->spRequest->Goal.fNormalizedSpeedAtGoal=CombatPath::GetNormalizedSpeed(CombatPath::SPEED_CHARGE);
 }
};
struct ChargeMapTraits {};struct ChargeHashPolicy {};
class ChargeMapKernel : public ChargeMapTraits,public ChargeHashPolicy {
public:
 unsigned int uiSize,uiFree,uiLastFree;void* pTerminator;
 ChargeMapKernel(void* terminator):pTerminator(terminator) { uiSize=0;uiFree=0;uiLastFree=0; }
};
struct ChargeMapAllocator {};
class ChargeScatterTable : public ChargeMapKernel,public ChargeMapAllocator {
public: void* pTable;ChargeScatterTable(void* terminator):ChargeMapKernel(terminator),pTable(0) {}
};
struct ChargeHashMapTraits {};
class ChargeNodeMap : public ChargeHashMapTraits,public ChargeScatterTable {
public: ChargeNodeMap(void* terminator):ChargeScatterTable(terminator) {}
};
extern unsigned int DAT_14374dd40;
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
 NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
 NiPointer<CombatChargingSearchData> spSearchData;
 ChargeNodeMap NodeMap;
 CombatPathingSearchPolicyCharge():NodeMap(&DAT_14374dd40) {}
 void Setup(CombatNavmeshSearch*);
};template<class Goal,class Policy> class CombatNavmeshSearchT : public CombatNavmeshSearch,public Goal,public Policy {
public:
 CombatNavmeshSearchT(CombatPathBuilder*,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>&);
 virtual ~CombatNavmeshSearchT();
};
static_assert(sizeof(CombatNavmeshSearch)==464,"search layout");
static_assert(sizeof(CombatPathingGoalPolicyCharge)==56,"charge goal layout");
static_assert(sizeof(CombatPathingSearchPolicyCharge)==88,"charge policy layout");
// src: PC_PDB_2019 0x14085eb20
template<>
CombatNavmeshSearchT<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge>::CombatNavmeshSearchT(CombatPathBuilder* builder,const BSTSmartPointer<CombatPathingRequest,BSTSmartPointerIntrusiveRefCount>& request):CombatNavmeshSearch(builder,request)
{
 if(!spRequest.pObject->QuerySearchFlag(this)) eState=static_cast<STATE>(2);
 CombatPathingGoalPolicyCharge::Setup(this);
 CombatPathingSearchPolicyCharge::Setup(this);
}
}   // namespace f4m_14085eb20

// @f4 0x14085ece0
// CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>::CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw>   combatpathbuilder.inl:203
namespace f4m_14085ecf0 {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class CombatNavmeshSearch;
class CombatPathBuilder;

class CombatPathingRequest
{
public:
    virtual ~CombatPathingRequest();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual bool CanSearch(CombatNavmeshSearch* apSearch) const = 0;

    uint64_t unk08;
    NiPoint3 kStartLocation;
    uint32_t unk1C;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2C;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3C;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4C;
    uint32_t unk50;
    uint32_t unk54;
    NiPoint3 kGoalLocation;
};

struct CombatPathingFlags
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0A;
    uint8_t unk0B;
    uint8_t unk0C;
    uint8_t unk0D;
    uint8_t unk0E;
    uint8_t unk0F;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1A;
    uint8_t unk1B;
    uint8_t unk1C;
    uint8_t unk1D;
    uint8_t unk1E;
    uint8_t unk1F;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
    uint8_t unk24;
    uint8_t unk25;
    uint8_t unk26;
    uint8_t unk27;
    uint8_t unk28;
    uint8_t unk29;
    uint8_t unk2A;
    uint8_t unk2B;
    uint8_t unk2C;
    uint8_t unk2D;
    uint8_t unk2E;
    uint8_t unk2F;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t unk37;
    uint8_t unk38;
    uint8_t unk39;
    uint8_t unk3A;
    uint8_t unk3B;
    uint8_t unk3C;
    uint8_t unk3D;
    uint8_t unk3E;
    uint8_t unk3F;
    uint8_t unk40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint8_t unk44;
    uint8_t unk45;
    uint8_t unk46;
    uint8_t unk47;
    uint8_t unk48;
    uint8_t unk49;
    uint8_t unk4A;
    uint8_t unk4B;
    uint8_t unk4C;
    uint8_t unk4D;
    uint8_t unk4E;
    uint8_t unk4F;
    uint8_t unk50;
    uint8_t unk51;
    uint8_t unk52;
    uint8_t unk53;
    uint8_t unk54;
    uint8_t unk55;
    uint8_t unk56;
    uint8_t unk57;
    uint8_t unk58;
    uint8_t unk59;
    uint8_t unk5A;
    uint8_t unk5B;
    uint8_t unk5C;
    uint8_t unk5D;
    uint8_t unk5E;
    uint8_t unk5F;
    uint8_t unk60;
    uint8_t unk61;
    uint8_t unk62;
    uint8_t unk63;
    uint8_t unk64;
    uint8_t unk65;
    uint8_t unk66;
    uint8_t unk67;
    uint8_t unk68;
    uint8_t unk69;
    uint8_t unk6A;
    uint8_t unk6B;
    uint8_t unk6C;
    uint8_t unk6D;
    uint8_t unk6E;
    uint8_t unk6F;
    uint8_t unk70;
    uint8_t unk71;
    uint8_t unk72;
    uint8_t unk73;
    uint8_t unk74;
    uint8_t unk75;
    uint8_t unk76;
    uint8_t unk77;
    uint8_t unk78;
    uint8_t unk79;
    uint8_t unk7A;
    uint8_t unk7B;
    uint8_t unk7C;
    uint8_t unk7D;
    uint8_t unk7E;
    uint8_t unk7F;
    uint8_t unk80;
    uint8_t unk81;
    uint8_t unk82;
    uint8_t unk83;
    uint8_t unk84;
    uint8_t unk85;
    uint8_t unk86;
    uint8_t unk87;
    uint8_t unk88;
    uint8_t unk89;
    uint8_t unk8A;
    uint8_t unk8B;
    uint8_t unk8C;
    uint8_t unk8D;
    uint8_t unk8E;
    uint8_t unk8F;
    uint8_t unk90;
    uint8_t unk91;
    uint8_t unk92;
    uint8_t unk93;
    uint8_t unk94;
    uint8_t unk95;
    uint8_t unk96;
    uint8_t unk97;
    uint8_t unk98;
    uint8_t unk99;
    uint8_t unk9A;
    uint8_t unk9B;
    uint8_t unk9C;
    uint8_t unk9D;
    uint8_t unk9E;
    uint8_t unk9F;
    uint8_t unkA0;
    uint8_t unkA1;
    uint8_t unkA2;
    uint8_t unkA3;
    uint8_t unkA4;
    uint8_t unkA5;
    uint8_t unkA6;
    uint8_t unkA7;
    uint8_t unkA8;
    uint8_t unkA9;
    uint8_t unkAA;
    uint8_t unkAB;
    uint8_t unkAC;
    bool bSearchStarted;
};

struct CombatPathingContext
{
    uint64_t unk00;
    uint64_t unk08;
    CombatPathingFlags* pFlags;
};

class CombatNavmeshSearch
{
public:
    CombatNavmeshSearch(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearch();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    CombatPathingContext* pContext;
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    int32_t eSearchState;
    uint32_t unk1CC;
};

class CombatPathingGoalPolicyWithdraw
{
public:
    CombatPathingGoalPolicyWithdraw() : pSearch(0) {}

    // Takes the withdraw locations from the search's request.
    void Setup(CombatNavmeshSearch* apSearch)
    {
        pSearch = apSearch;
        const CombatPathingRequest* pRequest = apSearch->spRequest.pPtr;
        kWithdrawFrom = pRequest->kStartLocation;
        kWithdrawTo = pRequest->kGoalLocation;
    }

    CombatNavmeshSearch* pSearch;
    NiPoint3 kWithdrawFrom;
    NiPoint3 kWithdrawTo;
    uint64_t unk20;
};

class CombatPathingSearchPolicyStandard
{
public:
    CombatPathingSearchPolicyStandard() : pSearch(0), pPath(0), bUnk10(false), bUnk11(false), bAllowPartial(true), bUnk13(false), bUnk14(false), iUnk18(0) {}

    void Setup(CombatNavmeshSearch* apSearch);

    CombatNavmeshSearch* pSearch;
    void* pPath;
    bool bUnk10;
    bool bUnk11;
    bool bAllowPartial;
    bool bUnk13;
    bool bUnk14;
    int32_t iUnk18;
};

class CombatPathingSearchPolicyWithdraw : public CombatPathingSearchPolicyStandard
{
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy
{
public:
    CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest);
    virtual ~CombatNavmeshSearchT();
};

// src: PC_PDB_2019 0x14085ecf0
template <>
CombatNavmeshSearchT<CombatPathingGoalPolicyWithdraw, CombatPathingSearchPolicyWithdraw>::CombatNavmeshSearchT(CombatPathBuilder* apBuilder, const BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>& arspRequest)
    : CombatNavmeshSearch(apBuilder, arspRequest)
{
    if (!spRequest->CanSearch(this))
        eSearchState = 2;
    CombatPathingGoalPolicyWithdraw::Setup(this);
    pContext->pFlags->bSearchStarted = true;
    CombatPathingSearchPolicyWithdraw::Setup(this);
}
}   // namespace f4m_14085ecf0

// @f4 0x140863270
// CombatAnimation::~CombatAnimation
namespace f4m_140863280 {
void BSTArrayBase_dtor(BSTArrayBase* base);

// BSTArrayBase with its out-of-line destructor (not declared in the shared header yet).
struct BSTArrayBaseOwner : BSTArrayBase
{
    ~BSTArrayBaseOwner() { BSTArrayBase_dtor(this); }
};

class ScrapHeap;

class BSScrapArrayAllocator
{
public:
    void Deallocate();

    ScrapHeap* pAllocator;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSScrapArray
{
public:
    ~BSScrapArray()
    {
        T* pData = static_cast<T*>(allocator.data);
        if (pData)
        {
            unsigned int uiCount = base.size;
            for (unsigned int i = 0; i < uiCount; ++i)
                pData[i].~T();
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBaseOwner base;
};

class BSFixedString
{
public:
    ~BSFixedString();

    void* pData;
};

class ActionInput
{
public:
    virtual ~ActionInput();

    char inputState[0x20];
};

class BGSActionData : public ActionInput
{
public:
    virtual ~BGSActionData() {}

    BSFixedString AnimationEvent;
    BSFixedString TargetAnimationEvent;
    char actionState[0x28];
};

class __declspec(novtable) TESActionData : public BGSActionData
{
public:
    virtual ~TESActionData() {}
};

namespace AnimationSystemUtils {

struct UtilsClipData
{
    ~UtilsClipData();

    char clipState[0x20];
};

}

class CombatAnimation
{
public:
    enum STATE
    {
        STATE_NONE
    };

    ~CombatAnimation();

    TESActionData ActionData;
    BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
    STATE eState;
};

// src: PC_PDB_2019 0x140863280
CombatAnimation::~CombatAnimation()
{
}
}   // namespace f4m_140863280

// @f4 0x14086ac50
// CombatSharedPathT<CombatPath>::BeginPath   combatsharedpath.inl:161
namespace f4m_14086ac60 {
struct HandleBase {
  virtual ~HandleBase();
  virtual void destroy() throw();
  volatile long count;
  __forceinline void DestroyReference() throw() { destroy(); }
  __forceinline void release() throw() {
    unsigned refs = _InterlockedDecrement(&count);
    if (!(refs & 0x3ff))
      DestroyReference();
  }
};
struct CombatState {
  char state[0x48];
  unsigned flags;
};
struct CombatController {
  char controller[0x58];
  CombatState *current;
};
struct Actor {
  char objectData[0x20];
  HandleBase handle;
  char referenceAndActorState[0x328 - 0x30];
  CombatController *pCombatController;
};

struct ActorHandle {
  unsigned value;
  ActorHandle(unsigned v) : value(v) {}
  ActorHandle(const ActorHandle &h) : value(h.value) {}
  operator unsigned() const { return value; }
};
extern const ActorHandle BSUntypedPointerHandle_hNull;
extern bool BSPointerHandleManagerInterface_GetSmartPointer_2(unsigned &, Actor *&) throw();
struct ActorRef {
  Actor *held;
  Actor *actor;
  __forceinline void clear() throw() {
    actor = 0;
    if (held) {
      Actor *old = held;
      held = 0;
      old->handle.release();
    }
  }
  __forceinline ActorRef(ActorHandle h) : held(0) {
    BSPointerHandleManagerInterface_GetSmartPointer_2(h.value, held);
    actor = held;
  }
};
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  ActorRef spActor, spPartner;
  bool Lock() throw();
  __forceinline AcquirePartnerLock(ActorHandle attacker,
                                   ActorHandle partner) throw()
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  void Restore() {
    partnerLock->Unlock();
    actorLock->Lock();
    actorLock = 0;
    partnerLock = 0;
  }
  ~AcquirePartnerLock() throw();
};

class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  long refCount;
  unsigned flags;
  ActorHandle hActor;
  enum STATE { RUNNING = 2, FAILED = 6, STOPPING = 7, STOPPED = 8 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
};
class CombatMovementRequest {
public:
  char header[16];
  int flags;
};
extern bool CombatSharedPath_SendMovementRequest(Actor &, CombatMovementRequest *);
extern unsigned DAT_145a5c828;
template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList {
    ActorHandle *data;
    unsigned capacity, allocatorState, count;
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.count ? PartnerArray.data[0] : BSUntypedPointerHandle_hNull;
  }

protected:
  bool StartQueuedPath();
  void ClearCurrentPartner();
  void BeginPath();
};
template <>
// src: PC_PDB_2019 0x14086ac60
void CombatSharedPathT<CombatPath>::BeginPath() {
  if (!spMovementRequest && eInternalState != RUNNING && testFlag(2)) {
    SetState(FAILED);
    eInternalState = FAILED;
    return;
  }
  if (eState == STOPPING) {
    SetState(STOPPED);
    eInternalState = STOPPED;
    return;
  }
  if (spMovementRequest && eInternalState != RUNNING) {
    SetState(RUNNING);
    eInternalState = STOPPED;
    AcquirePartnerLock partnerLock(hActor, partner());
    bool valid = partnerLock.spActor.actor && partnerLock.spPartner.actor &&
                 partnerLock.spActor.actor->pCombatController &&
                 partnerLock.spPartner.actor->pCombatController;
    if (valid) {
      partnerLock.Lock();
      Actor *actor = partnerLock.spActor.actor;
      if (actor && partnerLock.spPartner.actor &&
          CombatSharedPath_SendMovementRequest(*partnerLock.spPartner.actor, spMovementRequest)) {
        if (partnerLock.actorLock && partnerLock.partnerLock) {
          partnerLock.Restore();
          actor = partnerLock.spActor.actor;
        }
        actor->pCombatController->current->flags |= DAT_145a5c828;
        CombatPath *old = spPartnerFollowPath;
        if (old) {
          spPartnerFollowPath = 0;
          if (!_InterlockedDecrement(&old->refCount))
            old->DeleteThis();
        }
        if (((spMovementRequest->flags >> 29) & 7) == 4 && !StartQueuedPath())
          ClearCurrentPartner();
      } else
        ClearCurrentPartner();
    } else {
      partnerLock.spPartner.clear();
      partnerLock.spActor.clear();
      ClearCurrentPartner();
    }
  } else if (!StartQueuedPath() && eState != FAILED)
    Repath();
}
}   // namespace f4m_14086ac60

// @f4 0x14086af00
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge,CombatPathingSearchPolicyCharge> >::Build   combatpath.inl:120
namespace f4m_14086af10 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void* MemoryManager_Allocate(uint64_t* heap, size_t size, uint32_t alignment, bool aligned);    // src: symbol map (MemoryManager::Allocate)
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);                      // src: symbol map (MemoryManager::Deallocate)

// Reference-counted object (count at 0x08), released through its first virtual function.
class Shared_14086af10 {
public:
    virtual void Unk00(uint32_t flags);     // called with 1 when the last reference goes

    // Drops one reference; the last one releases the object.
    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;                 // 0x08  reference count
};

// Owning reference to a Shared_14086af10.
struct SharedRef_14086af10 {
    SharedRef_14086af10(Shared_14086af10* target) : object(target)
    {
        if (object)
            _InterlockedIncrement(reinterpret_cast<long*>(&object->unk08));
    }
    ~SharedRef_14086af10()
    {
        if (object)
            object->DecRef();
    }

    Shared_14086af10* object;
};

// The 0xB0-byte request object, reference counted at 0x00.
struct Request_14086af10 {
    uint32_t unk00;                 // 0x00  reference count
};

Request_14086af10* BSPathingSolution_ctor(void* memory);         // constructs the request in memory
void BSPathingSolution_dtor(Request_14086af10* request);         // destroys the request

// Owning reference to a request; the last one destroys and frees it.
struct RequestRef_14086af10 {
    RequestRef_14086af10(Request_14086af10* target) : request(target)
    {
        if (request)
            _InterlockedIncrement(reinterpret_cast<long*>(&request->unk00));
    }
    ~RequestRef_14086af10()
    {
        Request_14086af10* held = request;
        if (held && _InterlockedDecrement(reinterpret_cast<long*>(&held->unk00)) == 0) {
            BSPathingSolution_dtor(held);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, reinterpret_cast<OwnedObject*>(held), 0);
        }
    }

    Request_14086af10* request;
};

// The object whose first field the request is made for.
struct Source_14086af10 {
    Shared_14086af10* target;       // 0x00
};

struct Queue_14086af10;
struct Handler_14086af10;

extern Queue_14086af10* DAT_1458ceb18;
extern Handler_14086af10* DAT_145a5c770;

bool BSPathing_BuildPath(Queue_14086af10* queue, const SharedRef_14086af10& target, const RequestRef_14086af10& request);
bool CombatPathManager_SetPath(Handler_14086af10* handler, void* argument, const SharedRef_14086af10& target,
                   const RequestRef_14086af10& request);

// Builds a new request and passes it, with the source's target, to the queue and then to the handler; true when
// both accept it.
bool CombatPathRequest_Build(Source_14086af10* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xb0, 0, false);
    RequestRef_14086af10 request(memory ? BSPathingSolution_ctor(memory) : 0);
    bool queued = BSPathing_BuildPath(DAT_1458ceb18, source->target, request);
    return queued ? CombatPathManager_SetPath(DAT_145a5c770, argument, source->target, request) : false;
}
}   // namespace f4m_14086af10

// @f4 0x14086b070
// CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyWithdraw,CombatPathingSearchPolicyWithdraw> >::Build   combatpath.inl:120
namespace f4m_14086b080 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
void __fastcall MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
void* BSPathingSolution_ctor(void* mem);
void BSPathingSolution_dtor(void* obj);
extern void* DAT_1458ceb18;
extern void* DAT_145a5c770;
}

struct _14086b080_Node {
    long refCount;
};

struct _14086b080_NodePtr {
    _14086b080_Node* ptr;
    _14086b080_NodePtr(_14086b080_Node* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14086b080_NodePtr() {
        _14086b080_Node* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, p, false);
        }
    }
};

struct _14086b080_Ref {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14086b080_RefPtr {
    _14086b080_Ref* ptr;
    _14086b080_RefPtr(_14086b080_Ref* p) : ptr(p) {
        if (ptr) _InterlockedIncrement(&ptr->refCount);
    }
    ~_14086b080_RefPtr() {
        _14086b080_Ref* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

extern "C" {
bool BSPathing_BuildPath(void* map, const _14086b080_RefPtr& a, _14086b080_NodePtr* n);
bool CombatPathManager_SetPath(void* map, void* k, const _14086b080_RefPtr& a, _14086b080_NodePtr* n);
}

// Allocates a tracking node and registers it in both global tables.
// src: reasoned name
bool RegisterTrackingNode_14086b080(_14086b080_Ref** self, void* arg2) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(DAT_1438cc980, 0xb0, 0, false);
    _14086b080_NodePtr node(mem ? (_14086b080_Node*)BSPathingSolution_ctor(mem) : 0);
    bool ok = BSPathing_BuildPath(DAT_1458ceb18, *self, &node);
    return ok ? CombatPathManager_SetPath(DAT_145a5c770, arg2, *self, &node) : false;
}
}   // namespace f4m_14086b080

// @f4 0x14086f080
// CombatBehaviorTreeNodeObject1<CombatBehaviorChargePast,bool>::Enter   combatbehaviortreenode.inl:107
namespace f4m_14086f090 {
struct NodeName {
    __forceinline NodeName() {
        CombatBehaviorEventSink_ctor();
    }

    void CombatBehaviorEventSink_ctor();

    uint8_t data[0x1f];
};

struct NodeLinks {
    __forceinline NodeLinks() : first(0), second(0) {}

    void* first;
    void* second;
};

struct CommandNode {
    __forceinline explicit CommandNode(uint8_t flags) : flags(flags), active(true) {}

    uint8_t type;
    NodeName name;
    NodeLinks links;
    uint8_t unk30;
    uint8_t flags;
    bool active;
};

struct CommandBuffer {
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    uint8_t* data;
    uint32_t unk08;
    uint32_t used;
    uint8_t unk10[0x110];
    uint32_t current;
};

void CombatBehaviorChargePast_Enter(uint8_t* command);

struct CommandWriter {
    void CombatBehaviorTreeNodeObject1_Enter(CommandBuffer* buffer);

    uint8_t unk00[0x28];
    uint8_t flags;
};

// Appends a command node and processes the current command.
void CommandWriter::CombatBehaviorTreeNodeObject1_Enter(CommandBuffer* buffer) {
    uint32_t newUsed = buffer->used + 0x40;
    buffer->CombatBehaviorStack_CheckBuffer(newUsed);
    uint32_t offset = buffer->used;
    buffer->used = newUsed;
    void* memory = buffer->data + offset;
    if (memory) {
        new (memory) CommandNode(flags);
    }
    CombatBehaviorChargePast_Enter(buffer->data + buffer->current);
}
}   // namespace f4m_14086f090

// @f4 0x14086f550
// CombatBehaviorTreeNodeObject<CombatBehaviorChargePast>::Enter   combatbehaviortreenode.inl:95
namespace f4m_14086f560 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)
class CombatNonSupportContactEvent;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor(); }

    // CombatBehaviorEventSink<CombatBehaviorChargePast,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor();
};

// A behavior that charges past a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorChargePast : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorChargePast, CombatNonSupportContactEvent> {
public:
    CombatBehaviorChargePast() : passed(false), charging(true) {}

    // CombatBehaviorChargePast::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChargePast_Enter();
    void Enter() { CombatBehaviorChargePast_Enter(); }

    uint8_t unset02[30];  // src: reasoned (not set by the constructor)
    CombatPointer first;
    CombatPointer second;
    uint8_t unset30[1];  // src: reasoned (not set by the constructor)
    bool passed;
    bool charging;
    uint8_t unset33[0xD];  // src: reasoned (not set by the constructor)
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChargePast>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChargePast))) CombatBehaviorChargePast;
    thread->GetObject<CombatBehaviorChargePast>()->Enter();
}
}   // namespace f4m_14086f560

// @f4 0x1408770e0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1408770f0 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath : public CombatObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// The stack of behavior objects of one behavior thread.  src: PC_PDB_2019 CombatBehaviorStack
class CombatBehaviorStack {
public:
    // A position on the stack.  src: PC_PDB_2019 CombatBehaviorStack::ObjectPtr
    class ObjectPtr {
    public:
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };

    void CheckBuffer(uint32_t auiSize);

    template <class T>
    ObjectPtr Allocate()
    {
        uint32_t newSize = uiSize + sizeof(T);
        CheckBuffer(newSize);
        ObjectPtr result;
        result.pStack = this;
        result.uiPosition = uiSize;
        uiSize = newSize;
        new (pBuffer + result.uiPosition) T();
        return result;
    }

    unsigned char* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
};

class CombatBehaviorTreeNode;

// A BSTTuple<const CombatBehaviorTreeNode*, unsigned int>.  src: PC_PDB_2019 BSTTuple
struct Unknown1408770f0FrameTuple {
    const CombatBehaviorTreeNode* first;
    uint32_t second;
};

// A BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>.  src: PC_PDB_2019 BSTSmallArray
class Unknown1408770f0FrameArray {
public:
    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        Unknown1408770f0FrameTuple* heap;
        Unknown1408770f0FrameTuple local[16];
    };
    BSTArrayBase base;
};

// A thread running a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread {
public:
    template <class T>
    T* GetCurrentObject()
    {
        return reinterpret_cast<T*>(Stack.pBuffer + uiStackPosition);
    }

    CombatBehaviorStack Stack;
    Unknown1408770f0FrameArray StackFrameArray;
    uint32_t uiStackPosition;
};

// A node of a combat behavior tree.  src: PC_PDB_2019 CombatBehaviorTreeNode
class CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// A tree node that keeps an object of type T on the thread's stack.  src: PC_PDB_2019 CombatBehaviorTreeNodeObjectBase
template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const;
};

// The current combat AI time.  src: PC_PDB_2019 (AITimer static members)
extern float AITimer_fTimer;

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) {}

    void Start(float afDuration)
    {
        fStartTime = AITimer_fTimer;
        fTargetTime = afDuration;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 (CombatBehaviorNode)
class CombatBehaviorNode {
};

// src: PC_PDB_2019 (ConditionalChildSelector)
class ConditionalChildSelector {
};

// A selector that re-picks its child on an interval.  src: PC_PDB_2019 CombatBehaviorDynamicSelector
template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector {
public:
    CombatBehaviorDynamicSelector(float afInterval = 1.0f) : pChildThread(0), uiCurrentChild(0xffffffff), fInterval(afInterval)
    {
        UpdateTimer.Start(afInterval);
    }

    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    CombatBehaviorThread* pChildThread;
    uint32_t uiCurrentChild;
    float fInterval;
    AITimer UpdateTimer;
};

// Rebuilds the behavior's object on the thread's stack and reads it from a save game.  src: PC_PDB_2019 0x1408770f0
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicSelector<ConditionalChildSelector> >::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer) const
{
    apThread->Stack.Allocate<CombatBehaviorDynamicSelector<ConditionalChildSelector> >();
    apThread->GetCurrentObject<CombatBehaviorDynamicSelector<ConditionalChildSelector> >()->LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_1408770f0

// @f4 0x1408773b0
// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChargePast>::LoadGame   combatbehaviortreenode.inl:70
namespace f4m_1408773c0 {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// A buffer a saved game is read from.  src: RTTI
class BGSLoadFormBuffer;

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// src: RTTI (class key)
class CombatNonSupportContactEvent;

// The empty first base of a behavior (the event sink sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Lets a behavior receive one kind of combat event.  src: modding community (Buffout 4 PDB)
template <class Behavior, class Event>
class CombatBehaviorEventSink {
public:
    CombatBehaviorEventSink() { CombatBehaviorEventSink_ctor(); }

    // CombatBehaviorEventSink<CombatBehaviorChargePast,CombatNonSupportContactEvent>::CombatBehaviorEventSink(void)  // src: modding community (Buffout 4 PDB)
    CombatBehaviorEventSink* CombatBehaviorEventSink_ctor();
};

// A behavior that charges past a target.  src: RTTI (name); layout src: reasoned
class CombatBehaviorChargePast : public CombatBehaviorBase, public CombatBehaviorEventSink<CombatBehaviorChargePast, CombatNonSupportContactEvent> {
public:
    CombatBehaviorChargePast() : passed(false), charging(true) {}

    // CombatBehaviorChargePast::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChargePast_Enter();
    void Enter() { CombatBehaviorChargePast_Enter(); }
    // CombatBehaviorChargePast::LoadGame(BGSLoadFormBuffer*)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChargePast_LoadGame(BGSLoadFormBuffer* buffer);
    void LoadGame(BGSLoadFormBuffer* buffer) { CombatBehaviorChargePast_LoadGame(buffer); }

    uint8_t unset02[30];  // src: reasoned (not set by the constructor)
    CombatPointer first;
    CombatPointer second;
    uint8_t unset30[1];  // src: reasoned (not set by the constructor)
    bool passed;
    bool charging;
    uint8_t unset33[0xD];  // src: reasoned (not set by the constructor)
};

// The part of a behavior tree node that keeps its behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Loads the node: makes its behavior object on top of the thread's stack and lets it read its saved state.
// src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChargePast>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChargePast))) CombatBehaviorChargePast;
    thread->GetObject<CombatBehaviorChargePast>()->LoadGame(buffer);
}
}   // namespace f4m_1408773c0

// @f4 0x140878830
// CombatSharedPathT<CombatCoveredPath>::LoadGame   combatsharedpath.inl:612
namespace f4m_140878840 {
class BGSLoadGameBuffer;
class BSPathingSolution;
class CombatSharedObject;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {};
class CombatMovementRequest : public CombatObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

template <class T> class BSTSmartPointer {
public:
  T *pObject;
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class AITimer {
public:
  float fStart;
  float fEnd;
};
template <class T> class CombatFlagsT {
public:
  T iFlags;
};

extern void CombatCoveredPath_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatObject *CombatObjectT_Load(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatSharedObject *CombatObjectT_LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *self) throw();
extern bool BSTArray_SetSize(void *self, unsigned int aiNewSize) throw();
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *self, void *arhHandle) throw();
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void *apData, unsigned int auiSize, unsigned int auiElementSize) throw();
extern void CombatFlagsT_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void AITimer_LoadGame(AITimer *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();

class CombatCoveredPath {
public:
  virtual ~CombatCoveredPath();
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pad[0x78 - 8];
};

struct ActorHandle {
  unsigned int uiHandle;
};
template <class T> struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

  BSTSmartPointer<BSPathingSolution> spPath;
  NiPointer<CombatPath> spMeetPartnerPath;
  NiPointer<CombatPath> spPartnerPath;
  NiPointer<CombatPath> spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle> PartnerArray;
  int eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength;
  float fFollowPathLength;
};

// src: PC_PDB_2019 0x140878840
template <>
void CombatSharedPathT<CombatCoveredPath>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
  PathingStreamLoadGame stream(apLoadGameBuffer);
  BSPathingStreamRead &rStream = stream;
  rStream.ReadPathingSolution(spPath);
  spMeetPartnerPath = static_cast<CombatPath *>(CombatObjectT_Load(apLoadGameBuffer));
  spPartnerPath = static_cast<CombatPath *>(CombatObjectT_Load(apLoadGameBuffer));
  spPartnerFollowPath = static_cast<CombatPath *>(CombatObjectT_Load(apLoadGameBuffer));
  spMovementRequest = reinterpret_cast<CombatMovementRequest *>(CombatObjectT_LoadPointer(apLoadGameBuffer));
  unsigned int uiCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  BSTArray_SetSize(&PartnerArray, uiCount);
  for (unsigned int i = 0; i < uiCount; ++i)
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &PartnerArray[i]);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eInternalState, 4, 4);
  CombatFlagsT_LoadGame(&InternalFlags, apLoadGameBuffer);
  AITimer_LoadGame(&UpdateTimer, apLoadGameBuffer);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fPathLength, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fFollowPathLength, 4, 4);
}
}   // namespace f4m_140878840

// @f4 0x140878a00
// CombatSharedPathT<CombatPath>::LoadGame   combatsharedpath.inl:612
namespace f4m_140878a10 {
class BGSLoadGameBuffer;
class BSPathingSolution;
class CombatSharedObject;

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
};
class CombatObject : public NiRefObject {};
class CombatPath : public CombatObject {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);
  char pathData[0x40 - 0x10];
};
class CombatMovementRequest : public CombatObject {};

template <class T> class NiPointer {
public:
  T *object;
  NiPointer &operator=(T *p) {
    T *old = object;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      object = p;
      if (old) {
        unsigned int uiCount = _InterlockedDecrement(&old->refCount);
        if (uiCount == 0)
          old->DeleteThis();
      }
    }
    return *this;
  }
};

template <class T> class BSTSmartPointer {
public:
  T *pObject;
};

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void ReadPathingSolution(BSTSmartPointer<BSPathingSolution> &arSolution);
};

class PathingStreamLoadGame : public BSPathingStreamRead {
public:
  PathingStreamLoadGame(BGSLoadGameBuffer *apBuffer) throw();
  virtual ~PathingStreamLoadGame() throw();
  BGSLoadGameBuffer *pBuffer;
};

class AITimer {
public:
  float fStart;
  float fEnd;
};
template <class T> class CombatFlagsT {
public:
  T iFlags;
};

extern void CombatPath_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatObject *CombatObjectT_Load(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern CombatSharedObject *CombatObjectT_LoadPointer(BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern unsigned int BGSLoadGameBuffer_LoadVariableSizedValue(BGSLoadGameBuffer *self) throw();
extern bool BSTArray_SetSize(void *self, unsigned int aiNewSize) throw();
extern bool BGSLoadGameBuffer_LoadFormID(BGSLoadGameBuffer *self, void *arhHandle) throw();
extern void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer *self, void *apData, unsigned int auiSize, unsigned int auiElementSize) throw();
extern void CombatFlagsT_LoadGame(void *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();
extern void AITimer_LoadGame(AITimer *self, BGSLoadGameBuffer *apLoadGameBuffer) throw();


struct ActorHandle {
  unsigned int uiHandle;
};
template <class T> struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  T &operator[](unsigned int i) { return static_cast<T *>(data)[i]; }
};

template <class T> class CombatSharedPathT : public T {
public:
  virtual void LoadGame(BGSLoadGameBuffer *apLoadGameBuffer);

  BSTSmartPointer<BSPathingSolution> spPath;
  NiPointer<CombatPath> spMeetPartnerPath;
  NiPointer<CombatPath> spPartnerPath;
  NiPointer<CombatPath> spPartnerFollowPath;
  NiPointer<CombatMovementRequest> spMovementRequest;
  BSTArray<ActorHandle> PartnerArray;
  int eInternalState;
  CombatFlagsT<int> InternalFlags;
  AITimer UpdateTimer;
  float fPathLength;
  float fFollowPathLength;
};

// src: PC_PDB_2019 0x140878a10
template <>
void CombatSharedPathT<CombatPath>::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
  CombatPath_LoadGame(this, apLoadGameBuffer);
  PathingStreamLoadGame stream(apLoadGameBuffer);
  BSPathingStreamRead &rStream = stream;
  rStream.ReadPathingSolution(spPath);
  spMeetPartnerPath = static_cast<CombatPath *>(CombatObjectT_Load(apLoadGameBuffer));
  spPartnerPath = static_cast<CombatPath *>(CombatObjectT_Load(apLoadGameBuffer));
  spPartnerFollowPath = static_cast<CombatPath *>(CombatObjectT_Load(apLoadGameBuffer));
  spMovementRequest = reinterpret_cast<CombatMovementRequest *>(CombatObjectT_LoadPointer(apLoadGameBuffer));
  unsigned int uiCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
  BSTArray_SetSize(&PartnerArray, uiCount);
  for (unsigned int i = 0; i < uiCount; ++i)
    BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &PartnerArray[i]);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &eInternalState, 4, 4);
  CombatFlagsT_LoadGame(&InternalFlags, apLoadGameBuffer);
  AITimer_LoadGame(&UpdateTimer, apLoadGameBuffer);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fPathLength, 4, 4);
  BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fFollowPathLength, 4, 4);
}
}   // namespace f4m_140878a10

// @f4 0x140881830
// CombatSharedPathT<CombatCoveredPath>::UpdatePath   combatsharedpath.inl:489
namespace f4m_140881840 {
class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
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
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle();
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_hNull;
class CombatController;
class Actor : public TESObjectREFR {
public:
  char actorState[0x328 - sizeof(TESObjectREFR)];
  CombatController *pCombatController;
};
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  CombatHandlePtr(ActorHandle ahObject) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
        ahObject, spObject);
    pObject = spObject.m_pObject;
  }
  void clear() {
    pObject = 0;
    spObject = 0;
  }
};
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class CombatPathController;
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  CombatHandlePtr<Actor> spActor, spPartner;
  bool Lock();
  AcquirePartnerLock(ActorHandle attacker, ActorHandle partner)
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  ~AcquirePartnerLock();
};

class CombatPath : public NiRefObject {
public:
  virtual ~CombatPath();
  virtual void pathSlot2();
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &length) const;
  float pathLength() {
    float length = 0;
    return GetPathDistance(length) ? length : -1.0f;
  }
  ActorHandle hActor;
  enum STATE { FAILED = 6 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
  CombatPathController *GetPathController(unsigned) const;
  void RemovePathController(CombatPathController *);
};
// The covered-path variant: its own Update and Repath, plus 0x38 bytes of cover state.
class CombatCoveredPath : public CombatPath {
public:
  virtual void Update();
  char coverData[0x38];

protected:
  void Repath();
};
class CombatMovementRequest : public NiRefObject {
public:
  virtual ~CombatMovementRequest();
  virtual void requestSlot2();
  virtual void requestSlot3();
  virtual void requestSlot4();
  virtual void Update();
  int flags;
  int requestType() const { return (flags >> 29) & 7; }
  void cancel() {
    flags &= 0x1fffffff;
    flags |= 3u << 29;
  }
};

template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size
               ? static_cast<const ActorHandle *>(PartnerArray.data)[0]
               : BSUntypedPointerHandle_hNull;
  }

protected:
  void UpdatePath();
};

extern SettingT<GameSettingCollection>
    fCombatSharedPathMeetPartnerStartPathDistance;
extern unsigned DAT_145a59530, DAT_145a5952c;
class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *);
};

// src: PC_PDB_2019 0x140881840
template <> void CombatSharedPathT<CombatCoveredPath>::UpdatePath() {
  if (spMeetPartnerPath) {
    spMeetPartnerPath->Update();

    if (unsigned(spMeetPartnerPath->eState) - 5u <= 1 ||
        !(spMeetPartnerPath->pathLength() >=
          fCombatSharedPathMeetPartnerStartPathDistance.uValue.f) ||
        !spMovementRequest) {
      CombatPath *previous = spMeetPartnerPath;
      if (previous) {
        spMeetPartnerPath = 0;
        previous->DecRefCount();
      }
      Repath();
      if (spMovementRequest) {
        AcquirePartnerLock partnerLock(hActor, partner());
        bool valid = partnerLock.spActor.pObject &&
                     partnerLock.spPartner.pObject &&
                     partnerLock.spActor.pObject->pCombatController &&
                     partnerLock.spPartner.pObject->pCombatController;
        if (valid) {
          partnerLock.Lock();
          if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
              spMovementRequest->GetRefCount() >= 2 &&
              spMovementRequest->requestType() - 2u > 1) {
            spMovementRequest->Update();
          } else {
            spMovementRequest->cancel();
          }
        } else {
          partnerLock.spPartner.clear();
          partnerLock.spActor.clear();
          spMovementRequest->cancel();
        }
      }
    }
  } else
    CombatCoveredPath::Update();
  if (spMovementRequest && (spMovementRequest->requestType() == 3 ||
                            spMovementRequest->GetRefCount() < 2)) {
    CombatMovementRequest *old = spMovementRequest;
    spMovementRequest = 0;
    if (old)
      old->DecRefCount();
    if (testFlag(2) && !testFlag(3)) {
      SetState(FAILED);
      eInternalState = FAILED;
    } else {
      if (!(DAT_145a59530 & 1)) {
        DAT_145a59530 |= 1;
        DAT_145a5952c = CombatObjectBase::GenerateClassType(
            "CombatFollowTargetPathController");
      }
      RemovePathController(GetPathController(DAT_145a5952c));
    }
  }
}
}   // namespace f4m_140881840

// @f4 0x140881b00
// CombatSharedPathT<CombatPath>::UpdatePath   combatsharedpath.inl:489
namespace f4m_140881b10 {
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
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
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle();
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

extern const ActorHandle BSUntypedPointerHandle_hNull;
class CombatController;
class Actor : public TESObjectREFR {
public:
  char actorState[0x328 - sizeof(TESObjectREFR)];
  CombatController *pCombatController;
};
template <class T> class CombatHandlePtr {
public:
  NiPointer<T> spObject;
  T *pObject;
  CombatHandlePtr(ActorHandle ahObject) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(
        ahObject, spObject);
    pObject = spObject.m_pObject;
  }
  void clear() {
    pObject = 0;
    spObject = 0;
  }
};
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class CombatPathController;
struct AcquirePartnerLock {
  BSSpinLock *actorLock, *partnerLock;
  CombatHandlePtr<Actor> spActor, spPartner;
  bool Lock();
  AcquirePartnerLock(ActorHandle attacker, ActorHandle partner)
      : actorLock(0), partnerLock(0), spActor(attacker), spPartner(partner) {}
  ~AcquirePartnerLock();
};

class CombatPath : public NiRefObject {
public:
  virtual ~CombatPath();
  virtual void pathSlot2();
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void pathSlot8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &length) const;
  float pathLength() {
    float length = 0;
    return GetPathDistance(length) ? length : -1.0f;
  }
  ActorHandle hActor;
  enum STATE { FAILED = 6 };
  STATE eState;
  char requestData[0x40 - 0x18];
  void SetState(STATE);
  void Repath();
  CombatPathController *GetPathController(unsigned) const;
  void RemovePathController(CombatPathController *);
};
class CombatMovementRequest : public NiRefObject {
public:
  virtual ~CombatMovementRequest();
  virtual void requestSlot2();
  virtual void requestSlot3();
  virtual void requestSlot4();
  virtual void Update();
  int flags;
  int requestType() const { return (flags >> 29) & 7; }
  void cancel() {
    flags &= 0x1fffffff;
    flags |= 3u << 29;
  }
};

template <class Base> class CombatSharedPathT : public Base {
public:
  void *spPath;
  CombatPath *spMeetPartnerPath, *spPartnerPath, *spPartnerFollowPath;
  CombatMovementRequest *spMovementRequest;
  struct PartnerList : BSTArrayHeapAllocator, BSTArrayBase {
  } PartnerArray;
  typename Base::STATE eInternalState;
  int InternalFlags;
  bool testFlag(unsigned n) const { return (unsigned(InternalFlags) >> n) & 1; }
  const ActorHandle &partner() const {
    return PartnerArray.size
               ? static_cast<const ActorHandle *>(PartnerArray.data)[0]
               : BSUntypedPointerHandle_hNull;
  }

protected:
  void UpdatePath();
};

extern SettingT<GameSettingCollection>
    fCombatSharedPathMeetPartnerStartPathDistance;
extern unsigned DAT_145a59530, DAT_145a5952c;
class CombatObjectBase {
public:
  static unsigned GenerateClassType(const char *);
};

// src: PC_PDB_2019 0x140881b10
template <> void CombatSharedPathT<CombatPath>::UpdatePath() {
  if (spMeetPartnerPath) {
    spMeetPartnerPath->Update();

    if (unsigned(spMeetPartnerPath->eState) - 5u <= 1 ||
        !(spMeetPartnerPath->pathLength() >=
          fCombatSharedPathMeetPartnerStartPathDistance.uValue.f) ||
        !spMovementRequest) {
      CombatPath *previous = spMeetPartnerPath;
      if (previous) {
        spMeetPartnerPath = 0;
        previous->DecRefCount();
      }
      Repath();
      if (spMovementRequest) {
        AcquirePartnerLock partnerLock(hActor, partner());
        bool valid = partnerLock.spActor.pObject &&
                     partnerLock.spPartner.pObject &&
                     partnerLock.spActor.pObject->pCombatController &&
                     partnerLock.spPartner.pObject->pCombatController;
        if (valid) {
          partnerLock.Lock();
          if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
              spMovementRequest->GetRefCount() >= 2 &&
              spMovementRequest->requestType() - 2u > 1) {
            spMovementRequest->Update();
          } else {
            spMovementRequest->cancel();
          }
        } else {
          partnerLock.spPartner.clear();
          partnerLock.spActor.clear();
          spMovementRequest->cancel();
        }
      }
    }
  } else
    CombatPath::Update();
  if (spMovementRequest && (spMovementRequest->requestType() == 3 ||
                            spMovementRequest->GetRefCount() < 2)) {
    CombatMovementRequest *old = spMovementRequest;
    spMovementRequest = 0;
    if (old)
      old->DecRefCount();
    if (testFlag(2) && !testFlag(3)) {
      SetState(FAILED);
      eInternalState = FAILED;
    } else {
      if (!(DAT_145a59530 & 1)) {
        DAT_145a59530 |= 1;
        DAT_145a5952c = CombatObjectBase::GenerateClassType(
            "CombatFollowTargetPathController");
      }
      RemovePathController(GetPathController(DAT_145a5952c));
    }
  }
}
}   // namespace f4m_140881b10
