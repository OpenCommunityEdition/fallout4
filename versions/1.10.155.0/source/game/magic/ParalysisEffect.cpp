#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <typeinfo>

// @f4 0x140c78f30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c78f40 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c78f40

// @f4 0x140c78f80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c78f90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c78f90

// @f4 0x140c78fd0
// ParalysisEffect::ParalysisEffect   paralysiseffect.cpp:62
namespace f4m_140c78fe0 {
struct DispatchObject140c78fe0 { const void* dispatch; };
extern const char DAT_142d310a8[];
void ValueModifierEffect_ctor(DispatchObject140c78fe0* self);

DispatchObject140c78fe0* ParalysisEffect_ctor(DispatchObject140c78fe0* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = DAT_142d310a8;
    return self;
}
}   // namespace f4m_140c78fe0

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

// @f4 0x140c79130
// ParalysisEffect::Update   paralysiseffect.cpp:85
namespace f4m_140c79140 {
struct Node_140c79140;

struct Resolver_140c79140 {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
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
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual bool unk5f8(void *node);
    virtual bool unk600(bool flag);
};

void ValueModifierEffect_Update(Node_140c79140 *node);
Resolver_140c79140 *MagicTarget_GetTargetAsActor(void *context);
void ActiveEffect_Dispel(Node_140c79140 *node, bool flag);

struct Node_140c79140 {
    uint8_t unk00[0x58];
    void *resolverSource;
};

void ParalysisEffect_Update(Node_140c79140 *node)
{
    ValueModifierEffect_Update(node);
    if (node->resolverSource)
    {
        Resolver_140c79140 *resolver = MagicTarget_GetTargetAsActor(node->resolverSource);
        if (resolver && resolver->unk600(true))
        {
            ActiveEffect_Dispel(node, true);
            return;
        }
    }
}
}   // namespace f4m_140c79140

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

// @f4 0x140c791e0
// <lambda_7a4f3a0f90a8f5e98be78c1614cb6df6>::operator()   aiprocess.h:1380
namespace f4m_140c791f0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7a4f3a0f_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140c791f0

// @f4 0x140c79210
// <lambda_555e120d7f8b53dad4b77a18447a9ed8>::operator()   aiprocess.h:1395
namespace f4m_140c79220 {
struct ScrapArray;
struct ScrapRecord;
struct AppendVisitor
{
    ScrapArray* records;
};

uint32_t BSTArray_Add_2(ScrapArray* records, const ScrapRecord& record);

uint32_t lambda_555e120d_op_call(const AppendVisitor* visitor, const ScrapRecord& record)
{
    BSTArray_Add_2(visitor->records, record);
    return 1;
}
}   // namespace f4m_140c79220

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

// @f4 0x140c792d0
// <lambda_8aefb81285e5d4d5f3c3d8a70d903127>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c792e0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8aefb812_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c792e0

// @f4 0x140c79350
// <lambda_ba50722ba42c25f3adf5ec4a8ad407fd>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c79360 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_ba50722b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c79360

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

// @f4 0x140c79460
// <lambda_325ba77e1c5db98626911f5aa3803e42>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c79470 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_325ba77e_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c79470

// @f4 0x140c794b0
// <lambda_325ba77e1c5db98626911f5aa3803e42>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c794c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_325ba77e(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140c794c0

// @f4 0x140c79530
// <lambda_38f5016fd371e3fd96b9cbf0e8e30b22>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c79540 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_38f5016f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c79540

// @f4 0x140c79550
// <lambda_38f5016fd371e3fd96b9cbf0e8e30b22>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c79560 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_38f5016f(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c79560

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

// @f4 0x140c795d0
// <lambda_1472134381b2047c3b5947aeced7644d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c795e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_14721343(ManagedObject* const& object)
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
}   // namespace f4m_140c795e0

// @f4 0x140c79670
// <lambda_f06f2f05d4fe03e27b52de42b6a8e5af>::operator()   aiprocess.h:1441
namespace f4m_140c79680 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_f06f2f05_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140c79680

// @f4 0x140c796b0
// <lambda_f3c635ff909a5d50ad5a07b111d084ee>::operator()   aiprocess.h:1453
namespace f4m_140c796c0 {
void BSTArray_Add_2(void* apArg1);

int lambda_f3c635ff_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140c796c0

// @f4 0x140c796f0
// <lambda_846d2b4c80c3aff70ad67476380390e2>::operator()   aiprocess.h:1441
namespace f4m_140c79700 {
struct Form_140c79700
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c79700
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140c79700** form);

struct Functor_140c79700
{
    const uint8_t* formType;
    Collector_140c79700** collector;

    uint32_t operator()(Form_140c79700** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_846d2b4c_op_call(Functor_140c79700* self, Form_140c79700** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c79700

// @f4 0x140c79730
// ParalysisEffect::`scalar deleting destructor'
namespace f4m_140c79740 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ParalysisEffect;

void ActiveEffect_dtor(ParalysisEffect* object);  // ParalysisEffect's destructor

// src: RTTI (slot 0 of ParalysisEffect's vtable, .?AVParalysisEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ParalysisEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c79740

// @f4 0x142a977d0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a977e0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a977e0

// @f4 0x142a97800
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a97810 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a97810

// @f4 0x142a97810
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a97820 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a97820

// @f4 0x142a97820
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a97830 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a97830

// @f4 0x142a97830
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a97840 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a97840

// @f4 0x142a97840
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a97850 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a97850

// @f4 0x142a97850
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a97860 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a97860

// @f4 0x142a97870
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a97880 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a97880

// @f4 0x142a97890
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a978a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a978a0

// @f4 0x142a978a0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a978b0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a978b0

// @f4 0x142a978c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a978d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a978d0

// @f4 0x142a978e0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a978f0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a978f0

// @f4 0x142a97900
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a97910 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a97910

// @f4 0x142a97920
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a97930 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a97930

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

// @f4 0x142a97970
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a97980 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6ac04;
extern float DAT_145a6ac08;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6ac04 = fBS2HkScaleSC_f;
	DAT_145a6ac08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a97980

// @f4 0x142a979a0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a979b0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6abf4;
extern float DAT_145a6abf8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6abf4 = fHk2BSScaleSC;
	DAT_145a6abf8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a979b0

// @f4 0x142bd5b00
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5b10 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd5b10() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd5b10

// @f4 0x142bd5b60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5b70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5b70

// @f4 0x142bd5b70
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5b80 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5b80

// @f4 0x142bd5b80
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd5b90 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5b90

// @f4 0x142bd5b90
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5ba0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd5ba0
