#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSPathingLocation.h"
#include "MemoryManager.h"
#include <float.h>
#include "NiPointer.h"

// @f4 0x1410e30c0
// CombatBehaviorAvoidThreat::Update   combatbehavioravoidthreat.cpp:854
namespace f4m_1410e30d0 {
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
// The handle is read through the first pointer and the owned actor is written through the second.
// @f4-second-body 0x140023870
bool BSPointerHandleManagerInterface_GetSmartPointer(const ActorHandle &handle, NiPointer<Actor> &out) {
    if (handle.iBits) {
        unsigned index = handle.iBits & 0x1fffff;
        unsigned age = handle.iBits & 0x3e00000;
        HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
        out = static_cast<Actor *>(entry.object);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (out->m_uiRefCount >> 11) != index) {
            out = 0;
        }
    } else
        out = 0;
    return out != 0;
}
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
    Actor *direct;
    ActorHandle handle;
    ActorSource(Actor *ptr, ActorHandle h) : direct(ptr) { handle.iBits = (ptr ? BSUntypedPointerHandle_hNull : h).iBits; }
};
struct ActorRef {
    NiPointer<Actor> held;
    Actor *actor;
    explicit ActorRef(const ActorSource &source) {
        if (source.handle.iBits) {
            BSPointerHandleManagerInterface_GetSmartPointer(source.handle, held);
            actor = held;
        } else {
            actor = source.direct;
        }
    }
};

extern float TESObjectREFR_GetHealth(const TESObjectREFR *);
extern float Actor_GetRadius(const Actor *);
extern void BSPathingLocation_ctor(BSPathingLocation *);
extern void BSPathingLocation_dtor(BSPathingLocation *);
// The location is constructed before resolving the attacker and destroyed on both exits.
struct EndLocation : BSPathingLocation {
    EndLocation() { BSPathingLocation_ctor(this); }
    ~EndLocation() { BSPathingLocation_dtor(this); }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ReferenceHandle;
// The scoring and glance calls pass the address of a separate handle copy.
template <class Handle> struct HandleArgument : Handle {
    template <class H> HandleArgument(const H &h) { this->iBits = h.iBits; }
    HandleArgument(const HandleArgument &h) { this->iBits = h.iBits; }
};

struct CombatThreat {
    char objectData[0x14];
    ReferenceHandle hThreatRef;
    NiPoint3 ThreatLocation, ThreatAngle;
    float fRadius, fDamage;
};
struct CombatBehaviorContextAvoidThreat {
    CombatThreat *spThreat;
};
class CombatController {
  public:
    char behaviorState[0x48];
    void *pCombatState;
    char steering[0x18];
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
extern void CombatBehaviorThread_SetFailed(CombatBehaviorThread *, bool);
extern void CombatBehaviorThread_Ascend(CombatBehaviorThread *);

struct CombatPath : NiRefObject {
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    bool CanResumePath() const { return eState != 1 && eState != 3 && eState != 7 && eState != 9; }
    virtual void Update();
    virtual void Start();
    virtual void Resume();
    virtual void Slot8();
    virtual bool GetEndLocation(BSPathingLocation &);
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void SetSpeed(int);
    unsigned hActor, eState, eLastState;
};
struct CombatAimController : NiRefObject {
    char aimState[0x40 - 16];
};
struct CommandOptions {
    unsigned value;
    CommandOptions(unsigned v) : value(v) {}
};
extern void *op_new(size_t);
class CombatDisableAimController : public CombatAimController {
  public:
    // The constructor takes an untyped owner, a 32-bit priority and the options by value.
    CombatDisableAimController(void *owner, unsigned priority, CommandOptions options);
    static void *operator new(size_t n) { return op_new(n); }
};
struct CombatObject : NiRefObject {};
struct CombatViewControllerGlance : CombatObject {
    static __forceinline void *Allocate() {
        return MemoryManager::Instance().Allocate(sizeof(CombatViewControllerGlance), 0, false);
    }
    char viewState[64 - sizeof(CombatObject)];
};
// The glance constructor receives storage first and a separate handle copy after the priority.
extern CombatViewControllerGlance *CombatViewControllerGlance_ctor(void *, CombatController *, int,
                                                 HandleArgument<ReferenceHandle>, float, float);
// Assignment returns the destination smart pointer by reference.
extern NiPointer<CombatAimController> &NiPointer_op_assign(NiPointer<CombatAimController> *, CombatAimController *);
extern void CombatAimController_Start(CombatAimController *);
extern void CombatPath_Restart(CombatPath *);
extern bool CombatPath_QBuildingFailed(const CombatPath *);
extern void CombatPath_Stop(CombatPath *);
extern float CombatPath_GetPathDistance(const CombatPath *);
class CombatDialogueManager;
extern CombatDialogueManager *DAT_145a5c978;
extern bool CombatDialogueManager_StartDialogue(const CombatDialogueManager *, CombatController *, int, int, bool, float);
extern void CombatController_ClearStance(CombatController *);
extern float BSRandom_Float0To1();
class CombatBehaviorAvoidThreat;
// Both context lookups pass the action itself as the base subobject.
extern CombatBehaviorContextAvoidThreat *CombatBehaviorContextChild_GetContext(const CombatBehaviorAvoidThreat *);
extern void CombatController_AddCombatObject(CombatController *, CombatObject *);
class CombatThreatMap;
extern CombatThreatMap *DAT_1458d3478;
extern float CombatThreatMap_CalculateThreatScore(const CombatThreatMap *, Actor *, const NiPoint3 &, float, float,
                           const CombatThreat *);
// The first score call passes a stack copy of the actor handle by address.
extern float CombatThreatMap_CalculateThreatScore_2(const CombatThreatMap *, HandleArgument<ActorHandle>, const NiPoint3 &, float,
                           float, float, float);
extern float AITimer_fTimer;
extern const float DAT_142c4b1f4, DAT_142c4b1f0;
extern float DAT_143722ec8, DAT_143722f40, DAT_143722f70, DAT_143723000, DAT_143722fe8, DAT_143722fb8,
    DAT_143723018, DAT_143722f58, DAT_143722f88, DAT_143722fd0;
static inline CombatController *Controller() { return CombatBehaviorController_pCurrentThread->pController->pCombatController; }
struct ThreatCheck {
    const CombatThreatMap *map;
    float Score(Actor *attacker, const HandleArgument<ActorHandle> &attackerHandle) const {
        return CombatThreatMap_CalculateThreatScore_2(map, attackerHandle, attacker->data.Location, Actor_GetRadius(attacker),
                             TESObjectREFR_GetHealth(attacker), 0, DAT_143722f40);
    }
};
struct CombatTimer : AITimer {
    bool Elapsed() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
    void Start(float t) {
        fStartTime = AITimer_fTimer;
        fTargetTime = t;
    }
    void Clear() {
        fStartTime = -FLT_MAX;
        fTargetTime = -FLT_MAX;
    }
};
struct CombatBehaviorAvoidThreatBase {
    NiPointer<CombatPath> spPath;
    NiPointer<CombatPath> spInterruptedPath;
};
class CombatBehaviorAvoidThreat : public CombatBehaviorAvoidThreatBase {
  public:
    NiPointer<CombatAimController> spAimController;
    CombatTimer WaitTimer, CheckThreatTimer;
    float fThreatScore;
    void Update();
    static void Finish(bool failed) {
        CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(thread, failed);
        CombatBehaviorThread_Ascend(thread);
    }
    bool ShouldRestart(Actor *actor, const NiPoint3 &location) const {
        float factor = DAT_143722ec8;
        return CombatThreatMap_CalculateThreatScore(DAT_1458d3478, actor, location, 0, DAT_143722f40, 0) >= fThreatScore * factor;
    }
    void ClearAim() {
        if (spAimController)
            spAimController = 0;
    }
};
// src: PC_PDB_2019 0x1410e30d0
void CombatBehaviorAvoidThreat::Update() {
    if (WaitTimer.fTargetTime > DAT_142c4b1f4) {
        if (WaitTimer.Elapsed() || CheckThreatTimer.Elapsed()) {
            CombatController *controller = Controller();
            ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
            Actor *attacker = spattacker.actor;

            ThreatCheck check = {DAT_1458d3478};
            float thresholdFactor = DAT_143722ec8;
            HandleArgument<ActorHandle> attackerHandle(Controller()->hAttacker);
            if (check.Score(attacker, attackerHandle) >= thresholdFactor * fThreatScore) {
                CombatPath_Restart(spPath);
                WaitTimer.Clear();
            } else if (WaitTimer.Elapsed()) {
                CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
            }
            CheckThreatTimer.Start(DAT_143722f70);
        }
        return;
    }
    spPath->Update();
    if (spPath->eState == 6) {
        bool failed = CombatPath_QBuildingFailed(spPath);
        Finish(failed);
    } else if (spPath->eLastState == 7 && spPath->CanResumePath()) {
        CombatDialogueManager_StartDialogue(DAT_145a5c978, Controller(), 3, 31, false, DAT_142c4b1f0);
        CombatController_ClearStance(Controller());
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        Actor *attacker = spattacker.actor;

        float chance = DAT_143723000;
        if (BSRandom_Float0To1() <= chance) {
            CombatThreat *threat = CombatBehaviorContextChild_GetContext(this)->spThreat;
            float damageFactor = DAT_143722fe8;
            float damage = threat->fDamage;
            if (damage > TESObjectREFR_GetHealth(attacker) * damageFactor) {
                float minDistance = DAT_143722fb8;
                if (CombatPath_GetPathDistance(spPath) > minDistance) {
                    NiPointer_op_assign(&spAimController,
                                  new CombatDisableAimController(Controller(), 6, 0x80000000u));
                    CombatAimController_Start(spAimController);
                    spPath->SetSpeed(7);
                }
            }
        }
        CombatBehaviorContextAvoidThreat *context = CombatBehaviorContextChild_GetContext(this);
        void *memory = CombatViewControllerGlance::Allocate();
        CombatController_AddCombatObject(Controller(),
                      memory
                          ? CombatViewControllerGlance_ctor(memory, Controller(), 4,
                                          context->spThreat
                                              ? HandleArgument<ReferenceHandle>(context->spThreat->hThreatRef)
                                              : HandleArgument<ReferenceHandle>(BSUntypedPointerHandle_hNull),
                                          0, DAT_143723018)
                          : 0);
        spPath->Resume();
        CheckThreatTimer.Start(DAT_143722f58);
    } else if (spPath->eState == 5) {
        ClearAim();
        WaitTimer.Start(DAT_143722f88);
    } else if (spPath->eState == 2 && CheckThreatTimer.Elapsed()) {
        EndLocation endLocation;
        CombatController *controller = Controller();
        ActorRef spattacker(ActorSource(controller->spCachedAttacker, controller->hAttacker));
        Actor *attacker = spattacker.actor;

        if (!spAimController &&
            CombatThreatMap_CalculateThreatScore(DAT_1458d3478, attacker, attacker->data.Location, 0, DAT_143722f40, 0) <= 0) {
            CombatPath_Stop(spPath);
        } else {
            if (spPath->GetEndLocation(endLocation) && ShouldRestart(attacker, endLocation.Location)) {
                CombatPath_Restart(spPath);
            } else if (spAimController) {
                float minDistance = DAT_143722fd0;
                if (CombatPath_GetPathDistance(spPath) < minDistance)
                    ClearAim();
            }
        }
        CheckThreatTimer.Start(DAT_143722f70);
    }
}
}   // namespace f4m_1410e30d0
