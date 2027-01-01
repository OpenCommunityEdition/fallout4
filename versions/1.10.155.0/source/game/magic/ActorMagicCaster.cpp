#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <intrin.h>
#include <stddef.h>
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include <new>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <emmintrin.h>
#include "BSTEventSink.h"
#include <Windows.h>

// @f4 0x140c52300
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140c52310 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140c52310

// @f4 0x140c52320
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140c52330 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140c52330

// @f4 0x140c52360
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_140c52370 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140c52370

// @f4 0x140c52370
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c52380 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c52380

// @f4 0x140c523c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c523d0 {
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
}   // namespace f4m_140c523d0

// @f4 0x140c52410
// ActorMagicCaster::ActorMagicCaster   actormagiccaster.cpp:321
namespace f4m_140c52420 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x10];
    void* m60; // +0x60
    void* m68; // +0x68
    void* m70; // +0x70
    void* m78; // +0x78
    int m80; // +0x80
    uint8_t pad84[0x4];
    void* m88; // +0x88
    void* m90; // +0x90
    void* m98; // +0x98
    int ma0; // +0xa0
    uint8_t pada4[0x4];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    void* mb8; // +0xb8
    void* mc0; // +0xc0
    void* mc8; // +0xc8
    void* md0; // +0xd0
    void* md8; // +0xd8
    void* me0; // +0xe0
    void* me8; // +0xe8
    int mf0; // +0xf0
    int mf4; // +0xf4
    int mf8; // +0xf8
};

extern unsigned char DAT_142d2d638[];
extern unsigned char DAT_142d2d658[];
extern unsigned char DAT_142d2d758[];
extern unsigned char DAT_142d2d838[];
void SimpleAnimationGraphManagerHolder_ctor(void*);
void MagicCaster_ctor(void*, void*, int);
void BSFixedString_ctor(void*);

void* ActorMagicCaster_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    MagicCaster_ctor(apArg1, apArg2, apArg3);
    SimpleAnimationGraphManagerHolder_ctor(&apArg1->m48);
    apArg1->m0 = DAT_142d2d658;
    apArg1->m48 = DAT_142d2d758;
    apArg1->m60 = DAT_142d2d838;
    (&apArg1->m70)[0] = 0;
    (&apArg1->m78)[0] = 0;
    apArg1->m80 = 0;
    apArg1->m88 = 0;
    apArg1->m90 = 0;
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->m68 = DAT_142d2d638;
    BSFixedString_ctor(&apArg1->ma8);
    apArg1->mb0 = 0;
    apArg1->mb8 = apArg2;
    apArg1->mc0 = 0;
    apArg1->mc8 = 0;
    apArg1->md0 = 0;
    apArg1->md8 = 0;
    apArg1->me0 = 0;
    apArg1->me8 = 0;
    apArg1->mf0 = 0;
    apArg1->mf4 = apArg3;
    apArg1->mf8 = 0;
    return apArg1;
}
}   // namespace f4m_140c52420

// @f4 0x140c52690
// ActorMagicCaster::RequestCastImpl   actormagiccaster.cpp:1362
namespace f4m_140c526a0 {
struct Actor;
struct MagicItem;

enum CannotCastReason // src: PDB 1.10.155
{
    CannotCast_None = 0
};

extern "C" {
extern unsigned char DAT_143786494[];

void SourceActionMap_DoAction(Actor* actor, unsigned int action);
void MagicCaster_SetCurrentSpell(void* self, MagicItem* spell);
void MagicCaster_FinishCast(void* self);
bool Actor_SetWantCasting(Actor* actor, int source, bool want);
}

// Subset of the ActorMagicCaster vtable used here. // src: PDB 1.10.155
struct ActorMagicCasterVtbl
{
    void* pad0[0x58 / 8];
    bool (__fastcall *CheckCast)(void* self, MagicItem* spell, bool dual, MagicItem* unused, CannotCastReason* reason, bool flag);
    void* pad1[1];
    Actor* (__fastcall *GetCasterAsActor)(void* self);
    void* pad2[9];
    bool (__fastcall *GetIsDualCasting)(void* self);
};

// Fields of ActorMagicCaster this function reads. // src: PDB 1.10.155
struct ActorMagicCaster
{
    ActorMagicCasterVtbl* vtable;      // 0x00
    char pad0[0x20];                   // 0x08
    MagicItem* pCurrentSpell;          // 0x28
    char pad1[0x88];                   // 0x30
    Actor* pCasterActor;               // 0xb8
    char pad2[0x34];                   // 0xc0
    int eCastingSource;                // 0xf4
    unsigned int uiFlags;              // 0xf8
};

// Action recorded for each casting source. // src: PDB 1.10.155
struct SourceActionMap
{
    unsigned int eInterruptAction;     // 0x00
    char pad0[0x0c];                   // 0x04
};

// ActorMagicCaster::RequestCastImpl // src: PDB 1.10.155
void ActorMagicCaster_RequestCastImpl(ActorMagicCaster* self)
{
    ActorMagicCasterVtbl* vtable = self->vtable;
    MagicItem* spell = self->pCurrentSpell;
    CannotCastReason reason = CannotCast_None;
    bool secondaryFlag = false;

    if (!vtable->CheckCast(self, spell, vtable->GetIsDualCasting(self), nullptr, &reason, secondaryFlag))
    {
        int source = self->eCastingSource;
        Actor* caster = self->vtable->GetCasterAsActor(self);
        if ((unsigned int)(source - 3) > 1)
        {
            SourceActionMap* map = (SourceActionMap*)DAT_143786494;
            unsigned int action = map[source].eInterruptAction;
            if (action != 0x18a)
                SourceActionMap_DoAction(caster, action);
        }
        MagicCaster_SetCurrentSpell(self, nullptr);
        self->uiFlags &= 0xfffffffcu;
    }
    else
    {
        Actor* caster = self->pCasterActor;
        if (caster == nullptr || !Actor_SetWantCasting(caster, self->eCastingSource, true))
            MagicCaster_FinishCast(self);
    }
}
}   // namespace f4m_140c526a0

// @f4 0x140c52770
// ActorMagicCaster::StartChargeImpl   actormagiccaster.cpp:339
namespace f4m_140c52780 {
class MagicItem;class NiNode;class TESRace;class bhkWorld;class BGSArtObject;class WeaponEnchantmentController;class BGSArtObjectCloneTask;class BSLight;
namespace MagicSystem{enum CannotCastReason{UnknownReason};enum CastingSource{SourceUnknown=-1};}
enum DEFAULT_OBJECT{NoDefaultObject=394};
namespace SourceActionMap{bool DoAction(TESObjectREFR*,DEFAULT_OBJECT);}
extern DEFAULT_OBJECT gSourceActionMap_f[][4];
template<class T,class A>class BSTArray:public A,public BSTArrayBase{};
struct BSSoundHandle{unsigned int soundID;bool assumeSuccess;unsigned int state;};
template<class T>class NiPointer{public:T* pObject;};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class P=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer{public:T* pPtr;};
template<unsigned int A,unsigned int B>class BSUntypedPointerHandle{public:unsigned int value;};
template<class T,class H>class BSPointerHandle:public H{};
// src: modding community, CommonLibF4 MagicCaster virtual interface
class MagicCaster{
public:virtual ~MagicCaster();virtual void Unk01();virtual void CastSpellImmediate(MagicItem*,bool,TESObjectREFR*,float,bool,float,Actor*);virtual void Unk03();virtual void Unk04();virtual bool StartChargeImpl();virtual void Unk06();virtual void Unk07();virtual void Unk08();virtual void Unk09();virtual void Unk0A();virtual bool CheckCast(MagicItem*,bool,float*,MagicSystem::CannotCastReason*,bool);virtual TESObjectREFR* GetCasterStatsObject()const;virtual Actor* GetCasterAsActor()const;
 BSTArray<BSSoundHandle,BSTArrayHeapAllocator> hSounds;BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDesiredTarget;MagicItem* pCurrentSpell;unsigned int eState;float fCastingTimer,fCurrentSpellCost,fMagnitudeOverride,fNextTargetUpdate,fProjectileTimer;
 void FinishCast();void StartReady();void InterruptCast(bool);
};
class IAnimationGraphManagerHolder{public:virtual ~IAnimationGraphManagerHolder();};
class BSAnimationGraphManager;class SimpleAnimationGraphManagerLoadingTask;
class SimpleAnimationGraphManagerHolder:public IAnimationGraphManagerHolder{public:BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;NiPointer<SimpleAnimationGraphManagerLoadingTask> spLoadingTask;};
template<class E>class BSTEventSink{public:virtual ~BSTEventSink();};struct BSAnimationGraphEvent;
struct RefAttachTechniqueInput{unsigned char attachTechniqueInput[32];TESObjectREFR* pObject;TESRace* pRace;bhkWorld* pHavokWorld;unsigned int uiCollisionGroup;BSFixedString TechniqueSuffix;};
class BGSLoadGameSubBuffer{public:unsigned char Buffer[8];};
class ActorMagicCaster:public MagicCaster,public SimpleAnimationGraphManagerHolder,public BSTEventSink<BSAnimationGraphEvent>{
public:RefAttachTechniqueInput CastingArtData;NiPointer<BGSArtObjectCloneTask> spCloneTask;Actor* pCasterActor;NiNode* pMagicNode;NiPointer<BSLight> spLight;void(*pfInterruptHandler)();BGSLoadGameSubBuffer LoadGameSubBuffer;BGSArtObject* pWaitingForCastingArt;WeaponEnchantmentController* pWeaponEnchantmentController;float fCostCharged;MagicSystem::CastingSource eCastingSource;unsigned int uiFlags;
 virtual bool StartChargeImpl();
};
// src: PC_PDB_2019 0x140c52780
bool ActorMagicCaster::StartChargeImpl(){
 if(!pCurrentSpell){FinishCast();return false;}
 MagicSystem::CastingSource source=eCastingSource;fCostCharged=0;
 Actor* actor=GetCasterAsActor();bool acted=false;
 if(source!=3&&source!=4){DEFAULT_OBJECT action=gSourceActionMap_f[source][0];if(action!=NoDefaultObject)acted=SourceActionMap::DoAction(actor,action);}
 bool shouldInterrupt=!acted;
 if(fCastingTimer<=0){fNextTargetUpdate=0;fCastingTimer=0;StartReady();shouldInterrupt=false;}
 if(shouldInterrupt)InterruptCast(false);
 return acted;
}
}   // namespace f4m_140c52780

// @f4 0x140c52840
// ActorMagicCaster::StartReadyImpl   actormagiccaster.cpp:407
namespace f4m_140c52850 {
// src: reasoned layout from this function: the caster's actor (slot 105 gives its state)
class CasterOwnerActor {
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
    virtual int32_t v105();
};

// src: reasoned layout from this function: 16-byte entries indexed by the caster's slot (the first field an ID)
struct CasterSlotEntry {
    uint32_t id;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
};
extern CasterSlotEntry DAT_14378648c[];   // the per-slot table

class MagicItem;

// src: RTTI (.?AVActorMagicCaster@@, a MagicCaster); fields from this function; slot 13 gives the current spell
class ActorMagicCasterView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual MagicItem* v13();

    uint8_t unk08[0x20];
    CasterOwnerActor* actor;   // 28
    uint8_t unk30[0xc4];
    int32_t slot;              // F4
};

void MagicCaster_FinishCast(ActorMagicCasterView* caster);   // the step without an actor
void MagicCaster_StartCast(ActorMagicCasterView* caster);   // the interrupt step
bool SourceActionMap_DoAction(MagicItem* spell, uint32_t id);  // whether the spell continues for the slot's ID

// src: RTTI (slot 6 of ActorMagicCaster's vtable); the function's name is not known. Without an actor runs
// MagicCaster_FinishCast; for an actor in state 2, for slots 3 and 4, for a slot whose table ID is 0x18A, or when the current
// spell does not continue, runs MagicCaster_StartCast.
void ActorMagicCaster_StartReadyImpl(ActorMagicCasterView* caster)
{
    if (!caster->actor) {
        MagicCaster_FinishCast(caster);
        return;
    }
    if (caster->actor->v105() == 2) {
        MagicCaster_StartCast(caster);
        return;
    }
    int32_t slot = caster->slot;
    MagicItem* spell = caster->v13();
    uint32_t id;
    if (static_cast<uint32_t>(slot - 3) <= 1 || (id = DAT_14378648c[slot].id) == 0x18a || !SourceActionMap_DoAction(spell, id)) {
        MagicCaster_StartCast(caster);
    }
}
}   // namespace f4m_140c52850

// @f4 0x140c528e0
// ActorMagicCaster::StartCastImpl   actormagiccaster.cpp:428
namespace f4m_140c528f0 {
class Target;
class Subject;

struct StateInfo
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t startId;
    uint32_t stopId;
};

extern StateInfo gSourceActionMap_f[];

bool SourceActionMap_DoAction(Subject* subject, uint32_t id);

class Controller
{
public:
    virtual ~Controller();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual bool Start(Target* target, bool flag, void* data, uint32_t* result, bool force);
    virtual void Slot12();
    virtual Subject* GetSubject();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual bool GetStartFlag();

    void MagicCaster_FinishCast();
    void MagicCaster_InterruptCast(bool started);
    void MagicCaster_SetCurrentSpell(bool started);
    void ActorMagicCaster_StartCastImpl();

    uint8_t pad08[0x20];
    Target* target;
    uint8_t pad30[0xc4];
    int32_t state;
    uint32_t flags;
};

// Starts the controller on its target; reports the state's start or stop id to the subject and records the result.
void Controller::ActorMagicCaster_StartCastImpl()
{
    Target* current = target;
    if (!current) {
        MagicCaster_FinishCast();
        return;
    }
    uint32_t result = 0;
    bool started = Start(current, GetStartFlag(), 0, &result, false);
    int32_t currentState = state;
    if (started) {
        Subject* subject = GetSubject();
        if (currentState == 3 || currentState == 4 || gSourceActionMap_f[currentState].startId == 0x18a ||
            !SourceActionMap_DoAction(subject, gSourceActionMap_f[currentState].startId))
            MagicCaster_InterruptCast(true);
    } else {
        Subject* subject = GetSubject();
        if (currentState != 3 && currentState != 4 && gSourceActionMap_f[currentState].stopId != 0x18a)
            SourceActionMap_DoAction(subject, gSourceActionMap_f[currentState].stopId);
        MagicCaster_SetCurrentSpell(false);
        flags &= ~3u;
    }
}
}   // namespace f4m_140c528f0

// @f4 0x140c52b00
// ActorMagicCaster::FinishCastImpl   actormagiccaster.cpp:1382
namespace f4m_140c52b10 {
// Finishes a cast: when the caster has an actor, tells it to stop casting from this caster's source and to stop
// dual casting; then clears the two low flag bits and the value at +0xF0.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// src: RTTI (Actor)
class Actor
{
public:
    void Actor_SetWantCasting(uint32_t source, bool casting);   // sets whether the actor casts from a source
    void Actor_SetDualCasting(bool dualCasting);                 // sets whether the actor dual casts
};

// src: RTTI (MagicCaster)
class MagicCaster
{
public:
    virtual ~MagicCaster();

    unsigned char unknown008[0x40];
};

// src: RTTI (ActorMagicCaster; SimpleAnimationGraphManagerHolder at +0x48, BSTEventSink at +0x60)
class ActorMagicCaster : public MagicCaster
{
public:
    void ActorMagicCaster_FinishCastImpl();

    unsigned char unknown048[0x70];
    Actor* actor;           // 0B8
    unsigned char unknown0C0[0x30];
    float unknown0F0;       // 0F0
    uint32_t source;        // 0F4
    uint32_t flags;         // 0F8
};

void ActorMagicCaster::ActorMagicCaster_FinishCastImpl()
{
    if (actor)
    {
        actor->Actor_SetWantCasting(source, false);
        actor->Actor_SetDualCasting(false);
    }
    flags &= ~3u;
    unknown0F0 = 0.0f;
}
}   // namespace f4m_140c52b10

// @f4 0x140c52b50
// ActorMagicCaster::GetCasterAsActor   actormagiccaster.cpp:1400
namespace f4m_140c52b60 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* ActorMagicCaster_GetCasterAsActor(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140c52b60

// @f4 0x140c52b60
// ActorMagicCaster::GetMagicNode   actormagiccaster.cpp:520
namespace f4m_140c52b70 {
class BSFixedString;
const BSFixedString& GetMagicCastingNodeName(uint32_t index);

class NodeLike_140c52b70
{
public:
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual NodeLike_140c52b70* GetNode();
};

class Actor_140c52b70
{
public:
    virtual ~Actor_140c52b70() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual void d5() {}
    virtual void d6() {}
    virtual void d7() {}
    virtual void d8() {}
    virtual void d9() {}
    virtual void d10() {}
    virtual void d11() {}
    virtual void d12() {}
    virtual void d13() {}
    virtual void d14() {}
    virtual void d15() {}
    virtual void d16() {}
    virtual void d17() {}
    virtual void d18() {}
    virtual void d19() {}
    virtual void d20() {}
    virtual void d21() {}
    virtual void d22() {}
    virtual void d23() {}
    virtual void d24() {}
    virtual void d25() {}
    virtual void d26() {}
    virtual void d27() {}
    virtual void d28() {}
    virtual void d29() {}
    virtual void d30() {}
    virtual void d31() {}
    virtual void d32() {}
    virtual void d33() {}
    virtual void d34() {}
    virtual void d35() {}
    virtual void d36() {}
    virtual void d37() {}
    virtual void d38() {}
    virtual void d39() {}
    virtual void d40() {}
    virtual void d41() {}
    virtual void d42() {}
    virtual void d43() {}
    virtual void d44() {}
    virtual void d45() {}
    virtual void d46() {}
    virtual void d47() {}
    virtual void d48() {}
    virtual void d49() {}
    virtual void d50() {}
    virtual void d51() {}
    virtual void d52() {}
    virtual void d53() {}
    virtual void d54() {}
    virtual void d55() {}
    virtual void d56() {}
    virtual void d57() {}
    virtual void d58() {}
    virtual void d59() {}
    virtual void d60() {}
    virtual void d61() {}
    virtual void d62() {}
    virtual void d63() {}
    virtual void d64() {}
    virtual void d65() {}
    virtual void d66() {}
    virtual void d67() {}
    virtual void d68() {}
    virtual void d69() {}
    virtual void d70() {}
    virtual void d71() {}
    virtual void d72() {}
    virtual void d73() {}
    virtual void d74() {}
    virtual void d75() {}
    virtual void d76() {}
    virtual void d77() {}
    virtual void d78() {}
    virtual void d79() {}
    virtual void d80() {}
    virtual void d81() {}
    virtual void d82() {}
    virtual void d83() {}
    virtual void d84() {}
    virtual void d85() {}
    virtual void d86() {}
    virtual void d87() {}
    virtual void d88() {}
    virtual void d89() {}
    virtual void d90() {}
    virtual void d91() {}
    virtual void d92() {}
    virtual void d93() {}
    virtual void d94() {}
    virtual void d95() {}
    virtual void d96() {}
    virtual void d97() {}
    virtual void d98() {}
    virtual void d99() {}
    virtual void d100() {}
    virtual void d101() {}
    virtual void d102() {}
    virtual void d103() {}
    virtual void d104() {}
    virtual void d105() {}
    virtual void d106() {}
    virtual void d107() {}
    virtual void d108() {}
    virtual void d109() {}
    virtual void d110() {}
    virtual void d111() {}
    virtual void d112() {}
    virtual void d113() {}
    virtual void d114() {}
    virtual void d115() {}
    virtual void d116() {}
    virtual void d117() {}
    virtual void d118() {}
    virtual void d119() {}
    virtual void d120() {}
    virtual void d121() {}
    virtual void d122() {}
    virtual void d123() {}
    virtual void d124() {}
    virtual void d125() {}
    virtual void d126() {}
    virtual void d127() {}
    virtual void d128() {}
    virtual void d129() {}
    virtual void d130() {}
    virtual void d131() {}
    virtual void d132() {}
    virtual void d133() {}
    virtual void d134() {}
    virtual void d135() {}
    virtual void d136() {}
    virtual void d137() {}
    virtual void d138() {}
    virtual void* Get458(bool flag);
    virtual NodeLike_140c52b70* Get460();
    virtual bool Get468();
    virtual bool Get470();
};

extern Actor_140c52b70* TESObjectREFR_pPlayerRefr;

NodeLike_140c52b70* BSUtilities_GetObjectByName(void* a, const BSFixedString& name, bool create, bool recurse);

// src: RTTI (class name)
struct ActorMagicCaster
{
    void* vtable;
    char pad[0xb8 - 8];
    Actor_140c52b70* actor;      // 0xb8
    NodeLike_140c52b70* node;    // 0xc0
    char pad2[0xf4 - 0xc8];
    uint32_t index;              // 0xf4

    NodeLike_140c52b70* ActorMagicCaster_GetMagicNode();
};

NodeLike_140c52b70* ActorMagicCaster::ActorMagicCaster_GetMagicNode()
{
    if (node)
        return node;
    if (!actor->Get460())
        return 0;
    bool flag;
    if (actor == TESObjectREFR_pPlayerRefr)
        flag = !actor->Get470();
    else
        flag = false;
    const BSFixedString& name = GetMagicCastingNodeName(index);
    bool create = true;
    NodeLike_140c52b70* found = BSUtilities_GetObjectByName(actor->Get458(flag), name, create, create);
    node = found ? found->GetNode() : 0;
    return node;
}
}   // namespace f4m_140c52b70

// @f4 0x140c52c30
// ActorMagicCaster::ClearMagicNode   actormagiccaster.cpp:538
namespace f4m_140c52c40 {
// ActorMagicCaster_ClearMagicNode: clears the pointer at +0xC0.
// src: reasoned (name unknown)
struct Object_140c52c40 {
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
    void*    value;  // C0

    void ActorMagicCaster_ClearMagicNode();
};

void Object_140c52c40::ActorMagicCaster_ClearMagicNode()
{
    value = 0;
}
}   // namespace f4m_140c52c40

// @f4 0x140c53100
// ActorMagicCaster::SpellCast   actormagiccaster.cpp:1192
namespace f4m_140c53110 {
namespace EffectArchetypes {
    enum ArchetypeID {
        kNone = -1,
        kInvisibility = 11,
        kEtherealize = 41
    };
}

namespace MagicSystem {
    enum CastingSource {
        kLeftHand = 0
    };
}

// src: RTTI
class Actor;
// src: RTTI
class ActorValueInfo;
// src: RTTI
class EffectSetting;
// src: RTTI
class NiAVObject;
// src: RTTI
class TESImageSpaceModifier;

// src: RTTI
class TESBoundObject {
public:
    virtual void v000(); virtual void v001(); virtual void v002(); virtual void v003(); virtual void v004();
    virtual void v005(); virtual void v006(); virtual void v007(); virtual void v008(); virtual void v009();
    virtual void v010(); virtual void v011(); virtual void v012(); virtual void v013(); virtual void v014();
    virtual void v015(); virtual void v016(); virtual void v017(); virtual void v018(); virtual void v019();
    virtual void v020(); virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual void v025(); virtual void v026(); virtual void v027(); virtual void v028(); virtual void v029();
    virtual void v030(); virtual void v031(); virtual void v032(); virtual void v033(); virtual void v034();
    virtual void v035(); virtual void v036(); virtual void v037(); virtual void v038(); virtual void v039();
    virtual void v040(); virtual void v041(); virtual void v042(); virtual void v043(); virtual void v044();
    virtual void v045(); virtual void v046(); virtual void v047(); virtual void v048(); virtual void v049();
    virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void v055(); virtual void v056(); virtual void v057(); virtual void v058(); virtual void v059();
    virtual void v060(); virtual void v061(); virtual void v062(); virtual void v063(); virtual void v064();
    virtual void v065(); virtual void v066(); virtual void v067(); virtual void v068(); virtual void v069();
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074();
    virtual void v075(); virtual void v076(); virtual void v077(); virtual void v078(); virtual void v079();
    virtual void v080(); virtual void v081(); virtual void v082(); virtual void v083(); virtual void v084();
    virtual void v085(); virtual void v086(); virtual void v087(); virtual void v088(); virtual void v089();
    virtual void v090(); virtual void v091(); virtual void v092(); virtual void v093(); virtual void v094();
    virtual void v095(); virtual void v096(); virtual void v097(); virtual void v098(); virtual void v099();
    virtual void v100(); virtual void v101(); virtual void v102();
    virtual int GetSpellType() const;
    virtual void v104(); virtual void v105(); virtual void v106();
    virtual int GetCastingType() const;
    virtual void v108(); virtual void v109(); virtual void v110(); virtual void v111(); virtual void v112();
    virtual bool IgnoresResourceCost() const;

    char pad08[0xc];
    uint32_t formID;
};

// src: PC_PDB_2019 0x140078da0
class MagicItem : public TESBoundObject {
public:
    float GetCost(Actor* actor) const;  // src: PC_PDB_2019 0x140078da0
    bool HasEffect(EffectArchetypes::ArchetypeID archetype) const;  // src: PC_PDB_2019 0x140078a30
    EffectSetting* GetAVEffect();  // src: PC_PDB_2019 0x140078040
};

class SpellItem : public MagicItem {
};

// src: RTTI
class EffectSetting {
public:
    char pad000[0x150];
    TESImageSpaceModifier* imageSpaceModifier;
};

// src: RTTI
class ActorValueOwner {
public:
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void ModActorValue(int modifier, const ActorValueInfo& info, float delta);
};

struct Handle_140c53110 {
    unsigned int value;
};

// src: RTTI
class TESObjectREFR {
public:
    virtual void slot0();
    Handle_140c53110 TESObjectREFR_GetHandle();

    char pad08[0x50];
};

// src: PC_PDB_2019 0x140e118e0
class Actor : public TESObjectREFR, public ActorValueOwner {
public:
    void AddCastPower(SpellItem* spell);  // src: PC_PDB_2019 0x140e118e0
    void DispelAlteredStates(EffectArchetypes::ArchetypeID archetype);  // src: PC_PDB_2019 0x140e155b0
    void RemoveCastScroll(TESBoundObject* scroll, MagicSystem::CastingSource source);  // src: PC_PDB_2019 0x140e12550
};

namespace MagicUtilities {
    bool UsesResourceOnRelease(const MagicItem* item, MagicSystem::CastingSource source);
    const ActorValueInfo* GetAssociatedResource(const MagicItem* item, MagicSystem::CastingSource source);
}

// src: PC_PDB_2019 0x140666140
class MagicFormulas {
public:
    static float CalcDualCastCost(ActorValueOwner* owner, float cost);  // src: PC_PDB_2019 0x140666140
};

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* TriggerIfNotActive(TESImageSpaceModifier* modifier, float strength, NiAVObject* target);  // src: PC_PDB_2019 0x140396a70
};

class RefObject_140c53110 {
public:
    virtual void slot0();
    virtual void DeleteThis();

    long refCount;
};

struct Reference_140c53110 {
    char pad00[0x20];
    RefObject_140c53110 handleRef;
};

struct CasterPtr_140c53110;

bool BSPointerHandleManagerInterface_GetSmartPointer(const unsigned int*, CasterPtr_140c53110&);

struct CasterPtr_140c53110 {
    CasterPtr_140c53110(const Handle_140c53110& handle) : object(0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(&handle.value, *this);
    }
    ~CasterPtr_140c53110()
    {
        if (object) {
            RefObject_140c53110* counted = &object->handleRef;
            if ((_InterlockedDecrement(&counted->refCount) & 0x3ff) == 0) {
                counted->DeleteThis();
            }
        }
    }

    Reference_140c53110* object;
};

void TESObjectREFR_Events_SendSpellCast(const CasterPtr_140c53110&, uint32_t) throw();
extern Actor* TESObjectREFR_pPlayerRefr;

// src: RTTI
class MagicCaster {
public:
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3(); virtual void slot4();
    virtual void slot5(); virtual void slot6(); virtual void slot7(); virtual void slot8(); virtual void slot9();
    virtual void SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem* apSpell);
    virtual void slot11(); virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15();
    virtual void slot16(); virtual void slot17(); virtual void slot18(); virtual void slot19(); virtual void slot20();
    virtual void slot21(); virtual void slot22();
    virtual bool IsDualCasting() const;

    char pad08[0x20];
    MagicItem* currentSpell;
};

// src: RTTI
class ActorMagicCaster : public MagicCaster {
public:
    virtual void SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem* apSpell);

    char pad30[0x88];
    Actor* pCasterActor;
    char padC0[0x34];
    MagicSystem::CastingSource eCastingSource;
};

// src: PC_PDB_2019 0x140c53110
void ActorMagicCaster::SpellCast(bool abSuccess, unsigned int auiTargetCount, MagicItem* apSpell)
{
    if (pCasterActor && abSuccess) {
        if (!apSpell) {
            apSpell = currentSpell;
        }
        if (apSpell) {
            int type = apSpell->GetSpellType();
            if (type == 2 || type == 3) {
                pCasterActor->AddCastPower(static_cast<SpellItem*>(apSpell));
            }
            if (!apSpell->IgnoresResourceCost()
                && !(type == 6 && apSpell->GetCastingType() == 1 && auiTargetCount == 0)
                && MagicUtilities::UsesResourceOnRelease(apSpell, eCastingSource)) {
                float cost = apSpell->GetCost(pCasterActor);
                if (IsDualCasting()) {
                    cost = MagicFormulas::CalcDualCastCost(pCasterActor, cost);
                }
                const ActorValueInfo* resource = MagicUtilities::GetAssociatedResource(apSpell, eCastingSource);
                if (resource && cost > 0.0f) {
                    pCasterActor->ModActorValue(2, *resource, -cost);
                }
            }
            EffectArchetypes::ArchetypeID archetype = EffectArchetypes::kInvisibility;
            if (!apSpell->HasEffect(EffectArchetypes::kInvisibility)) {
                archetype = apSpell->HasEffect(EffectArchetypes::kEtherealize) ? EffectArchetypes::kEtherealize : EffectArchetypes::kNone;
            }
            pCasterActor->DispelAlteredStates(archetype);
            if (pCasterActor == TESObjectREFR_pPlayerRefr) {
                EffectSetting* effect = apSpell->GetAVEffect();
                if (effect && effect->imageSpaceModifier) {
                    ImageSpaceModifierInstanceForm::TriggerIfNotActive(effect->imageSpaceModifier, 1.0f, 0);
                }
            }
            if (type == 13) {
                pCasterActor->RemoveCastScroll(apSpell, eCastingSource);
            }
            CasterPtr_140c53110 caster(pCasterActor->TESObjectREFR_GetHandle());
            TESObjectREFR_Events_SendSpellCast(caster, apSpell->formID);
        }
    }
}
}   // namespace f4m_140c53110

// @f4 0x140c537c0
// ActorMagicCaster::FailCast   actormagiccaster.cpp:499
namespace f4m_140c537d0 {
enum DEFAULT_OBJECT { DO_COUNT = 0x18a };

class TESObjectREFR;
class Actor;
class MagicItem;
class MagicTarget;

namespace MagicSystem {
enum CannotCastReason : int;
enum CastingSource { LEFT_HAND, RIGHT_HAND, OTHER, INSTANT, CASTING_SOURCE_COUNT };
}

namespace SourceActionMap {
bool DoAction(Actor* apActor, DEFAULT_OBJECT aeAction);
}

// gSourceActionMap from its first eInterruptAction (0xC in) on: a row of four actions for each casting source.
extern const DEFAULT_OBJECT DAT_143786494[][4];

class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void Update(float afDelta);
    virtual void CastSpellImmediate(MagicItem*, bool, TESObjectREFR*, float, bool, float, Actor*);
    virtual MagicTarget* FindTouchTarget();
    virtual void RequestCastImpl();
    virtual bool StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl(bool);
    virtual void SpellCast(bool, unsigned int, MagicItem*);
    virtual bool CheckCast(MagicItem*, bool, float*, MagicSystem::CannotCastReason*, bool);
    virtual TESObjectREFR* GetCasterStatsObject() const;
    virtual Actor* GetCasterAsActor() const;   // slot 13

    void SetCurrentSpell(MagicItem* apSpell);

    char pad08[0x40];
};

class ActorMagicCaster : public MagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    void FailCast(MagicSystem::CannotCastReason);
    void InterruptCastingAnimation();

    char pad48[0xAC];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
    unsigned int uiFlags;                        // 0xF8
};

inline void ActorMagicCaster::InterruptCastingAnimation()
{
    const int source = eCastingSource;
    Actor* pactor = GetCasterAsActor();
    if (source != MagicSystem::INSTANT && source != MagicSystem::CASTING_SOURCE_COUNT) {
        DEFAULT_OBJECT eaction = DAT_143786494[source][0];
        if (eaction != DO_COUNT) {
            SourceActionMap::DoAction(pactor, eaction);
        }
    }
}

// src: PC_PDB_2019 0x140c537d0
void ActorMagicCaster::FailCast(MagicSystem::CannotCastReason)
{
    InterruptCastingAnimation();
    SetCurrentSpell(NULL);
    uiFlags &= ~(DUAL_CAST | SKIP_CHECK_CAST);
}
}   // namespace f4m_140c537d0

// @f4 0x140c53830
// ActorMagicCaster::GetCastingSource   actormagiccaster.cpp:1662
namespace f4m_140c53840 {
namespace MagicSystem {
enum CastingSource : int;
}

class ActorMagicCaster
{
public:
    virtual MagicSystem::CastingSource GetCastingSource() const;

    char pad08[0xEC];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
};

// src: PC_PDB_2019 0x140c53840
MagicSystem::CastingSource ActorMagicCaster::GetCastingSource() const
{
    return eCastingSource;
}
}   // namespace f4m_140c53840

// @f4 0x140c53840
// ActorMagicCaster::GetIsDualCasting   actormagiccaster.cpp:1669
namespace f4m_140c53850 {
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).
class ActorMagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    virtual bool GetIsDualCasting() const;

    bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }

    char pad08[0xF0];
    unsigned int uiFlags;   // 0xF8
};

// src: PC_PDB_2019 0x140c53850
bool ActorMagicCaster::GetIsDualCasting() const
{
    return IsFlagSet(DUAL_CAST);
}
}   // namespace f4m_140c53850

// @f4 0x140c53850
// ActorMagicCaster::SetDualCasting   actormagiccaster.cpp:1675
namespace f4m_140c53860 {
class ActorMagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    virtual void SetDualCasting(bool abValue);

    void SetFlag(Flags aeFlag, bool abValue)
    {
        if (abValue) {
            uiFlags |= aeFlag;
        } else {
            uiFlags &= ~aeFlag;
        }
    }

    char pad08[0xF0];
    unsigned int uiFlags;   // 0xF8
};

// src: PC_PDB_2019 0x140c53860
void ActorMagicCaster::SetDualCasting(bool abValue)
{
    SetFlag(DUAL_CAST, abValue);
}
}   // namespace f4m_140c53860

// @f4 0x140c53870
// ActorMagicCaster::AttachCastingArt   actormagiccaster.cpp:614
namespace f4m_140c53880 {
class BGSArtObject;
class ActorMagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    void AttachCastingArt(BGSArtObject* apCastingArt);
    void AttachEnchantmentVisuals();

    bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }
    void SetFlag(Flags aeFlag, bool abValue)
    {
        if (abValue) {
            uiFlags |= aeFlag;
        } else {
            uiFlags &= ~aeFlag;
        }
    }

    char pad00[0xE0];
    BGSArtObject* pWaitingForCastingArt;   // 0xE0
    char padE8[0x10];
    unsigned int uiFlags;                  // 0xF8
};

// Asks for the casting art; the caster attaches it once its copy is loaded.
// src: PC_PDB_2019 0x140c53880
void ActorMagicCaster::AttachCastingArt(BGSArtObject* apCastingArt)
{
    if (!IsFlagSet(CASTING_ART_ATTACHED)) {
        pWaitingForCastingArt = apCastingArt;
        SetFlag(START_CLONE_TASK, true);
        AttachEnchantmentVisuals();
    }
}
}   // namespace f4m_140c53880

// @f4 0x140c538a0
// ActorMagicCaster::AttachCastingArt   actormagiccaster.cpp:738
namespace f4m_140c538b0 {
class NiAVObject;
class NiNode;
class TESObjectREFR;
class TESRace;
class bhkWorld
{
public:
    static bool EnableCollision(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
};

class Actor
{
public:
    char pad00[0xB8];
    TESObjectCELL* pParentCell;   // 0xB8
};

struct RefAttachTechniqueInput
{
    virtual ~RefAttachTechniqueInput();
    virtual void Clear();

    NiNode* spRoot;                 // 0x8
    NiAVObject* spAttaching;        // 0x10
    unsigned int uiAttachPoint;     // 0x18
    TESObjectREFR* pObject;         // 0x20
    TESRace* pRace;                 // 0x28
    bhkWorld* pHavokWorld;          // 0x30
    unsigned int uiCollisionGroup;  // 0x38
    const char* TechniqueSuffix;    // 0x40
};

class BGSAttachTechniques
{
public:
    static bool AttachItem(RefAttachTechniqueInput& arData);
};

class ActorMagicCaster
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    void AttachCastingArt();
    void AttachEnchantmentVisuals();
    void AttachLight();

    bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }

    char pad00[0x68];
    RefAttachTechniqueInput CastingArtData;   // 0x68
    char padB0[0x8];
    Actor* pCasterActor;                      // 0xB8
    char padC0[0x38];
    unsigned int uiFlags;                     // 0xF8
};

// src: PC_PDB_2019 0x140c538b0
void ActorMagicCaster::AttachCastingArt()
{
    if (!IsFlagSet(CASTING_ART_ATTACHED) && CastingArtData.spAttaching) {
        TESObjectCELL* pcell = pCasterActor->pParentCell;
        CastingArtData.pHavokWorld = pcell ? pcell->GetbhkWorld() : NULL;
        BGSAttachTechniques::AttachItem(CastingArtData);
        AttachLight();
        if (CastingArtData.pHavokWorld) {
            bhkWorld::EnableCollision(CastingArtData.spAttaching, true, true, false);
        }
        AttachEnchantmentVisuals();
        uiFlags |= CASTING_ART_ATTACHED;
    }
}
}   // namespace f4m_140c538b0

// @f4 0x140c53930
// ActorMagicCaster::DetachCastingArt   actormagiccaster.cpp:761
namespace f4m_140c53940 {
struct BSAnimationGraphEvent;
struct RefAttachTechniqueInput
{
    virtual ~RefAttachTechniqueInput();
    virtual void Clear();

    char pad08[0x40];
};

class BGSAttachTechniques
{
public:
    static bool DetachItem(RefAttachTechniqueInput& arData);
};

class IOTask
{
public:
    virtual ~IOTask();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&iRefCount) == 0) {
            delete this;
        }
    }

    char pad08[0x28];
    volatile long iRefCount;   // 0x30
};

class BGSArtObjectCloneTask : public IOTask {};

class IOManager
{
public:
    bool TryCancelTask(IOTask* apTask, void* apTaskOwner);
};

extern IOManager* pIOManager_f;   // pIOManager

template <class T>
class NiPointer
{
public:
    void Release()
    {
        T* ptmp = m_pObject;
        if (ptmp) {
            m_pObject = NULL;
            ptmp->DecRefCount();
        }
    }

    T* m_pObject;   // 0x0
};

class MagicCaster
{
public:
    char pad00[0x48];
};

class IAnimationGraphManagerHolder
{
public:
    void ClearAnimationGraphManager();

    char pad00[0x8];
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    void ClearAnimationLoadingTask();

    char pad08[0x10];
};

template <class T>
class BSTEventSink
{
public:
    char pad00[0x8];
};

class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    enum Flags { DUAL_CAST = 0x1, SKIP_CHECK_CAST = 0x2, START_CLONE_TASK = 0x4, CASTING_ART_ATTACHED = 0x8, CHECK_DEFERRED_INTERRUPT = 0x10, DEFER_INTERRUPT = 0x20 };

    void DetachCastingArt(bool abClearData);
    void DetachEnchantmentVisuals();
    void DetachLight();

    bool IsFlagSet(unsigned int auiFlag) const { return (uiFlags & auiFlag) != 0; }

    RefAttachTechniqueInput CastingArtData;         // 0x68
    NiPointer<BGSArtObjectCloneTask> spCloneTask;   // 0xB0
    char padB8[0x40];
    unsigned int uiFlags;                           // 0xF8
};

// src: PC_PDB_2019 0x140c53940
void ActorMagicCaster::DetachCastingArt(bool abClearData)
{
    if (IsFlagSet(CASTING_ART_ATTACHED)) {
        DetachLight();
        BGSAttachTechniques::DetachItem(CastingArtData);
        uiFlags &= ~CASTING_ART_ATTACHED;
    }
    if (abClearData) {
        CastingArtData.Clear();
        ClearAnimationLoadingTask();
        ClearAnimationGraphManager();
    }
    DetachEnchantmentVisuals();
    if (spCloneTask.m_pObject) {
        pIOManager_f->TryCancelTask(spCloneTask.m_pObject, NULL);
    }
    spCloneTask.Release();
}
}   // namespace f4m_140c53940

// @f4 0x140c539e0
// ActorMagicCaster::AdjustLight   actormagiccaster.cpp:1337
namespace f4m_140c539f0 {
// src: PC_PDB_2019 0x140c539f0

struct NiAVObjectLike {
    char pad0[0xa0];
    NiPoint3 localTranslate;
};

struct BSLightLike {
    char pad0[0xb8];
    NiAVObjectLike* pNode;
};

class ActorMagicCaster {
public:
    void AdjustLight(NiPoint3 const& arAdjustPos);

private:
    char pad0[0xc8];
    BSLightLike* spLight;
};

void ActorMagicCaster::AdjustLight(NiPoint3 const& arAdjustPos)
{
    if (spLight) {
        NiAVObjectLike* pNode = spLight->pNode;
        if (pNode) {
            NiPoint3 const& src = pNode->localTranslate;
            NiPoint3 t;
            t.x = src.x - arAdjustPos.x;
            t.y = src.y - arAdjustPos.y;
            t.z = src.z - arAdjustPos.z;
            pNode->localTranslate = t;
        }
    }
}
}   // namespace f4m_140c539f0

// @f4 0x140c53a40
// ActorMagicCaster::AttachEnchantmentVisuals   actormagiccaster.cpp:568
namespace f4m_140c53a50 {
extern unsigned __int64 TESObjectREFR_pPlayerRefr;
extern unsigned int BGSEquipIndex_DEFAULT;

struct Actor;
struct MagicItemTable;
struct MagicItem;
struct ActorValueOwner;
struct ActorBase;
struct ActorMagicCaster;
struct ActorValueInfo;
struct TESEffectShader;
struct EnchantmentRecord;
struct EffectSetting;

struct MagicItemTable
{
    unsigned char reserved[0x338];
    int (__fastcall *GetSpellType)(MagicItem* item);
    unsigned char reserved340[0x348 - 0x340];
    int (__fastcall *IsEnchantment)(MagicItem* item);
};

struct MagicItem
{
    MagicItemTable* table;
};

struct ActorValueOwner
{
    virtual void slot0();
    virtual float GetValue(const ActorValueInfo* resource);
};

struct ActorBase
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void slot8();
    virtual void slot9();
    virtual void slot10();
    virtual void slot11();
    virtual void slot12();
    virtual void slot13();
    virtual void slot14();
    virtual void slot15();
    virtual void slot16();
    virtual void slot17();
    virtual void slot18();
    virtual void slot19();
    virtual void slot20();
    virtual void slot21();
    virtual void slot22();
    virtual void slot23();
    virtual void slot24();
    virtual void slot25();
    virtual void slot26();
    virtual void slot27();
    virtual void slot28();
    virtual void slot29();
    virtual void slot30();
    virtual void slot31();
    virtual void slot32();
    virtual void slot33();
    virtual void slot34();
    virtual void slot35();
    virtual void slot36();
    virtual void slot37();
    virtual void slot38();
    virtual void slot39();
    virtual void slot40();
    virtual void slot41();
    virtual void slot42();
    virtual void slot43();
    virtual void slot44();
    virtual void slot45();
    virtual void slot46();
    virtual void slot47();
    virtual void slot48();
    virtual void slot49();
    virtual void slot50();
    virtual void slot51();
    virtual void slot52();
    virtual void slot53();
    virtual void slot54();
    virtual void slot55();
    virtual void slot56();
    virtual void slot57();
    virtual void slot58();
    virtual void slot59();
    virtual void slot60();
    virtual void slot61();
    virtual void slot62();
    virtual void slot63();
    virtual void slot64();
    virtual void slot65();
    virtual void slot66();
    virtual void slot67();
    virtual void slot68();
    virtual void slot69();
    virtual void slot70();
    virtual void slot71();
    virtual void slot72();
    virtual void slot73();
    virtual void slot74();
    virtual void slot75();
    virtual void slot76();
    virtual void slot77();
    virtual void slot78();
    virtual void slot79();
    virtual void slot80();
    virtual void slot81();
    virtual void slot82();
    virtual void slot83();
    virtual void slot84();
    virtual void slot85();
    virtual void slot86();
    virtual void slot87();
    virtual void slot88();
    virtual void slot89();
    virtual void slot90();
    virtual void slot91();
    virtual void slot92();
    virtual void slot93();
    virtual void slot94();
    virtual void slot95();
    virtual void slot96();
    virtual void slot97();
    virtual void slot98();
    virtual void slot99();
    virtual void slot100();
    virtual void slot101();
    virtual void slot102();
    virtual void slot103();
    virtual void slot104();
    virtual void slot105();
    virtual void slot106();
    virtual void slot107();
    virtual void slot108();
    virtual void slot109();
    virtual void slot110();
    virtual void slot111();
    virtual void slot112();
    virtual void slot113();
    virtual void slot114();
    virtual void slot115();
    virtual void slot116();
    virtual void slot117();
    virtual void slot118();
    virtual void slot119();
    virtual void slot120();
    virtual void slot121();
    virtual void slot122();
    virtual void slot123();
    virtual void slot124();
    virtual void slot125();
    virtual void slot126();
    virtual void slot127();
    virtual void slot128();
    virtual void slot129();
    virtual void slot130();
    virtual void slot131();
    virtual void slot132();
    virtual void slot133();
    virtual void slot134();
    virtual void slot135();
    virtual void slot136();
    virtual void slot137();
    virtual void slot138();
    virtual void slot139();
    virtual void slot140();
    virtual void slot141();
    virtual bool Is3rdPersonVisible();
    virtual void slot143();
    virtual void slot144();
    virtual void slot145();
    virtual void slot146();
    virtual void slot147();
    virtual void slot148();
    virtual void slot149();
    virtual void slot150();
    virtual void slot151();
    virtual void slot152();
    virtual void slot153();
    virtual void slot154();
    virtual void slot155();
    virtual void slot156();
    virtual void slot157();
    virtual void slot158();
    virtual void slot159();
    virtual void slot160();
    virtual void* GetBiped(bool firstPerson);
    unsigned char reserved[0x58 - 0x08];
};

struct Actor : ActorBase, ActorValueOwner
{
    unsigned char reserved60[0x300 - 0x60];
    union
    {
        void* process;
        void* pCurrentProcess;
    };
    unsigned char reserved308[0x3E8 - 0x308];
    MagicItem* equippedItems[4];
};

struct TESEffectShader
{
    unsigned char reserved[0xEB];
    unsigned char flags;
};

struct EnchantmentRecord
{
    unsigned char reserved[0x28];
    TESEffectShader* pEffectShader;
};

struct EffectSetting
{
    unsigned char reserved[0xB0];
    TESEffectShader* pEnchantEffect;
    unsigned char reservedB8[0x140 - 0xB8];
    EnchantmentRecord* pEnchantVisuals;
};

// src: PC_PDB_2019 0x140c53a50
struct ActorMagicCaster
{
    unsigned char reserved00[0xB8];
    Actor* pCasterActor;
    unsigned char reservedC0[0xE8 - 0xC0];
    void* pWeaponEnchantmentController;
    unsigned char reservedF0[0xF4 - 0xF0];
    int eCastingSource;
    unsigned char reservedF8[0x100 - 0xF8];

    void AttachEnchantmentVisuals();
};

void* op_new(size_t size);
const void* MagicItem_GetAVEffect(MagicItem* item);
float MagicItem_GetCost(MagicItem* item, Actor* actor);
const ActorValueInfo* MagicUtilities_GetAssociatedResource(MagicItem* item, int castingSource);
void ReferenceEffect_InstantiateHitEffects(void* controller, void* list);
void* WeaponEnchantmentController_ctor(void* memory, ActorMagicCaster* owner, Actor* actor, MagicItem* item);
void* AIProcess_GetWeaponBone(void* process, Actor* actor, void* equipObject, unsigned int equipIndex);
void* AIProcess_GetTorchBone(void* process, void* equipObject);
void BSShaderUtil_EnableBloodDecalGeometry(void* object, bool enable);
void BSShaderUtil_SetWeaponBloodAmount(void* object, float amount);

void ActorMagicCaster::AttachEnchantmentVisuals()
{
    if (pWeaponEnchantmentController)
        return;

    MagicItem* item = pCasterActor->equippedItems[eCastingSource];
    if (!item)
        return;
    if (item->table->GetSpellType(item) != 6)
        return;
    if (!item->table->IsEnchantment(item))
        return;

    const ActorValueInfo* resource = MagicUtilities_GetAssociatedResource(item, eCastingSource);
    if (resource)
    {
        if (!(pCasterActor->GetValue(resource) >= MagicItem_GetCost(item, pCasterActor)))
            return;
    }

    void* memory = op_new(0x40);
    if (memory)
        memory = WeaponEnchantmentController_ctor(memory, this, pCasterActor, item);
    pWeaponEnchantmentController = memory;

    EffectSetting* effect = (EffectSetting*)MagicItem_GetAVEffect(item);
    EnchantmentRecord* record = effect->pEnchantVisuals;
    TESEffectShader* shader = record ? record->pEffectShader : effect->pEnchantEffect;
    if (shader)
    {
        TESEffectShader* shaderAgain = record ? record->pEffectShader : effect->pEnchantEffect;
        if (shaderAgain->flags & 1)
        {
            void* equipObject = pCasterActor->GetBiped(pCasterActor == (Actor*)TESObjectREFR_pPlayerRefr && !pCasterActor->Is3rdPersonVisible());
            void* bone;
            if (eCastingSource == 1)
            {
                void* process = pCasterActor->pCurrentProcess;
                bone = AIProcess_GetWeaponBone(process, pCasterActor, equipObject, BGSEquipIndex_DEFAULT);
            }
            else
            {
                void* process = pCasterActor->process;
                bone = AIProcess_GetTorchBone(process, equipObject);
            }
            BSShaderUtil_EnableBloodDecalGeometry(bone, true);
            BSShaderUtil_SetWeaponBloodAmount(bone, 0.0f);
        }
    }

    ReferenceEffect_InstantiateHitEffects(pWeaponEnchantmentController, nullptr);
}
}   // namespace f4m_140c53a50

// @f4 0x140c53d40
// ActorMagicCaster::SwitchCastingNode   actormagiccaster.cpp:927
namespace f4m_140c53d50 {
// Casting-art attachment data; offsets follow the class layout from the PDB.
struct AttachTechniqueInput
{
    void** vftable;
    void* spRoot;
    void* spAttaching;
    unsigned int uiAttachPoint;
    char pad1[4];
    void* pObject;
    void* pRace;
    void* pHavokWorld;
    unsigned int uiCollisionGroup;
    char pad2[4];
    __int64 techniqueSuffix;
};

struct ArtObjectCloneTask
{
    void** vftable;
    char pad0[0x28];
    volatile long refCount; // +0x30
};

// ActorMagicCaster  // src: PDB 1.10.155
struct ActorMagicCaster
{
    void** vftable;
    char basePad[0x60];
    AttachTechniqueInput castingArtData; // +0x68
    ArtObjectCloneTask* cloneTask;       // +0xb0
    void* casterActor;                   // +0xb8
    char pad3[0x34];
    unsigned int castingSource; // +0xf4
    unsigned int flags;         // +0xf8

    bool isLightAttached() const { return ((flags >> 3) & 1u) != 0; }
    void SwitchCastingNode();
};

extern "C" {
extern unsigned __int64 TESObjectREFR_pPlayerRefr;
extern unsigned __int64 TaskQueueInterface_pInstance;
extern unsigned __int64 pIOManager_f;

void BGSAttachTechniques_DetachItem(AttachTechniqueInput* input);
void ActorMagicCaster_DetachEnchantmentVisuals(ActorMagicCaster* self);
void ActorMagicCaster_DetachLight(ActorMagicCaster* self);
void BSAttachTechniques_AttachTechniqueInput_SetRoot(AttachTechniqueInput* input, void* node);
void TaskQueueInterface_QueueAttachDetachCastingAudioVisuals(void* instance, void* actor, unsigned int source, bool attach, bool immediate);
void IOManager_TryCancelTask(void* manager, ArtObjectCloneTask* task, void* unused);
void BSShaderUtil_InvalidateRenderPasses(void* object);
}

// ActorMagicCaster::SwitchCastingNode  // src: PDB 1.10.155
void ActorMagicCaster::SwitchCastingNode()
{
    ActorMagicCaster* self = this;
    if (self->casterActor != (void*)TESObjectREFR_pPlayerRefr)
        return;

    unsigned char attached;
    if (self->castingArtData.spRoot == nullptr || self->castingArtData.spAttaching == nullptr)
    {
        attached = false;
    }
    else
    {
        attached = true;
        if (self->isLightAttached())
        {
            ActorMagicCaster_DetachLight(self);
            BGSAttachTechniques_DetachItem(&self->castingArtData);
            self->flags &= ~8u;
        }
        ActorMagicCaster_DetachEnchantmentVisuals(self);

        ArtObjectCloneTask* task = self->cloneTask;
        if (task != nullptr)
            IOManager_TryCancelTask((void*)pIOManager_f, task, nullptr);

        task = self->cloneTask;
        if (task != nullptr)
        {
            self->cloneTask = nullptr;
            unsigned int newRefCount = _InterlockedDecrement(&task->refCount);
            if (newRefCount == 0)
            {
                void (__fastcall* destructor)(ArtObjectCloneTask*, int) =
                    (void (__fastcall*)(ArtObjectCloneTask*, int))task->vftable[0];
                destructor(task, 1);
            }
        }

        BSShaderUtil_InvalidateRenderPasses(self->castingArtData.spAttaching);
    }

    ((void(__fastcall*)(ActorMagicCaster*))self->vftable[0x80 / 8])(self); // ClearMagicNode
    if (attached)
    {
        void* node = ((void* (__fastcall*)(ActorMagicCaster*))self->vftable[0x78 / 8])(self); // GetMagicNode
        BSAttachTechniques_AttachTechniqueInput_SetRoot(&self->castingArtData, node);
        TaskQueueInterface_QueueAttachDetachCastingAudioVisuals((void*)TaskQueueInterface_pInstance, self->casterActor, self->castingSource, true, false);
    }
}
}   // namespace f4m_140c53d50

// @f4 0x140c53e50
// ActorMagicCaster::SelectSpellImpl   actormagiccaster.cpp:1407
namespace f4m_140c53e60 {
namespace MagicSystem {
enum CastingSource : int;
}

enum WEAPON_STATE { WEAPON_SHEATHED, WEAPON_WANT_TO_DRAW, WEAPON_DRAWING, WEAPON_DRAWN, WEAPON_WANT_TO_SHEATH, WEAPON_SHEATHING, WEAPON_STATE_COUNT };

class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;   // TESObjectREFR::pPlayerRefr

class Actor
{
public:
    bool QIsPlayer() const { return this == TESObjectREFR_pPlayerRefr; }
    WEAPON_STATE GetWeaponState() const { return static_cast<WEAPON_STATE>(nWeaponState); }
    bool GetWeaponMagicDrawn() const { return GetWeaponState() >= WEAPON_DRAWN; }

    char pad00[0x134];
    unsigned int bReanimating : 1;   // 0x134 (the second word of its ActorState base)
    unsigned int nWeaponState : 3;
};

class UI
{
public:
    bool QMenuMode() const { return uiMenuMode > 0; }

    char pad00[0x1E0];
    unsigned int uiMenuMode;   // 0x1E0
};

extern UI* DAT_1458d0898;   // the UI singleton
class TaskQueueInterface
{
public:
    void QueueAttachDetachCastingAudioVisuals(Actor* apActor, MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface::pInstance
class ActorMagicCaster
{
public:
    virtual void SelectSpellImpl();

    char pad08[0xB0];
    Actor* pCasterActor;                         // 0xB8
    char padC0[0x34];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
};

// Shows the spell in the caster's hand, unless the hands are down or the player is in a menu.
// src: PC_PDB_2019 0x140c53e60
void ActorMagicCaster::SelectSpellImpl()
{
    if (pCasterActor->GetWeaponMagicDrawn() && (!pCasterActor->QIsPlayer() || !DAT_1458d0898->QMenuMode())) {
        TaskQueueInterface_pInstance->QueueAttachDetachCastingAudioVisuals(pCasterActor, eCastingSource, true, true);
    }
}
}   // namespace f4m_140c53e60

// @f4 0x140c53eb0
// ActorMagicCaster::DeselectSpellImpl   actormagiccaster.cpp:1416
namespace f4m_140c53ec0 {
namespace MagicSystem {
enum CastingSource : int;
}

class Actor
{
public:
    void HandleCastingAudioVisuals(MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh);
};

class TaskQueueInterface
{
public:
    void QueueAttachDetachCastingAudioVisuals(Actor* apActor, MagicSystem::CastingSource aeSource, bool abAttach, bool abFresh);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface::pInstance
class BGSSaveLoadGame
{
public:
    bool IsGlobalFlagSet(unsigned int auiFlag) const { return (iGlobalFlags & auiFlag) != 0; }

    char pad00[0x360];
    unsigned int iGlobalFlags;   // 0x360
};

extern BGSSaveLoadGame* pSaveLoadGame_f;   // pSaveLoadGame

class ActorMagicCaster
{
public:
    virtual void DeselectSpellImpl();

    char pad08[0xB0];
    Actor* pCasterActor;                         // 0xB8
    char padC0[0x34];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
};

// src: PC_PDB_2019 0x140c53ec0
void ActorMagicCaster::DeselectSpellImpl()
{
    if (!pSaveLoadGame_f->IsGlobalFlagSet(0x2)) {
        TaskQueueInterface_pInstance->QueueAttachDetachCastingAudioVisuals(pCasterActor, eCastingSource, false, true);
    } else {
        pCasterActor->HandleCastingAudioVisuals(eCastingSource, false, true);
    }
}
}   // namespace f4m_140c53ec0

// @f4 0x140c53f20
// ActorMagicCaster::SetCurrentSpellImpl   actormagiccaster.cpp:796
namespace f4m_140c53f30 {
class MagicItem;

namespace MagicSystem {
enum CastingSource : int;
enum Delivery { SELF, TOUCH, AIMED, TARGET_ACTOR, TARGET_LOCATION, DELIVERY_COUNT };
}

// MagicItem::GetDelivery, slot 107.
inline MagicSystem::Delivery GetDelivery(MagicItem* apSpell) { return (*reinterpret_cast<MagicSystem::Delivery (***)(MagicItem*)>(apSpell))[107](apSpell); }

template <unsigned int N>
class BSTSmallArrayHeapAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
    __forceinline const T* QBuffer() const { return uiUsingInternalBuffer ? InternalA : pExternal; }
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);

    unsigned int uiAllocSize : 31;   // 0x0
    unsigned int uiUsingInternalBuffer : 1;
    union {
        T InternalA[2];   // 0x8
        T* pExternal;
    };
    unsigned int uiSize;   // 0x10
};

namespace {
class ReticuleController
{
public:
    void Add(MagicSystem::CastingSource aeNewSource);
    void Remove(MagicSystem::CastingSource aeSource);

    BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4> > DataA;   // 0x0
};
}

extern ReticuleController DAT_143786528;   // reticuleController

inline void ReticuleController::Remove(MagicSystem::CastingSource aeSource)
{
    const unsigned int uisize = DataA.uiSize;
    int iindex = -1;
    for (unsigned int i = 0; i < uisize && iindex == -1; ++i) {
        if (DataA.QBuffer()[i] == aeSource) {
            iindex = i;
        }
    }
    if (static_cast<unsigned int>(iindex) < uisize) {
        DataA.Remove(iindex, 1);
    }
}

class Actor;
extern Actor* TESObjectREFR_pPlayerRefr;   // TESObjectREFR::pPlayerRefr

class ActorMagicCaster
{
public:
    virtual void SetCurrentSpellImpl(MagicItem* apSpell);

    char pad08[0xB0];
    Actor* pCasterActor;                         // 0xB8
    char padC0[0x34];
    MagicSystem::CastingSource eCastingSource;   // 0xF4
};

// The player's reticule follows the spells that are cast at a place.
// src: PC_PDB_2019 0x140c53f30
void ActorMagicCaster::SetCurrentSpellImpl(MagicItem* apSpell)
{
    if (pCasterActor && pCasterActor == TESObjectREFR_pPlayerRefr) {
        if (apSpell && GetDelivery(apSpell) == MagicSystem::TARGET_LOCATION) {
            DAT_143786528.Add(eCastingSource);
        } else {
            DAT_143786528.Remove(eCastingSource);
        }
    }
}
}   // namespace f4m_140c53f30

// @f4 0x140c54000
// ActorMagicCaster::SetSkipCheckCast   actormagiccaster.cpp:1347
namespace f4m_140c54010 {
// ActorMagicCaster is not in the shared headers yet; declare only what this
// function needs. The class name comes from the game's type information.
// src: RTTI
class ActorMagicCaster {
public:
    virtual void ActorMagicCaster_SetSkipCheckCast();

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
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    unsigned int flags;  // 0xF8
};

static_assert(offsetof(ActorMagicCaster, flags) == 0xF8, "flags offset");

// Sets bit 1 of the caster flags.
void ActorMagicCaster::ActorMagicCaster_SetSkipCheckCast() {
    flags |= 2;
}
}   // namespace f4m_140c54010

// @f4 0x140c54010
// ActorMagicCaster::GetReleaseAction   actormagiccaster.cpp:1517
namespace f4m_140c54020 {
// One row of the id table: a 16-byte record whose first word is the id.
// src: reasoned name
struct IdTableEntry {
    int32_t id;        // +0x00
    char pad04[0x0c];
};

// A 16-byte-strided table of ids.  src: reasoned name
extern "C" IdTableEntry DAT_143786490[];

// The object holding the table index.  src: reasoned name
struct TableHolder {
    char pad000[0x0f4];
    int32_t index;  // +0x0f4
};

extern "C" void* BSTSingletonImplicit_QInstance(void);

// Resolves the holder's index through the id table, then returns the entry of
// the object's array that the id selects.  src: reasoned name
void* GetIndexedValue(TableHolder* self)
{
    int32_t id = DAT_143786490[self->index].id;

    if (id != 0x18a)
        return *(void**)((char*)BSTSingletonImplicit_QInstance() + 0x20 + id * 8);

    return NULL;
}
}   // namespace f4m_140c54020

// @f4 0x140c54060
// ActorMagicCaster::GetReleaseEvent   actormagiccaster.cpp:1529
namespace f4m_140c54070 {
extern const unsigned char DAT_142c4bb83[];  // literal the shared empty string is built from
extern unsigned char DAT_1458d4170[];        // shared empty BSFixedString
extern unsigned DAT_1458d4178;               // its one-time-initialization guard
extern unsigned char FixedStrings_strLeftSpellRelease[];        // left-hand spell release event name
extern unsigned char FixedStrings_strRightSpellRelease[];        // right-hand spell release event name

extern void BSFixedString_ctor_2(__int64, __int64);  // BSFixedString::BSFixedString(const char*)
extern void atexit_f(__int64);           // atexit
extern void QEmptyString_2_destroy_empty();                  // destructor registered for the empty string

// ActorMagicCaster fields through the casting source. // src: PDB 1.10.155
struct ActorMagicCaster
{
    unsigned char reserved[0xf4];
    unsigned int eCastingSource;
};

// ActorMagicCaster::GetReleaseEvent  // src: PDB 1.10.155
// Returns the release event name for the current casting hand; the shared
// empty string covers the remaining casting sources.
void* ActorMagicCaster_GetReleaseEvent(const ActorMagicCaster* pThis)
{
    unsigned int source = pThis->eCastingSource;
    switch (source)
    {
    case 0:
        return (void*)FixedStrings_strLeftSpellRelease;
    case 1:
        return (void*)FixedStrings_strRightSpellRelease;
    default:
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            BSFixedString_ctor_2((__int64)DAT_1458d4170, (__int64)DAT_142c4bb83);
            atexit_f((__int64)&QEmptyString_2_destroy_empty);
        }
        return (void*)DAT_1458d4170;
    }
}
}   // namespace f4m_140c54070

// @f4 0x140c540d0
// ActorMagicCaster::SaveGame   actormagiccaster.cpp:1544
namespace f4m_140c540e0 {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class NiControllerManager;
class BGSSaveGameBuffer;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    static void SaveControllerManager(NiControllerManager* apManager, BGSSaveGameBuffer* apSaveGameBuffer, float afTime);
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    uint8_t GetVersion() const;
    uint32_t StartVariableSizedValue();
    void SaveVariableSizedValue(uint32_t auiSize, uint32_t auiPosition);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    // src: reasoned name (the form version kept in the header)
    uint8_t GetVersion() const { return ucVersion; }

    uint8_t Header[0x08];       // 18 BGSSaveLoadFormHeader
    uint8_t ucVersion;          // 20 (in the header)
    uint8_t pad21[0x28 - 0x21];
    TESForm* pForm;             // 28
};

class NiAVObject;
class NiObjectNET;
class BGSArtObject;

// src: PC_PDB_2019
class NiControllerManager
{
public:
    static NiControllerManager* GetNiControllerManager(const NiObjectNET* apObject);
};

// src: PC_PDB_2019 (NiPointer<NiAVObject>)
struct NiAVObjectPointer
{
    NiAVObject* m_pObject;
};

// src: PC_PDB_2019
class BGSSaveLoadGame
{
public:
    // src: reasoned name (flag bit 2 of the save/load manager)
    bool GetSaveAnimationGraphs() const { return (m_flags >> 2) & 1; }

    uint8_t pad000[0x360];
    uint32_t m_flags;       // 360
};

extern BGSSaveLoadGame* pSaveLoadGame_f;  // the save/load manager

// src: PC_PDB_2019
class IAnimationStreamWrite
{
public:
    virtual ~IAnimationStreamWrite() {}
};

// src: PC_PDB_2019
class AnimationStreamSaveGame : public IAnimationStreamWrite
{
public:
    AnimationStreamSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) : pSaveGameBuffer(apSaveGameBuffer) {}
    virtual ~AnimationStreamSaveGame();

    BGSSaveGameBuffer* pSaveGameBuffer;     // 08
};

// src: PC_PDB_2019
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool SaveAnimationGraphManager(IAnimationStreamWrite& arStream, bool abSaveAll) const;
};

// src: PC_PDB_2019
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);    // slot 25

    uint8_t pad08[0x48 - 0x08];
};

// src: PC_PDB_2019
class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t CastingArtData[0xb0 - 0x68];        // 68 RefAttachTechniqueInput
    void* spCloneTask;                          // b0 NiPointer<BGSArtObjectCloneTask>
    void* pCasterActor;                         // b8 Actor*
    void* pMagicNode;                           // c0 NiNode*
    void* spLight;                              // c8 NiPointer<BSLight>
    void* pfInterruptHandler;                   // d0
    void* LoadGameSubBuffer;                    // d8 BGSLoadGameSubBuffer
    BGSArtObject* pWaitingForCastingArt;        // e0
    void* pWeaponEnchantmentController;         // e8
    float fCostCharged;                         // f0
    uint32_t eCastingSource;                    // f4 MagicSystem::CastingSource
    uint32_t uiFlags;                           // f8
};

// src: PC_PDB_2019 0x140c540e0
void ActorMagicCaster::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    MagicCaster::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(fCostCharged);
    apSaveGameBuffer->SaveFormID((const TESForm*)pWaitingForCastingArt, 0);
    apSaveGameBuffer->Write(uiFlags);
    {
        __declspec(align(8)) char saveStreamStorage[sizeof(AnimationStreamSaveGame)];
        AnimationStreamSaveGame* saveStream = new (saveStreamStorage) AnimationStreamSaveGame(apSaveGameBuffer);
        const uint8_t ucversion = apSaveGameBuffer->GetVersion();
        apSaveGameBuffer->Write(ucversion);
        const uint32_t uistart = apSaveGameBuffer->StartVariableSizedValue();
        const uint32_t uiposition = apSaveGameBuffer->m_size;
        SaveAnimationGraphManager(*saveStream, pSaveLoadGame_f->GetSaveAnimationGraphs());
        apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->m_size - uiposition, uistart);
        saveStream->AnimationStreamSaveGame::~AnimationStreamSaveGame();
    }
}
}   // namespace f4m_140c540e0

// @f4 0x140c54200
// ActorMagicCaster::LoadGame   actormagiccaster.cpp:1564
namespace f4m_140c54210 {
// src: PC_PDB_2019
class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apInstance, uint32_t* apState);
};

extern MemoryManager DAT_1438cc980;     // the memory manager singleton
extern uint32_t DAT_1438cce00;          // its initialization fence (2 = ready)

// src: reasoned name (the singleton accessor, inlined)
struct MemoryManagerAccess : MemoryManager
{
    static __forceinline MemoryManager& Get()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980;
    }
};

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019
class BGSArtObject : public TESForm
{
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: PC_PDB_2019
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019
class BGSLoadGameSubBuffer
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (frees the buffer, inlined)
    void FreeBuffer()
    {
        char* p = pBuffer;
        MemoryManagerAccess::Get().Deallocate(p, false);
        pBuffer = 0;
    }

    char* pBuffer;      // 00
};

// src: PC_PDB_2019
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: PC_PDB_2019
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    uint8_t pad08[0x18 - 0x08];
};

// src: PC_PDB_2019 (BSTEventSink<BSAnimationGraphEvent>)
class AnimationGraphEventSink
{
public:
    virtual ~AnimationGraphEventSink();
};

// src: PC_PDB_2019 (vtable slots from the code)
class MagicCaster
{
public:
    virtual ~MagicCaster();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual void vm12();
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);    // slot 26

    uint8_t pad08[0x28 - 0x08];
    void* pCurrentSpell;            // 28 (the spell being cast; tested for null in LoadGame)
    uint8_t pad30[0x48 - 0x30];
};

// src: PC_PDB_2019
class ActorMagicCaster : public MagicCaster, public SimpleAnimationGraphManagerHolder, public AnimationGraphEventSink
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t CastingArtData[0xb0 - 0x68];        // 68 RefAttachTechniqueInput
    void* spCloneTask;                          // b0 NiPointer<BGSArtObjectCloneTask>
    void* pCasterActor;                         // b8 Actor*
    void* pMagicNode;                           // c0 NiNode*
    void* spLight;                              // c8 NiPointer<BSLight>
    void* pfInterruptHandler;                   // d0
    BGSLoadGameSubBuffer LoadGameSubBuffer;     // d8
    BGSArtObject* pWaitingForCastingArt;        // e0
    void* pWeaponEnchantmentController;         // e8
    float fCostCharged;                         // f0
    uint32_t eCastingSource;                    // f4 MagicSystem::CastingSource
    uint32_t uiFlags;                           // f8
};

// src: PC_PDB_2019 0x140c54210
void ActorMagicCaster::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    FormTypeScope scope(0x5c);
    MagicCaster::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&fCostCharged, sizeof(float), sizeof(float));
    uint32_t uiformID = 0;
    apLoadGameBuffer->LoadFormID(uiformID);
    pWaitingForCastingArt = dynamic_cast<BGSArtObject*>(TESForm::GetFormByNumericID(uiformID));
    apLoadGameBuffer->LoadDataEndian(&uiFlags, sizeof(uiFlags), sizeof(uiFlags));
    if (pCurrentSpell && eCastingSource <= 1)
        uiFlags |= 0x10;
    else
        uiFlags &= ~0x10;
    uiFlags &= ~0x20;
    LoadGameSubBuffer.FreeBuffer();
    LoadGameSubBuffer.LoadGame(apLoadGameBuffer);
    scope.Restore();
}
}   // namespace f4m_140c54210

// @f4 0x140c54340
// ActorMagicCaster::FinishLoadGame   actormagiccaster.cpp:1584
namespace f4m_140c54350 {
struct ActorMagicCaster;
struct Object2;

struct ActorMagicCaster
{
    uint8_t pad0[0x28];
    void* m28;
    uint8_t pad30[0x88];
    Object2* pCasterActor;
    uint8_t padc0[0x34];
    int mf4;
    unsigned int uiFlags;
};

struct Object2
{
    uint8_t pad0[0x134];
    int m134;
};

extern "C" void MagicCaster_FinishLoadGame(void*);
extern "C" void MagicCaster_PrepareCastingSounds(void*, void*);
extern "C" void Actor_HandleCastingAudioVisuals(void*, int, bool, unsigned char);

void UISaveLoadStaticData_Revert(void* apLoadGameBuffer);

void ActorMagicCaster_FinishLoadGame(ActorMagicCaster* apThis)
{
    MagicCaster_FinishLoadGame(apThis);
    if (apThis->m28 == 0)
    {
        MagicCaster_PrepareCastingSounds(apThis, ((void**)apThis->pCasterActor)[(__int64)apThis->mf4 + 125]);
    }
    apThis->uiFlags &= -9;
    Actor_HandleCastingAudioVisuals(apThis->pCasterActor, apThis->mf4, ((int)((unsigned int)apThis->pCasterActor->m134 >> 1) & 7) >= 3, 1);
}
}   // namespace f4m_140c54350

// @f4 0x140c543b0
// ActorMagicCaster::SaveReticuleController   actormagiccaster.cpp:302
namespace f4m_140c543c0 {
// src: reasoned name

extern unsigned char DAT_143786528[];
void* ReticuleController_SaveGame(void*, void*);

void* ActorMagicCaster_SaveReticuleController(char* rcx)
{
    return ReticuleController_SaveGame(DAT_143786528, rcx);
}
}   // namespace f4m_140c543c0

// @f4 0x140c543d0
// ActorMagicCaster::LoadReticuleController   actormagiccaster.cpp:306
namespace f4m_140c543e0 {
// src: reasoned name

extern unsigned char DAT_143786528[];
void* ReticuleController_LoadGame(void*, void*);

void* ActorMagicCaster_LoadReticuleController(char* rcx)
{
    return ReticuleController_LoadGame(DAT_143786528, rcx);
}
}   // namespace f4m_140c543e0

// @f4 0x140c543f0
// ActorMagicCaster::ReAddLight   actormagiccaster.cpp:1304
namespace f4m_140c54400 {
void ShadowSceneNode_AddLight(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorMagicCaster_ReAddLight(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xC8));
    if (value1 != 0) {
        ShadowSceneNode_AddLight(arg1, value1);
    }
}
}   // namespace f4m_140c54400

// @f4 0x140c54410
// ActorMagicCaster::PrepareSound   actormagiccaster.cpp:1651
namespace f4m_140c54420 {
struct Slots_140c54420
{
    char pad[0x3e8];
    void* slot[4];
};

struct ActorMagicCaster
{
    char pad0[0xb8];
    Slots_140c54420* slots;
    char pad1[0xf4 - 0xc0];
    int index;

    void* ActorMagicCaster_PrepareSound(void* a, void* b);
};

void* MagicCaster_PrepareSound(ActorMagicCaster* self, void* a, void* b);

void* ActorMagicCaster::ActorMagicCaster_PrepareSound(void* a, void* b)
{
    if (!b)
    {
        Slots_140c54420* s = slots;
        if (s && (unsigned)index <= 3)
            b = s->slot[index];
    }
    return MagicCaster_PrepareSound(this, a, b);
}
}   // namespace f4m_140c54420

// @f4 0x140c54440
// ActorMagicCaster::InterruptCastingAnimation   actormagiccaster.cpp:513
namespace f4m_140c54450 {
struct ModeTarget;

// Mode table entry; only the action id is used here.
struct ModeEntry
{
    uint32_t actionId;
    uint8_t entryData[0xc];
};

extern ModeEntry DAT_143786494[];

// Object with a current mode index; slot 13 returns the object the mode's action applies to.
class ModeOwner
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual ModeTarget* GetTarget();

    uint8_t data08[0xec];
    int mode;  // 0xf4
};

void SourceActionMap_DoAction(ModeTarget* target, uint32_t actionId);

// Applies the current mode's action to the target, except for modes 3 and 4 and the 0x18a action.
void ActorMagicCaster_InterruptCastingAnimation(ModeOwner* owner)
{
    int mode = owner->mode;
    ModeTarget* target = owner->GetTarget();
    if (mode != 3 && mode != 4)
    {
        uint32_t actionId = DAT_143786494[mode].actionId;
        if (actionId != 0x18a)
            SourceActionMap_DoAction(target, actionId);
    }
}
}   // namespace f4m_140c54450

// @f4 0x140c54490
// ActorMagicCaster::StartCastingAnimations   actormagiccaster.cpp:381
namespace f4m_140c544a0 {
// addr: 0x140c544a0
// src: RTTI, PC_PDB_2019 0x140c544a0
struct Actor_140c544a0;

struct CastingSourceEntry_140c544a0
{
    int iEvent;
    int iPad[3];
};

extern CastingSourceEntry_140c544a0 gSourceActionMap_f[];

bool SourceActionMap_DoAction(Actor_140c544a0* pActor, int iEvent);

struct MagicCaster_140c544a0
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual Actor_140c544a0* GetCasterAsActor();


    char pad08[0x20];
    void* pCurrentSpell;
};

void MagicCaster_FinishCast(MagicCaster_140c544a0* pCaster);

struct ActorMagicCaster_140c544a0 : MagicCaster_140c544a0
{
    char pad30[0xc4];
    int eCastingSource;
    bool ActorMagicCaster_StartCastingAnimations();
};

inline bool PlayCastingEvent(Actor_140c544a0* pActor, int eSource)
{
    bool bResult = false;
    if (eSource != 3 && eSource != 4)
    {
        int iEvent = gSourceActionMap_f[eSource].iEvent;
        if (iEvent != 0x18a)
        {
            bResult = SourceActionMap_DoAction(pActor, iEvent);
        }
    }
    return bResult;
}

bool ActorMagicCaster_140c544a0::ActorMagicCaster_StartCastingAnimations()
{
    bool bResult = false;
    if (pCurrentSpell != 0)
    {
        int eSource = eCastingSource;
        bResult = PlayCastingEvent(GetCasterAsActor(), eSource);
    }
    else
    {
        MagicCaster_FinishCast(this);
    }
    return bResult;
}
}   // namespace f4m_140c544a0

// @f4 0x140c54500
// ActorMagicCaster::AttachLight   actormagiccaster.cpp:1282
namespace f4m_140c54510 {
// addr: 0x140c54510
// src: public symbol name, PC_PDB_2019 0x140c54510

struct Actor_140c54510;
struct MagicItem_140c54510;
struct NiNode_140c54510;
struct NiLight_140c54510;
struct BSLight_140c54510;
struct TESObjectLIGH_140c54510;
struct ShadowSceneNode_140c54510;

// A light as tracked by the shadow scene node. // src: PDB 1.10.155
struct BSLight_140c54510
{
    virtual ~BSLight_140c54510() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // 0x08
};

// Smart pointer to a reference-counted object. // src: PDB 1.10.155
template <typename T>
struct NiPointer_140c54510
{
    T* m_pObject; // 0x00
};

// An effect setting's data block, as far as the light pointer goes. // src: PDB 1.10.155
struct EffectSetting_140c54510
{
    char pad0[0x98];
    TESObjectLIGH_140c54510* pLight; // 0x98

    TESObjectLIGH_140c54510* GetLight() const { return pLight; }
};

// The subset of the Actor fields used here. // src: PDB 1.10.155
struct Actor_140c54510
{
    char pad0[0x3e8];
    MagicItem_140c54510* pSelectedSpell[2]; // 0x3e8
};

// Subset of the ActorMagicCaster vtable used here. // src: PDB 1.10.155
struct ActorMagicCasterVtbl_140c54510
{
    void* pad0[0x68 / 8];
    Actor_140c54510* (__fastcall *GetCasterAsActor)(void* self); // 0x68
    void* pad1[1];                                     // 0x70
    NiNode_140c54510* (__fastcall *GetMagicNode)(void* self);    // 0x78
};

enum PROCESS_TYPE // src: PDB 1.10.155
{
    PROCESS_TYPE_HIGH = 0
};

// Fields of ActorMagicCaster this function reads. // src: PDB 1.10.155
struct ActorMagicCaster_140c54510
{
    ActorMagicCasterVtbl_140c54510* vtable;  // 0x00
    char pad0[0xc8 - 0x08];
    NiPointer_140c54510<BSLight_140c54510> spLight;    // 0xc8
    char pad1[0xf4 - 0xd0];
    int eCastingSource;            // 0xf4

protected:
    void ActorMagicCaster_AttachLight(); // src: PC_PDB_2019 0x140c54510
};

// MagicItem::GetAVEffect // src: PC_PDB_2019 0x140078040
EffectSetting_140c54510* MagicItem_GetAVEffect(MagicItem_140c54510* item);
// TESObjectLIGH::GenDynamic // src: PC_PDB_2019 0x140320a60
NiLight_140c54510* TESObjectLIGH_GenDynamic(TESObjectLIGH_140c54510* light, Actor_140c54510* caster, NiNode_140c54510* attachNode,
                       bool a4, bool a5, bool a6, void* artObject, float a8, bool a9);
// Actor::GetCurrentProcessType // src: PC_PDB_2019 0x140d73dd0
int Actor_GetCurrentProcessType(Actor_140c54510* actor);
// ShadowSceneNode::GetQueuedLight // src: PC_PDB_2019 0x142811790
BSLight_140c54510* ShadowSceneNode_GetQueuedLight(ShadowSceneNode_140c54510* scene, NiLight_140c54510* light);

extern ShadowSceneNode_140c54510* BSShaderManager_St;

// src: PC_PDB_2019 0x140c54510
void ActorMagicCaster_140c54510::ActorMagicCaster_AttachLight()
{
    Actor_140c54510* caster = this->vtable->GetCasterAsActor(this);
    if (Actor_GetCurrentProcessType(caster) == PROCESS_TYPE_HIGH)
    {
        int castingSource = this->eCastingSource;
        MagicItem_140c54510* spell = this->vtable->GetCasterAsActor(this)->pSelectedSpell[castingSource];
        TESObjectLIGH_140c54510* light = spell != nullptr ? MagicItem_GetAVEffect(spell)->GetLight() : nullptr;
        if (light != nullptr)
        {
            NiNode_140c54510* magicNode = this->vtable->GetMagicNode(this);
            Actor_140c54510* casterActor = this->vtable->GetCasterAsActor(this);
            NiLight_140c54510* created = TESObjectLIGH_GenDynamic(light, casterActor, magicNode, true, true, true, nullptr, 0.0f, false);
            BSLight_140c54510* queuedLight = ShadowSceneNode_GetQueuedLight(BSShaderManager_St, created);
            BSLight_140c54510* previous = this->spLight.m_pObject;
            if (previous != queuedLight)
            {
                if (queuedLight != nullptr)
                    _InterlockedIncrement(&queuedLight->m_uiRefCount);
                this->spLight.m_pObject = queuedLight;
                if (previous != nullptr)
                {
                    uint32_t newRefCount = (uint32_t)_InterlockedDecrement(&previous->m_uiRefCount);
                    if (newRefCount == 0)
                        previous->DeleteThis();
                }
            }
        }
    }
}
}   // namespace f4m_140c54510

// @f4 0x140c54610
// ActorMagicCaster::DetachLight   actormagiccaster.cpp:1313
namespace f4m_140c54620 {
struct Object_140c54620;
struct Object2_140c54620;
struct Object3_140c54620;
struct Object4_140c54620;
struct Object5_140c54620;

struct Object_140c54620
{
    uint8_t pad0[0xc8];
    unsigned char mc8; // +0xc8
};

struct Object2_140c54620
{
    Object3_140c54620* m0; // +0x0
};

struct Object3_140c54620
{
    virtual void unk0();
    virtual void unk8();
    int m8; // +0x8
    uint8_t padc[0xac];
    Object4_140c54620* mb8; // +0xb8
};

struct Object4_140c54620
{
    uint8_t pad0[0x28];
    Object5_140c54620* m28; // +0x28
};

struct Object5_140c54620
{
    virtual void unk0();
    virtual void unk8();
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
    virtual void* unk1e8(void*);
};


extern void* BSShaderManager_St;
void* ShadowSceneNode_RemoveLight(void*, Object2_140c54620*);

void ActorMagicCaster_DetachLight(Object_140c54620* apArg1)
{
    Object2_140c54620* sub = (Object2_140c54620*)&apArg1->mc8;
    if (sub->m0 != 0)
    {
        ShadowSceneNode_RemoveLight(BSShaderManager_St, sub);
        if (sub->m0->mb8 != 0 && sub->m0->mb8->m28 != 0)
        {
            sub->m0->mb8->m28->unk1e8(sub->m0->mb8);
        }
        if (sub->m0 != 0)
        {
            Object3_140c54620* value4 = sub->m0;
            sub->m0 = 0;
            if (_InterlockedDecrement((long*)&value4->m8) == 0)
            {
                value4->unk8();
                return;
            }
        }
    }
}
}   // namespace f4m_140c54620

// @f4 0x140c54680
// ActorMagicCaster::AdjustActiveEffect   actormagiccaster.cpp:1500
namespace f4m_140c54690 {
struct ActorValueOwner
{
};

struct Actor
{
    char pad0[0x58];
    ActorValueOwner actorValueOwner;
};

struct ActorMagicCaster;
struct MagicItem;

struct MagicItemVTable
{
    char pad0[0x358];
    int (__fastcall* GetDelivery)(MagicItem* pItem);
};

struct MagicItem
{
    MagicItemVTable* vtable;
};

struct ActorMagicCasterVTable
{
    char pad0[0xb8];
    bool (__fastcall* GetIsDualCasting)(ActorMagicCaster* pCaster);
};

struct ActorMagicCaster
{
    ActorMagicCasterVTable* vtable;
    char pad8[0x20];
    MagicItem* pCurrentSpell;
    char pad30[0x88];
    Actor* pCasterActor;
};

struct ActiveEffect
{
    char pad0[0x48];
    MagicItem* pSpell;
};

extern "C" void MagicCaster_AdjustActiveEffect(ActorMagicCaster* pCaster, ActiveEffect* pEffect, float afStrength, bool abHostileOnly);
extern "C" float MagicItem_GetCost(MagicItem* pSpell, Actor* pCasterActor);
extern "C" float MagicFormulas_CalcDualCastingEffectivenessMult(ActorValueOwner* pOwner, float cost);

// ActorMagicCaster_AdjustActiveEffect: ActorMagicCaster::AdjustActiveEffect  // src: PDB 1.10.155
void ActorMagicCaster_AdjustActiveEffect(ActorMagicCaster* pCaster, ActiveEffect* pEffect, float afStrength, bool abHostileOnly)
{
    MagicCaster_AdjustActiveEffect(pCaster, pEffect, afStrength, abHostileOnly);

    MagicItem* pCurrentSpell = pCaster->pCurrentSpell;
    if (pCurrentSpell != nullptr && pCurrentSpell->vtable->GetDelivery(pCurrentSpell) != 2 &&
        pCaster->vtable->GetIsDualCasting(pCaster))
    {
        Actor* pCasterActor = pCaster->pCasterActor;
        ActorValueOwner* pOwner;
        if (pCasterActor != nullptr)
            pOwner = &pCasterActor->actorValueOwner;
        else
            pOwner = nullptr;

        float cost = MagicItem_GetCost(pEffect->pSpell, pCasterActor);
        float mult = MagicFormulas_CalcDualCastingEffectivenessMult(pOwner, cost);
        MagicCaster_AdjustActiveEffect(pCaster, pEffect, mult, false);
    }
}
}   // namespace f4m_140c54690

// @f4 0x140c54710
// ActorMagicCaster::GetCasterStatsObject   actormagiccaster.cpp:1643
namespace f4m_140c54720 {
struct Object {
    uint8_t pad0[0xb8];
    void* field;
};

void* ActorMagicCaster_GetCasterStatsObject(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140c54720

// @f4 0x140c54720
// ActorMagicCaster::GetThirdPersonMagicNode   actormagiccaster.cpp:548
namespace f4m_140c54730 {
// ActorMagicCaster_GetThirdPersonMagicNode -- ActorMagicCaster::GetThirdPersonMagicNode (PDB 1.10.155)

class BSFixedString;
class NiAVObject;
class PlayerCharacter;
class ActorMagicCaster;

extern PlayerCharacter* TESObjectREFR_pPlayerRefr;

const BSFixedString& GetMagicCastingNodeName(unsigned int);

struct BSUtilities
{
    static NiAVObject* GetObjectByName(NiAVObject* parent, const BSFixedString& name, bool first, bool second);
};

class ActorMagicCaster
{
public:
    NiAVObject* ActorMagicCaster_GetThirdPersonMagicNode();
};

NiAVObject* ActorMagicCaster::ActorMagicCaster_GetThirdPersonMagicNode()
{
    if (*(PlayerCharacter**)((char*)this + 0xb8) != TESObjectREFR_pPlayerRefr)
    {
        return ((NiAVObject* (*)(ActorMagicCaster*))(*(void***)this)[0x78 / 8])(this);
    }

    const BSFixedString& name = GetMagicCastingNodeName(*(unsigned int*)((char*)this + 0xf4));
    PlayerCharacter* owner = *(PlayerCharacter**)((char*)this + 0xb8);
    NiAVObject* parent = ((NiAVObject* (*)(PlayerCharacter*, int))(*(void***)owner)[0x458 / 8])(owner, 0);
    NiAVObject* node = BSUtilities::GetObjectByName(parent, name, true, true);
    if (node)
    {
        return ((NiAVObject* (*)(NiAVObject*))(*(void***)node)[0x20 / 8])(node);
    }
    return 0;
}
}   // namespace f4m_140c54730

// @f4 0x140c547b0
// ActorMagicCaster::PostChangeAnimationManager   actormagiccaster.cpp:1433
namespace f4m_140c547c0 {
// A reference-counted object: the deleting call is vtable slot 0, the count 0x08.  src: reasoned name
class RefObject
{
public:
    virtual void DeleteThis(uint32_t uiFlags);  // 0x00

    uint32_t m_uiRefCount;  // 0x08
};

// The argument block the method fills.  src: reasoned name
struct TargetBlock
{
    void* m_pObject;  // 0x00
};

extern "C" void BSAnimationGraphManager_AddDependentManager(RefObject* pObject, TargetBlock* pBlock, bool bFlag);
extern "C" void BSAnimationGraphManager_RemoveDependentManager(RefObject* pObject, TargetBlock* pBlock);

// The source the result is fetched from.  src: reasoned name
class ResultSource
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual bool GetResult(RefObject** ppResult, TargetBlock* pBlock);  // 0x20
};

// The object holding the result source.  src: reasoned name
struct SourceHolder
{
    uint8_t m_uiUnk000[0x48];
    ResultSource m_kSource;  // 0x48
};

// The object this method belongs to.  src: reasoned name
struct MethodOwner
{
    uint8_t m_uiUnk000[0x70];
    SourceHolder* m_pHolder;  // 0x70
};

// Drops the reference the lookup handed back.  src: reasoned name
inline void ReleaseResult(RefObject* pResult)
{
    if (pResult != NULL)
    {
        if (_InterlockedDecrement((long*)&pResult->m_uiRefCount) == 0)
            pResult->DeleteThis(1);
    }
}

// Looks the result up through the holder and passes it to both blocks.  src: reasoned name
void ApplyResultToBlocks(MethodOwner* pThis, TargetBlock* pA, TargetBlock* pB)
{
    RefObject* pResult = NULL;
    SourceHolder* pHolder = pThis->m_pHolder;
    if (pHolder != NULL && pHolder->m_kSource.GetResult(&pResult, pB))
    {
        if (pA->m_pObject != NULL)
            BSAnimationGraphManager_AddDependentManager(pResult, pA, true);
        if (pB->m_pObject != NULL)
            BSAnimationGraphManager_RemoveDependentManager(pResult, pB);
    }

    ReleaseResult(pResult);
}
}   // namespace f4m_140c547c0

// @f4 0x140c54840
// ActorMagicCaster::InitializeAnimationGraphVariables   actormagiccaster.cpp:1448
namespace f4m_140c54850 {
uint64_t BShkbAnimationGraph_SetVariableImpl(uint64_t, uint64_t, bool);

extern unsigned char FixedStrings_strRightGraphName[];
extern unsigned char FixedStrings_strLeftGraphName[];

uint8_t ActorMagicCaster_InitializeAnimationGraphVariables(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
    if (value1 > 1) {
        return 1;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    BShkbAnimationGraph_SetVariableImpl(value2, reinterpret_cast<uintptr_t>(FixedStrings_strRightGraphName), value1 == 1);
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg1 + 0xac);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    BShkbAnimationGraph_SetVariableImpl(value5, reinterpret_cast<uintptr_t>(FixedStrings_strLeftGraphName), value4 == 0);
    return 1;
}
}   // namespace f4m_140c54850

// @f4 0x140c548a0
// ActorMagicCaster::CreateAnimationChannels   actormagiccaster.cpp:1462
namespace f4m_140c548b0 {
extern const unsigned char DAT_142d2d850[];
extern const unsigned char DAT_142d2d870[];
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned char FixedStrings_strWardStrengthC[];

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void* MemoryManager_Allocate(void* cbuffer, unsigned __int64 size, unsigned int alignment, bool inPlace);
void BSFixedString_ctor_3(void* self, const void* source);
void BSTArray_Add(void* array, void* channel);

struct FixedString { const char* data; };

struct AnimationGraphDataChannel
{
    const void* vftable;      // 0x00
    unsigned uiRefCount;      // 0x08
    unsigned pad0c;           // 0x0c
    FixedString ChannelName;  // 0x10
    union
    {
        float fValue;
        unsigned iValue;
    } value;                  // 0x18
    int pad1c;                // 0x1c
    void* rotObject;          // 0x20
};                            // 0x28

struct ActorMagicCaster
{
    char pad[0x68];
    struct
    {
        const void* vftable;
        void* m_pObject;
    } spRoot;

    bool CreateAnimationChannels(void* arChannelA);
};

extern __declspec(thread) unsigned etMemContextS;

// Saves the thread-local memory context on construction.
struct Marker
{
    unsigned saved;
    Marker() : saved(etMemContextS) { etMemContextS = 0x5c; }
};

bool ActorMagicCaster::CreateAnimationChannels(void* arChannelA)  // src: PC_PDB_2019 0x140c548b0
{
    void* destination = arChannelA;
    Marker marker;

    if (spRoot.m_pObject != nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        AnimationGraphDataChannel* channel =
            (AnimationGraphDataChannel*)MemoryManager_Allocate(DAT_1438cc980, 0x28, 0, false);
        if (channel != nullptr)
        {
            void* root = spRoot.m_pObject;
            channel->uiRefCount = 0;
            channel->vftable = DAT_142d2d850;
            BSFixedString_ctor_3(&channel->ChannelName, FixedStrings_strWardStrengthC);
            channel->value.fValue = 0.0f;
            channel->vftable = DAT_142d2d870;
            channel->rotObject = root;
            channel->value.iValue = 0;
        }
        else
        {
            channel = nullptr;
        }
        BSTArray_Add(destination, channel);
    }
    etMemContextS = marker.saved;
    return true;
}
}   // namespace f4m_140c548b0

// @f4 0x140c549a0
// ActorMagicCaster::SetupAnimEventSinks   actormagiccaster.cpp:1602
namespace f4m_140c549b0 {
struct Object;
struct ActorMagicCaster;
struct Object3;

struct Object
{
    Object3* m0; // +0x0
};

struct ActorMagicCaster
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x68];
    unsigned char m68; // +0x68
};

void BSTEventSource_RegisterSink(void*, void*, void*);

bool ActorMagicCaster_SetupAnimEventSinks(ActorMagicCaster* apThis, Object* aspNewGraph)
{
    if (aspNewGraph->m0 != 0)
    {
        if (((uint8_t*)apThis - 0x48) != 0)
        {
            BSTEventSource_RegisterSink(&aspNewGraph->m0->m68, &apThis->m18, aspNewGraph->m0);
            return true;
        }
        BSTEventSource_RegisterSink(&aspNewGraph->m0->m68, 0, aspNewGraph->m0);
        return true;
    }
    return false;
}
}   // namespace f4m_140c549b0

// @f4 0x140c549f0
// ActorMagicCaster::ModifyInitialAnimationStateImpl   actormagiccaster.cpp:1684
namespace f4m_140c54a00 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* manager, int* state);

class Base_FUN_140d069a0
{
public:
    Base_FUN_140d069a0() throw();
    virtual void b0();
    char data[0x20];
};

class Member_FUN_140d06340
{
public:
    Member_FUN_140d06340() throw();
    char data[0x28];
};

class BGSLoadFormBuffer : public Base_FUN_140d069a0, public Member_FUN_140d06340
{
public:
    BGSLoadFormBuffer() throw() {}
    virtual void b0();
};

class AnimationStreamLoadGame
{
public:
    AnimationStreamLoadGame(BGSLoadFormBuffer* b) throw() : buffer(b) {}
    virtual void s0();
    BGSLoadFormBuffer* buffer;
};

void BGSLoadGameBuffer_dtor(BGSLoadFormBuffer* self) throw();
class Loader_140c54a00;
void BGSLoadGameSubBuffer_CreateLoadFormData(Loader_140c54a00* target, BGSLoadFormBuffer* buffer, int flag);
void AnimationStreamLoadGame_dtor(AnimationStreamLoadGame* stream) throw();
class ActorMagicCaster;
void IAnimationGraphManagerHolder_LoadAnimationGraphManager(ActorMagicCaster* self, AnimationStreamLoadGame* stream);

class Loader_140c54a00
{
public:
    void Free()
    {
        void* memory = data;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
        data = 0;
    }
    void* data;
};

class ActorMagicCaster
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void ActorMagicCaster_ModifyInitialAnimationStateImpl();

    char pad08[0x90 - 0x08];
    Loader_140c54a00 loader;    // 0x90
};

void ActorMagicCaster::ActorMagicCaster_ModifyInitialAnimationStateImpl()
{
    Loader_140c54a00* l = &loader;
    if (l->data)
    {
        BGSLoadFormBuffer buffer;
        BGSLoadGameSubBuffer_CreateLoadFormData(l, &buffer, 0);
        AnimationStreamLoadGame stream(&buffer);
        IAnimationGraphManagerHolder_LoadAnimationGraphManager(this, &stream);
        l->Free();
        AnimationStreamLoadGame_dtor(&stream);
        BGSLoadGameBuffer_dtor(&buffer);
    }
}
}   // namespace f4m_140c54a00

// @f4 0x140c54ad0
// ActorMagicCaster::ProcessEvent   actormagiccaster.cpp:1618
namespace f4m_140c54ae0 {
typedef uint64_t vfunc_t(...);

class BSAudioManager;
class BSSoundHandle;
class ImageSpaceModifierInstanceForm;
class NiAVObject;
class NiPoint3;
namespace BSISoundDescriptor {
struct ExtraResolutionData;
}
namespace BGSAnimSoundStateManager { BSFixedString const & QStopTag(); }
uint32_t ActorMagicCaster_ProcessEvent(uint8_t *self,uint8_t *a1, uint8_t *a2);
class BSAudioManager {
public:
    void GetSoundHandleByName(BSSoundHandle &, char const *, float, unsigned int, BSISoundDescriptor::ExtraResolutionData *);
    float GetListenerDistance(NiPoint3 const &) const;
};
class BSSoundHandle {
public:
    bool Play();
    void SetObjectToFollow(NiAVObject *);
};
class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm * Trigger(BSFixedString const &);
    static void Stop(BSFixedString const &);
};

extern int64_t FixedStrings_strImod;
extern int64_t FixedStrings_strRimod;
extern int64_t TESObjectREFR_pPlayerRefr;

uint64_t BSAudioManager_QInstance();

struct SoundHandle_140c54ae0 {
    uint32_t id;
    bool flag0;
    bool flag1;
    SoundHandle_140c54ae0() : id(0xffffffff), flag0(false), flag1(false) {}
};

uint32_t ActorMagicCaster_ProcessEvent(uint8_t *self,uint8_t *a1, uint8_t *a2)
{
    uint32_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint8_t *v4;
    char *v5;
    float v6;

    v2 = ((uint8_t *)&(BGSAnimSoundStateManager::QStopTag()));
    if ((*(int64_t *)v2 == *(int64_t *)(a1 + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QLength(), v1 != 0)) {
        v3 = (uint8_t *)(*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x58) + 0x460)))(*(int64_t **)(self + 0x58));
        if (!((v3 == (uint8_t *)0x0) || (*(int64_t *)(self + 0x58) == TESObjectREFR_pPlayerRefr))) {
            v4 = (uint8_t *)BSAudioManager_QInstance();
            v6 = ((BSAudioManager *)(v4))->GetListenerDistance(*(NiPoint3 const *)((uint8_t *)(v3 + 0xa0)));
        }
        else {
            v6 = 0.0f;
        }
        SoundHandle_140c54ae0 home_10;
        v5 = ((char *)(((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QString()));
        v4 = (uint8_t *)BSAudioManager_QInstance();
        ((BSAudioManager *)(v4))->GetSoundHandleByName(*(BSSoundHandle *)((uint8_t *)&home_10), (char const *)(v5), v6, 0x10, (BSISoundDescriptor::ExtraResolutionData *)((uint8_t *)0x0));
        ((BSSoundHandle *)((uint8_t *)&home_10))->SetObjectToFollow((NiAVObject *)(v3));
        ((BSSoundHandle *)((uint8_t *)&home_10))->Play();
        return 0;
    }
    if ((FixedStrings_strImod == *(int64_t *)(a1 + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QLength(), v1 != 0)) {
        ImageSpaceModifierInstanceForm::Trigger(*(BSFixedString const *)((uint8_t *)(a1 + 0x10)));
        return 0;
    }
    if ((FixedStrings_strRimod == *(int64_t *)(a1 + 8)) && (v1 = ((BSFixedString *)((uint8_t *)(a1 + 0x10)))->QLength(), v1 != 0)) {
        ImageSpaceModifierInstanceForm::Stop(*(BSFixedString const *)((uint8_t *)(a1 + 0x10)));
    }
    return 0;
}
}   // namespace f4m_140c54ae0

// @f4 0x140c54c20
// ActorMagicCaster::GetCastingString   actormagiccaster.cpp:1474
namespace f4m_140c54c30 {
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& other) throw();
    const char* data;
};

extern BSFixedString FixedStrings_strMagicLeft;
extern BSFixedString FixedStrings_strMagicRight;
extern BSFixedString FixedStrings_strMagicOther;

class ActorMagicCaster
{
public:
    char pad00[0xf4];
    int castingSource;          // 0xf4

    // src: PC_PDB_2019 0x140c54c30
    bool GetCastingString(BSFixedString& arCastingString);
};

bool ActorMagicCaster::GetCastingString(BSFixedString& arCastingString)
{
    switch (castingSource)
    {
    case 0:
        arCastingString = FixedStrings_strMagicLeft;
        return true;
    case 1:
        arCastingString = FixedStrings_strMagicRight;
        return true;
    case 2:
        arCastingString = FixedStrings_strMagicOther;
        return true;
    }
    return false;
}
}   // namespace f4m_140c54c30

// @f4 0x140c54c90
// ActorMagicCaster::CheckAttachCastingArt   actormagiccaster.cpp:628
namespace f4m_140c54ca0 {
class TESRace;
class bhkWorld;
class TESObjectCELL;
class MagicItem;
class Actor;
class NiNode;
class TESObjectREFR;
class MagicTarget;
class BGSArtObject;
class IOManager;
namespace MagicSystem {
enum CannotCastReason;
}
class NiObjectNET : public NiRefObject {};
class NiAVObject : public NiObjectNET {};
class NiNode : public NiAVObject {};
class MagicCaster {
public:
  virtual ~MagicCaster();
  virtual void Update(float afDelta);
  virtual void CastSpellImmediate(MagicItem *apSpell, bool abLoadCast,
                                  TESObjectREFR *apDesiredTarget,
                                  float afEffectivenessMult,
                                  bool abAdjustOnlyHostileEffectiveness,
                                  float afMagnitudeOverride, Actor *__formal);
  virtual MagicTarget *FindTouchTarget();
  virtual void RequestCastImpl();
  virtual bool StartChargeImpl();
  virtual void StartReadyImpl();
  virtual void StartCastImpl();
  virtual void FinishCastImpl();
  virtual void InterruptCastImpl(bool __formal);
  virtual void SpellCast(bool, unsigned int, MagicItem *);
  virtual bool CheckCast(MagicItem *, bool, float *,
                         MagicSystem::CannotCastReason *, bool);
  virtual TESObjectREFR *GetCasterStatsObject() const;
  virtual Actor *GetCasterAsActor() const;
  virtual TESObjectREFR *GetCasterObjectReference(Actor **appCasterActor) const;
  virtual NiNode *GetMagicNode();
  char castingState[0x48 - 8];
};
class CFilter {
public:
  unsigned short filterBits, group;
  CFilter(const CFilter &other);
};
class Actor {
public:
  char form[0xb8];
  TESObjectCELL *pParentCell;
  char actorState[0x3e8 - 0xc0];
  MagicItem *pSelectedSpell[4];
  char spellData[16];
  TESRace *pRace;
  CFilter GetCollisionFilter() const;
};
class IOTask {
public:
  virtual ~IOTask();
  char taskState[0x30 - 8];
  long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
};
class BGSArtObjectCloneTask : public IOTask {
public:
  char resources[0xc0 - 0x38];
  NiNode *spClone;
};
class IAnimationGraphManagerHolder {};
class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder {
  char graphState[0x18];
};
struct RefAttachTechniqueInput {
  char attachData[0x18];
  int castingSource;
  void *pObject;
  TESRace *pRace;
  bhkWorld *pHavokWorld;
  unsigned uiCollisionGroup;
  BSFixedString TechniqueSuffix;
};
struct CastingFlags {
  unsigned bits;
  bool Test(unsigned n) const { return ((bits >> n) & 1) != 0; }
  void Clear(unsigned n) { bits &= ~(1u << n); }
};
template <class T> struct NiPointer {
  T *ptr;
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  __forceinline NiPointer &operator=(T *next) {
    if (ptr != next) {
      T *previous = ptr;
      ptr = next;
      if (next)
        next->IncRefCount();
      if (previous && !_InterlockedDecrement(&previous->refCount))
        delete previous;
    }
    return *this;
  }
};
class ActorMagicCaster : public MagicCaster {
public:
  SimpleAnimationGraphManagerHolder graph;
  void *eventSink;
  RefAttachTechniqueInput CastingArtData;
  NiPointer<BGSArtObjectCloneTask> spCloneTask;
  Actor *pCasterActor;
  char handlers[0xe0 - 0xc0];
  BGSArtObject *pWaitingForCastingArt;
  char chargeState[12];
  int eCastingSource;
  CastingFlags uiFlags;
  void CheckAttachCastingArt();
};
extern IOManager *pIOManager_f;
extern BSFixedString FixedStrings_strMagicLeft, FixedStrings_strMagicRight, FixedStrings_strMagicOther;
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
extern bool MagicItem_IsLoaded(MagicItem *self) throw();
extern void SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(SimpleAnimationGraphManagerHolder *self) throw();
extern bool IOManager_TryCancelTask(IOManager *self, class IOTask *apTask,
                          void *apTaskOwner) throw();
extern void BGSArtObjectCloneTask_Create(void *arspCloneTask,
                          class BGSArtObject *apArtObject) throw();
extern bool BGSArtObjectCloneTask_PollAvailableState(BGSArtObjectCloneTask const *self) throw();
extern bool
SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask(SimpleAnimationGraphManagerHolder const *self) throw();
extern class BSFixedString &
BSFixedString_op_assign(BSFixedString *self, class BSFixedString const &aRhs) throw();
extern void NiObjectNET_SetName(NiObjectNET *self,
                          class BSFixedString &&amName) throw();
extern bool SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager(SimpleAnimationGraphManagerHolder *self,
                          class NiAVObject &ar3DForInfo,
                          int aePriority) throw();
extern bool
SimpleAnimationGraphManagerHolder_IsAnimationLoadingComplete(SimpleAnimationGraphManagerHolder const *self) throw();
extern bool IAnimationGraphManagerHolder_SetAnimationGraphTargets(IAnimationGraphManagerHolder *self,
                          class NiAVObject &arNodeToAnimate,
                          bool abMapBonesC) throw();
extern void BSAttachTechniques_AttachTechniqueInput_SetAttaching(void *self, class NiAVObject *apAttaching) throw();
extern void BSAttachTechniques_AttachTechniqueInput_SetRoot(void *self, class NiNode *apRoot) throw();
extern class bhkWorld *TESObjectCELL_GetbhkWorld(TESObjectCELL const *self) throw();
extern void ActorMagicCaster_AttachCastingArt(ActorMagicCaster *self) throw();
extern void ActorMagicCaster_InterruptCastingAnimation(ActorMagicCaster *self) throw();

// src: PC_PDB_2019 0x140c54ca0
void ActorMagicCaster::CheckAttachCastingArt() {
  if (uiFlags.Test(3) || !pWaitingForCastingArt)
    return;
  MagicItem *spell = pCasterActor->pSelectedSpell[eCastingSource];
  if (spell) {
    if (!MagicItem_IsLoaded(spell))
      return;
    NiNode *root = GetMagicNode();
    if (!root)
      return;
    if (uiFlags.Test(2)) {
      SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(&graph);
      if (spCloneTask) {
        IOManager_TryCancelTask(pIOManager_f, spCloneTask, 0);
        spCloneTask = 0;
      }
      BGSArtObjectCloneTask_Create(&spCloneTask, pWaitingForCastingArt);
      uiFlags.Clear(2);
    }
    CastingArtData.castingSource = eCastingSource;
    CastingArtData.pRace = pCasterActor->pRace;
    if (!spCloneTask || !BGSArtObjectCloneTask_PollAvailableState(spCloneTask))
      return;
    if (!SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask(&graph)) {
      NiNode *clone = spCloneTask->spClone;
      if (clone)
        clone->IncRefCount();
      BSFixedString name;
      BSFixedString_ctor(&name);
      switch (eCastingSource) {
      case 0:
        BSFixedString_op_assign(&name, FixedStrings_strMagicLeft);
        break;
      case 1:
        BSFixedString_op_assign(&name, FixedStrings_strMagicRight);
        break;
      case 2:
        BSFixedString_op_assign(&name, FixedStrings_strMagicOther);
        break;
      }
      NiObjectNET_SetName(clone, static_cast<BSFixedString &&>(name));
      bool attach = true;
      if (clone)
        attach = !SimpleAnimationGraphManagerHolder_CreateBackgroundSimpleManager(&graph, *clone, 0);
      BSFixedString_dtor(&name);
      if (clone)
        clone->DecRefCount();
      if (!attach)
        return;
    } else {
      if (!SimpleAnimationGraphManagerHolder_IsAnimationLoadingComplete(&graph))
        return;
      NiNode *clone = spCloneTask->spClone;
      if (clone) {
        clone->IncRefCount();
        IAnimationGraphManagerHolder_SetAnimationGraphTargets(&graph, *clone, true);
        clone->DecRefCount();
      }
    }
    NiNode *clone = spCloneTask->spClone;
    if (clone)
      clone->IncRefCount();
    BSAttachTechniques_AttachTechniqueInput_SetAttaching(&CastingArtData, clone);
    BSAttachTechniques_AttachTechniqueInput_SetRoot(&CastingArtData, root);
    CastingArtData.pHavokWorld = pCasterActor->pParentCell
                                     ? TESObjectCELL_GetbhkWorld(pCasterActor->pParentCell)
                                     : 0;
    CastingArtData.uiCollisionGroup = pCasterActor->GetCollisionFilter().group;
    ActorMagicCaster_AttachCastingArt(this);
    SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(&graph);
    pWaitingForCastingArt = 0;
    spCloneTask = 0;
    if (uiFlags.Test(5)) {
      ActorMagicCaster_InterruptCastingAnimation(this);
      uiFlags.Clear(5);
    }
    uiFlags.Clear(4);
    if (clone)
      clone->DecRefCount();
  } else {

    SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(&graph);
    pWaitingForCastingArt = 0;
    if (spCloneTask)
      IOManager_TryCancelTask(pIOManager_f, spCloneTask, 0);
    spCloneTask = 0;
  }
}
}   // namespace f4m_140c54ca0

// @f4 0x140c55050
// <lambda_fe35fb0f44049a8fd320249eae961863>::operator()   aiprocess.h:1380
namespace f4m_140c55060 {
void BSTArray_Add_2(void* target);

int32_t lambda_fe35fb0f_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_140c55060

// @f4 0x140c55080
// <lambda_019470d1dae774024fc58f516b32fc9c>::operator()   aiprocess.h:1395
namespace f4m_140c55090 {
void BSTArray_Add_3(void* target);

int32_t lambda_019470d1_op_call(void** owner)
{
    BSTArray_Add_3(*owner);
    return true;
}
}   // namespace f4m_140c55090

// @f4 0x140c550a0
// SourceActionMap::DoAction   actormagiccaster.cpp:114
namespace f4m_140c550b0 {
class TESFile;
class TESObjectREFR;

enum DEFAULT_OBJECT : int; // src: PC_PDB_2019

// src: modding community action form hierarchy
class BGSKeyword : public TESForm {};
class BGSAction : public BGSKeyword {};

// src: PC_PDB_2019 0x14006b2a0
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// src: modding community default object manager layout
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    // src: reasoned name for the default object lookup
    TESForm* GetObject(DEFAULT_OBJECT object) const { return objects[static_cast<int>(object)]; }

private:
    TESForm* objects[394];
};

// src: PC_PDB_2019 0x141b41ca0
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString() throw();

private:
    const char* data;
};

// src: PC_PDB_2019 0x14016a990
class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        kRequired = 2 // src: reasoned name for the priority used by casting
    };

    struct Data
    {
        float value; // src: reasoned name for the scalar action argument
    };

    virtual ~ActionInput() throw();

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw();

private:
    ACTIONPRIORITY priority;
    uint32_t sourceHandle;
    uint32_t targetHandle;
    BGSAction* action;
    Data data;
};

// src: RTTI
class ActionOutput
{
public:
    ActionOutput() throw() : result(0) {}

    int GetResult() const { return result; } // src: reasoned name for the action outcome

private:
    BSFixedString eventName;
    BSFixedString targetEventName;
    int result;
};

// src: PC_PDB_2019 0x140013c70
class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw()
        : ActionInput(priority, source, action, target, data), actionState(_mm_setzero_si128())
    {
    }

    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;

private:
    __m128i actionState;
};

// src: PC_PDB_2019 0x140013d50
class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action,
        TESObjectREFR* target, Data data) throw()
        : BGSActionData(priority, source, action, target, data),
          actionFlags(0), actionTime(0)
    {
    }

    virtual ~TESActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();

private:
    unsigned int actionFlags;
    unsigned int actionContext;
    unsigned int actionTime;
};

namespace SourceActionMap
{
    bool DoAction(TESObjectREFR* apCaster, DEFAULT_OBJECT aeAction);
}

// src: PC_PDB_2019 0x140c550b0
bool SourceActionMap::DoAction(TESObjectREFR* apCaster, DEFAULT_OBJECT aeAction)
{
    bool success = false;
    const BGSDefaultObjectManager& manager = BGSDefaultObjectManager::QInstance();
    BGSAction* action = static_cast<BGSAction*>(manager.GetObject(aeAction));
    if (action)
    {
        ActionInput::Data data = {0.0f};
        TESActionData actionData(ActionInput::kRequired, apCaster, action, 0, data);
        success = actionData.DoIt() && actionData.GetResult() == 0;
    }
    return success;
}
}   // namespace f4m_140c550b0

// @f4 0x140c55270
// <lambda_0410d75b037f44427179fdcd34dea996>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c55280 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0410d75b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c55280

// @f4 0x140c552f0
// <lambda_07e7c2e402521d43eb23a2d06c342891>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c55300 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_07e7c2e4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c55300

// @f4 0x140c55370
// <lambda_30171d0c11fcb1ee5cfaf93995ae056c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c55380 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_30171d0c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c55380

// @f4 0x140c55400
// <lambda_98a307a30a6acd1c6061a1616221a3bf>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c55410 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_98a307a3_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c55410

// @f4 0x140c55450
// <lambda_98a307a30a6acd1c6061a1616221a3bf>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c55460 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_98a307a3(ManagedObject* const& object)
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
}   // namespace f4m_140c55460

// @f4 0x140c554d0
// <lambda_df6408861d7b9b1bb8b5dc50c2ae1241>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c554e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_df640886_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c554e0

// @f4 0x140c554f0
// <lambda_df6408861d7b9b1bb8b5dc50c2ae1241>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c55500 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_df640886(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140c55500

// @f4 0x140c55540
// <lambda_631f4358f8ed6531faef90ce912069cd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c55550 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_631f4358_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c55550

// @f4 0x140c55590
// <lambda_631f4358f8ed6531faef90ce912069cd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c555a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_631f4358(ManagedObject* const& object)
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
}   // namespace f4m_140c555a0

// @f4 0x140c55650
// <lambda_d762b8561530f0a903236764eb7732ae>::operator()   aiprocess.h:1441
namespace f4m_140c55660 {
// src: modding community (TESForm_140c55660, formType at 0x1A)
struct TESForm_140c55660
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add_2(void* array, TESForm_140c55660* const& form);

struct FormTypeFilter_140c55660
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_d762b856_op_call(const FormTypeFilter_140c55660* filter, TESForm_140c55660* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add_2(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_140c55660

// @f4 0x140c55690
// <lambda_2c86464aba53018402fb3dd2fa43ca73>::operator()   aiprocess.h:1453
namespace f4m_140c556a0 {
void BSTArray_Add_3(void* apArg1);

int lambda_2c86464a_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_3(apArg1);
    return 1;
}
}   // namespace f4m_140c556a0

// @f4 0x140c556d0
// <lambda_321ee45950a93e2e44c89b1d855212ce>::operator()   aiprocess.h:1441
namespace f4m_140c556e0 {
struct Form_140c556e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140c556e0
{
    void* unk00;
};

void BSTArray_Add_3(void* collector, Form_140c556e0** form);

struct Functor_140c556e0
{
    const uint8_t* formType;
    Collector_140c556e0** collector;

    uint32_t operator()(Form_140c556e0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_3((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_321ee459_op_call(Functor_140c556e0* self, Form_140c556e0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140c556e0

// @f4 0x140c55720
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::Add<BSTAnimationGraphDataChannel<Actor,float,ActorWardHealthChannel> *>   bstarray.inl:629
namespace f4m_140c55730 {
// A reference-counted object the array keeps pointers to.
struct ReferencedObject {
    void* dispatch;
    long referenceCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct ObjectPointer {
    ReferencedObject* object;

    explicit ObjectPointer(ReferencedObject* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->referenceCount);
    }
};

// Allocator that keeps its items in the scrap heap's block.
// src: RTTI (the symbol map names the vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* heap;
    ObjectPointer* entries;
    uint32_t capacity;
};

// A BSTArray of ObjectPointer on the scrap allocator.
struct ObjectPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add(ObjectPointerArray* array, ReferencedObject* object)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity,
                                                  sizeof(ObjectPointer));
    if (index != uint32_t(-1))
        new (array->allocator.entries + index) ObjectPointer(object);
    return index;
}
}   // namespace f4m_140c55730

// @f4 0x140c55800
// Find<enum MagicSystem::CastingSource,ArrayEqualFunctor<enum MagicSystem::CastingSource,enum MagicSystem::CastingSource>,BSTSmallArrayHeapAllocator<4>,enum MagicSystem::CastingSource>   bstarrayalg.h:197
namespace f4m_140c55810 {
struct SearchValue
{
    uint32_t value;
};

struct SearchArray
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    void* data;
    uint32_t count;
};

int Find_f(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        uint32_t* entries;
        if (object->unknown000 & 0x80000000)
            entries = (uint32_t*)&object->data;
        else
            entries = (uint32_t*)object->data;
        if (entries[startIndex] == target->value)
            result = startIndex;
    }
    return result;
}
}   // namespace f4m_140c55810

// @f4 0x140c55860
// Find<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4>,enum MagicSystem::CastingSource>   bstarrayalg.h:220
namespace f4m_140c55870 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_2(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace f4m_140c55870

// @f4 0x140c558c0
// BSTArray<NiPointer<BSTempEffect>,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::ClearControllerEnchantmentEffectsVisitor>   bstarray.h:688
namespace f4m_140c558d0 {
// Gamebryo's RTTI record: the class name and the base class's record.
struct NiRTTI {
    const char* name;       // +0x00
    const NiRTTI* base;     // +0x08
};

// The RTTI record every element is tested against.
extern NiRTTI ReferenceEffect_ms_RTTI;

// One element of the array: an object with a vtable whose third virtual returns its RTTI.
class Entry {
public:
    virtual ~Entry();
    virtual void Unk08();
    virtual const NiRTTI* GetRTTI();    // vtable + 0x10

    void* unk08;      // +0x08
    void* unk10;      // +0x10
    void* unk18;      // +0x18
    void* unk20;      // +0x20
    void* unk28;      // +0x28
    void* unk30;      // +0x30
};

// BSTArray<Entry*>: the heap block followed by the shared element count.
class EntryArray {
public:
    Entry** begin() const { return base.size == 0 ? 0 : (Entry**)allocator.data; }
    Entry** end() const { return base.size == 0 ? 0 : (Entry**)allocator.data + base.size; }

    BSTArrayHeapAllocator allocator;   // +0x00
    BSTArrayBase base;                 // +0x10
};

int BSTArray_ForEach(EntryArray* array, void** ppValue)
{
    Entry** it = array->begin();
    Entry** last = array->end();
    while (it != last) {
        Entry* entry = *it;
        if (!entry) {
            ++it;
            continue;
        }
        const NiRTTI* rtti = entry->GetRTTI();
        if (!rtti) {
            ++it;
            continue;
        }
        do {
            if (rtti == &ReferenceEffect_ms_RTTI) {
                if (entry->unk30 == *ppValue)
                    entry->unk30 = 0;
                break;
            }
            rtti = rtti->base;
        } while (rtti);
        ++it;
    }
    return 1;
}
}   // namespace f4m_140c558d0

// @f4 0x140c559e0
// BGSLoadGameBuffer::LoadFormID<BGSArtObject>   bgsloadgamebuffer.h:123
namespace f4m_140c559f0 {
class BGSArtObject : public TESForm
{
public:
	virtual ~BGSArtObject();
};

bool BGSLoadGameBuffer_LoadFormID(void* a_stream, uint32_t* a_formID);
TESForm* TESForm_GetFormByNumericID(uint32_t a_formID);

bool BGSLoadGameBuffer_LoadFormID_2(void* a_stream, BGSArtObject** a_spell)
{
	uint32_t formID = 0;
	bool result = BGSLoadGameBuffer_LoadFormID(a_stream, &formID);
	*a_spell = dynamic_cast<BGSArtObject*>(TESForm_GetFormByNumericID(formID));
	return result;
}
}   // namespace f4m_140c559f0

// @f4 0x140c55a60
// BSTAnimationGraphDataChannel<Actor,float,ActorWardHealthChannel>::BSTAnimationGraphDataChannel<Actor,float,ActorWardHealthChannel>   bsanimationgraphchannel.h:109
namespace f4m_140c55a70 {
// BSFixedString: one pooled string pointer.  src: symbol map (copy constructor name)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    const char* data;
};

class Actor;
class ActorWardHealthChannel;

// Intrusive reference count base.  src: reasoned (zeroed before the vtable store, i.e. by a base constructor)
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

// src: RTTI (BSAnimationGraphChannel): a named, reference-counted channel feeding a value into an animation graph
class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    BSAnimationGraphChannel(const BSFixedString& name) : name(name) {}
    virtual ~BSAnimationGraphChannel();

    BSFixedString name;
};

// src: RTTI (BSTAnimationGraphDataChannel<Ref, T, Channel>): the channel's value and the object it reads it from
template <class Ref, class T, class Channel>
class BSTAnimationGraphDataChannel : public BSAnimationGraphChannel {
public:
    BSTAnimationGraphDataChannel(const BSFixedString& name, Ref* ref, const T& initial)
        : BSAnimationGraphChannel(name), value(0), ref(ref)
    {
        value = initial;
    }
    virtual ~BSTAnimationGraphDataChannel();

    T value;
    Ref* ref;
};

// src: RTTI (constructor of the BSTAnimationGraphDataChannel whose vtable it stores)
template BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>::BSTAnimationGraphDataChannel(
    const BSFixedString& name, Actor* ref, const float& initial);
}   // namespace f4m_140c55a70

// @f4 0x140c55ac0
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:43
namespace f4m_140c55ad0 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140c55ad0

// @f4 0x140c55af0
// BSTSmallArray<enum MagicSystem::CastingSource,1>::BSTSmallArray<enum MagicSystem::CastingSource,1>   bstsmallarray.inl:129
namespace f4m_140c55b00 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace f4m_140c55b00

// @f4 0x140c55b80
// BSAnimationGraphChannel::BSAnimationGraphChannel   bsanimationgraphchannel.h:33
namespace f4m_140c55b90 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& aRhs);

    const char* pData;   // 0x0
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;   // 0x0
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted
{
public:
    BSAnimationGraphChannel(const BSFixedString& arChannelName);
    virtual ~BSAnimationGraphChannel();
    virtual void PollChannelUpdateImpl(const bool) = 0;
    virtual void ResetImpl() = 0;

    const BSFixedString ChannelName;   // 0x10
    unsigned int iValue;               // 0x18
};

// src: PC_PDB_2019 0x140c55b90
BSAnimationGraphChannel::BSAnimationGraphChannel(const BSFixedString& arChannelName)
    : ChannelName(arChannelName), iValue(0)
{
}
}   // namespace f4m_140c55b90

// @f4 0x140c55bd0
// RefAttachTechniqueInput::RefAttachTechniqueInput   bgsattachtechniques.h:41
namespace f4m_140c55be0 {
// The vtable of the technique input.  src: RTTI (??_7RefAttachTechniqueInput@@6B@)
extern "C" char DAT_142d2d638[];

// Constructs a fixed string object in place.  src: reasoned name
extern "C" void BSFixedString_ctor(void* string);

// A technique input object built around a fixed string.  src: reasoned name
struct RefAttachTechniqueInput {
    void* vtable;       // +0x00
    void* link08;       // +0x08
    void* link10;       // +0x10
    uint32_t value18;   // +0x18
    uint32_t pad1c;     // +0x1c
    void* link20;       // +0x20
    void* link28;       // +0x28
    void* link30;       // +0x30
    uint32_t value38;   // +0x38
    uint32_t pad3c;     // +0x3c
    void* name;         // +0x40
};

// Initialises the input object and its fixed string.  src: reasoned name
RefAttachTechniqueInput* BuildTechniqueInput(RefAttachTechniqueInput* self)
{
    self->link08 = NULL;
    self->link10 = NULL;
    self->value18 = 0;
    self->vtable = DAT_142d2d638;
    self->link20 = NULL;
    self->link28 = NULL;
    self->link30 = NULL;
    self->value38 = 0;
    BSFixedString_ctor(&self->name);
    return self;
}
}   // namespace f4m_140c55be0

// @f4 0x140c55c20
// `anonymous namespace'::ReticuleController::ReticuleController   actormagiccaster.cpp:232
namespace f4m_140c55c30 {
void BSTArrayBase_ctor(BSTArrayBase* array);

// A small container with an embedded array subobject at +0x10.
// src: reasoned name (container with an embedded array subobject)
struct Target {
    int32_t field00;
    uint64_t unk08;
    BSTArrayBase array10;
    void* ptr18;

    Target();
};

Target::Target() {
    field00 = 0x80000000;
    BSTArrayBase_ctor(&array10);
    ptr18 = nullptr;
}
}   // namespace f4m_140c55c30

// @f4 0x140c55c70
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::~BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:155
namespace f4m_140c55c80 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void BSTArray_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_140c55c80

// @f4 0x140c55cb0
// BSTSmallArray<enum MagicSystem::CastingSource,1>::~BSTSmallArray<enum MagicSystem::CastingSource,1>
namespace f4m_140c55cc0 {
// Small-buffer array block: one item inline (flag bit 31 set) or a heap block.
struct SmallArrayAllocator
{
    uint32_t capacityAndFlags;
    uint32_t pad04;
    union
    {
        void* heapData;
        uint64_t localData;
    };  // 0x08

    void* data() { return (capacityAndFlags & 0x80000000) ? &localData : heapData; }
};

// BSTSmallArray: the block, then the element count.
struct SmallArray : SmallArrayAllocator, BSTArrayBase
{
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayAllocator* allocator);
void BSTArrayBase_dtor(BSTArrayBase* array);

// Destructor body: frees the block if there is one, then tears down the count.
void BSTSmallArray_dtor(SmallArray* array)
{
    if (array->data())
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(array);
}
}   // namespace f4m_140c55cc0

// @f4 0x140c55d30
// MagicItemDataCollector::~MagicItemDataCollector   magicutilities.h:94
namespace f4m_140c55d40 {
// src: RTTI (MagicItemDataCollector : MagicItemTraversalFunctor). Destructor: frees the collected-data array, then
// the base part (vtable only).

void BSTArrayBase_dtor(BSTArrayBase* base) throw();                     // ~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();       // ~BSTArrayHeapAllocator

// src: RTTI (MagicItemTraversalFunctor)
class MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemTraversalFunctor() {}

    char unk08[0x10 - 0x08];
};

struct DataArray140c55d40
{
    ~DataArray140c55d40() throw()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10
};

// src: RTTI (MagicItemDataCollector)
class MagicItemDataCollector : public MagicItemTraversalFunctor
{
public:
    virtual ~MagicItemDataCollector();

    DataArray140c55d40 data;   // 10
};

MagicItemDataCollector::~MagicItemDataCollector()
{
}
}   // namespace f4m_140c55d40

// @f4 0x140c55d90
// RefAttachTechniqueInput::~RefAttachTechniqueInput
namespace f4m_140c55da0 {
// Both destructors are virtual in the game; declared plainly here because this one does not set the virtual table again.
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* pData;   // 0x0
};

namespace BSAttachTechniques {
struct AttachTechniqueInput
{
    ~AttachTechniqueInput() throw();

    char pad00[0x20];
};
}

struct RefAttachTechniqueInput : public BSAttachTechniques::AttachTechniqueInput
{
    ~RefAttachTechniqueInput();

    char pad20[0x20];
    BSFixedString TechniqueSuffix;   // 0x40
};

// src: PC_PDB_2019 0x140c55da0
RefAttachTechniqueInput::~RefAttachTechniqueInput()
{
}
}   // namespace f4m_140c55da0

// @f4 0x140c55db0
// `anonymous namespace'::ReticuleController::~ReticuleController
namespace f4m_140c55dc0 {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* value);

void ReticuleController_dtor(Object* object)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        object->value = 0;
    }
    BSTArrayBase_dtor(&object->value);
}
}   // namespace f4m_140c55dc0

// @f4 0x140c55e60
// `anonymous namespace'::ClearControllerEnchantmentEffectsVisitor::operator()   actormagiccaster.cpp:208
namespace f4m_140c55e70 {
struct EventNode {
    void* unk00;
    EventNode* next;
};

extern EventNode ReferenceEffect_ms_RTTI;

class GameEvent {
public:
    virtual void v00();
    virtual void v01();
    virtual EventNode* GetChain();

    uint8_t unk08[0x28];
    void* owner;
};

struct OwnerSink {
    uint32_t ClearControllerEnchantmentEffectsVisitor_op_call(GameEvent* event);

    void* owner;
};

// Clears the event owner when the event chain contains the watched node.
uint32_t OwnerSink::ClearControllerEnchantmentEffectsVisitor_op_call(GameEvent* event) {
    if (event) {
        for (EventNode* node = event->GetChain(); node; node = node->next) {
            if (node == &ReferenceEffect_ms_RTTI) {
                if (event->owner != owner) {
                    return 1;
                }
                event->owner = 0;
                return 1;
            }
        }
    }
    return 1;
}
}   // namespace f4m_140c55e70

// @f4 0x140c55ed0
// ??_EActorMagicCaster@@WEI@EAAPEAXI@Z
namespace f4m_140c55ee0 {
struct ActorMagicCasterPrimaryBase_140c55ee0 {
    virtual ~ActorMagicCasterPrimaryBase_140c55ee0();
    char pad[0x40];
};

struct ActorMagicCasterSecondaryBase_140c55ee0 {
    virtual ~ActorMagicCasterSecondaryBase_140c55ee0();
};

class ActorMagicCaster : public ActorMagicCasterPrimaryBase_140c55ee0, public ActorMagicCasterSecondaryBase_140c55ee0 {
public:
    // src: RTTI 0x140c55ee0
    virtual ~ActorMagicCaster();
};


template <class T>
void InstantiateVtable_140c55ee0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c55ee0<ActorMagicCaster>();
}   // namespace f4m_140c55ee0

// @f4 0x140c55edc
// ??_EActorMagicCaster@@WGA@EAAPEAXI@Z
namespace f4m_140c55eec {
class MagicItem;
class TESObjectREFR;
class BSAnimationGraphManager;
struct BSAnimationGraphEvent;

// src: RTTI ActorMagicCaster primary base and animation holder.
// Only their combined extent before the event sink is known.
// src: reasoned member names from casting, targeting and animation operations.
class CasterAndAnimationState
{
public:
    virtual ~CasterAndAnimationState();

    MagicItem* currentSpell;
    TESObjectREFR* desiredTarget;
    NiPoint3 targetLocation;
    unsigned int castingState;
    float castingTimer;
    float currentSpellCost;
    float magnitudeOverride;
    float nextTargetUpdate;
    void* castingSounds;
    void* castingArt;
    BSAnimationGraphManager* graphManager;
    void* animationChannels;
    unsigned int graphFlags;
    unsigned int castingFlags;
};

static_assert(sizeof(CasterAndAnimationState) == 0x60, "Event sink offset");

// src: PC_PDB_2019 0x140c55eec (unverified function name conflicts with RTTI)
// src: RTTI ActorMagicCaster secondary deleting destructor
class ActorMagicCaster : public CasterAndAnimationState, public BSTEventSink<BSAnimationGraphEvent>
{
public:
    virtual ~ActorMagicCaster();
};

// The event sink shares the complete object's virtual destructor.
ActorMagicCaster::~ActorMagicCaster()
{
}
}   // namespace f4m_140c55eec

// @f4 0x140c55ef0
// BSTAnimationGraphDataChannel<Actor,float,ActorWardHealthChannel>::`scalar deleting destructor'
namespace f4m_140c55f00 {
// src: PC_PDB_2019 0x140c55f00
// Byte-identical twin of the verified 0x140de6cc0 (scalar deleting destructor
// of BSAnimationGraphChannel). Body transcribed from the target disassembly.

class BSFixedString
{
public:
    ~BSFixedString() throw();
};

class MemoryManager
{
public:
    void Deallocate(void* pData, bool align) throw();
protected:
    static void UpdateInitState(char* pData, unsigned int* pState) throw();
    friend void* BSTAnimationGraphDataChannel_scalar_deleting_destructor(void*, unsigned int);
};

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern "C" char DAT_142d2d850[];   // ??_7BSAnimationGraphChannel@@6B@

// src: PC_PDB_2019 0x140c55f00
void* BSTAnimationGraphDataChannel_scalar_deleting_destructor(void* p, unsigned int flags)
{
    void** self = (void**)p;
    *self = DAT_142d2d850;
    ((BSFixedString*)((char*)p + 0x10))->~BSFixedString();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        ((MemoryManager*)DAT_1438cc980)->Deallocate(p, false);
    }
    return p;
}
}   // namespace f4m_140c55f00

// @f4 0x140c55f60
// ActorMagicCaster::`scalar deleting destructor'
namespace f4m_140c55f70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class ActorMagicCaster;

void ActorMagicCaster_dtor(ActorMagicCaster* object);  // ActorMagicCaster's destructor

// src: RTTI (slot 0 of ActorMagicCaster's vtable, .?AVActorMagicCaster@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ActorMagicCaster* object, unsigned int flags)
{
    ActorMagicCaster_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c55f70

// @f4 0x140c55fc0
// BSAttachTechniques::AttachTechniqueInput::`scalar deleting destructor'
namespace f4m_140c55fd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSAttachTechniques {
    struct AttachTechniqueInput;
}

void BSAttachTechniques_AttachTechniqueInput_dtor(BSAttachTechniques::AttachTechniqueInput* object);  // BSAttachTechniques::AttachTechniqueInput's destructor

// src: RTTI (slot 0 of BSAttachTechniques::AttachTechniqueInput's vtable, .?AUAttachTechniqueInput@BSAttachTechniques@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSAttachTechniques::AttachTechniqueInput* object, unsigned int flags)
{
    BSAttachTechniques_AttachTechniqueInput_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c55fd0

// @f4 0x140c56020
// BSAnimationGraphChannel::`scalar deleting destructor'
namespace f4m_140c56030 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d2d850[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);

void* BSAnimationGraphChannel_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d2d850;
    BSFixedString_dtor(&apArg1->m10, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c56030

// @f4 0x140c56090
// MagicItemDataCollector::`scalar deleting destructor'
namespace f4m_140c560a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4fc10[];
extern unsigned char DAT_142d2d608[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

void* MagicItemDataCollector_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d2d608;
    if ((&apArg1->m10)[0] != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c4fc10;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c560a0

// @f4 0x140c56130
// RefAttachTechniqueInput::`scalar deleting destructor'
namespace f4m_140c56140 {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*, int);
void* BSAttachTechniques_AttachTechniqueInput_dtor(void*);

void* RefAttachTechniqueInput_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    BSFixedString_dtor(&apArg1->m40, apArg2);
    BSAttachTechniques_AttachTechniqueInput_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140c56140

// @f4 0x140c561b0
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::Add   bstarray.inl:584
namespace f4m_140c561c0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140c561c0 {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t BSTArray_Add_4(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140c561c0::BSTArray_Add_4(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140c561c0

// @f4 0x140c56230
// `anonymous namespace'::ReticuleController::Add   actormagiccaster.cpp:238
namespace f4m_140c56240 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }
    uint32_t* GetData() throw() { return (capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap; }

    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

struct IntArray_140c56240 : public BSTSmallArrayHeapAllocator<4>
{
    BSTArrayBase base;          // 0x10

    void ReticuleController_Add(uint32_t value);
};

void IntArray_140c56240::ReticuleController_Add(uint32_t value)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < base.size && found == 0xffffffff; ++i)
        if (((capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap)[i] == value)
            found = i;
    if (found >= base.size)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(this);
        uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(uint32_t));
        if (index != 0xffffffff)
        {
            uint32_t* p = &((capacity & 0x80000000) ? (uint32_t*)local : (uint32_t*)heap)[index];
            if (p)
                *p = value;
        }
    }
}
}   // namespace f4m_140c56240

// @f4 0x140c562e0
// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140c562f0 {
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerBSAnimationGraphChannelBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<BSAnimationGraphChannel,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140c562f0

// @f4 0x140c56320
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::AddUninitialized   bstarray.inl:731
namespace f4m_140c56330 {
// The allocator functor's vtable for a four-element small array.
// src: RTTI (??_7?$BSTArrayAllocatorFunctor@V?$BSTSmallArrayHeapAllocator@$03@@@@6B@)
extern "C" char DAT_142cbbb98[];

// The small-array allocator: a capacity-and-flags word, a count and the heap block.
struct SmallArrayAllocator {
    uint32_t capacityAndFlags;  // +0x00
    uint32_t size;              // +0x04
    void* data;                 // +0x08
};

// The small array: the allocator followed by the shared array base.  src: reasoned name
struct SmallArray {
    SmallArrayAllocator allocator;  // +0x00
    BSTArrayBase base;              // +0x10
};

// The stack allocator functor handed to the array.  src: reasoned name
struct AllocatorFunctor {
    void* vtable;     // +0x00
    void* allocator;  // +0x08
};

// Appends one four-byte element and returns its index, or -1 when the array is full.
uint32_t BSTArray_AddUninitialized(SmallArray* self)
{
    uint32_t capacity = self->allocator.capacityAndFlags;

    AllocatorFunctor functor;
    functor.allocator = self;
    functor.vtable = DAT_142cbbb98;

    return self->base.AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
        capacity & 0x7fffffff, 4);
}
}   // namespace f4m_140c56330

// @f4 0x140c56360
// `anonymous namespace'::ReticuleController::CheckUpdate   actormagiccaster.cpp:265
namespace f4m_140c56370 {
struct TimedInlineWordArray {
  uint32_t capacityFlags;
  union Storage {
    const uint32_t *heap;
    uint32_t inlineValues[2];
  } storage;
  BSTArrayBase elements;
  uint64_t nextTick;
  const uint32_t *Data() const {
    return capacityFlags & 0x80000000 ? storage.inlineValues : storage.heap;
  }
};
// src: reasoned — accepts a matching first key at most once per 200 system
// ticks.
bool AcceptTimedFirstKey(TimedInlineWordArray *object, uint32_t key) {
  if (object->elements.size && object->Data()[0] == key &&
      GetTickCount64() >= object->nextTick) {
    object->nextTick = GetTickCount64() + 200;
    return true;
  }
  return false;
}
}   // namespace f4m_140c56370

// @f4 0x140c563b0
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::Clear   bstarray.inl:1188
namespace f4m_140c563c0 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c563c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray_140c563c0 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_140c563c0 allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray_140c563c0::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_140c563c0

// @f4 0x140c56400
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::DestructItems   bstarray.inl:1452
namespace f4m_140c56410 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140c56410

// @f4 0x140c56410
// BSLight::GetLight   bslight.h:240
namespace f4m_140c56420 {
class NiLight;

class BSLight
{
public:
    NiLight* GetLight() const;

    char pad00[0xB8];
    NiLight* spLight;   // 0xB8
};

// src: PC_PDB_2019 0x140c56420
NiLight* BSLight::GetLight() const
{
    return spLight;
}
}   // namespace f4m_140c56420

// @f4 0x140c56420
// ActorMagicCaster::IsFlagSet   actormagiccaster.h:140
namespace f4m_140c56430 {
class ActorMagicCaster
{
public:
    bool IsFlagSet(unsigned int auiFlag) const;

    char pad00[0xF8];
    unsigned int uiFlags;   // 0xF8
};

// src: PC_PDB_2019 0x140c56430
bool ActorMagicCaster::IsFlagSet(unsigned int auiFlag) const
{
    return (uiFlags & auiFlag) != 0;
}
}   // namespace f4m_140c56430

// @f4 0x140c56430
// BSTempEffect::IsKindOf   bstempeffect.h:121
namespace f4m_140c56440 {
class NiRTTI
{
public:
    const char* m_pcName;         // 0x0
    const NiRTTI* m_pkBaseRTTI;   // 0x8
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    bool IsKindOf(const NiRTTI* pkRTTI) const;
};

// src: PC_PDB_2019 0x140c56440
bool BSTempEffect::IsKindOf(const NiRTTI* pkRTTI) const
{
    for (const NiRTTI* pkTmp = GetRTTI(); pkTmp; pkTmp = pkTmp->m_pkBaseRTTI) {
        if (pkTmp == pkRTTI) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140c56440

// @f4 0x140c56470
// BSTempEffect::IsKindOf   bstempeffect.h:121
namespace f4m_140c56480 {
class NiRTTI
{
public:
    const char* m_pcName;         // 0x0
    const NiRTTI* m_pkBaseRTTI;   // 0x8
};

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;

    static bool IsKindOf(const NiRTTI* pkRTTI, const BSTempEffect* pkObject);
};

// src: PC_PDB_2019 0x140c56480
bool BSTempEffect::IsKindOf(const NiRTTI* pkRTTI, const BSTempEffect* pkObject)
{
    if (pkObject) {
        for (const NiRTTI* pkCurrent = pkObject->GetRTTI(); pkCurrent; pkCurrent = pkCurrent->m_pkBaseRTTI) {
            if (pkCurrent == pkRTTI) {
                return true;
            }
        }
    }
    return false;
}
}   // namespace f4m_140c56480

// @f4 0x140c564b0
// `anonymous namespace'::ReticuleController::LoadGame   actormagiccaster.cpp:280
namespace f4m_140c564c0 {
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
bool BSTArray_SetSize(void*, uint32_t);
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, uint32_t, uint32_t);

void ReticuleController_LoadGame(void* pThis, void* stream) {
    char* self = (char*)pThis;
    uint32_t count = BGSLoadGameBuffer_LoadVariableSizedValue(stream);
    BSTArray_SetSize(self, count);

    for (uint32_t i = 0; i < count; ++i) {
        uint32_t* arr = (*(uint32_t*)self & 0x80000000) ? (uint32_t*)(self + 8) : *(uint32_t**)(self + 8);
        uint32_t val;
        BGSLoadGameBuffer_LoadDataEndian(stream, &val, 4, 4);
        arr[i] = val;
    }
}
}   // namespace f4m_140c564c0

// @f4 0x140c56540
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::MoveItems   bstarray.inl:1478
namespace f4m_140c56550 {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_140c56550 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void BSTArray_MoveItems(Array_140c56550* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, destIndex, srcIndex, count, 4);
}
}   // namespace f4m_140c56550

// @f4 0x140c56580
// BSTAnimationGraphDataChannel<Actor,float,ActorWardHealthChannel>::PollChannelUpdateImpl   bsanimationgraphchannel.h:119
namespace f4m_140c56590 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorWardHealthChannel_op_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl(Object* object, uint8_t flag)
{
    float result;
    ActorWardHealthChannel_op_call(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace f4m_140c56590

// @f4 0x140c56700
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::Remove   bstarray.inl:1040
namespace f4m_140c56710 {
extern "C" void BSTArrayBase_MoveItems(void* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Cls_140c56710 {
    uint32_t flags;
    uint32_t unk04;
    uint64_t unk08;
    uint32_t size;
};

extern "C" void BSTArray_Remove(Cls_140c56710* self, uint32_t srcIndex, uint32_t count)
{
    uint32_t size = self->size;
    if (count == size) {
        void* data;
        if (self->flags & 0x80000000U) {
            data = &self->unk08;
        } else {
            data = *reinterpret_cast<void**>(&self->unk08);
        }
        if (data != nullptr) {
            self->size = 0;
        }
        return;
    }
    uint32_t remaining = size - srcIndex - count;
    void* data;
    if (self->flags & 0x80000000U) {
        data = &self->unk08;
    } else {
        data = *reinterpret_cast<void**>(&self->unk08);
    }
    BSTArrayBase_MoveItems(&self->size, data, srcIndex, srcIndex + count, remaining, 4);
    self->size -= count;
}
}   // namespace f4m_140c56710

// @f4 0x140c567f0
// BSTAnimationGraphDataChannel<Actor,float,ActorWardHealthChannel>::ResetImpl   bsanimationgraphchannel.h:126
namespace f4m_140c56800 {
class Actor;

class ActorWardHealthChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl(BSTAnimationGraphDataChannel<Actor, float, ActorWardHealthChannel>* object)
{
}
}   // namespace f4m_140c56800

// @f4 0x140c56800
// `anonymous namespace'::ReticuleController::SaveGame   actormagiccaster.cpp:274
namespace f4m_140c56810 {
// src: PC_PDB_2019 (BGSSaveGameBuffer, 24 bytes: the buffer at 0x8, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveVariableSizedValue(unsigned int auiValue) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* Buffer;                      // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;          // 0x10
    unsigned int iBufferPosition;      // 0x14
};

namespace
{
    // src: PC_PDB_2019 (ReticuleController: a small array of form ids (local storage while bit 31 of the capacity is set))
    class ReticuleController
    {
    public:
        void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

        // The id count; a controller that was never created has none.
        unsigned int QSize() const { return this ? uiSize : 0; }

        unsigned int uiCapacityAndFlags;   // 0x00
        unsigned int uiPad04;
        unsigned int* pHeapData;           // 0x08
        unsigned int uiSize;               // 0x10
    };

    // Saves the controller's form ids: their count, then each one.
    // src: PC_PDB_2019 0x140c56810
    void ReticuleController::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
    {
        const unsigned int uiCount = QSize();
        apSaveGameBuffer->SaveVariableSizedValue(uiCount);
        for (unsigned int i = 0; i < uiCount; ++i)
        {
            const unsigned int* pIds = (uiCapacityAndFlags & 0x80000000) ? reinterpret_cast<const unsigned int*>(&pHeapData) : pHeapData;
            const unsigned int uiFormID = pIds[i];
            apSaveGameBuffer->SaveData(uiFormID);
        }
    }
}
}   // namespace f4m_140c56810

// @f4 0x140c56910
// BSAttachTechniques::AttachTechniqueInput::SetRoot   bsattachtechniques.h:54
namespace f4m_140c56920 {
class NiNode
{
public:
    virtual ~NiNode();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        const long lcount = _InterlockedDecrement(&m_uiRefCount);
        if (lcount == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;   // 0x8
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* apObject)
    {
        T* ptmp = m_pObject;
        if (ptmp != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (ptmp) {
                ptmp->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;   // 0x0
};

namespace BSAttachTechniques {
struct AttachTechniqueInput
{
    void SetRoot(NiNode* apRoot);

    char pad00[0x8];
    NiPointer<NiNode> spRoot;   // 0x8
};
}

// The first count and the last are those of a temporary pointer to the new root.
// src: PC_PDB_2019 0x140c56920
void BSAttachTechniques::AttachTechniqueInput::SetRoot(NiNode* apRoot)
{
    if (apRoot) {
        apRoot->IncRefCount();
    }
    spRoot = apRoot;
    if (apRoot) {
        apRoot->DecRefCount();
    }
}
}   // namespace f4m_140c56920

// @f4 0x140c56970
// BSTArray<enum MagicSystem::CastingSource,BSTSmallArrayHeapAllocator<4> >::SetSize   bstarray.inl:380
namespace f4m_140c56980 {
struct MagicSystem_CastingSource;  // MagicSystem::CastingSource

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<MagicSystem::CastingSource, BSTSmallArrayHeapAllocator<4>>
struct MagicSystem_CastingSourceArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool MagicSystem_CastingSourceArraySmall4::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(MagicSystem::CastingSource) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(MagicSystem::CastingSource) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_140c56980

// @f4 0x140c56a20
// MagicItem::UsesProjectile   magicitem.h:387
namespace f4m_140c56a30 {
namespace MagicSystem {
enum Delivery { SELF, TOUCH, AIMED, TARGET_ACTOR, TARGET_LOCATION, DELIVERY_COUNT };
}

class MagicItem
{
public:
    // Slot 107.
    MagicSystem::Delivery GetDelivery() const { return (*reinterpret_cast<MagicSystem::Delivery (***)(const MagicItem*)>(const_cast<MagicItem*>(this)))[107](this); }
    bool UsesProjectile() const;
};

// src: PC_PDB_2019 0x140c56a30
bool MagicItem::UsesProjectile() const
{
    return GetDelivery() == MagicSystem::AIMED;
}
}   // namespace f4m_140c56a30

// @f4 0x142a944b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a944c0 {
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
}   // namespace f4m_142a944c0

// @f4 0x142a944e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a944f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a944f0

// @f4 0x142a944f0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a94500 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a94500()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a94500

// @f4 0x142a94540
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a94550 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a94550

// @f4 0x142a94550
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a94560 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a94560

// @f4 0x142a94560
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a94570 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a94570

// @f4 0x142a94570
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a94580 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a94580

// @f4 0x142a94580
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a94590 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_5();

void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a94590

// @f4 0x142a94590
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a945a0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a945a0

// @f4 0x142a945a0
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142a945b0 {
void BSAttachTechniques_destroy_AttachTechniqueM();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142a945b0

// @f4 0x142a945b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a945c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a945c0

// @f4 0x142a945d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a945e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a945e0

// @f4 0x142a945f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a94600 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a94600

// @f4 0x142a94600
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a94610 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a94610

// @f4 0x142a94620
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a94630 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a94630

// @f4 0x142a94640
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a94650 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a94650

// @f4 0x142a94660
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a94670 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a94670

// @f4 0x142a94680
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a94690 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a94690

// @f4 0x142a946a0
// `anonymous namespace'::`dynamic initializer for 'reticuleController''   actormagiccaster.cpp:297
namespace f4m_142a946b0 {
extern unsigned char DAT_143786538[];
extern void* DAT_143786540;
void BSTArrayBase_ctor(void*);
void atexit_f(void (*)());
void destroy_reticuleController();

void init_reticuleController()
{
    BSTArrayBase_ctor(DAT_143786538);
    DAT_143786540 = 0;
    atexit_f(destroy_reticuleController);
}
}   // namespace f4m_142a946b0

// @f4 0x142a946d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a946e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a69f54;
extern float DAT_145a69f58;

// src: reasoned name (static initializer: fills a uniform three-component value from a scalar)
void InitUniformVector_145a69f50()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a69f54 = fBS2HkScaleSC_f;
    DAT_145a69f58 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a946e0

// @f4 0x142a94700
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a94710 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a69f44;
extern float DAT_145a69f48;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a69f44 = fHk2BSScaleSC;
	DAT_145a69f48 = fHk2BSScaleSC;
}
}   // namespace f4m_142a94710

// @f4 0x142bd4840
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd4850 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd4850

// @f4 0x142bd48a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd48b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd48b0

// @f4 0x142bd48b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bd48c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd48c0

// @f4 0x142bd48c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd48d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd48d0

// @f4 0x142bd48d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd48e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd48e0

// @f4 0x142bd48e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bd48f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bd48f0

// @f4 0x142bd48f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd4900 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bd4900

// @f4 0x142bd4900
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bd4910 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437864c8;
void BSTScatterTableBase_dtor(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor(&DAT_1437864c8); }
}   // namespace f4m_142bd4910

// @f4 0x142bd4910
// `anonymous namespace'::`dynamic atexit destructor for 'reticuleController''
namespace f4m_142bd4920 {
extern uint32_t DAT_143786528;
extern uint64_t DAT_143786530;
extern uint32_t DAT_143786538;

void BSTArray_DestructItems(uint32_t* object, uint32_t mode, uint32_t value);
void BSTSmallArrayHeapAllocatorCore_Deallocate(uint32_t* object);
void BSTArrayBase_dtor(uint32_t* state);

void destroy_reticuleController()
{
    if ((DAT_143786528 & 0x80000000u) != 0 || DAT_143786530 != 0)
    {
        BSTArray_DestructItems(&DAT_143786528, 0, DAT_143786538);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&DAT_143786528);
        DAT_143786538 = 0;
    }
    BSTArrayBase_dtor(&DAT_143786538);
}
}   // namespace f4m_142bd4920
