#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x1410cc7e0
// CombatBehaviorContextAcquireObject::Enter   combatbehavioracquire.cpp:187
namespace f4m_1410cc7f0 {
// src: PC_PDB_2019 0x1410cc7f0
// CombatBehaviorContextAcquireObject::Enter
// Unit: Game/AI/Combat/CombatBehaviorAcquire.cpp (CombatBehaviorAcquire.obj)
//
// Entering the acquire-object behaviour.  The attacker comes from the thread-local behaviour
// state: the combat controller's cached pointer when it has one, otherwise the actor resolved
// from its handle into a smart pointer held for the length of the step.  While the retry timer
// has run out and nothing more important holds the resource, an actor that can use weapons, may
// pick objects up, has some confidence and can move looks for an object to acquire: it is worth
// walking to one only once the last acquisition is old enough, while the actor is not already
// pathing or fleeing, and then only when it fights unarmed or its target is far away.  Any other
// answer re-arms the retry timer and fails the behaviour.

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    // Release, then pick the other holder's object up again: dropping the last reference can run
    // arbitrary code, so the pointer has to be read back either way.
    template <class T, class S>
    void DecRefCountThen(T*& arpOut, S& arSource)
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
        {
            DeleteThis();
            arpOut = arSource.spActor.m_pObject;
        }
        else
            arpOut = arSource.spActor.m_pObject;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* m_pObject;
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
public:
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

// src: PC_PDB_2019 RACE_DATA  (shared/tesforms/character/tesrace.h)
struct RACE_DATA
{
    float fHeightMale;                              // +0x00
    float fHeightFemale;                            // +0x04
    float fWeightMaleX;                             // +0x08
    float fWeightMaleY;
    float fWeightMaleZ;
    float fWeightFemaleX;                           // +0x14
    float fWeightFemaleY;
    float fWeightFemaleZ;
    int iFlags;                                     // +0x20
};

// src: PC_PDB_2019 TESRace  (shared/tesforms/character/tesrace.h)
class TESRace : public TESForm
{
public:
    bool QCanUseWeapons() const;                    // 0x140603fb0

    // The object-acquiring race flag (RACE_DATA::iFlags bit 28).
    bool QCanAcquireObjects() const
    {
        return (((unsigned int)Data.iFlags) >> 28) & 1;
    }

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    RACE_DATA Data;                                 // +0x180
};

enum ACTOR_CONFIDENCE
{
    ACTOR_CONFIDENCE_COWARD = 0,
    ACTOR_CONFIDENCE_CAUTIOUS = 1,
    ACTOR_CONFIDENCE_AVERAGE = 2,
    ACTOR_CONFIDENCE_BRAVE = 3,
    ACTOR_CONFIDENCE_FOOLHARDY = 4
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    ACTOR_CONFIDENCE GetActorConfidence();          // 0x140da3820
    bool CanMove() const;                           // 0x140d89c60
    bool HasActivePath() const;                     // 0x140daf880
    bool IsFleeing();                               // 0x140d97220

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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    TESRace* pRace;                                 // +0x418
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
    // 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The same resolve as above (0x140023870), declared again for the target's call site alone: the
// holder it fills is not touched through anything but the argument, so nothing else in the block
// has to be assumed to read it.
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_hNull;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern const float AITimer_fTimer;

class AITimer
{
public:
    AITimer() { }

    bool QDone() const
    {
        return AITimer_fTimer - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp() { }

    float fTimeStamp;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
template <class T>
class CombatBlackboardKey;

class CombatBlackboard
{
public:
    // 0x1409baf30 (AITimer), 0x14088a390 (AITimeStamp)
    template <class T> T GetValue(const CombatBlackboardKey<T>& arKey) const;
    // 0x1409bb070 (AITimer)
    template <class T> void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

// The acquire-object retry timer, the acquire-object resource name, and the time stamp of the
// last object the actor went for.
extern const CombatBlackboardKey<AITimer> AcquireObjectTimerKey;
extern const BSFixedString CombatMovementResource;
extern const CombatBlackboardKey<AITimeStamp> CombatDisarmedTimeStampKey;

// The shortest gap between two acquisitions, the greatest distance to a target that still leaves
// time to acquire something, and the retry delay after a refused acquisition.
extern const float DAT_1437249e0;
extern const float DAT_143724ab8;
extern const float DAT_143724b00;

class CombatController;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    unsigned int GetResourcePriority(const BSFixedString& arName) const;    // 0x1410c0210

    uint64_t unk000;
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
    CombatController* pCombatController;            // +0x068
};

class CombatGroup;
class CombatState;
class CombatInventory;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;                      // +0x040
    CombatState* pCombatState;                      // +0x048
    CombatInventory* pCombatInventory;              // +0x050
    CombatBlackboard* pCombatBlackboard;            // +0x058
    CombatBehaviorController* pBehaviorController;  // +0x060
    ActorHandle hAttacker;                          // +0x068
    ActorHandle hTarget;                            // +0x06c
    ActorHandle hLastTarget;                        // +0x070
    unsigned int eCurrentStance;                    // +0x074
    unsigned int eDesiredStance;                    // +0x078
    unsigned int unk07c;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk168;
    uint64_t unk170;
    NiPointer<Actor> spCachedAttacker;              // +0x178
    NiPointer<Actor> spCachedTarget;                // +0x180
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    uint64_t unk000;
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    CombatBehaviorController* pController;          // +0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatUtilities
{
public:
    static bool IsActorUsingUnarmed(Actor* apActor);                        // 0x1410b1da0
    static float CalculateDistanceSquared(const TESObjectREFR* apFirst,     // 0x1410b6a90
                                          const TESObjectREFR* apSecond);

    // Is the target too far away to be worth leaving it for an object?
    static __forceinline bool IsTargetOutOfAcquireRange(Actor* apAttacker, Actor* apTarget)
    {
        const float fMaxTargetDistance = DAT_143724ab8;
        return ((reinterpret_cast<uintptr_t>(apTarget) & 1) != 0
                    ? CalculateDistanceSquared(apAttacker, apTarget)
                    : CalculateDistanceSquared(apAttacker, apTarget)) >
               fMaxTargetDistance * fMaxTargetDistance;
    }
};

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
    // Written for the behaviour's own bookkeeping and never read back here.
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    static ActorHandle GetAttackerHandle()
    {
        return CombatBehaviorController_pCurrentThread->pController->pCombatController->hAttacker;
    }
    static ActorHandle GetTargetHandle()
    {
        return CombatBehaviorController_pCurrentThread->pController->pCombatController->hTarget;
    }
    static Actor* GetCachedAttacker()
    {
        return CombatBehaviorController_pCurrentThread->pController->pCombatController->spCachedAttacker.m_pObject;
    }
    static Actor* GetCachedTarget()
    {
        return CombatBehaviorController_pCurrentThread->pController->pCombatController->spCachedTarget.m_pObject;
    }

    static Actor* GetAttacker(CombatActorPtr& arAttacker, Actor*& arpResolved)
    {
        const ActorHandle hContext = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_hNull : hContext;
        Actor* pAttacker;
        arpResolved = 0;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arpResolved = arAttacker.spActor.m_pObject;
            pAttacker = arpResolved;
        }
        else
            pAttacker = kRef.pActor;
        return pAttacker;
    }

    // The actor to use comes back through a reference as well: the behaviour has the pointer
    // before the holder is filled in.
    static void GetTarget(CombatActorPtr& arTarget, Actor*& arpResolved, Actor*& arpTarget)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hContext = GetTargetHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedTarget();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_hNull : hContext;
        arpResolved = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface_GetSmartPointer(kRef.hActor, arTarget.spActor);
            arpResolved = arTarget.spActor.m_pObject;
            arpTarget = arpResolved;
            arTarget.pActor = arpResolved;
            return;
        }
        arpTarget = kRef.pActor;
        arTarget.pActor = kRef.pActor;
    }
};

// game/ai/combat/combatbehaviorcontext.h
template <class TContext>
class CombatBehaviorContext
{
public:
    void Fail();                                    // 0x1410d7f70
};

class BGSObjectInstance;
class CombatPath;

// src: PC_PDB_2019 CombatAcquireObject  (game/ai/combat/combatbehavioracquire.h)
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;    // +0x00
    uint64_t Object;                                                        // +0x08
    uint64_t unk010;
    float fRadius;                                                          // +0x18
    float fLocationX;                                                       // +0x1c
    float fLocationY;                                                       // +0x20
    float fLocationZ;                                                       // +0x24
    float fAngle;                                                           // +0x28
    unsigned int unk02c;
};

// src: PC_PDB_2019 CombatBehaviorContextAcquireObject  (game/ai/combat/combatbehavioracquire.h)
class CombatBehaviorContextAcquireObject
    : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
public:
    void Enter();

    CombatAcquireObject Object;                     // +0x00
    CombatAcquireObject SecondaryObject;            // +0x30
    NiPointer<CombatPath> spPath;                   // +0x60
};

// src: PC_PDB_2019 0x1410cc7f0
void CombatBehaviorContextAcquireObject::Enter()
{
    CombatActorPtr spattacker;
    Actor* pResolvedAttacker;
    Actor* const pAttacker = CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker);

    CombatBehaviorController* const pController = CombatBehaviorController_pCurrentThread->pController;
    spattacker.pActor = pAttacker;
    CombatController* const pCombatController = pController->pCombatController;

    if (pCombatController->pCombatBlackboard->GetValue<AITimer>(AcquireObjectTimerKey).QDone() &&
        pCombatController->pBehaviorController->GetResourcePriority(CombatMovementResource) < 3)
    {
        bool bAcquire = false;
        if (pAttacker->pRace->QCanUseWeapons() && pAttacker->pRace->QCanAcquireObjects() &&
            pAttacker->GetActorConfidence() != ACTOR_CONFIDENCE_COWARD && pAttacker->CanMove())
        {
            if (AITimer_fTimer - pCombatController->pCombatBlackboard
                    ->GetValue<AITimeStamp>(CombatDisarmedTimeStampKey).fTimeStamp < DAT_1437249e0)
            {
                bAcquire = true;
            }
            else if (!pAttacker->HasActivePath() && !pAttacker->IsFleeing())
            {
                CombatActorPtr sptarget;
                Actor* pResolvedTarget;
                Actor* pTarget;
                CombatBehaviorAccessors::GetTarget(sptarget, pResolvedTarget, pTarget);

                if (CombatUtilities::IsActorUsingUnarmed(pAttacker) ||
                    CombatUtilities::IsTargetOutOfAcquireRange(pAttacker, pTarget))
                    bAcquire = true;

                if (pResolvedTarget)
                    pResolvedTarget->DecRefCountThen(pResolvedAttacker, spattacker);
            }
        }

        if (!bAcquire)
        {
            AITimer kTimer;
            kTimer.fStartTime = AITimer_fTimer;
            kTimer.fTargetTime = DAT_143724b00;
            pCombatController->pCombatBlackboard->Set<AITimer>(AcquireObjectTimerKey, kTimer);
            Fail();
        }
    }
    else
        Fail();

    if (pResolvedAttacker)
        pResolvedAttacker->DecRefCount();
}
}   // namespace f4m_1410cc7f0

// @f4 0x1410ccb10
// CombatBehaviorContextAcquireObject::Exit   combatbehavioracquire.cpp:270
namespace f4m_1410ccb20 {
class Actor;
class TESObjectREFR;

extern unsigned BSUntypedPointerHandle_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void Delete() throw() { DeleteThis(); }
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  char pad1b[5];
  int GetFormType() const { return formType; }
};
class AIProcess {
public:
  ObjectRefHandle AIProcess_GetCurrentFurniture() const throw();
  ObjectRefHandle AIProcess_GetOccupiedFurniture() const throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  void ClearFurniture() throw();
  char actorData[0x2d0];
  AIProcess *pCurrentProcess;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor),
        hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_hNull) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

extern float AITimer_fTimer;
extern float DAT_1437249e0, DAT_143724b48, DAT_143724b30, DAT_143724b18;

class AITimeStamp {
public:
  AITimeStamp() throw() {}
  float GetElapsed() const { return AITimer_fTimer - fTime; }
  float fTime;
};
class AITimer {
public:
  AITimer() throw() {}
  bool Expired() const { return AITimer_fTimer - fStartTime >= fTimer; }
  void Start(float afTimer) {
    fStartTime = AITimer_fTimer;
    fTimer = afTimer;
  }
  float fStartTime, fTimer;
};
template <class T> class CombatBlackboardKey {
public:
  unsigned uiKey;
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
  template <class T> void Set(const CombatBlackboardKey<T> &arKey, const T &arData) throw();
};
extern CombatBlackboardKey<AITimer> AcquireObjectTimerKey;
extern CombatBlackboardKey<AITimeStamp> CombatDisarmedTimeStampKey;

class CombatController {
public:
  char behaviorState[0x58];
  CombatBlackboard *pBlackboard;
  char blackboardState[8];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackState[0x148];
  int iState;
  char executionState[0xc];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

struct CombatAcquireObject {
  ObjectRefHandle hObject;
  char pad04[4];
  TESForm *pObject;
  char objectData[0x20];
};
class CombatPath;
template <class Context> class CombatBehaviorContext {};
class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject> {
public:
  CombatAcquireObject Object;
  CombatAcquireObject SecondaryObject;
  NiPointer<CombatPath> spPath;
  void Exit();
};

// src: PC_PDB_2019 0x1410ccb20
void CombatBehaviorContextAcquireObject::Exit() {
  CombatController *pController = GetCombatController();
  if (pController->pBlackboard->GetValue(AcquireObjectTimerKey).Expired()) {
    float ftimer;
    if (CombatBehaviorController_pCurrentThread->iState == 1)
      ftimer = pController->pBlackboard->GetValue(CombatDisarmedTimeStampKey).GetElapsed() < DAT_1437249e0 ? DAT_143724b48 : DAT_143724b30;
    else
      ftimer = DAT_143724b18;
    AITimer timer;
    timer.Start(ftimer);
    pController->pBlackboard->Set(AcquireObjectTimerKey, timer);
  }
  if (Object.pObject) {
    switch (Object.pObject->GetFormType()) {
    case 0x2a:
    case 0x37: {
    CombatController *pCombatController = GetCombatController();
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, ActorHandle(pCombatController->hAttacker)));
    if (spattacker && spattacker->pCurrentProcess && spattacker->pCurrentProcess->AIProcess_GetCurrentFurniture().iBits &&
        !spattacker->pCurrentProcess->AIProcess_GetOccupiedFurniture().iBits)
      spattacker->ClearFurniture();
    } break;
    }
  }
}
}   // namespace f4m_1410ccb20

// @f4 0x1410cdf60
// CombatBehaviorFindObject::EvaluateWeapon   combatbehavioracquire.cpp:584
namespace f4m_1410cdf70 {
class Actor;
class HandleManager;
class TESObjectREFR;
class TESBoundObject;
class BGSLoadedReferenceCollection;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
extern NiPoint3 NiPoint3_ZERO;
__declspec(align(16)) class NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(float ax, float ay, float az) : NiPoint3(ax, ay, az) {}
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void CallDeleteThis() throw() { DeleteThis(); }
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      CallDeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char pad08[8];
  unsigned flags;
  bool IsFlagSet(unsigned bit) const { return ((flags >> bit) & 1u) != 0; }
  char pad14[6];
  unsigned char formType;
  char pad1b[5];
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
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
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
  bool operator==(const BSPointerHandle &h) const {
    return this->value == h.value;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

struct BSIntrusiveRefCounted {
  volatile long refCount;
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  static void Destroy(T *p) throw() { delete p; }
  static void Release(T *p) throw() {
    if (p && !_InterlockedDecrement(&p->refCount))
      Destroy(p);
  }
  ~BSTSmartPointer() throw() { Release(ptr); }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  BGSObjectInstance(const BGSObjectInstance &arCopy) throw();
  BGSObjectInstance &operator=(const BGSObjectInstance &arCopy) throw();
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  const T *get() const { return static_cast<const T *>(pObject); }
  BGSObjectInstanceT(T *apObject, TBO_InstanceData *apInstanceData = 0)
      : BGSObjectInstance(apObject, apInstanceData) {}
};

class CombatAcquireObject {
public:
  ObjectHandle hRef;
  BGSObjectInstance Object;
  float fRadius;
  NiPoint3 Location;
  float fAngle;
  CombatAcquireObject()
      : Object(0, 0), fRadius(-1.0f), Location(NiPoint3_ZERO),
        fAngle(-3.402823466e+38f) {}
  CombatAcquireObject(const ObjectHandle &ahRef, float afRadius,
                      const BGSObjectInstance &arObject)
      : hRef(ahRef), Object(arObject), fRadius(afRadius),
        Location(NiPoint3_ZERO), fAngle(-3.402823466e+38f) {}
  bool IsValid() const { return hRef.value != 0; }
};

class BGSWorldLocation {
public:
  NiPoint3 Point;
  void *pSpace;
};

class TESAmmo : public TESForm {};
class CombatInventory {
public:
  bool HasItem(const BGSObjectInstance &) const throw();
};
class TESObjectWEAP : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char pad10[0x68 - 0x10];
    TESAmmo *pAmmo;
  };
  char pad20[0x198 - 0x20];
  InstanceData weaponData;
  char remainingWeaponData[0x2cf - 0x208];
  signed char weaponType;
  TESAmmo *GetAmmo(const InstanceData *apData) const {
    return apData ? apData->pAmmo : weaponData.pAmmo;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0xc0 - 0x30];
  NiPoint3A Rotation;
  NiPoint3A Location;
  TESForm *pObjectReference;
  char extraState[0x100 - 0xe8];
  class ExtraDataList *extraList;

  BGSWorldLocation TESObjectREFR_GetWorldLocation() const throw();
  ObjectHandle TESObjectREFR_GetHandle() throw();
  float TESObjectREFR_GetModelBoundXYSize() const throw();
};

class Actor : public TESObjectREFR {
public:
  char pad110[0x2d0 - 0x110];
  unsigned uiFlags;
  bool IsTeammate() const { return (uiFlags >> 26) & 1; }
};

struct FindObjectData {
  ObjectHandle hRef;
  char pad04[0x14];
  float fDistanceSquared;
  unsigned pad1c;
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  T *begin() const { return static_cast<T *>(data); }
  T &operator[](unsigned i) const { return begin()[i]; }
};
extern void BSTArray_dtor(void *self) throw();
extern void FindObjectIterator_ctor(void *self, TESForm *apForm, TESObjectREFR *apRef,
                          const NiPoint3 &arLocation, float afRadius) throw();
class FindObjectIterator {
public:
  __forceinline FindObjectIterator(TESForm *apForm, TESObjectREFR *apRef,
                                   const NiPoint3 &arLocation, float afRadius) {
    FindObjectIterator_ctor(this, apForm, apRef, arLocation, afRadius);
  }
  ~FindObjectIterator() throw() { BSTArray_dtor(&ObjectArray); }
  char iteratorState[0x20];
  BSScrapArray<FindObjectData> ObjectArray;
  NiPoint3 SearchCenter;
  float fSearchRadius;
};

class CombatController {
public:
  char pad00[0x48];
  void *pTarget;
  CombatInventory *pInventory;
  CombatInventory *GetInventory() const { return pInventory; }
};
extern void BGSLoadedReferenceCollection_GatherObjects(BGSLoadedReferenceCollection *self,
                          FindObjectIterator &arIterator,
                          unsigned auiFindFlags) throw();
extern bool CombatInventory_HasItem(const CombatInventory *self,
                          const BGSObjectInstance &arItem) throw();
extern float CombatInventory_CalculateItemScore(const CombatInventory *self,
                           const BGSObjectInstance &arItem,
                           TESForm *apSecondaryItem) throw();
extern BGSLoadedReferenceCollection *pLoadedReferenceCollection;
extern float DAT_143724aa0;
extern float DAT_143724a70;
extern float DAT_143724ae8;

class CombatRange {
public:
  float fMinRange, fMaxRange;
  float Interpolate(float fraction) const {
    return fMinRange + fraction * (fMaxRange - fMinRange);
  }
};
class CombatBehaviorFindObject {
public:
  class SearchData {
  public:
    CombatController *pCombatController;
    Actor *pAttacker;
    char pad10[0x48 - 0x10];
    float fCurrentOffensiveScore;
    float fCurrentDefensiveScore;
    CombatRange AcquireRange;
    bool bTargetUnreachable;
    int CombatBehaviorFindObject_SearchData_CheckLocation(const BGSWorldLocation &arWorldLocation,
                      float afDistanceSquared) const throw();
  };
  class ObjectArrayT : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    unsigned BSTArray_Add(CombatAcquireObject aP0, CombatAcquireObject aP1,
                           float aP2) throw();
  };
  ObjectArrayT ObjectArray;
  void *spPath;

protected:
  void EvaluateWeapon(TESObjectREFR *apWeaponRef,
                      const BGSObjectInstanceT<TESObjectWEAP> &arWeapon,
                      float afDistanceSquared, const SearchData &arSearchData);
};

extern bool Actor_CanUseWeapon(const Actor *,
                          const BGSObjectInstanceT<TESObjectWEAP> &,
                          bool) throw();
extern bool CombatInventory_CheckCanEquip(const CombatInventory *,
                          const BGSObjectInstance &) throw();
extern unsigned ExtraDataList_GetAmmoCount(const ExtraDataList *) throw();
extern float DAT_143724ba8, DAT_143724b90;

// src: PC_PDB_2019 0x1410cdf70
void CombatBehaviorFindObject::EvaluateWeapon(
    TESObjectREFR *apWeaponRef,
    const BGSObjectInstanceT<TESObjectWEAP> &arWeapon, float afDistanceSquared,
    const SearchData &arSearchData) {
  CombatAcquireObject ammoItem;
  if (apWeaponRef->IsFlagSet(23))
    return;
  if (arSearchData.bTargetUnreachable &&
      static_cast<unsigned char>(arWeapon.get()->weaponType - 7) > 2)
    return;
  if (arWeapon.get()->weaponType == 10 || arWeapon.get()->weaponType == 11)
    return;
  if (!Actor_CanUseWeapon(arSearchData.pAttacker, arWeapon, false) ||
      !CombatInventory_CheckCanEquip(arSearchData.pCombatController->GetInventory(), arWeapon))
    return;
  if (arSearchData.CombatBehaviorFindObject_SearchData_CheckLocation(apWeaponRef->TESObjectREFR_GetWorldLocation(),
                                 afDistanceSquared) != 13)
    return;
  TESAmmo *ammo =
      arWeapon.get()->GetAmmo(static_cast<const TESObjectWEAP::InstanceData *>(
          arWeapon.spInstanceData.ptr));
  int result = 13;
  if (ammo && !ExtraDataList_GetAmmoCount(apWeaponRef->extraList) &&
      !arSearchData.pCombatController->GetInventory()->HasItem(
          BGSObjectInstanceT<TESAmmo>(ammo))) {
    FindObjectIterator ammoIterator(reinterpret_cast<TESForm *>(ammo),
                                    arSearchData.pAttacker,
                                    apWeaponRef->Location, DAT_143724ba8);
    BGSLoadedReferenceCollection_GatherObjects(pLoadedReferenceCollection, ammoIterator,
                  (arSearchData.pAttacker->IsTeammate() ? 0 : 8) | 3);
    for (unsigned i = 0;
         i < ammoIterator.ObjectArray.size && !ammoItem.IsValid(); ++i) {
      NiPointer<TESObjectREFR> spammoRef;
      ObjectManager::GetSmartPointer(ammoIterator.ObjectArray[i].hRef,
                                     spammoRef);
      if (spammoRef.ptr) {
        if (arSearchData.CombatBehaviorFindObject_SearchData_CheckLocation(
                spammoRef.ptr->TESObjectREFR_GetWorldLocation(),
                ammoIterator.ObjectArray[i].fDistanceSquared) != 0) {
          ammoItem = CombatAcquireObject(spammoRef.ptr->TESObjectREFR_GetHandle(),
                                         spammoRef.ptr->TESObjectREFR_GetModelBoundXYSize(),
                                         BGSObjectInstanceT<TESAmmo>(ammo));
        }
      }
    }
    result = ammoItem.IsValid() ? 13 : 10;
  }

  if (result != 13)
    return;
  float score = CombatInventory_CalculateItemScore(arSearchData.pCombatController->GetInventory(),
                              arWeapon, ammo);
  score *= static_cast<unsigned>(arWeapon.get()->weaponType + 1) <= 7
               ? DAT_143724b90
               : 1.0f;
  const ObjectHandle ammoHandle = ammoItem.hRef;
  score *= ammoHandle.value && !(ammoHandle == apWeaponRef->TESObjectREFR_GetHandle())
               ? DAT_143724aa0
               : 1.0f;
  if (!(score > arSearchData.fCurrentOffensiveScore * DAT_143724a70))
    return;
  float distance = arSearchData.AcquireRange.fMaxRange;
  float ratio = arSearchData.fCurrentOffensiveScore > 0.0f
                    ? score / arSearchData.fCurrentOffensiveScore
                    : 3.402823466e+38f;
  if (ratio < DAT_143724ae8) {
    distance = arSearchData.AcquireRange.Interpolate((ratio - 1.0f) /
                                                     (DAT_143724ae8 - 1.0f));
  }
  if (afDistanceSquared > distance * distance)
    return;
  CombatAcquireObject weaponItem(apWeaponRef->TESObjectREFR_GetHandle(),
                                 apWeaponRef->TESObjectREFR_GetModelBoundXYSize(), arWeapon);
  ObjectArray.BSTArray_Add(weaponItem, ammoItem, score);
}
}   // namespace f4m_1410cdf70

// @f4 0x1410cff50
// CombatBehaviorAcquireFurniture::Update   combatbehavioracquire.cpp:1049
namespace f4m_1410cff60 {
class Actor;
class BGSKeyword;
class CombatController;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject;
class TESContainer;
class TESObjectREFR;
struct RemoveItemData;

extern unsigned BSUntypedPointerHandle_hNull;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
  template <class U>
  bool operator==(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits == aRhs.iBits;
  }
  template <class U>
  bool operator!=(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits != aRhs.iBits;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr);
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.iBits = BSUntypedPointerHandle_hNull;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    const typename Interface::HandleType &rHandle = aHandle;
    Interface::GetSmartPointer(rHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<ActorManager> ActorSmartPointer;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

class BGSKeywordForm {
public:
  virtual void KeywordMethod0();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const;
  bool HasKeywordNoThrow(const BGSKeyword *apKeyword,
                         const TBO_InstanceData *apData) const throw() {
    bool bHasKeyword = HasKeyword(apKeyword, apData);
    return bHasKeyword;
  }
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned uiWriterThread;
  volatile unsigned uiLock;
};
template <class T> struct BSAutoLockReadLockPolicy {
  static void Lock(T &lock) { lock.LockForRead(); }
  static void Unlock(T &lock) { lock.UnlockRead(); }
};
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

struct BGSInventoryItem {
  TESBoundObject *pObject;
  void *pStackData;
};
struct BGSInventoryItemIterator {
  BGSInventoryItemIterator(BGSInventoryItem *apItem) : pItem(apItem) {}
  BGSInventoryItem &operator*() const { return *pItem; }
  BGSInventoryItemIterator &operator++() {
    ++pItem;
    return *this;
  }
  bool operator!=(const BGSInventoryItemIterator &aRhs) const {
    return pItem != aRhs.pItem;
  }
  BGSInventoryItem *pItem;
};
class BGSInventoryList {
public:
  char header[0x58];
  BGSInventoryItem *pData;
  unsigned __int64 uiCapacity;
  unsigned uiSize;
  char pad[0x78 - 0x6c];
  BSReadWriteLock rwLock;
  __forceinline BGSInventoryItem *begin() { return uiSize == 0 ? 0 : pData; }
  __forceinline BGSInventoryItem *end() {
    return uiSize == 0 ? 0 : pData + uiSize;
  }
};

class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  char formData[8];
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual ObjectRefHandle RemoveItemImpl(RemoveItemData &arData);
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual void RefMethod140();
  virtual void RefMethod141();
  virtual void RefMethod142();
  virtual void RefMethod143();
  virtual void RefMethod144();
  virtual void RefMethod145();
  virtual void RefMethod146();
  virtual void RefMethod147();
  virtual void RefMethod148();
  virtual void RefMethod149();
  virtual void RefMethod150();
  virtual void RefMethod151();
  virtual void RefMethod152();
  virtual void RefMethod153();
  virtual void RefMethod154();
  virtual void RefMethod155();
  virtual void RefMethod156();
  virtual void RefMethod157();
  virtual void RefMethod158();
  virtual void RefMethod159();
  virtual void RefMethod160();
  virtual void RefMethod161();
  virtual void RefMethod162();
  virtual void RefMethod163();
  virtual void RefMethod164();
  virtual void RefMethod165();
  virtual void RefMethod166();
  virtual void RefMethod167();
  virtual void RefMethod168();
  virtual void RefMethod169();
  virtual void RefMethod170();
  virtual void RefMethod171();
  virtual void RefMethod172();
  virtual void RefMethod173();
  virtual void RefMethod174();
  virtual void RefMethod175();
  virtual void RefMethod176();
  virtual void RefMethod177();
  virtual void RefMethod178();
  virtual void RefMethod179();
  virtual void RefMethod180();
  virtual void RefMethod181();
  virtual void RefMethod182();
  virtual void RefMethod183();
  virtual void RefMethod184();
  virtual void RefMethod185();
  virtual void RefMethod186();
  virtual void RefMethod187();
  virtual void RefMethod188();
  virtual void RefMethod189();
  virtual void RefMethod190();
  virtual void RefMethod191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void RefMethod193();
  virtual void RefMethod194();
  virtual void RefMethod195();
  virtual void RefMethod196();
  virtual void RefMethod197();
  char sinks[0x50 - 0x30];
  BGSKeywordForm keywordForm;
  char referenceData[0xe0 - 0x58];
  TESBoundObject *pBaseObject;
  char loadedData[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  ExtraDataList *pExtraList;
  char tail[8];
  void RemoveItem(RemoveItemData &arData) throw() { RemoveItemImpl(arData); }
};

class Actor : public TESObjectREFR {
public:
  virtual void ActorMethod198();
  virtual void ActorMethod199();
  virtual void ActorMethod200();
  virtual void ActorMethod201();
  virtual void SetPosition(const NiPoint3 &arPosition,
                           bool abUpdateCharController);
  void SetPositionNoThrow(const NiPoint3 &arPosition,
                          bool abUpdateCharController) throw() {
    SetPosition(arPosition, abUpdateCharController);
  }
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor),
        hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&BSUntypedPointerHandle_hNull)
                       : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *self, bool abFailed) throw();
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *self) throw();
extern void CombatBehaviorAccessors_Fail() throw();
extern void *op_new(unsigned __int64 aSize) throw();
extern bool Actor_EnterFurniture(Actor *self) throw();
extern void Actor_SetHeading(Actor *self, float afAngle) throw();
extern BGSKeyword *PowerArmor_GetFurnitureKeyword() throw();
extern bool PowerArmor_ReferenceHasBattery(TESObjectREFR &arRef) throw();
extern bool PowerArmor_IsPowerArmorBattery(const TESBoundObject *apItemData) throw();
extern TESContainer *TESObjectREFR_HasContainer(const TESObjectREFR *self) throw();
extern BGSInventoryItem &BGSInventoryItem_GetScratchItem() throw();
extern unsigned TESObjectREFR_GetInventoryObjectCount(const TESObjectREFR *self,
                              const TESBoundObject *apObject) throw();
extern bool Actor_IsMovementAnimationDriven(const Actor *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();

extern float DEG_1;
struct CombatPathParameters {
  char data[0x48];
  float fGoalHeading;
  char more[0x54 - 0x4c];
  float fGoalHeadingTolerance;
  char rest[0x83 - 0x58];
  unsigned char bFlag0 : 1;
  unsigned char bFlag1 : 1;
  unsigned char bUseGoalHeading : 1;
  unsigned char bIgnoreGoalHeading : 1;
};
class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void PathMethod2();
  virtual void PathMethod3();
  virtual void PathMethod4();
  virtual void UpdateImpl();
  virtual void PathMethod6();
  virtual void StartImpl();
  virtual void PathMethod8();
  virtual void PathMethod9();
  virtual void PathMethod10();
  virtual void PathMethod11();
  virtual void PathMethod12();
  virtual void PathMethod13();
  virtual void PathMethod14();
  virtual void PathMethod15();
  virtual void PathMethod16();
  virtual CombatPathParameters *GetParametersImpl();
  long references;
  unsigned flags, hActor, eState;
  void Update() throw() { UpdateImpl(); }
  void Start() throw() { StartImpl(); }
  void Delete() throw() { DeleteThis(); }
  CombatPathParameters *GetParameters() throw() {
    CombatPathParameters *pParameters = GetParametersImpl();
    return pParameters;
  }
  bool Running() const { return eState >= 1 && eState <= 4; }
  __forceinline void SetGoalHeading(float afHeading) throw() {
    const float afTolerance = DEG_1;
    CombatPathParameters *pParameters = GetParameters();
    pParameters->bIgnoreGoalHeading = false;
    pParameters->bUseGoalHeading = true;
    pParameters->fGoalHeading = afHeading;
    if (afTolerance != 1.17549435e-38f)
      pParameters->fGoalHeadingTolerance = afTolerance;
  }
};
struct CombatPathFlag {
  CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
  __int64 iFlags;
};
struct CombatFlags {
  template <class Flags>
  CombatFlags(const Flags &arFlags) : iFlags(arFlags.iFlags) {}
  __int64 iFlags;
};
extern CombatPath *CombatPathUtilities_CreatePath(Actor *apActor, const NiPoint3 &arDestination,
                                 float afRadius,
                                 CombatFlags aParameters) throw();
extern void NiPointer_op_assign(void *self, CombatPath *apObject) throw();

struct CommandFlag {
  CommandFlag(unsigned auiFlags) : uiFlags(auiFlags) {}
  unsigned uiFlags;
};
template <class Storage> class CombatFlagsT {
public:
  template <class Flags>
  CombatFlagsT(const Flags &arFlags) : uiFlags(arFlags.uiFlags) {}
  Storage uiFlags;
};
class CombatAimController {
public:
  enum PRIORITY { DisableAim = 6 };
  char data[0x40];
};
class CombatDisableAimController : public CombatAimController {
public:
  void *operator new(size_t aSize) throw() { return op_new(aSize); }
  CombatDisableAimController(CombatController *apCombatController,
                             PRIORITY aePriority,
                             CombatFlagsT<int> aFlags) throw();
};
struct CombatAimControllerPointer {
  CombatAimController *ptr;
};
extern void NiPointer_op_assign_2(CombatAimControllerPointer *self,
                          CombatAimController *apObject) throw();
struct CombatPathPointer {
  CombatPath *ptr;
  void Reset() throw() {
    if (ptr) {
      CombatPath *old = ptr;
      ptr = 0;
      if (old && !_InterlockedDecrement(&old->references))
        old->Delete();
    }
  }
};

struct BSTSmallArrayHeapAllocatorCore {
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    unsigned aLocal[4];
  };
  void *GetData() { return bLocal ? static_cast<void *>(aLocal) : pHeap; }
};
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();
struct StackIndexArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  StackIndexArray() throw() {
    uiCapacity = 0;
    bLocal = true;
    BSTArrayBase_ctor(this);
  }
  ~StackIndexArray() throw() {
    if (GetData()) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};
struct RemoveItemData {
  RemoveItemData(TESBoundObject *apObject, unsigned auiCount,
                 TESObjectREFR *apOtherContainer) throw()
      : pObject(apObject), uiCount(auiCount), eReason(0),
        pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0) {}
  StackIndexArray stackData;
  TESBoundObject *pObject;
  unsigned uiCount;
  unsigned eReason;
  TESObjectREFR *pOtherContainer;
  const NiPoint3 *pDropLoc;
  const NiPoint3 *pRotate;
};
struct ExtraDataListPointer {
  ExtraDataListPointer() : ptr(0) {}
  ExtraDataListPointer(const ExtraDataListPointer &aRhs);
  ~ExtraDataListPointer();
  const ExtraDataList *ptr;
};
extern void PowerArmor_HandleItemTransfer(TESObjectREFR &arArmorFurniture,
                          TESBoundObject &arItem, bool abFromContainer,
                          ExtraDataListPointer aspItemExtra) throw();

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long references;
  char data[0x68 - 0x10];
  TESBoundObject *pAmmo;
};
class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESForm {
public:
  char data[0x200 - 0x20];
  TESBoundObject *pAmmo;
};
class TESFurnitureData : public TESBoundObject {
public:
  char data[0x180 - 0x20];
  TESForm *pAssociatedForm;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pInstanceData = spInstanceData;
    if (pInstanceData && !_InterlockedDecrement(&pInstanceData->references))
      delete pInstanceData;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};

struct ContainerVisitor {
  BGSInventoryItem *pScratchItem;
  void *pFunctor;
};
extern void TESContainer_ForEachContainerObject(TESContainer *self,
                          ContainerVisitor &arVisitor) throw();

template <class Functor>
static __forceinline void ForEachInventoryItem(Actor *apActor,
                                               Functor &arFunctor) throw() {
  BGSInventoryList *pList = apActor->pInventoryList;
  if (pList) {
    BSAutoReadLock locker(pList->rwLock);
    for (BGSInventoryItemIterator it = pList->begin(), itEnd = pList->end();
         it != itEnd; ++it) {
      if (!arFunctor(*it))
        break;
    }
  } else {
    TESContainer *pContainer = TESObjectREFR_HasContainer(apActor);
    if (pContainer) {
      ContainerVisitor visitor;
      visitor.pScratchItem = &BGSInventoryItem_GetScratchItem();
      visitor.pFunctor = &arFunctor;
      TESContainer_ForEachContainerObject(pContainer, visitor);
    }
  }
}

struct FindBatteryFunctor {
  __forceinline FindBatteryFunctor(TESBoundObject *&arpBattery)
      : rpBattery(arpBattery) {}
  __forceinline bool operator()(const BGSInventoryItem &arItem) const {
    rpBattery = PowerArmor_IsPowerArmorBattery(arItem.pObject) ? arItem.pObject : 0;
    return rpBattery == 0;
  }
  TESBoundObject *&rpBattery;
};
struct CombatAcquireObject {
  ObjectRefHandle hObject;
  char data[0x18];
  NiPoint3 Position;
  float fHeading;
};
class CombatBehaviorAcquireFurniture {
public:
  CombatPathPointer spPath;
  CombatAimControllerPointer spAimController;
  CombatAcquireObject Furniture;
  void Update();
};

static inline CombatController *GetCombatController() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

// src: PC_PDB_2019 0x1410cff60
void CombatBehaviorAcquireFurniture::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->eState == 6) {
      CombatBehaviorThread *pThread = CombatBehaviorController_pCurrentThread;
      CombatBehaviorThread_SetFailed(pThread, true);
      CombatBehaviorThread_Ascend(pThread);
    } else if (!spPath.ptr->Running()) {
      if (!spAimController.ptr) {
        NiPointer_op_assign_2(&spAimController, new CombatDisableAimController(
                                            GetCombatController(),
                                            CombatAimController::DisableAim,
                                            CommandFlag(0x80000000)));
        CombatController *pController = GetCombatController();
        ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                        ActorHandle(pController->hAttacker)));
        NiPointer_op_assign(&spPath, CombatPathUtilities_CreatePath(spattacker, Furniture.Position,
                                             -1.0f, CombatPathFlag(5)));
        spPath.ptr->SetGoalHeading(Furniture.fHeading);
        spPath.ptr->Start();
      } else {
        spPath.Reset();
        CombatController *pController = GetCombatController();
        ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                        ActorHandle(pController->hAttacker)));
        RefSmartPointer spfurniture(Furniture.hObject);
        if (spfurniture && Actor_EnterFurniture(spattacker)) {
          spattacker->SetPositionNoThrow(Furniture.Position, true);
          Actor_SetHeading(spattacker, Furniture.fHeading);
          if (spfurniture->keywordForm.HasKeywordNoThrow(PowerArmor_GetFurnitureKeyword(), 0) &&
              !PowerArmor_ReferenceHasBattery(*spfurniture)) {
            TESBoundObject *pbattery = 0;
            FindBatteryFunctor findBattery(pbattery);
            ForEachInventoryItem(spattacker, findBattery);
            if (pbattery) {
              RemoveItemData removeItemData(pbattery, 1, spfurniture);
              spattacker->RemoveItem(removeItemData);
              PowerArmor_HandleItemTransfer(*spfurniture, *pbattery, false,
                            ExtraDataListPointer());
            }
          } else {
            TESForm *pForm =
                static_cast<TESFurnitureData *>(spfurniture->pBaseObject)
                    ->pAssociatedForm;
            BGSObjectInstance weapon(
                pForm && pForm->cFormType == 0x2b ? pForm : 0, 0);
            if (weapon.pObject) {
              TESBoundObject *pAmmo =
                  weapon.spInstanceData
                      ? weapon.spInstanceData->pAmmo
                      : static_cast<TESObjectWEAP *>(weapon.pObject)->pAmmo;
              if (pAmmo && TESObjectREFR_GetInventoryObjectCount(spfurniture, pAmmo) == 0) {
                RemoveItemData removeItemData(
                    pAmmo, TESObjectREFR_GetInventoryObjectCount(spattacker, pAmmo), spfurniture);
                spattacker->RemoveItem(removeItemData);
              }
            }
          }
        } else {
          CombatBehaviorAccessors_Fail();
        }
      }
    }
  } else {
    CombatController *pController = GetCombatController();
    ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                    ActorHandle(pController->hAttacker)));
    if (!Actor_IsMovementAnimationDriven(spattacker))
      CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
  }
}
}   // namespace f4m_1410cff60

// @f4 0x1410d2120
// CombatBehaviorFindObject::SearchData::CheckLocation   combatbehavioracquire.cpp:373
namespace f4m_1410d2130 {
// addr: 0x1410d2130
// src: public symbol PC_PDB_2019 0x1410d2130
// CombatBehaviorFindObject::SearchData::CheckLocation(arWorldLocation, afDistanceSquared)


class NiPoint3_1410d2130 {
public:
    float x, y, z;
};

class BGSWorldLocation_1410d2130 {
public:
    NiPoint3_1410d2130 Point;
    void* pSpace;
};

class CombatController_1410d2130;

class BSPointerHandle_1410d2130 {
public:
    BSPointerHandle_1410d2130(const BSPointerHandle_1410d2130& arOther) : iBits(arOther.iBits) {}
    uint32_t iBits;
};

class Actor_1410d2130 {
public:
    // Actor::GetActorHandle
    BSPointerHandle_1410d2130 Actor_GetActorHandle();
};

class CombatPositionMap_1410d2130 {
public:
    // CombatPositionMap::CheckPosition
    bool CombatPositionMap_CheckPosition(Actor_1410d2130* apActor, const NiPoint3_1410d2130& arPoint) const;
};

class CombatThreatMap_1410d2130 {
public:
    // CombatThreatMap::CheckLocationForThreats
    bool CombatThreatMap_CheckLocationForThreats(BSPointerHandle_1410d2130 ahActor, const NiPoint3_1410d2130& arPoint, float afRadius, float afTime) const;
};

// CombatUtilities::CalculateDistanceSquared
extern float CombatUtilities_CalculateDistanceSquared(const BGSWorldLocation_1410d2130& arLocationA, const BGSWorldLocation_1410d2130& arLocationB);
// CombatUtilities::CheckLocationBetween
extern bool CombatUtilities_CheckLocationBetween(const NiPoint3_1410d2130& arPointA, const NiPoint3_1410d2130& arPointB, const NiPoint3_1410d2130& arPoint);
extern bool CombatController_CheckMovement(CombatController_1410d2130* apController, const BGSWorldLocation_1410d2130& arLocation, float afRadius);

extern float DAT_143724ad0;
extern CombatPositionMap_1410d2130* DAT_145a5cd58;
extern CombatThreatMap_1410d2130* DAT_1458d3478;

class SearchData_1410d2130 {
public:
    CombatController_1410d2130* pCombatController;
    Actor_1410d2130* pAttacker;
    float fAttackerRadius;
    float fAttackerSpeed;
    BGSWorldLocation_1410d2130 AttackerWorldLocation;
    BGSWorldLocation_1410d2130 TargetWorldLocation;
    float fCurrentOffensiveScore;
    float fCurrentDefensiveScore;

    int CombatBehaviorFindObject_SearchData_CheckLocation(const BGSWorldLocation_1410d2130& arWorldLocation, float afDistanceSquared);
};

int SearchData_1410d2130::CombatBehaviorFindObject_SearchData_CheckLocation(const BGSWorldLocation_1410d2130& arWorldLocation, float afDistanceSquared)
{
    int eResult = 13;
    float fRange = DAT_143724ad0;
    float fMinRange = DAT_143724ad0;
    if ((afDistanceSquared > fMinRange * fMinRange
            && CombatUtilities_CalculateDistanceSquared(TargetWorldLocation, arWorldLocation) < fRange * fRange)
        || CombatUtilities_CheckLocationBetween(TargetWorldLocation.Point, AttackerWorldLocation.Point, arWorldLocation.Point)) {
        return 6;
    }
    if (!CombatController_CheckMovement(pCombatController, arWorldLocation, 0.0f)) {
        return 7;
    }
    if (!DAT_145a5cd58->CombatPositionMap_CheckPosition(pAttacker, arWorldLocation.Point)) {
        return 8;
    }
    float fTime = sqrtf(afDistanceSquared) / fAttackerSpeed;
    CombatThreatMap_1410d2130* pThreatMap = DAT_1458d3478;
    if (pThreatMap->CombatThreatMap_CheckLocationForThreats(pAttacker->Actor_GetActorHandle(), arWorldLocation.Point, fAttackerRadius, fTime)) {
        eResult = 9;
    }
    return eResult;
}
}   // namespace f4m_1410d2130
