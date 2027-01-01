#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <typeinfo>

// @f4 0x140c79000
// ParalysisEffect::Instantiate   paralysiseffect.cpp:116
namespace f4m_140c79010 {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t DAT_1438cce00;
    extern uint8_t DAT_1438cc980[];
    extern void* DAT_142d310a8[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct _140c79010_Tls {
    uint32_t prev;
    _140c79010_Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~_140c79010_Tls() { etMemContextS = prev; }
};

struct _140c79010_Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect_140c79010(void* a, void* b, void* c) {
    _140c79010_Tls guard(0x5c);
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    _140c79010_Obj* obj = (_140c79010_Obj*)MemoryManager_Allocate(DAT_1438cc980, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = DAT_142d310a8;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace f4m_140c79010

// @f4 0x140c790c0
// ParalysisEffect::Start   paralysiseffect.cpp:68
namespace f4m_140c790d0 {
class MagicTarget;
class ProcessLists;

// src: RTTI (.?AVActor@@); slot 192 is a state test, slot 97 takes a value
class ParalysisTargetActor {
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
    virtual void v097(uint32_t value);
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
    virtual bool v192(bool flag);
};

// src: RTTI (.?AVParalysisEffect@@, an ActiveEffect); fields from this function
struct ParalysisEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;     // 58
};

extern ProcessLists* TaskQueueInterface_pInstance;                                                   // the process lists (modding-community name)
ParalysisTargetActor* MagicTarget_GetTargetAsActor(MagicTarget* target);                            // the target's actor
void ValueModifierEffect_Start(ParalysisEffectView* effect);                                     // the base effect's finish
void TaskQueueInterface_QueueActorKnockParalyze(ProcessLists* lists, ParalysisTargetActor* actor, uint32_t flags);  // updates the actor in the lists

// src: RTTI (slot 22 of ParalysisEffect's vtable); the function's name is not known. Unless the target actor's slot
// 192 (true) holds, runs the base finish, updates the actor in the process lists and calls its slot 97 with 0.
void ParalysisEffect_Start(ParalysisEffectView* effect)
{
    if (effect->target) {
        ParalysisTargetActor* actor = MagicTarget_GetTargetAsActor(effect->target);
        if (actor && !actor->v192(true)) {
            ValueModifierEffect_Start(effect);
            TaskQueueInterface_QueueActorKnockParalyze(TaskQueueInterface_pInstance, actor, 0);
            actor->v097(0);
        }
    }
}
}   // namespace f4m_140c790d0

// @f4 0x140c79180
// ParalysisEffect::Finish   paralysiseffect.cpp:95
namespace f4m_140c79190 {
struct Process_140c79190
{
    char pad000[0x328];
    float paralysisTime[2];     // 0x328
};

struct Actor_140c79190;
struct Target_140c79190;

Actor_140c79190* MagicTarget_GetTargetAsActor(Target_140c79190* target);
Process_140c79190* Actor_GetCharController(Actor_140c79190* actor);

// src: RTTI (ParalysisEffect, virtual function slot 23)
class ParalysisEffect_140c79190
{
public:
    void ParalysisEffect_Finish();

    char pad00[0x58];
    Target_140c79190* target;   // 0x58
};

// The base ActiveEffect implementation of the same slot.
void ValueModifierEffect_Finish(ParalysisEffect_140c79190* effect);

// Clears the target's paralysis timers, then runs the base finish.
void ParalysisEffect_140c79190::ParalysisEffect_Finish()
{
    if (target)
    {
        Actor_140c79190* actor = MagicTarget_GetTargetAsActor(target);
        if (actor)
        {
            Process_140c79190* process = Actor_GetCharController(actor);
            if (process)
                process->paralysisTime[0] = process->paralysisTime[1] = 0.0f;
        }
    }
    ValueModifierEffect_Finish(this);
}
}   // namespace f4m_140c79190

// @f4 0x140c79230
// `anonymous namespace'::CheckTarget   paralysiseffect.cpp:38
namespace f4m_140c79240 {
class Actor;
class MagicTarget {public:Actor* GetTargetAsActor();};
class EffectSetting;class MagicItem;
class ActiveEffectFactory {
public:struct CheckTargetArgs {
 enum FailReason { NONE=0 };
 MagicTarget* pTarget;Actor* pCaster;float fMagnitude;EffectSetting* pEffectSetting;MagicItem* pSpell;bool bDualCast;FailReason eFailReason;
};
};
class ValueModifierEffect {public:static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs&);};
class ActorState {
public:
 void* movementStateVTable;
 unsigned int nMoveMode:14,nFlyState:3,nLifeState:4,nKnockState:4,nMeleeAttackState:3,bTalkingToPlayer:1,bForceRun:1,bForceSneak:1,bHeadTracking:1;
 unsigned int secondaryState;
};
template<class T,class Owner>class NiTFlags {public:T value;bool IsSet(unsigned int bit)const{return (value>>bit)&1;}};
class Actor {
public:
 unsigned char unknown00[296];ActorState state;unsigned char unknown138[408];NiTFlags<unsigned int,Actor> m_uFlags;
 bool IsDeferredKill();bool CanKnockDown(bool);bool ShouldBeRagdolled()const;
};
namespace {
// src: PC_PDB_2019 0x140c79240
bool CheckTarget(ActiveEffectFactory::CheckTargetArgs& arArgs) {
 bool baseValid=ValueModifierEffect::CheckTarget(arArgs);
 if(baseValid) {
 if(arArgs.pTarget) {
  Actor* actor=arArgs.pTarget->GetTargetAsActor();
  if(actor && !actor->IsDeferredKill() && actor->state.nLifeState!=1 && actor->CanKnockDown(false)) {
   if(!actor->ShouldBeRagdolled() || actor->m_uFlags.IsSet(31))return true;
  }
 }
 baseValid=false;
 }
 return baseValid;
}
}
}   // namespace f4m_140c79240

// @f4 0x140c793d0
// <lambda_12861291b5ec9e28cbcf24369414ae8f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c793e0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_12861291_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c793e0

// @f4 0x140c79580
// <lambda_1472134381b2047c3b5947aeced7644d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c79590 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14721343_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c79590

// @f4 0x142a97940
// `anonymous namespace'::`dynamic initializer for 'paralyzeRegistrar''   paralysiseffect.cpp:54
namespace f4m_142a97950 {
extern unsigned char DAT_145a6abe4[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ParalysisEffect_Instantiate();
void CheckTarget_f();

void init_paralyzeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6abe4, 21, ParalysisEffect_Instantiate, 0, CheckTarget_f);
}
}   // namespace f4m_142a97950
