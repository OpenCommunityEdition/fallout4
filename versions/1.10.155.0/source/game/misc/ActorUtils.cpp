#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <stdlib.h>

// @f4 0x140ca5270
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca5280 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca5280

// @f4 0x140ca52c0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca52d0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ca52d0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ca52d0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ca52d0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140ca52d0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140ca52d0** item)
{
    EntryManager140ca52d0* manager = DAT_1458cd0a0;
    Entry140ca52d0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ca52d0

// @f4 0x140ca5310
// ActorUtils::IsDogmeat   actorutils.cpp:66
namespace f4m_140ca5320 {
struct AnimationManager;
struct AnimationGraph;
struct GraphHolder;

struct AnimationGraphInterface
{
    virtual void ResetGraph();
    virtual bool TestGraph(AnimationManager* manager, AnimationGraph* graph);
};

struct AnimatedReference
{
    uint8_t referenceState[0x50];
    AnimationGraphInterface graphInterface;
    uint8_t graphState[0xa8];
    GraphHolder* holder;
};

extern AnimationManager* DAT_1459d7190;
AnimationGraph* ExtraDataList_GetInstanceData(GraphHolder* holder);

bool ActorUtils_IsDogmeat(AnimatedReference* reference)
{
    AnimationManager* manager = DAT_1459d7190;
    if (manager)
    {
        GraphHolder* holder = reference->holder;
        AnimationGraph* graph = ExtraDataList_GetInstanceData(holder);
        if (reference->graphInterface.TestGraph(manager, graph))
            return true;
    }
    return false;
}
}   // namespace f4m_140ca5320

// @f4 0x140ca5370
// ActorUtils::IsLegendaryNPC   actorutils.cpp:75
namespace f4m_140ca5380 {
// ActorUtils_IsLegendaryNPC: asks the object's part at +0x50 (its virtual at +8) about the global in DAT_1459d70e8 and what
// ExtraDataList_GetInstanceData gives for the object's entry at +0x100; false when the global is not set. The object, its part, its
// entry and the global's type are private stand-ins in own words.

struct GlobalSubject;
struct ObjectEntry;
struct EntryValue;

extern GlobalSubject* DAT_1459d70e8;

EntryValue* ExtraDataList_GetInstanceData(ObjectEntry* entry);

class ObjectPart
{
public:
    virtual void unknown000();
    virtual bool unknown008(GlobalSubject* subject, EntryValue* value);
};

struct CheckedObject
{
    bool ActorUtils_IsLegendaryNPC();

    uint8_t unknown000[0x50];
    ObjectPart part;
    uint8_t unknown058[0xa8];
    ObjectEntry* entry;
};

bool CheckedObject::ActorUtils_IsLegendaryNPC()
{
    GlobalSubject* subject = DAT_1459d70e8;
    if (subject)
    {
        EntryValue* value = ExtraDataList_GetInstanceData(entry);
        if (part.unknown008(subject, value))
            return true;
    }
    return false;
}
}   // namespace f4m_140ca5380

// @f4 0x140ca53d0
// ActorUtils::PlayerCanStimpak   actorutils.cpp:84
namespace f4m_140ca53e0 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint64_t DAT_145a01450;
uint64_t ExtraDataList_GetInstanceData(uint64_t);
uint64_t ActorUtils_IsRobot(uint64_t);

uint8_t ActorUtils_PlayerCanStimpak(int64_t argument1)

{
  uint64_t value1;
  int64_t value2;
  char value3;
  
  value2 = DAT_145a01450;
  if (DAT_145a01450 != 0) {
    value1 = ExtraDataList_GetInstanceData((uint64_t)(*(uint64_t *)(argument1 + 0x100)));
    value3 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(value2), (uint64_t)(value1)));
    if (value3 != '\0') {
      value3 = (char)(ActorUtils_IsRobot((uint64_t)(argument1)));
      if (value3 == '\0') {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace f4m_140ca53e0

// @f4 0x140ca5440
// ActorUtils::IsRobot   actorutils.cpp:93
namespace f4m_140ca5450 {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance();
uint64_t ExtraDataList_GetInstanceData(uint64_t);

uint8_t ActorUtils_IsRobot(int64_t argument1)

{
  int64_t value1;
  uint64_t value2;
  char value3;
  
  value1 = BSTSingletonImplicit_QInstance();
  value1 = *(int64_t *)(value1 + 0x850);
  if (value1 != 0) {
    value2 = ExtraDataList_GetInstanceData((uint64_t)(*(uint64_t *)(argument1 + 0x100)));
    value3 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(argument1 + 0x50) + 8)))((uint64_t)(argument1 + 0x50), (uint64_t)(value1), (uint64_t)(value2)));
    if (value3 != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace f4m_140ca5450

// @f4 0x140ca54a0
// ActorUtils::HasStimpaks   actorutils.cpp:102
namespace f4m_140ca54b0 {
struct TrackedForm140ca54b0;

// Virtual table of the tracked form; only the slot used here is named.
struct TrackedFormVtbl140ca54b0 {
    void* earlierSlots[46];
    bool (*IsActive)(TrackedForm140ca54b0* form); // 170
};

// The globally tracked form.
struct TrackedForm140ca54b0 {
    TrackedFormVtbl140ca54b0* vtable; // 00
    uint8_t unk08[0xc];               // 08
    uint32_t formID;                  // 14
};

extern TrackedForm140ca54b0* DAT_1459dcbb0;
bool TESObjectREFR_HasObjectId(void* owner, uint32_t formID, void* extra);

// src: reasoned name (the tracked form is active and known to the owner)
bool IsTrackedFormActiveForOwner(void* owner)
{
    TrackedForm140ca54b0* form = DAT_1459dcbb0;
    if (form && form->vtable->IsActive(form) && TESObjectREFR_HasObjectId(owner, form->formID, 0)) {
        return true;
    }
    return false;
}
}   // namespace f4m_140ca54b0

// @f4 0x140ca5500
// ActorUtils::PlayerHasHealObjectForTargetActor   actorutils.cpp:111
namespace f4m_140ca5510 {
struct CheckContext;
struct CheckTarget;
struct SelectionManager;
struct SelectionForm;
struct SelectionFilter;

struct SelectionFilterDispatch
{
    void (*destroy)(SelectionFilter* filter);
    bool (*accept)(SelectionFilter* filter, SelectionForm* form, CheckTarget* target);
};

struct SelectionFilter
{
    const SelectionFilterDispatch* dispatch;
};

struct SelectionFormDispatch
{
    void (*operations[46])();
    bool (*isAvailable)(SelectionForm* form);
};

struct SelectionForm
{
    const SelectionFormDispatch* dispatch;
    const void* sourceFile;
    uint32_t flags;
    uint32_t id;
};

struct SelectionCheck
{
    uint8_t baseState[0x50];
    SelectionFilter filter;
    uint8_t filterState[0xa8];
    CheckContext* context;

    bool ActorUtils_PlayerHasHealObjectForTargetActor();
};

extern SelectionForm* DAT_145a01450;
extern SelectionForm* DAT_1459dcbb0;
extern SelectionManager* pPlayer;

CheckTarget* ExtraDataList_GetInstanceData(CheckContext* context);
bool ActorUtils_IsRobot(SelectionCheck* check);
bool ActorUtils_PlayerCanRepairKit(SelectionCheck* check);
bool ActorUtils_HasRepairKits(SelectionManager* manager);
bool TESObjectREFR_HasObjectId(SelectionManager* manager, uint32_t formId, bool allowInactive);

bool SelectionCheck::ActorUtils_PlayerHasHealObjectForTargetActor()
{
    SelectionForm* candidate = DAT_145a01450;
    if (candidate)
    {
        CheckTarget* target = ExtraDataList_GetInstanceData(context);
        if (filter.dispatch->accept(&filter, candidate, target) && !ActorUtils_IsRobot(this))
        {
            SelectionForm* form = DAT_1459dcbb0;
            SelectionManager* manager = pPlayer;
            if (form && form->dispatch->isAvailable(form) && TESObjectREFR_HasObjectId(manager, form->id, false))
            {
                return true;
            }
            return false;
        }
    }
    if (ActorUtils_PlayerCanRepairKit(this))
    {
        return ActorUtils_HasRepairKits(pPlayer);
    }
    return false;
}
}   // namespace f4m_140ca5510

// @f4 0x140ca55c0
// ActorUtils::PlayerCanCommandHealTarget   actorutils.cpp:128
namespace f4m_140ca55d0 {
class AIProcess;
class Actor;
enum COMMAND_TYPE {};
class PlayerCharacter;
class TESObjectREFR;
namespace ActorUtils { bool PlayerHasHealObjectForTargetActor(Actor const &); }
namespace ActorUtils { bool PlayerCanCommandHealTarget(Actor const & arActor); }
class AIProcess {
public:
    COMMAND_TYPE QCommandType();
};
class Actor {
public:
    bool GetCanDoFavor(bool) const;
};
class PlayerCharacter {
public:
    bool CloseEnoughForPlayerToActivate(TESObjectREFR const *) const;
};

extern uint8_t * pPlayer;

inline bool bit_26(uint32_t f) { return (f >> 26) & 1; }

inline uint8_t * acc_0x300_1(uint8_t *r) { return *(uint8_t * *)(r + 0x300); }

// src: PC_PDB_2019 0x140ca55d0
bool ActorUtils::PlayerCanCommandHealTarget(Actor const & arActor)
{
    uint8_t * a1 = (uint8_t *)&arActor;
    bool v1;
    uint32_t CVar2;

    v1 = ActorUtils::PlayerHasHealObjectForTargetActor(*(Actor const *)(a1));
    if ((v1) && ((*(uint32_t *)(a1 + 0x130) >> 0x11 & 0xf) - 7 <= 1)) {
        v1 = ((Actor *)(a1))->GetCanDoFavor(true);
        if ((v1) || (bit_26(*(uint32_t *)(a1 + 0x2d0)))) {
            v1 = ((PlayerCharacter *)(pPlayer))->CloseEnoughForPlayerToActivate((TESObjectREFR const *)((uint8_t *)a1));
            if (v1) {
                CVar2 = ((uint32_t)(((AIProcess *)(acc_0x300_1((uint8_t *)(pPlayer))))->QCommandType()));
                if (CVar2 == 0) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace f4m_140ca55d0

// @f4 0x140ca5650
// ActorUtils::IsReconScopeTarget   actorutils.cpp:141
namespace f4m_140ca5660 {
// The sub-object's vtable: slot 1 takes the payload and a flag.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                        // +0x00
    void (*slot1)(void* self, void* pPayload, uint32_t uFlags);  // +0x08
};

// The sub-object at +0x50.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Self {
    uint8_t m_pad00[0x50];
    SubObject m_kSub50;   // +0x50
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0xbf8];
    void* m_pFieldBF8;    // +0xbf8
};

// Looks the world object up.  src: traced callee
extern "C" Target* BSTSingletonImplicit_QInstance(void* self);

// Forwards the payload to the sub-object's slot.  src: reasoned name
void ActorUtils_IsReconScopeTarget(Self* self)
{
    Target* pTarget = BSTSingletonImplicit_QInstance(self);

    SubObject* pSub = &self->m_kSub50;
    pSub->m_pVtable->slot1(pSub, pTarget->m_pFieldBF8, 0);
}
}   // namespace f4m_140ca5660

// @f4 0x140ca5680
// ActorUtils::IsInRoboticsExpertCommandMode   actorutils.cpp:149
namespace f4m_140ca5690 {
// ActorUtils_IsInRoboticsExpertCommandMode: asks the object's part at +0x50 (its virtual at +8) about the global in DAT_145a015d8 and what
// ExtraDataList_GetInstanceData gives for the object's entry at +0x100; false when the global is not set. The object, its part, its
// entry and the global's type are private stand-ins in own words.

struct GlobalSubject;
struct ObjectEntry;
struct EntryValue;

extern GlobalSubject* DAT_145a015d8;

EntryValue* ExtraDataList_GetInstanceData(ObjectEntry* entry);

class ObjectPart
{
public:
    virtual void unknown000();
    virtual bool unknown008(GlobalSubject* subject, EntryValue* value);
};

struct CheckedObject
{
    bool ActorUtils_IsInRoboticsExpertCommandMode();

    uint8_t unknown000[0x50];
    ObjectPart part;
    uint8_t unknown058[0xa8];
    ObjectEntry* entry;
};

bool CheckedObject::ActorUtils_IsInRoboticsExpertCommandMode()
{
    GlobalSubject* subject = DAT_145a015d8;
    if (subject)
    {
        EntryValue* value = ExtraDataList_GetInstanceData(entry);
        if (part.unknown008(subject, value))
            return true;
    }
    return false;
}
}   // namespace f4m_140ca5690

// @f4 0x140ca56e0
// ActorUtils::PlayerCanRepairKit   actorutils.cpp:158
namespace f4m_140ca56f0 {
class Checker_140ca56f0
{
public:
    virtual void Slot0();
    virtual bool Check(void* target, void* context);
};

class Owner_140ca56f0
{
public:
    bool ActorUtils_PlayerCanRepairKit();

    char pad00[0x50];
    Checker_140ca56f0 checker;      // 0x50
    char pad58[0x100 - 0x58];
    void* source;                   // 0x100
};

void* ExtraDataList_GetInstanceData(void* source);
bool ActorUtils_IsRobot(Owner_140ca56f0* owner);

extern void* DAT_1459dce50;

bool Owner_140ca56f0::ActorUtils_PlayerCanRepairKit()
{
    void* target = DAT_1459dce50;
    if (target)
    {
        void* context = ExtraDataList_GetInstanceData(source);
        if (checker.Check(target, context) && ActorUtils_IsRobot(this))
            return true;
    }
    return false;
}
}   // namespace f4m_140ca56f0

// @f4 0x140ca5750
// ActorUtils::HasRepairKits   actorutils.cpp:167
namespace f4m_140ca5760 {
// src: reasoned (the current quest object: slot 46 says whether it is running, form id at 0x14)
class Quest_140ca5760
{
public:
    virtual void Unk00();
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
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual bool IsRunning(); // slot 46

    uint8_t  unk08[0xC];
    uint32_t formID; // 0x14
};

extern Quest_140ca5760* DAT_1459dcde0;

// src: reasoned
struct Reference_140ca5760
{
    bool ActorUtils_HasRepairKits();
    bool TESObjectREFR_HasObjectId(uint32_t formID, void* unused);
};

// Whether the reference belongs to the running current quest.
bool Reference_140ca5760::ActorUtils_HasRepairKits()
{
    Quest_140ca5760* quest = DAT_1459dcde0;
    if (quest && quest->IsRunning() && TESObjectREFR_HasObjectId(quest->formID, NULL))
        return true;
    return false;
}
}   // namespace f4m_140ca5760

// @f4 0x140ca57b0
// ActorUtils::HasHealObject   actorutils.cpp:173
namespace f4m_140ca57c0 {
class BGSKeyword;
class TBO_InstanceData;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm
{
public:
    virtual void v000(); virtual void v008(); virtual void v010(); virtual void v018();
    virtual void v020(); virtual void v028(); virtual void v030(); virtual void v038();
    virtual void v040(); virtual void v048(); virtual void v050(); virtual void v058();
    virtual void v060(); virtual void v068(); virtual void v070(); virtual void v078();
    virtual void v080(); virtual void v088(); virtual void v090(); virtual void v098();
    virtual void v0a0(); virtual void v0a8(); virtual void v0b0(); virtual void v0b8();
    virtual void v0c0(); virtual void v0c8(); virtual void v0d0(); virtual void v0d8();
    virtual void v0e0(); virtual void v0e8(); virtual void v0f0(); virtual void v0f8();
    virtual void v100(); virtual void v108(); virtual void v110(); virtual void v118();
    virtual void v120(); virtual void v128(); virtual void v130(); virtual void v138();
    virtual void v140(); virtual void v148(); virtual void v150(); virtual void v158();
    virtual void v160(); virtual void v168();
    virtual bool IsBoundObject() const;

    uint8_t pad08[0x0c];
    uint32_t uiFormID;
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x50];
    IKeywordFormBase KeywordForm;
    uint8_t pad58[0xa8];
    ExtraDataList* spExtraList;

    bool HasKeyword(const BGSKeyword* apKeyword) const
    {
        TBO_InstanceData* pInst = spExtraList->GetInstanceData();
        return KeywordForm.HasKeyword(apKeyword, pInst);
    }

    bool HasObjectId(uint32_t auiFormID, bool abCheckBase) const;
};

extern BGSKeyword* DAT_145a01450;
extern TESForm* DAT_1459dcbb0;
extern BGSKeyword* DAT_1459dce50;
extern TESForm* DAT_1459dcde0;

namespace ActorUtils
{
    bool IsRobot(const TESObjectREFR& arActor);

    // src: PC_PDB_2019 0x140ca57c0
    bool HasHealObject(const TESObjectREFR& arActor);
}

// src: PC_PDB_2019 0x140ca57c0
bool ActorUtils::HasHealObject(const TESObjectREFR& arActor)
{
    bool bResult = false;
    BGSKeyword* pKwStimpak = DAT_145a01450;
    if (pKwStimpak && arActor.HasKeyword(pKwStimpak) && !IsRobot(arActor))
    {
        TESForm* pStimpak = DAT_1459dcbb0;
        if (pStimpak && pStimpak->IsBoundObject() && arActor.HasObjectId(pStimpak->uiFormID, false))
        {
            bResult = true;
        }
    }
    if (!bResult)
    {
        BGSKeyword* pKwRepair = DAT_1459dce50;
        if (pKwRepair && arActor.HasKeyword(pKwRepair) && IsRobot(arActor))
        {
            TESForm* pKit = DAT_1459dcde0;
            if (pKit && pKit->IsBoundObject() && arActor.HasObjectId(pKit->uiFormID, false))
            {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140ca57c0

// @f4 0x140ca58e0
// ActorUtils::GetHealObjectForTarget   actorutils.cpp:188
namespace f4m_140ca58f0 {
struct ConditionTester
{
    virtual void Destroy();
    virtual bool Test(void* form, void* target);
};

struct ConditionOwner
{
    char header[0x50];
    ConditionTester tester;
    char body[0xa8];
    void* reference;
};

void* ExtraDataList_GetInstanceData(void* reference);
bool ActorUtils_IsRobot(ConditionOwner* owner);
bool ActorUtils_HasStimpaks(void* owner);
bool ActorUtils_HasRepairKits(void* owner);

extern void* DAT_145a01450;
extern void* DAT_1459dce50;
extern void* pPlayer;
extern void* DAT_1459dcbb0;
extern void* DAT_1459dcde0;

void* ActorUtils_GetHealObjectForTarget(ConditionOwner* owner, bool useOwner)
{
    void* firstForm = DAT_145a01450;
    if (firstForm)
    {
        void* target = ExtraDataList_GetInstanceData(owner->reference);
        if (owner->tester.Test(firstForm, target) && !ActorUtils_IsRobot(owner))
        {
            if ((useOwner && ActorUtils_HasStimpaks(owner)) || (!useOwner && ActorUtils_HasStimpaks(pPlayer)))
            {
                return DAT_1459dcbb0;
            }
        }
    }
    void* secondForm = DAT_1459dce50;
    if (secondForm)
    {
        void* target = ExtraDataList_GetInstanceData(owner->reference);
        if (owner->tester.Test(secondForm, target) && ActorUtils_IsRobot(owner))
        {
            if ((useOwner && ActorUtils_HasRepairKits(owner)) || (!useOwner && ActorUtils_HasRepairKits(pPlayer)))
            {
                return DAT_1459dcde0;
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140ca58f0

// @f4 0x140ca5a00
// ActorUtils::IsIncorrectHealObject   actorutils.cpp:208
namespace f4m_140ca5a10 {
// ActorUtils::IsIncorrectHealObject: whether a heal item is the wrong kind for the actor (a stimpak on a robot,
// a robot repair kit on anyone else).

class BGSKeyword;
class TBO_InstanceData;
class TESBoundObject;

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class TESObjectREFR
{
public:
    IKeywordFormBase& QKeywordFormBase() const { return *const_cast<IKeywordFormBase*>(reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x50)); }
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    __forceinline bool HasKeyword(const BGSKeyword* apKeyword) const { return QKeywordFormBase().HasKeyword(apKeyword, QExtraList()->GetInstanceData()); }
};

class Actor : public TESObjectREFR
{
};

extern TESBoundObject* DAT_1459dcbb0;   // the stimpak
extern Actor* TESObjectREFR_pPlayerRefr;            // the actor allowed any heal item
extern TESBoundObject* DAT_1459dcde0;   // the robot repair kit
extern BGSKeyword* DAT_1459dce50;       // the robot actor-type keyword

namespace ActorUtils
{
    bool IsIncorrectHealObject(const TESBoundObject& arItemToEquip, const Actor& arActor);
    bool PlayerCanStimpak(const TESObjectREFR& arRef);
    bool IsRobot(const TESObjectREFR& arRef);

    __forceinline int IsRobotWithKeyword(const TESObjectREFR& arRef)
    {
        const BGSKeyword* pKeyword = DAT_1459dce50;
        if (!pKeyword)
            return false;
        TBO_InstanceData* pInstance = arRef.QExtraList()->GetInstanceData();
        if (arRef.QKeywordFormBase().HasKeyword(pKeyword, pInstance) && IsRobot(arRef))
            return true;
        return false;
    }
}

// src: PC_PDB_2019 0x140ca5a10
bool ActorUtils::IsIncorrectHealObject(const TESBoundObject& arItemToEquip, const Actor& arActor)
{
    if (&arItemToEquip == DAT_1459dcbb0)
    {
        if (&arActor != TESObjectREFR_pPlayerRefr && !PlayerCanStimpak(arActor))
            return true;
    }
    else if (&arItemToEquip == DAT_1459dcde0)
    {
        return (unsigned char)IsRobotWithKeyword(arActor) ? false : true;
    }
    return false;
}
}   // namespace f4m_140ca5a10

// @f4 0x140ca5ab0
// ActorUtils::GetBodyPart3D   actorutils.cpp:228
namespace f4m_140ca5ac0 {
char* Actor_GetBodyPartData(char*);
void ActorUtils_GetBodyPart3D(char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorUtils_GetBodyPart3D_2(char* arg0, char* arg1, uint8_t arg2, uint8_t arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    char* result2 = (*reinterpret_cast<char* (***)(char*, uint8_t)>(arg0))[139](arg0, arg2);
    if (result2 != 0) {
        char* result3 = Actor_GetBodyPartData(arg0);
        ActorUtils_GetBodyPart3D(result3, result2, arg1, arg3);
    }
}
}   // namespace f4m_140ca5ac0

// @f4 0x140ca5b20
// ActorUtils::GetBodyPart3D   actorutils.cpp:239
namespace f4m_140ca5b30 {
extern "C" void* Actor_GetBodyPartData(void* self);
extern "C" void ActorUtils_GetBodyPart3D(void* a, void* b, void* c, uint8_t d);

extern "C" void ActorUtils_GetBodyPart3D_3(void* self, void* a2, void* a3, uint8_t a4)
{
    void* r = Actor_GetBodyPartData(self);
    ActorUtils_GetBodyPart3D(r, a2, a3, a4);
}
}   // namespace f4m_140ca5b30

// @f4 0x140ca5b70
// ActorUtils::GetAttackAction   actorutils.cpp:256
namespace f4m_140ca5b80 {
struct RefCounted_140ca5b80
{
    void** vtable;                  
    long count;                     
};

struct LocalState_140ca5b80
{
    void* field00;                              
    RefCounted_140ca5b80* field08;              
    void* field10;                              
    RefCounted_140ca5b80* field18;              
};
void BGSObjectInstance_ctor(void*,uint32_t,uint32_t);
uint32_t* Actor_GetWeaponEquipIndex(void* self, void* extra, LocalState_140ca5b80* state);
void* Actor_GetCurrentWeapon(void* self, void* out, uint32_t code);
int ActorUtils_GetAttackAction(void* object);

int ActorUtils_GetAttackAction_2(void* self)
{
    LocalState_140ca5b80 state;
    uint64_t extra;

    BGSObjectInstance_ctor((void*)&state, 0, 0);

    uint32_t* result = Actor_GetWeaponEquipIndex(self, &extra, &state);
    uint32_t code = *result;

    void* object = Actor_GetCurrentWeapon(self, &state.field10, code);
    int status = ActorUtils_GetAttackAction(object);

    RefCounted_140ca5b80* first = state.field18;
    if (first != 0)
    {
        if (_InterlockedDecrement(&first->count) == 0)
            ((void (*)(RefCounted_140ca5b80*, int))first->vtable[0])(first, 1);
    }

    RefCounted_140ca5b80* second = state.field08;
    if (second != 0)
    {
        if (_InterlockedDecrement(&second->count) == 0)
            ((void (*)(RefCounted_140ca5b80*, int))second->vtable[0])(second, 1);
    }

    return status;
}
}   // namespace f4m_140ca5b80

// @f4 0x140ca5c00
// ActorUtils::GetAttackAction   actorutils.cpp:264
namespace f4m_140ca5c10 {
class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TESObjectWEAP
{
public:
    enum WEAPON_TYPE
    {
        kGun = 9
    };

    enum WEAPON_FLAGS
    {
        kChargingAttackBit = 9,
        kHoldInputToPowerBit = 11,
        kAutomaticBit = 15
    };

    class InstanceData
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
        uint32_t flags;
        uint32_t unk114;
        uint32_t unk118;
        uint32_t unk11C;
        uint32_t unk120;
        uint32_t unk124;
        uint32_t unk128;
        uint32_t unk12C;
        uint32_t unk130;
        uint8_t unk134;
        uint8_t unk135;
        uint8_t unk136;
        int8_t type;
    };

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
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    InstanceData weaponData;
};

namespace ActorUtils
{
    inline bool HasWeaponFlag(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, uint32_t aBit)
    {
        const TESObjectWEAP::InstanceData* data = (const TESObjectWEAP::InstanceData*)arWeapon.instanceData;
        if (data)
            return ((data->flags >> aBit) & 1) != 0;
        return ((((const TESObjectWEAP*)arWeapon.object)->weaponData.flags >> aBit) & 1) != 0;
    }

    int GetAttackAction(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
}

// src: PC_PDB_2019 0x140ca5c10
int ActorUtils::GetAttackAction(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    int action = 0x25;
    const TESObjectWEAP* weapon = (const TESObjectWEAP*)arWeapon.object;
    if (weapon)
    {
        int8_t type = weapon->weaponData.type;
        // Melee types run from -1 (none) to 6 (two-handed axe); everything above is ranged.
        if ((unsigned int)(type + 1) > 7)
        {
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kHoldInputToPowerBit))
                return 0x73;
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kChargingAttackBit))
                return 0x72;
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kAutomaticBit))
                return 0x74;
            if (type == TESObjectWEAP::kGun)
                action = 0x71;
        }
    }
    return action;
}
}   // namespace f4m_140ca5c10

// @f4 0x140ca5cb0
// ActorUtils::GetKeywordForType   actorutils.cpp:291
namespace f4m_140ca5cc0 {
extern "C" void BSTArray_ForEach(void* self, void* arg);
extern "C" uint8_t BGSKeyword_pTypedKeywordsA;

struct Cls_140ca5cc0 {
    void* ptr;
    void* out;
};

extern "C" void* ActorUtils_GetKeywordForType(void* self, int index)
{
    void* result = nullptr;
    Cls_140ca5cc0 local;
    local.ptr = self;
    local.out = &result;
    if (index < 0x13) {
        uint8_t* table = &BGSKeyword_pTypedKeywordsA + static_cast<int64_t>(index) * 0x18;
        BSTArray_ForEach(table, &local);
        return result;
    }
    return nullptr;
}
}   // namespace f4m_140ca5cc0

// @f4 0x140ca5d10
// ActorUtils::ChangeAnimArchetype   actorutils.cpp:311
namespace f4m_140ca5d20 {
class BGSKeyword : public TESForm {};

// The value AIProcess::SetArchetypeChangeType takes; 2 = the anim archetype changed.
enum ArchetypePendingChangeType : unsigned char {};

// IKeywordFormBase's virtual functions (slot 1 is HasKeyword).
class KeywordFormInterface {
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const void *apInstanceData) const;
};

void TESObjectREFR_AddKeyword(TESObjectREFR &arRefr, const BGSKeyword *apKeyword);                       // TESObjectREFR::AddKeyword
void TESObjectREFR_RemoveKeyword(TESObjectREFR &arRefr, const BGSKeyword *apKeyword);                       // TESObjectREFR::RemoveKeyword
void BSTArray_ForEach(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> &arArray, void *apFunctor);
void ActorSounds_UpdateAwakeSound(Actor &arActor);                                                          // ActorSounds::UpdateAwakeSound
void Actor_HandleDefaultAnimationsSwitch(Actor &arActor);                                                          // Actor::HandleDefaultAnimationsSwitch
void Actor_HandleItemEquip(Actor &arActor, bool abAllowCulling);                                      // Actor::HandleItemEquip
void Actor_OnArchetypeChanged(Actor &arActor, const BSFixedString &arName);                              // Actor::OnArchetypeChanged
void AIProcess_SetArchetypeChangeType(AIProcess &arProcess, const ArchetypePendingChangeType &aeChange);          // AIProcess::SetArchetypeChangeType
BSFixedString &BSFixedString_ctor(BSFixedString &arString, const char *apChars);                   // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString &arString);                                                   // BSFixedString::~BSFixedString

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

extern BSTArray<BGSKeyword *, BSTArrayHeapAllocator> DAT_1459da468;

// TESObjectREFR's bytes below its keyword form: TESForm up to 0x20 and the bases that follow it.
// The keyword form itself (IKeywordFormBase) starts at 0x50 and has its own vftable there.
class ActorBelowKeywords {
public:
    virtual ~ActorBelowKeywords();
    unsigned char pad_0008[0x48];
};

class ActorKeywordForm : public ActorBelowKeywords, public KeywordFormInterface {
};

struct FindOwnedKeyword {
    Actor *pActor;
    BGSKeyword **ppFound;
    BSContainer::ForEachResult operator()(BGSKeyword *apKeyword) const
    {
        if (apKeyword && apKeyword->GetFormEditorID() && reinterpret_cast<ActorKeywordForm *>(pActor)->HasKeyword(apKeyword, nullptr)) {
            *ppFound = apKeyword;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

static __forceinline BGSKeyword **FirstItem()
{
    return DAT_1459da468.size == 0 ? 0 : static_cast<BGSKeyword **>(DAT_1459da468.data);
}

static __forceinline BGSKeyword **EndItem()
{
    return DAT_1459da468.size == 0 ? 0 : static_cast<BGSKeyword **>(DAT_1459da468.data) + DAT_1459da468.size;
}

// The game calls ForEach out of line for the first search and has it inlined in the loop.
static __forceinline BGSKeyword *FindArchetype(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BSTArray_ForEach(DAT_1459da468, &finder);
    return pFound;
}

static __forceinline BGSKeyword *FindArchetypeInline(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BGSKeyword **ppItem = FirstItem();
    BGSKeyword **ppEnd = EndItem();
    for (; ppItem != ppEnd; ++ppItem) {
        if (finder(*ppItem) == BSContainer::Stop)
            break;
    }
    return pFound;
}

namespace ActorUtils {
bool ChangeAnimArchetype(Actor &arActor, const BGSKeyword *apKeyword);
}

// src: PC_PDB_2019 0x140ca5d20
bool ActorUtils::ChangeAnimArchetype(Actor &arActor, const BGSKeyword *apKeyword)
{
    bool bResult = false;
    if (!apKeyword || !reinterpret_cast<ActorKeywordForm *>(&arActor)->HasKeyword(apKeyword, nullptr)) {
        BGSKeyword *pCurrent = FindArchetype(arActor);
        BGSKeyword *pPrevious = 0;
        while (pCurrent && pCurrent != pPrevious) {
            TESObjectREFR_RemoveKeyword(arActor, pCurrent);
            pPrevious = pCurrent;
            pCurrent = FindArchetypeInline(arActor);
        }

        if (apKeyword) {
            TESObjectREFR_AddKeyword(arActor, apKeyword);
            BSFixedString name;
            Actor_OnArchetypeChanged(arActor, BSFixedString_ctor(name, apKeyword->GetFormEditorID()));
            BSFixedString_dtor(name);
        }
        ActorSounds_UpdateAwakeSound(arActor);
        if (arActor.pCurrentProcess) {
            ArchetypePendingChangeType eChange = ArchetypePendingChangeType(2);
            AIProcess_SetArchetypeChangeType(*arActor.pCurrentProcess, eChange);
        }
        Actor_HandleDefaultAnimationsSwitch(arActor);
        Actor_HandleItemEquip(arActor, false);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140ca5d20

// @f4 0x140ca5ec0
// ActorUtils::ChangeAnimFlavor   actorutils.cpp:353
namespace f4m_140ca5ed0 {
class Actor;
class AIProcess;
class TBO_InstanceData;

class BGSKeyword : public TESForm {};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
};

enum ArchetypePendingChangeType : unsigned char {};

class AIProcess {
public:
    void SetArchetypeChangeType(const ArchetypePendingChangeType &aeAnimArchetypeChangeType);
};

// The bases of TESObjectREFR between TESForm (0x20) and IKeywordFormBase (0x50), as one block.
class TESObjectREFRBases {
public:
    virtual ~TESObjectREFRBases();
    unsigned char pad_0008[0x28];
};

class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase {
public:
    void RemoveKeyword(const BGSKeyword *apKeyword);
    void AddKeyword(const BGSKeyword *apKeyword);
};

class Actor : public TESObjectREFR {
public:
    unsigned char pad_0058[0x300 - 0x58];
    AIProcess *pCurrentProcess;
    void HandleDefaultAnimationsSwitch();
    void HandleItemEquip(bool aAllowCulling);
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Iterator {
        T *pItem;
        Iterator(T *apItem) : pItem(apItem) {}
        T &operator*() const { return *pItem; }
        Iterator &operator++() { ++pItem; return *this; }
        bool operator!=(const Iterator &arOther) const { return pItem != arOther.pItem; }
    };
    Iterator begin() const { return Iterator(size == 0 ? 0 : static_cast<T *>(data)); }
    Iterator end() const { return Iterator(size == 0 ? 0 : static_cast<T *>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F &arFunctor) const;
};

extern BSTArray<BGSKeyword *, BSTArrayHeapAllocator> DAT_1459da4f8;

struct FindOwnedKeyword {
    Actor *pActor;
    BGSKeyword **ppFound;
    BSContainer::ForEachResult operator()(BGSKeyword *apKeyword) const
    {
        if (apKeyword && apKeyword->GetFormEditorID() && pActor->HasKeyword(apKeyword, 0)) {
            *ppFound = apKeyword;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// The game calls ForEach out of line for the first search and has it inlined in the loop.
static __forceinline BGSKeyword *FindArchetype(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    DAT_1459da4f8.ForEach(finder);
    return pFound;
}

static __forceinline BGSKeyword *FindArchetypeInline(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    for (BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::Iterator it = DAT_1459da4f8.begin(), itEnd = DAT_1459da4f8.end(); it != itEnd; ++it) {
        if (finder(*it) == BSContainer::Stop)
            break;
    }
    return pFound;
}

namespace ActorUtils {
bool ChangeAnimFlavor(Actor &arActor, const BGSKeyword *apKeyword);
}

// src: PC_PDB_2019 0x140ca5ed0
bool ActorUtils::ChangeAnimFlavor(Actor &arActor, const BGSKeyword *apKeyword)
{
    bool bResult = false;
    if (!apKeyword || !arActor.HasKeyword(apKeyword, 0)) {
        BGSKeyword *pCurrent = FindArchetype(arActor);
        BGSKeyword *pPrevious = 0;
        while (pCurrent && pCurrent != pPrevious) {
            arActor.RemoveKeyword(pCurrent);
            pPrevious = pCurrent;
            pCurrent = FindArchetypeInline(arActor);
        }

        if (apKeyword)
            arActor.AddKeyword(apKeyword);
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetArchetypeChangeType(ArchetypePendingChangeType(1));
        arActor.HandleDefaultAnimationsSwitch();
        arActor.HandleItemEquip(false);
        bResult = true;
    }
    return bResult;
}
}   // namespace f4m_140ca5ed0

// @f4 0x140ca63e0
// ActorUtils::CanAlterActorValue   actorutils.cpp:599
namespace f4m_140ca63f0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x170];
    int m170; // +0x170
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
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
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146();
    virtual void vf147();
    virtual void vf148();
    virtual void vf149();
    virtual void vf150();
    virtual void vf151();
    virtual void vf152();
    virtual void vf153();
    virtual void vf154();
    virtual void vf155();
    virtual void vf156();
    virtual void vf157();
    virtual void vf158();
    virtual void vf159();
    virtual void vf160();
    virtual void vf161();
    virtual void vf162();
    virtual void vf163();
    virtual void vf164();
    virtual void vf165();
    virtual void vf166();
    virtual void vf167();
    virtual void vf168();
    virtual void vf169();
    virtual void vf170();
    virtual void vf171();
    virtual void vf172();
    virtual void vf173();
    virtual void vf174();
    virtual void vf175();
    virtual void vf176();
    virtual void vf177();
    virtual void vf178();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void vf183();
    virtual void vf184();
    virtual void vf185();
    virtual void vf186();
    virtual void vf187();
    virtual void vf188();
    virtual void vf189();
    virtual void vf190();
    virtual void vf191();
    virtual unsigned char vf192(unsigned char);
};

struct Object3
{
    uint8_t pad0[0x128];
    void* m128; // +0x128
    uint8_t pad130[0xd8];
    void* m208; // +0x208
};

Object3* BSTSingletonImplicit_QInstance_2();
unsigned char ActorUtils_IsConditionDismembered(void*, void*);

bool ActorUtils_CanAlterActorValue(Object2* apArg1, Object* apArg2)
{
    if (apArg2->m170 == 5)
    {
        if (apArg1->vf192(1) == 0)
        {
            if ((void*)apArg2 != (void*)BSTSingletonImplicit_QInstance_2()->m128 && (void*)apArg2 != (void*)BSTSingletonImplicit_QInstance_2()->m208)
            {
                return ((ActorUtils_IsConditionDismembered(apArg1, apArg2)) == 0);
            }
            if ((ActorUtils_IsConditionDismembered(apArg1, BSTSingletonImplicit_QInstance_2()->m128)) != 0 || (ActorUtils_IsConditionDismembered(apArg1, BSTSingletonImplicit_QInstance_2()->m208)) != 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_140ca63f0

// @f4 0x140ca64a0
// ActorUtils::IsConditionDismembered   actorutils.cpp:620
namespace f4m_140ca64b0 {
struct ExtraDataList_140ca64b0;

struct Owner_140ca64b0
{
    bool (**unk00)(Owner_140ca64b0*, bool);
    uint8_t unk08[0xf8];
    ExtraDataList_140ca64b0* extraData;
};

struct Limb_140ca64b0
{
    uint8_t unk00[0x24];
    uint8_t limb;
};

struct LimbData_140ca64b0
{
    uint8_t unk00[0x20];
    Limb_140ca64b0** limbs;
    uint8_t unk28[8];
    uint32_t count;
};

struct Match_140ca64b0
{
    uint8_t unk00[0x100];
    const void* bound;
};

extern Owner_140ca64b0* TESObjectREFR_pPlayerRefr;

extern "C" LimbData_140ca64b0* ExtraDataList_GetDismembermentExtra(const ExtraDataList_140ca64b0* list);
extern "C" bool ExtraDataList_RemoveDismembermentExtra(ExtraDataList_140ca64b0* list);
extern "C" void* Actor_GetBodyPartData(Owner_140ca64b0* owner);
extern "C" Match_140ca64b0* BGSBodyPartData_GetBodyPart(void* source, uint8_t limb);

bool ActorUtils_IsConditionDismembered(Owner_140ca64b0* owner, const void* tag)
{
    bool found = false;
    LimbData_140ca64b0* limbData = ExtraDataList_GetDismembermentExtra(owner->extraData);
    if (limbData != 0)
    {
        if (owner == TESObjectREFR_pPlayerRefr && !owner->unk00[192](owner, false))
        {
            ExtraDataList_RemoveDismembermentExtra(owner->extraData);
        }
        else if (limbData->count > 0)
        {
            void* source = Actor_GetBodyPartData(owner);
            if (source != 0)
            {
                for (uint32_t i = 0; i < limbData->count && !found; ++i)
                {
                    Limb_140ca64b0* limb = limbData->limbs[i];
                    Match_140ca64b0* match = BGSBodyPartData_GetBodyPart(source, limb->limb);
                    found = match != 0 && match->bound == tag;
                }
            }
        }
    }
    return found;
}
}   // namespace f4m_140ca64b0

// @f4 0x140ca6730
// ActorUtils::GetDrawnWeaponWeight   actorutils.cpp:717
namespace f4m_140ca6740 {
struct Object
{
    uint8_t unknown000[0x134];
    uint32_t unknown134;
    uint8_t unknown138[0x1c8];
    void* unknown300;
};

void AIProcess_ForEachEquippedItem(void* target, uint8_t index, float*** result);

float ActorUtils_GetDrawnWeaponWeight(Object* object)
{
    float result = 0.0f;
    if (object->unknown300 != 0)
    {
        int32_t state = (object->unknown134 >> 1) & 7;
        if (state >= 3)
        {
            float* value = &result;
            float** values = &value;
            AIProcess_ForEachEquippedItem(object->unknown300, 0x2b, &values);
        }
    }
    return result;
}
}   // namespace f4m_140ca6740

// @f4 0x140ca6a90
// ActorUtils::GetActorBoundLocation   actorutils.cpp:853
namespace f4m_140ca6aa0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    void SetVector(__m128 point) { _mm_store_ps(&x, point); }
    __m128 GetVector() const { return _mm_load_ps(&x); }
};

class TESObjectREFR {
public:
    float GetScale() const;
    const NiPoint3A& GetPosition() const { return position; }

    const NiPoint3& QueryBoundMax(NiPoint3& result) const { return dispatch->getBoundMax(this, result); }
    const NiPoint3& QueryBoundMin(NiPoint3& result) const { return dispatch->getBoundMin(this, result); }

private:
    struct Dispatch {
        void* precedingBounds[0x498 / sizeof(void*)];
        const NiPoint3& (*getBoundMin)(const TESObjectREFR*, NiPoint3&);
        const NiPoint3& (*getBoundMax)(const TESObjectREFR*, NiPoint3&);
    };
    const Dispatch* dispatch;
    unsigned char precedingPosition[0xc8];
    NiPoint3A position;
};

class Actor : public TESObjectREFR {
public:
    NiPoint3& GetActorRotation(NiPoint3& rotation) const;
};

namespace ActorUtils {
void ApplyActorRotation(const NiPoint3& rotation, NiPoint3& position);

// src: PC_PDB_2019 0x140ca6aa0
float GetActorBoundLocation(const Actor& actor, NiPoint3& position)
{
    NiPoint3 bound;
    const NiPoint3A maximum(actor.QueryBoundMax(bound));
    const NiPoint3A minimum(actor.QueryBoundMin(bound));
    NiPoint3A center;
    const float scale = actor.GetScale();
    const __m128 bottom = minimum.GetVector();
    const __m128 top = maximum.GetVector();
    const __m128 dimensions = _mm_sub_ps(top, bottom);
    const float width = _mm_cvtss_f32(dimensions);
    const float length = _mm_cvtss_f32(_mm_shuffle_ps(dimensions, dimensions, _MM_SHUFFLE(1, 1, 1, 1)));
    const float diameter = width > length ? width : length;
    center.SetVector(_mm_mul_ps(_mm_mul_ps(_mm_add_ps(top, bottom), _mm_set1_ps(0.5f)),
                               _mm_set1_ps(scale)));
    NiPoint3 rotation;
    ApplyActorRotation(actor.GetActorRotation(rotation), center);
    center.z = 0.0f;
    const __m128 location = _mm_add_ps(actor.GetPosition().GetVector(), center.GetVector());
    position.x = _mm_cvtss_f32(location);
    position.y = _mm_cvtss_f32(_mm_shuffle_ps(location, location, _MM_SHUFFLE(1, 1, 1, 1)));
    position.z = _mm_cvtss_f32(_mm_shuffle_ps(location, location, _MM_SHUFFLE(2, 2, 2, 2)));
    return diameter * 0.5f * scale;
}
}
}   // namespace f4m_140ca6aa0

// @f4 0x140ca6d80
// ActorUtils::ShouldRedressForObject   actorutils.cpp:876
namespace f4m_140ca6d90 {
struct InventoryForm
{
    void* vtable;
    uint64_t formState;
    uint32_t flags;
    uint32_t formId;
    uint16_t formVersion;
    uint8_t formType;
};

struct InventoryRules
{
    uint8_t ruleState[0x1c0];
    uint32_t keywordId;
};

struct InventoryMenu
{
    uint8_t menuState[0x418];
    InventoryRules* rules;
};

bool Actor_IsInActiveCombat(InventoryMenu* menu);
bool TESObjectARMO_GetShield(InventoryForm* form, uint32_t keywordId);

bool ActorUtils_ShouldRedressForObject(InventoryMenu* menu, InventoryForm* form)
{
    if (Actor_IsInActiveCombat(menu))
    {
        if (form->formType == 0x1d && !TESObjectARMO_GetShield(form, menu->rules->keywordId))
            return true;
    }
    else
    {
        const uint32_t formType = form->formType;
        if (formType == 29 || formType == 34 || formType == 43 || formType == 44)
            return true;
    }
    return false;
}
}   // namespace f4m_140ca6d90

// @f4 0x140ca7010
// ActorUtils::FixupCollisionForLandedFlyingActor   actorutils.cpp:1026
namespace f4m_140ca7020 {
// ActorUtils_FixupCollisionForLandedFlyingActor: when the character is eligible and has a free controller, tries to move it to
// its current position scaled into world units; on failure flags it (0x20000) and returns
// false. Returns true in every other case.

extern __m128 vHk2BSScaleSC_f;

struct MoveFlags
{
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct MoveController
{
    int hknpCharacterContext_getState();
};

class MovableCharacter
{
public:
    bool ActorUtils_FixupCollisionForLandedFlyingActor();
    bool Actor_DoesFly();
    MovableCharacter* Actor_GetCharController();
    bool bhkCharacterController_CheckGoodPos(__m128* a_position, MoveFlags* a_flags, int a_unk);

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __m128* GetPosition(__m128* a_out, bool a_world);

    unsigned char pad08[0x298];
    MoveController controller;
    unsigned char pad2a1[0x5f];
    unsigned int flags;
};

bool MovableCharacter::ActorUtils_FixupCollisionForLandedFlyingActor()
{
    if (Actor_DoesFly()) {
        MovableCharacter* actor = Actor_GetCharController();
        if (actor && actor->controller.hknpCharacterContext_getState() == 0) {
            MoveFlags moveFlags;
            moveFlags.a = 0;
            moveFlags.b = 0;
            moveFlags.c = 1;
            moveFlags.d = 1;
            moveFlags.e = 0;
            __m128 position;
            actor->GetPosition(&position, true);
            __m128 scaled = _mm_mul_ps(vHk2BSScaleSC_f, position);
            if (!actor->bhkCharacterController_CheckGoodPos(&scaled, &moveFlags, 0)) {
                actor->flags |= 0x20000;
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_140ca7020

// @f4 0x140ca7120
// ActorUtils::ArmorRatingVisitorBase::operator()   actorutils.cpp:987
namespace f4m_140ca7130 {
class TESForm;
class Actor;
class ExtraDataList;

class TBO_InstanceData {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  volatile long uiRefCount;
  char cData[0x48];
  unsigned short usRating;
};

class TESObjectARMO {
public:
  void *vtbl;
  char cFormData[0x12];
  unsigned char cFormType;
  char cArmorData[0x289];
  unsigned short usRating;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    char cRefCount[0x10];
    Stack *spNextStack;
    ExtraDataList *spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
    ExtraDataList *GetExtra() const { return spExtra; }
    bool IsEquipped() const { return (usFlags & 7) != 0; }
  };
  TESObjectARMO *pObject;
  Stack *spStackData;
  template <class Visitor> void VisitStacks(Visitor &arVisitor) const {
    const Stack *pStack = spStackData;
    bool bMore;
    do {
      if (!pStack)
        break;
      bMore = arVisitor(pStack);
      pStack = pStack->spNextStack;
    } while (bMore);
  }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pData = spInstanceData;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
      pData->DeleteThis(1);
  }
};

extern const BGSInventoryItem::Stack *BGSInventoryItem_GetStackAt(const BGSInventoryItem *self, unsigned int auiIndex) throw();
extern TBO_InstanceData *ExtraDataList_GetInstanceData(const ExtraDataList *self) throw();
extern float ExtraDataList_GetHealthPerc(const ExtraDataList *self) throw();
extern float GamePlayFormulas_CalculateItemHealthArmorBonus(float afItemHealth, const TESObjectARMO *apArmor, const TBO_InstanceData *apData) throw();
extern bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor *apActor, ...) throw();

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace ActorUtils {
class ArmorRatingVisitorBase {
public:
  virtual bool ShouldVisit(const TESObjectARMO *apArmor);
  virtual void PostVisit(const TESObjectARMO *apArmor);
  bool CallShouldVisit(const TESObjectARMO *apArmor) throw() { return ShouldVisit(apArmor); }
  void CallPostVisit(const TESObjectARMO *apArmor) throw() { PostVisit(apArmor); }
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem, unsigned int auiStackID);

  const Actor &rActor;
  float fRating;
  float fArmorPerks;
  bool bCheckEquipped;
};

// src: PC_PDB_2019 0x140ca7130
BSContainer::ForEachResult ArmorRatingVisitorBase::operator()(const BGSInventoryItem &arItem,
                                                              unsigned int auiStackID) {
  TESObjectARMO *pArmor = arItem.pObject;
  if (pArmor && pArmor->cFormType == 0x1d && CallShouldVisit(pArmor)) {
    const BGSInventoryItem::Stack *pcurrentStack = 0;
    if (auiStackID == 0xFFFFFFFF) {
      auto kFindStack = [&](const BGSInventoryItem::Stack *apStack) -> bool {
        pcurrentStack = (!bCheckEquipped || apStack->IsEquipped()) ? apStack : 0;
        return pcurrentStack == 0;
      };
      arItem.VisitStacks(kFindStack);
    } else {
      pcurrentStack = BGSInventoryItem_GetStackAt(&arItem, auiStackID);
    }
    TBO_InstanceData *pData = pcurrentStack ? ExtraDataList_GetInstanceData(pcurrentStack->spExtra) : 0;
    float fvalue = -1.0f;
    ExtraDataList *pExtra = arItem.spStackData->spExtra;
    float fHealth = ExtraDataList_GetHealthPerc(pExtra);
    float fBonus = GamePlayFormulas_CalculateItemHealthArmorBonus(fHealth > 1.0f ? fHealth : 1.0f, pArmor, ExtraDataList_GetInstanceData(pExtra));
    float fRaw = ((pData ? pData->usRating : pArmor->usRating) + fBonus) * fArmorPerks;
    float fRounded = (float)(int)fRaw;
    fvalue = fRounded - fRaw >= 0.0f ? fRounded : fRounded + 1.0f;
    Actor *pActor = const_cast<Actor *>(&rActor);
    BGSObjectInstance instance((TESForm *)pArmor, ExtraDataList_GetInstanceData(arItem.spStackData->GetExtra()));
    BGSEntryPoint_HandleEntryPoint(0x55, pActor, &instance, &fvalue);
    fRating += fvalue;
    CallPostVisit(pArmor);
  }
  return BSContainer::kContinue;
}
}
}   // namespace f4m_140ca7130

// @f4 0x140ca7330
// <lambda_a3416aed977a2e02e8328a448ae15df9>::operator()   aiprocess.h:1380
namespace f4m_140ca7340 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_a3416aed_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140ca7340

// @f4 0x140ca7360
// <lambda_fb3c154529d49a63b91ddf45b72bfe3c>::operator()   aiprocess.h:1395
namespace f4m_140ca7370 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_fb3c1545_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140ca7370

// @f4 0x140ca73a0
// <lambda_006c0694a676c5a94e3692aca0f740a2>::operator()   actorutils.cpp:295
namespace f4m_140ca73b0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_006c0694_op_call(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg1);
        char* result2 = (*reinterpret_cast<char* (***)(char*)>(arg1))[58](arg1);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            char* value4 = *reinterpret_cast<char**>((value3 + 0x50));
            uint8_t result5 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value3 + 0x50)))[1]((value3 + 0x50), arg1, 0);
            if (result5 != 0) {
                char* value6 = *reinterpret_cast<char**>((arg0 + 0x8));
                *reinterpret_cast<char**>(value6) = arg1;
            }
        }
    }
    char* value9 = *reinterpret_cast<char**>((arg0 + 0x8));
    char* value10 = *reinterpret_cast<char**>(value9);
    bool value11 = value10 == 0;
    return value11;
}
}   // namespace f4m_140ca73b0

// @f4 0x140ca7550
// <lambda_5dbedc482833643740717a36158b5ca9>::operator()   actorutils.cpp:496
namespace f4m_140ca7560 {
class Handler_140ca7560
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void Apply(void* target, float amount);
};

struct Source_140ca7560
{
    char pad00[0x20];
    void* target; // +0x20

    void* QTarget() const;
};

inline void* Source_140ca7560::QTarget() const
{
    return target;
}

struct Manager_140ca7560
{
    char pad00[0x58];
    Handler_140ca7560 handler; // +0x58
};

struct Owner_140ca7560
{
    Manager_140ca7560* manager; // +0x0

    int operator()(Source_140ca7560* apDamageType, int aiValue);
};

// src: PC_PDB_2019 0x140ca7560
int Owner_140ca7560::operator()(Source_140ca7560* apDamageType, int aiValue)
{
    void* target = apDamageType ? apDamageType->QTarget() : NULL;
    if (target && aiValue)
        manager->handler.Apply(target, (float)aiValue);
    return true;
}
}   // namespace f4m_140ca7560

// @f4 0x140ca75a0
// <lambda_27bc849bf83487534e69d815f15935f4>::operator()   actorutils.cpp:509
namespace f4m_140ca75b0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_27bc849b_op_call(char* arg0, char* arg1, void* arg2, void* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    float value2 = *reinterpret_cast<float*>((arg1 + 0x8));
    char* value3 = *reinterpret_cast<char**>(arg1);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x58));
    (*reinterpret_cast<void (***)(char*, char*, float, void*)>((value1 + 0x58)))[5]((value1 + 0x58), value3, value2, arg3);
    return 1;
}
}   // namespace f4m_140ca75b0

// @f4 0x140ca75f0
// <lambda_f91bca496021fca2410ebaf642225d41>::operator()   actorutils.cpp:662
namespace f4m_140ca7600 {
extern "C" bool BGSEquipSlot_ConditionRequired(void* self, void* arg);
extern "C" void ActorEquipManager_UnequipSlot(void* a, void* b, void* c, bool d, bool e);
extern "C" void* DAT_1459d75c8;

struct Cls_140ca7600 {
    void* unk00;
    void* unk08;
};

extern "C" uint32_t lambda_f91bca49_op_call(Cls_140ca7600* self, void* arg)
{
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg) + 0x10);
    void* rdx = self->unk00;
    if (BGSEquipSlot_ConditionRequired(rdi, rdx)) {
        ActorEquipManager_UnequipSlot(DAT_1459d75c8, self->unk08, rdi, true, false);
        return 0;
    }
    return 1;
}
}   // namespace f4m_140ca7600

// @f4 0x140ca7660
// <lambda_1d0727b0e7c2bdc54c2262a2e0b43451>::operator()   actorutils.cpp:680
namespace f4m_140ca7670 {
struct Resolver_140ca7670;

struct Node_140ca7670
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
    virtual Resolver_140ca7670* unk2b8();

    uint8_t unk08Bytes[0x12];        
    uint8_t kind;                    
};

struct Context_140ca7670
{
    Node_140ca7670* node;            
};

struct Source_140ca7670
{
    void* unk00;                     
};

struct Info_140ca7670
{
    void* unk00;                     
    union {
        uint16_t unk08;              
        void* unk08Ptr;              
    };
    Node_140ca7670* unk10;           
    void* unk18;                     
};

struct Resolver_140ca7670
{
    uint64_t unk00[7];               
    void* unk38;                     
    uint64_t unk40[0xf];             
    void* unkB8;                     
};

void BGSInventoryItem_ForEachStack(Context_140ca7670* context, Info_140ca7670* info);
Resolver_140ca7670* BGSInventoryItem_GetInstanceData(Context_140ca7670* context, uint16_t index);
void BGSTypedFormValuePair_ForEachPair(Info_140ca7670* info, void* target);
void BGSTypedFormValuePair_ForEachPair_2(Info_140ca7670* info, void* target);

int lambda_1d0727b0_op_call(Source_140ca7670* source, Context_140ca7670* context)
{
    Node_140ca7670* node = context->node;
    if (node == 0)
        return 1;

    Info_140ca7670 info;
    bool flag;

    uint8_t kind = node->kind;
    if (kind == 0x1d)
    {
        info.unk00 = 0;
        info.unk08 = 0;
        info.unk10 = node;
        info.unk18 = 0;
        BGSInventoryItem_ForEachStack(context, &info);

        Resolver_140ca7670* __restrict resolved = BGSInventoryItem_GetInstanceData(context, info.unk08);
        if (resolved == 0)
            resolved = node->unk2b8();

        flag = true;
        if (resolved != 0)
        {
            info.unk00 = source->unk00;
            info.unk08Ptr = &flag;
            BGSTypedFormValuePair_ForEachPair(&info, resolved->unk38);
        }
    }
    else if (kind == 0x2b)
    {
        info.unk00 = 0;
        info.unk08 = 0;
        info.unk10 = node;
        info.unk18 = 0;
        BGSInventoryItem_ForEachStack(context, &info);

        Resolver_140ca7670* __restrict resolved = BGSInventoryItem_GetInstanceData(context, info.unk08);
        if (resolved == 0)
            resolved = node->unk2b8();

        flag = true;
        if (resolved != 0)
        {
            info.unk00 = source->unk00;
            info.unk08Ptr = &flag;
            BGSTypedFormValuePair_ForEachPair_2(&info, resolved->unkB8);
        }
    }

    return 1;
}
}   // namespace f4m_140ca7670

// @f4 0x140ca7850
// <lambda_8a2e8a6b82010ce1ba094eafc76481b5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca7860 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8a2e8a6b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca7860

// @f4 0x140ca78d0
// <lambda_e7c4731da091af7d115c346ea72e1a91>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca78e0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_e7c4731d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca78e0

// @f4 0x140ca7980
// <lambda_8e5e8c47d6e1af6d18a78b272593f9f8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca7990 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8e5e8c47_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ca7990

// @f4 0x140ca79d0
// <lambda_8e5e8c47d6e1af6d18a78b272593f9f8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca79e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8e5e8c47(ManagedObject* const& object)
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
}   // namespace f4m_140ca79e0

// @f4 0x140ca7a50
// <lambda_3790b1fb5ac61c51efe66ea7d40f4b7f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca7a60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_3790b1fb_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ca7a60

// @f4 0x140ca7a70
// <lambda_3790b1fb5ac61c51efe66ea7d40f4b7f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca7a80 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_3790b1fb(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ca7a80

// @f4 0x140ca7b10
// <lambda_44f92950abcb1f6c452da114d703c4d4>::operator()   aiprocess.h:1441
namespace f4m_140ca7b20 {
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
int lambda_44f92950_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140ca7b20

// @f4 0x140ca7b50
// <lambda_f26f4973ca566441d8823a9d48a5976e>::operator()   aiprocess.h:1453
namespace f4m_140ca7b60 {
void BSTArray_Add_2(void* apArg1);

int lambda_f26f4973_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140ca7b60

// @f4 0x140ca7b80
// <lambda_b7a29f161024c07807026a576a08c40a>::operator()   tesobjectrefr.h:1062
namespace f4m_140ca7b90 {
uint64_t BGSInventoryItem_IsEquipped(uint64_t, uint32_t);
uint64_t BGSInventoryItem_GetInstanceData(uint64_t, uint32_t);
uint64_t BGSTypedFormValuePair_ForEachPair_3(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback140ca7b90_49)(uint64_t);

uint32_t lambda_b7a29f16_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult211 = BGSInventoryItem_IsEquipped(arg2, 0);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arg2);
        if (!(value381 == 0)) {
            const uint8_t value461 = *reinterpret_cast<const uint8_t*>(value381 + 0x1a);
            if (!(value461 != 0x1d)) {
                const uint64_t callResult571 = BGSInventoryItem_GetInstanceData(arg2, 0);
                if (callResult571 != 0) {
                    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(callResult571 + 0x30);
                    const uint64_t callResult911 = BGSTypedFormValuePair_ForEachPair_3(value301, value841);
                } else {
                    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value381);
                    const uint64_t callResult731 = (*reinterpret_cast<const MemberCallback140ca7b90_49*>(value671 + 0x2b8))(value381);
                    if (!(callResult731 == 0)) {
                        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(callResult731 + 0x30);
                        const uint64_t callResult911 = BGSTypedFormValuePair_ForEachPair_3(value301, value841);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ca7b90

// @f4 0x140ca7c20
// <lambda_bfa7a2eba363f91e3ad909e1a466f459>::operator()   tesobjectrefr.h:1062
namespace f4m_140ca7c30 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int DamageResistanceCollector_op_call(void*, void*);
int lambda_bfa7a2eb_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return DamageResistanceCollector_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140ca7c30

// @f4 0x140ca7c90
// <lambda_a2a3701dddf765035b85d4cc8f7f87d3>::operator()   actorutils.h:61
namespace f4m_140ca7ca0 {
extern "C" {
    extern float DAT_142c48d60;
    extern float DAT_142c4b1f0;
}

struct FUN_140ca7ca0_Inner {
    uint8_t unk00[0x58];
};

struct FUN_140ca7ca0_Outer {
    FUN_140ca7ca0_Inner* inner;
    uint8_t* flag;
};

struct FUN_140ca7ca0_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*FUN_140ca7ca0_VFunc)(void*, int, FUN_140ca7ca0_Target*, float);

extern "C" int32_t lambda_a2a3701d_op_call(FUN_140ca7ca0_Outer* self, FUN_140ca7ca0_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = DAT_142c48d60;
        } else {
            scale = DAT_142c4b1f0;
        }
        FUN_140ca7ca0_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        FUN_140ca7ca0_VFunc func = reinterpret_cast<FUN_140ca7ca0_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace f4m_140ca7ca0

// @f4 0x140ca7d20
// <lambda_acc8e3ff7aa412f429726af32845299c>::operator()   actorutils.h:61
namespace f4m_140ca7d30 {
extern "C" {
    extern float DAT_142c48d60;
    extern float DAT_142c4b1f0;
}

struct FUN_140ca7ca0_Inner {
    uint8_t unk00[0x58];
};

struct FUN_140ca7ca0_Outer {
    FUN_140ca7ca0_Inner* inner;
    uint8_t* flag;
};

struct FUN_140ca7ca0_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*FUN_140ca7ca0_VFunc)(void*, int, FUN_140ca7ca0_Target*, float);

extern "C" int32_t lambda_acc8e3ff_op_call(FUN_140ca7ca0_Outer* self, FUN_140ca7ca0_Target* target, uint32_t count)
{
    if (target != nullptr && target->type == 0x62 && count != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = DAT_142c48d60;
        } else {
            scale = DAT_142c4b1f0;
        }
        FUN_140ca7ca0_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        FUN_140ca7ca0_VFunc func = reinterpret_cast<FUN_140ca7ca0_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(count)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, target, value);
    }
    return 1;
}
}   // namespace f4m_140ca7d30

// @f4 0x140ca7da0
// <lambda_ba7236887239279fc6acdb9a49024a12>::operator()   tesobjectrefr.h:1072
namespace f4m_140ca7db0 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_1d0727b0_op_call(void*, void*);
int lambda_ba723688_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_1d0727b0_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140ca7db0

// @f4 0x140ca7e90
// <lambda_cc3b6c6fa12f5eadcf08197f0bb43384>::operator()   aiprocess.h:1441
namespace f4m_140ca7ea0 {
struct Form_140ca7ea0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140ca7ea0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140ca7ea0** form);

struct Functor_140ca7ea0
{
    const uint8_t* formType;
    Collector_140ca7ea0** collector;

    uint32_t operator()(Form_140ca7ea0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_cc3b6c6f_op_call(Functor_140ca7ea0* self, Form_140ca7ea0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140ca7ea0

// @f4 0x140ca7f20
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::Add<ActorValueInfo const &,float>   bstobjectarena.h:207
namespace f4m_140ca7f30 {
extern "C" void* BSTObjectArena_Reserve(void* self);

struct Node_140ca7f30 {
    void* unk00;
    float unk08;
};

extern "C" uint32_t BSTObjectArena_Add(void* self, void* arg, float value)
{
    Node_140ca7f30* node = static_cast<Node_140ca7f30*>(BSTObjectArena_Reserve(self));
    if (node != nullptr) {
        node->unk08 = value;
        node->unk00 = arg;
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) - 1;
}
}   // namespace f4m_140ca7f30

// @f4 0x140ca7f60
// BSCRC32::CRC<BGSDamageType const *>   bscrc32.h:107
namespace f4m_140ca7f70 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140ca7f70

// @f4 0x140ca7f80
// BSCRC32::CRC<BGSDamageType const *>   bscrc32.h:96
namespace f4m_140ca7f90 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t seed, uint32_t count)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *source, seed);
    return hash;
}
}   // namespace f4m_140ca7f90

// @f4 0x140ca7fa0
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::CopyTo<EquippedItem,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_140ca7fb0 {
class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSObjectInstance; operator= is out of line, BGSObjectInstance_op_assign)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// src: RTTI (EquippedItemData)
class EquippedItemData : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arPointer)
    {
        if (m_pObject != arPointer.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arPointer.m_pObject;
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (EquippedItem)
class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    NiPointer<EquippedItemData> data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        const T* pItem;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiCount);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->capacity;
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }

    // Copies the items into arDestArray, assigning over the items it already has.
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.size >= size)
        {
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.GetData()[uiIndex++] = *it;
            arDestArray.SetSize(size);
            bResult = true;
        }
        else if (arDestArray.Reserve(size))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            {
                if (uiIndex < uiDestSize)
                    arDestArray.GetData()[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
        return bResult;
    }
};

// src: PC_PDB_2019 0x140ca7fb0
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::CopyTo<EquippedItem, BSScrapArrayAllocator>(BSTArray<EquippedItem, BSScrapArrayAllocator>&) const;
}   // namespace f4m_140ca7fb0

// @f4 0x140ca8160
// BSTArray<BGSKeyword *,BSTArrayHeapAllocator>::ForEach<<lambda_006c0694a676c5a94e3692aca0f740a2> >   bstarray.h:700
namespace f4m_140ca8170 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Form base: the first 58 virtual slots are not used here.
class TESForm
{
public:
    virtual void FormVirtual00();
    virtual void FormVirtual01();
    virtual void FormVirtual02();
    virtual void FormVirtual03();
    virtual void FormVirtual04();
    virtual void FormVirtual05();
    virtual void FormVirtual06();
    virtual void FormVirtual07();
    virtual void FormVirtual08();
    virtual void FormVirtual09();
    virtual void FormVirtual10();
    virtual void FormVirtual11();
    virtual void FormVirtual12();
    virtual void FormVirtual13();
    virtual void FormVirtual14();
    virtual void FormVirtual15();
    virtual void FormVirtual16();
    virtual void FormVirtual17();
    virtual void FormVirtual18();
    virtual void FormVirtual19();
    virtual void FormVirtual20();
    virtual void FormVirtual21();
    virtual void FormVirtual22();
    virtual void FormVirtual23();
    virtual void FormVirtual24();
    virtual void FormVirtual25();
    virtual void FormVirtual26();
    virtual void FormVirtual27();
    virtual void FormVirtual28();
    virtual void FormVirtual29();
    virtual void FormVirtual30();
    virtual void FormVirtual31();
    virtual void FormVirtual32();
    virtual void FormVirtual33();
    virtual void FormVirtual34();
    virtual void FormVirtual35();
    virtual void FormVirtual36();
    virtual void FormVirtual37();
    virtual void FormVirtual38();
    virtual void FormVirtual39();
    virtual void FormVirtual40();
    virtual void FormVirtual41();
    virtual void FormVirtual42();
    virtual void FormVirtual43();
    virtual void FormVirtual44();
    virtual void FormVirtual45();
    virtual void FormVirtual46();
    virtual void FormVirtual47();
    virtual void FormVirtual48();
    virtual void FormVirtual49();
    virtual void FormVirtual50();
    virtual void FormVirtual51();
    virtual void FormVirtual52();
    virtual void FormVirtual53();
    virtual void FormVirtual54();
    virtual void FormVirtual55();
    virtual void FormVirtual56();
    virtual void FormVirtual57();
    virtual void* GetPrimaryKeywordForm();
};

class BGSKeyword : public TESForm
{
};

// Interface that answers whether a keyword is present.
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apCache) const;
};

// Owner whose keyword form sits at +0x50.
struct KeywordOwner
{
    uint8_t pad00[0x50];
    BGSKeywordForm keywordForm;
};

// The closure that records the first keyword the owner has.
struct FindOwnedKeyword
{
    KeywordOwner* pOwner;
    BGSKeyword** ppFound;

    BSContainer::ForEachResult operator()(BGSKeyword* const& rpKeyword) const
    {
        BGSKeyword* pKeyword = rpKeyword;
        if (pKeyword && pKeyword->GetPrimaryKeywordForm() && pOwner->keywordForm.HasKeyword(pKeyword, 0))
            *ppFound = pKeyword;
        return static_cast<BSContainer::ForEachResult>(*ppFound == 0);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ca8170
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSKeyword*, BSTArrayHeapAllocator>::ForEach<FindOwnedKeyword>(const FindOwnedKeyword& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSKeyword* const& rpKeyword : *this)
    {
        eResult = functor(rpKeyword);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_140ca8170

// @f4 0x140ca8220
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::ForEach<<lambda_27bc849bf83487534e69d815f15935f4> >   bstobjectarena.h:401
namespace f4m_140ca8230 {
struct Cls_140ca8230 {
    uint8_t unk00[8];
    uint8_t* unk08;
    uint8_t unk10[0x20];
    uint8_t* unk30;
    uint32_t unk38;
};

struct Item_140ca8230 {
    void* unk00;
    uint32_t unk08;
};

extern "C" int BSTObjectArena_ForEach(Cls_140ca8230* self, void* arg)
{
    uint8_t* rbx = self->unk08;
    uint32_t esi = self->unk38;
    Item_140ca8230* rdi = reinterpret_cast<Item_140ca8230*>(self->unk30);
    uint8_t* rbp = rbx + 0x200;
    void* r14 = arg;
    if (esi != 0) {
        do {
            void** rcx = *reinterpret_cast<void***>(r14);
            void* rdx = rdi->unk00;
            float xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rdi) + 8);
            void** vtbl = reinterpret_cast<void**>(rcx[0xb]);
            void* obj = reinterpret_cast<uint8_t*>(rcx) + 0x58;
            --esi;
            reinterpret_cast<void(*)(void*, void*, float)>(vtbl[5])(obj, rdx, xmm2);
            rdi = reinterpret_cast<Item_140ca8230*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
            if (reinterpret_cast<uint8_t*>(rdi) >= rbp) {
                rbx = *reinterpret_cast<uint8_t**>(rbx + 0x200);
                if (rbx != nullptr) {
                    rdi = reinterpret_cast<Item_140ca8230*>(rbx);
                    rbp = rbx + 0x200;
                }
            }
        } while (esi != 0);
    }
    return 1;
}
}   // namespace f4m_140ca8230

// @f4 0x140ca8690
// BGSInventoryList::ForEach<<lambda_bfa7a2eba363f91e3ad909e1a466f459> >   bgsinventorylist.h:151
namespace f4m_140ca86a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140ca86a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140ca86a0* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140ca86a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140ca86a0 {
    explicit ReadLockGuard140ca86a0(ReadWriteLock140ca86a0* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140ca86a0() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140ca86a0* lock;
};

struct Collection140ca86a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140ca86a0 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection140ca86a0::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140ca86a0 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_140ca86a0

// @f4 0x140ca86e0
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_dfefadc81debdb4370c15d366ce80547> >   bstarray.h:712
namespace f4m_140ca86f0 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_ForEach_3(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140ca86f0

// @f4 0x140ca8860
// BGSEquipSlot::ForEachBaseSlot<<lambda_e417bb30ecbf66ada6c44cfca3156b7e>,<lambda_821a44ef78a2f487574bb14356452e0f> >   bgsequipslot.h:126
namespace f4m_140ca8870 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140ca8870

// @f4 0x140ca8930
// TESObjectARMO::InstanceData::ForEachDamageType<`anonymous namespace'::DamageResistanceCollector>   tesobjectarmo.h:129
namespace f4m_140ca8940 {
// src: PC_PDB_2019 (BGSDamageType, a form of type 0xc)
class BGSDamageType : public TESForm
{
};

// src: PC_PDB_2019 (BSTTuple<T1, T2>: a pair)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }
};

// src: PC_PDB_2019 (TESObjectARMO::InstanceData: the damage types with their values at 0x30; other fields assumed)
struct TESObjectARMOInstanceData
{
    char cInstanceData[0x30];
    BSTArray<BSTTuple<BGSDamageType*, unsigned int> >* pDamageTypes;   // 0x30
};

namespace
{
    // src: PC_PDB_2019 (DamageResistanceCollector: sums the values of the damage types; fields assumed)
    struct DamageResistanceCollector
    {
        void operator()(const BGSDamageType* apDamageType, unsigned int auiValue)
        {
            if (apDamageType->cFormType == 0xc)   // a damage type
                fResistance += auiValue;
        }

        void* pUnknown00;
        float fResistance;   // 0x08
    };
}

namespace
{
    // Passes an entry to the caller's functor when it has a damage type and a value.
    template <class F>
    struct DamageTypeVisitor
    {
        explicit DamageTypeVisitor(F& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const BSTTuple<BGSDamageType*, unsigned int>& arEntry)
        {
            BGSDamageType* const pDamageType = arEntry.first;
            const unsigned int uiValue = arEntry.second;
            if (pDamageType && uiValue)
                rFunctor(pDamageType, uiValue);
            return BSContainer::Continue;
        }

        F& rFunctor;
    };
}

// TESObjectARMO::InstanceData::ForEachDamageType<DamageResistanceCollector> (the instance data is its first
// parameter): passes each damage type that has a value to the functor.
// src: PC_PDB_2019 0x140ca8940
void TESObjectARMO_InstanceData_ForEachDamageType(const TESObjectARMOInstanceData* apInstanceData, DamageResistanceCollector& arFunc)
{
    if (apInstanceData->pDamageTypes)
    {
        DamageTypeVisitor<DamageResistanceCollector> kVisitor(arFunc);
        apInstanceData->pDamageTypes->ForEach(kVisitor);
    }
}
}   // namespace f4m_140ca8940

// @f4 0x140ca89a0
// TESObjectARMO::InstanceData::ForEachDamageType<`anonymous namespace'::ResistanceCollection>   tesobjectarmo.h:129
namespace f4m_140ca89b0 {
struct Obj {
    char m_pad_0[0x30];
    void* m_v;
};

extern "C" void BGSTypedFormValuePair_ForEachPair_3(unsigned __int64, void*);
void TESObjectARMO_InstanceData_ForEachDamageType_2(Obj* self, unsigned __int64 a) { BGSTypedFormValuePair_ForEachPair_3(a, self->m_v); }
}   // namespace f4m_140ca89b0

// @f4 0x140ca89b0
// TESObjectREFR::ForEachEquippedItem<`anonymous namespace'::DamageResistanceCollector>   tesobjectrefr.h:1058
namespace f4m_140ca89c0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140ca89c0 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock140ca89c0* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock140ca89c0* lock) throw();

struct ReadLockGuard140ca89c0 {
    EntryLock140ca89c0* lock;
    ReadLockGuard140ca89c0(EntryLock140ca89c0* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140ca89c0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140ca89c0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140ca89c0 {
    uint8_t unk00[0x58];
    Entry140ca89c0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140ca89c0 lock;

    inline Entry140ca89c0* Begin() { return !count ? 0 : entries; }
    inline Entry140ca89c0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140ca89c0 {
    uint8_t unk00[0xf8];
    EntryList140ca89c0* list;
};

struct EntryVisitor140ca89c0;

bool BGSInventoryItem_IsEquipped(Entry140ca89c0* entry, void* filter) throw();
uint32_t DamageResistanceCollector_op_call(EntryVisitor140ca89c0* visitor, Entry140ca89c0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140ca89c0(EntryOwner140ca89c0* owner, EntryVisitor140ca89c0* visitor)
{
    EntryList140ca89c0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140ca89c0 guard(&list->lock);
    struct { Entry140ca89c0* p; } it;
    it.p = list->Begin();
    Entry140ca89c0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (DamageResistanceCollector_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140ca89c0

// @f4 0x140ca8a60
// TESObjectREFR::ForEachEquippedItem<`anonymous namespace'::ResistanceCollection>   tesobjectrefr.h:1058
namespace f4m_140ca8a70 {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTArray_ForEach_2(void* self, void* param);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct FUN_14041f820_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachEquippedItem(FUN_14041f820_Struct* self, void* param)
{
    void* p = self->unkf8;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = param;
        BSReadWriteLock_LockForRead(rbx);
        BSTArray_ForEach_2((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            BSReadWriteLock_UnlockRead(rbx);
        }
    }
}
}   // namespace f4m_140ca8a70

// @f4 0x140ca8ab0
// TESObjectREFR::ForEachEquippedItem<<lambda_1d0727b0e7c2bdc54c2262a2e0b43451> >   tesobjectrefr.h:1068
namespace f4m_140ca8ac0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140ca8ac0 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock140ca8ac0* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock140ca8ac0* lock) throw();

struct ReadLockGuard140ca8ac0 {
    EntryLock140ca8ac0* lock;
    ReadLockGuard140ca8ac0(EntryLock140ca8ac0* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140ca8ac0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140ca8ac0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140ca8ac0 {
    uint8_t unk00[0x58];
    Entry140ca8ac0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140ca8ac0 lock;

    inline Entry140ca8ac0* Begin() { return !count ? 0 : entries; }
    inline Entry140ca8ac0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140ca8ac0 {
    uint8_t unk00[0xf8];
    EntryList140ca8ac0* list;
};

struct EntryVisitor140ca8ac0;

bool BGSInventoryItem_IsEquipped(Entry140ca8ac0* entry, void* filter) throw();
uint32_t lambda_1d0727b0_op_call(EntryVisitor140ca8ac0* visitor, Entry140ca8ac0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140ca8ac0(EntryOwner140ca8ac0* owner, EntryVisitor140ca8ac0* visitor)
{
    EntryList140ca8ac0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140ca8ac0 guard(&list->lock);
    struct { Entry140ca8ac0* p; } it;
    it.p = list->Begin();
    Entry140ca8ac0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_1d0727b0_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140ca8ac0

// @f4 0x140ca8c30
// AIProcess::ForEachEquippedWeapon<<lambda_40e92ce6f4b1b897acce0663dcdf6ba5> >   aiprocess.h:1452
namespace f4m_140ca8c40 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_140ca8c40

// @f4 0x140ca8c50
// TESDataHandler::ForEachFormOfType<<lambda_3150f22aff2b49731c07ebebfc7ea952> >   tesdatahandler.h:413
namespace f4m_140ca8c60 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_3150f22a_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_3150f22a_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140ca8c60

// @f4 0x140ca8d50
// BGSTypedFormValuePair::ForEachPair<`anonymous namespace'::ResistanceCollection>   tesform.h:1571
namespace f4m_140ca8d60 {
extern "C" int ResistanceCollection_op_call(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_3(void* self, Arr* arr) {
    if (!arr) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = arr->size;
    if (n) {
        begin = arr->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ResistanceCollection_op_call(self, it->first, it->second)) break;
    }
}
}   // namespace f4m_140ca8d60

// @f4 0x140ca8dc0
// BGSTypedFormValuePair::ForEachPair<<lambda_a2a3701dddf765035b85d4cc8f7f87d3> >   tesform.h:1571
namespace f4m_140ca8dd0 {
// BGSTypedFormValuePair::ForEachPair<<lambda_a2a3701dddf765035b85d4cc8f7f87d3> > (src: PC_PDB_2019 0x140ca8dd0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void ModActorValue(int aeModifier, TESForm* apActorValue, float afDelta); // slot 6
};

struct Owner_140ca8dd0
{
    char pad[0x58];
    ActorValueOwner kValues;  // +0x58
};

struct SharedVal_140ca8dd0
{
    TESForm* pForm;           // +0x00
    unsigned int uiValue;     // +0x08
    unsigned int pad0c;
};

template <class T> class PairArray_140ca8dd0
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    void* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};


struct Lambda_140ca8dd0
{
    Owner_140ca8dd0* pOwner;
    const bool* pbAdd;
    void operator()(TESForm* apForm, unsigned int auiValue) const
    {
        pOwner->kValues.ModActorValue(1, apForm, (float)auiValue * (*pbAdd ? 1.0f : -1.0f));
    }
};

void BGSTypedFormValuePair_ForEachPair(const Lambda_140ca8dd0& arFunc, const PairArray_140ca8dd0<SharedVal_140ca8dd0>* apArray)
{
    if (apArray)
    {
        for (SharedVal_140ca8dd0* it = apArray->begin(), *last = apArray->end(); it != last; ++it)
        {
            TESForm* pForm = it->pForm;
            unsigned int uiValue = it->uiValue;
            if (pForm && pForm->formType == 0x62 && uiValue)
                arFunc(pForm, uiValue);
        }
    }
}
}   // namespace f4m_140ca8dd0

// @f4 0x140ca8e80
// BGSTypedFormValuePair::ForEachPair<<lambda_acc8e3ff7aa412f429726af32845299c> >   tesform.h:1571
namespace f4m_140ca8e90 {
// src: PC_PDB_2019 0x140ca8e90
struct PairVal { void* form; uint32_t value; };
template <class T, class Alloc> struct BSTArray { T* data; uint64_t _pad; uint32_t size; };
struct Lambda { void* p0; void* p8; };
struct FormHeader { char _pad[0x1a]; unsigned char formType; };
extern "C" { extern const float DAT_142c48d60; extern const float DAT_142c4b1f0; }
struct Range { PairVal* it; PairVal* end; };

// The target's indirect call takes four arguments: this(+0x58), 1, the form
// pointer, and the scaled value -- form lands in r8 and the float in xmm3.
void BGSTypedFormValuePair_ForEachPair_2(Lambda const& arFunc, BSTArray<PairVal, BSTArrayHeapAllocator> const* apPairs)
{
    if (!apPairs) return;
    Range r; r.end = 0; r.it = r.end;
    if (apPairs->size) { r.it = apPairs->data; r.end = r.it + apPairs->size; }
    PairVal* it = r.it; PairVal* end = r.end;
    if (it != end) {
        float f0 = DAT_142c48d60; float f1 = DAT_142c4b1f0;
        do {
            void* form = it->form;
            uint32_t value = it->value;
            if (form && ((FormHeader*)form)->formType == 0x62 && value)
            {
                bool flag = *(unsigned char*)arFunc.p8 != 0;
                float factor = flag ? f0 : f1;
                void* obj = arFunc.p0;
                void** vtable = *(void***)((char*)obj + 0x58);
                float scaled = (float)value * factor;
                ((void (__fastcall *)(void*, int, void*, float))vtable[6])((char*)obj + 0x58, 1, form, scaled);
            }
            it = it + 1;
        } while (it != end);
    }
}
}   // namespace f4m_140ca8e90

// @f4 0x140ca8f40
// BGSEquipSlot::ForEachRequiredBaseSlot<<lambda_821a44ef78a2f487574bb14356452e0f> >   bgsequipslot.h:79
namespace f4m_140ca8f50 {
// An empty tag object.
struct Tag140ca8f50 {
};
void BGSEquipSlot_ForEachBaseSlot(void* a, const Tag140ca8f50& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot(void* a, void* b)
{
    BGSEquipSlot_ForEachBaseSlot(a, Tag140ca8f50(), b);
}
}   // namespace f4m_140ca8f50

// @f4 0x140ca8fb0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTa   bstscattertable.h:342
namespace f4m_140ca8fc0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140ca8fc0

// @f4 0x140ca9020
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:962
namespace f4m_140ca9030 {
// BSTScatterTableBase_KillTable: clears a hash table: runs a_destroy on every used entry and marks it free;
// with a_release, also returns the entry block to the allocator and forgets it. The free
// counts are reset to the capacity.

struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

typedef void (*EntryDestroy)(void* a_key, void* a_value);

void ScrapHeap_Deallocate(void* a_allocator, TableEntry* a_entries);

struct ClearableTable
{
    void BSTScatterTableBase_KillTable(EntryDestroy a_destroy, bool a_release);

    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    unsigned char pad10[0x8];
    void* allocator;
    TableEntry* entries;
};

void ClearableTable::BSTScatterTableBase_KillTable(EntryDestroy a_destroy, bool a_release)
{
    TableEntry* entry = entries;
    if (entry) {
        unsigned int remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_destroy(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (a_release) {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    good = capacity;
}
}   // namespace f4m_140ca9030

// @f4 0x140ca90c0
// ActorUtils::ModifyActorValueProperties<TESObjectARMO::InstanceData>   actorutils.h:57
namespace f4m_140ca90d0 {
// Runs the visitor over the object's sub-record.  src: reasoned name
extern "C" void BGSTypedFormValuePair_ForEachPair(void* aContext, void* aObject);

// Runs the visitor with the argument as its context.
// src: reasoned name
void ActorUtils_ModifyActorValueProperties(void* a1, void* a2, unsigned char a3)
{
    if (a2 == NULL)
        return;

    void* context[2];
    context[0] = a1;
    context[1] = (void*)&a3;
    BGSTypedFormValuePair_ForEachPair(context, *(void**)((char*)a2 + 0x38));
}
}   // namespace f4m_140ca90d0

// @f4 0x140ca9100
// ActorUtils::ModifyActorValueProperties<TESObjectWEAP::InstanceData>   actorutils.h:57
namespace f4m_140ca9110 {
struct A2
{
    uint8_t m_auGap00[0xb8];
    void*   m_pFieldB8;
};

struct Ctx
{
    void*    m_pA1;
    uint8_t* m_pA3;
};

extern "C" void BGSTypedFormValuePair_ForEachPair_2(void* ctx, void* arg);

void ActorUtils_ModifyActorValueProperties_2(void* a1, A2* a2, uint8_t a3)
{
    if (!a2)
        return;
    Ctx ctx;
    ctx.m_pA1 = a1;
    ctx.m_pA3 = &a3;
    BGSTypedFormValuePair_ForEachPair_2(&ctx, a2->m_pFieldB8);
}
}   // namespace f4m_140ca9110

// @f4 0x140ca9140
// BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTa   bstscattertable.h:438
namespace f4m_140ca9150 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140ca9150

// @f4 0x140ca92b0
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:1058
namespace f4m_140ca92c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140ca92c0

// @f4 0x140ca9370
// BSTDefaultScrapScatterTable<BGSDamageType const *,int>::BSTDefaultScrapScatterTable<BGSDamageType const *,int>   bstscraphashmap.h:61
namespace f4m_140ca9380 {
extern const char DAT_143788be8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor(Entry* entry)
{
    entry->field_10 = DAT_143788be8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140ca9380

// @f4 0x140ca93d0
// BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *,int,BSTDefaultScrapScatterTable<BGSDamageType const *,int> > >::BSTHashMapBase<BSTHashMapTraits<BGSDamageType const *,int,BSTDefaultScrapScatterTa   bsthashmap.h:151
namespace f4m_140ca93e0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_143788be8;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor(InitObject* self)
{
    self->vtable = &DAT_143788be8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ca93e0

// @f4 0x140ca9430
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140ca9440 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140ca9440

// @f4 0x140ca9470
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:1004
namespace f4m_140ca9480 {
extern const char DAT_143788be8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor(Entry* entry)
{
    entry->field_10 = DAT_143788be8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140ca9480

// @f4 0x140ca9530
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage> >::BSTScatterTableScrapAllocator<BSTScatterTableEntry<BGSDamageType const *,int,BSTScatter   bstscraphashmap.h:32
namespace f4m_140ca9540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_GetThreadScrapHeap(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140ca9540

// @f4 0x140ca9570
// BSTScrapHashMap<BGSDamageType const *,int>::BSTScrapHashMap<BGSDamageType const *,int>   bstscraphashmap.h:81
namespace f4m_140ca9580 {
// The two handles the object takes from the database.
struct DatabaseHandles_140ca9580
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140ca9580
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140ca9580 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_143788be8;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject_140ca9580* BSTScrapHashMap_ctor(InitObject_140ca9580* self)
{
    self->vtable = &DAT_143788be8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140ca9580 handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ca9580

// @f4 0x140ca95f0
// `anonymous namespace'::DamageResistanceCollector::DamageResistanceCollector   actorutils.cpp:525
namespace f4m_140ca9600 {
void TESObjectREFR_ForEachEquippedItem_2(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* DamageResistanceCollector_ctor(char* arg0, char* arg1, char* arg2)
{
    *reinterpret_cast<char**>(arg0) = arg2;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x300));
    if (value1 != 0) {
        TESObjectREFR_ForEachEquippedItem_2(arg1, arg0);
    }
    return arg0;
}
}   // namespace f4m_140ca9600

// @f4 0x140ca9770
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_140ca9780 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140ca9780

// @f4 0x140ca9890
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:1024
namespace f4m_140ca98a0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140ca98a0

// @f4 0x140ca9a50
// `anonymous namespace'::DamageResistanceCollector::operator()   actorutils.cpp:537
namespace f4m_140ca9a60 {
extern "C" bool TESObjectARMO_Protects(void* self, void* a, int b);
extern "C" void* BGSInventoryItem_GetInstanceData(void* self, int a);
extern "C" void TESObjectARMO_InstanceData_ForEachDamageType(void* self, void* a);

struct Cls_140ca9a60 {
    void* unk00;
    float unk08;
};

struct Sub_140ca9a60 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x2a4 - 0x1b];
    uint16_t unk2a4;
};

struct Inner_140ca9a60 {
    uint8_t unk00[0x54];
    uint16_t unk54;
};

extern "C" int DamageResistanceCollector_op_call(Cls_140ca9a60* self, void** value)
{
    Sub_140ca9a60* sub = static_cast<Sub_140ca9a60*>(*value);
    if (sub != nullptr && sub->unk1a == 0x1d) {
        if (TESObjectARMO_Protects(sub, self->unk00, 0)) {
            Inner_140ca9a60* inner = static_cast<Inner_140ca9a60*>(BGSInventoryItem_GetInstanceData(value, 0));
            uint16_t v;
            if (inner != nullptr) {
                v = inner->unk54;
            } else {
                v = sub->unk2a4;
            }
            float f = static_cast<float>(static_cast<int>(v));
            f = f + self->unk08;
            self->unk08 = f;
            if (inner != nullptr) {
                TESObjectARMO_InstanceData_ForEachDamageType(inner, self);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ca9a60

// @f4 0x140ca9b10
// `anonymous namespace'::ResistanceCollection::operator()   actorutils.cpp:403
namespace f4m_140ca9b20 {
struct Armor;
struct ArmorInstance;
struct ArmorVisitor;
struct ArmorData;

struct ArmorDispatch
{
    void (*operations[0x2b8 / sizeof(void*)])();
    ArmorInstance* (*getDefaultInstance)(Armor* armor);
};

struct Armor
{
    const ArmorDispatch* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t registrationState;
    uint8_t formType;
};

struct ArmorInstance
{
    uint8_t instanceState[0x30];
    ArmorData* armorData;
};

struct InventoryEntry
{
    Armor* form;
};

ArmorInstance* BGSInventoryItem_GetInstanceData(const InventoryEntry* entry, uint32_t stackIndex);
void BGSTypedFormValuePair_ForEachPair_3(ArmorVisitor* visitor, ArmorData* armorData);

uint32_t ResistanceCollection_op_call_2(ArmorVisitor* visitor, const InventoryEntry* entry)
{
    Armor* armor = entry->form;
    if (armor && armor->formType == 0x1d)
    {
        ArmorInstance* instance = BGSInventoryItem_GetInstanceData(entry, 0);
        if (!instance)
            instance = armor->dispatch->getDefaultInstance(armor);
        if (instance)
            BGSTypedFormValuePair_ForEachPair_3(visitor, instance->armorData);
    }
    return 1;
}
}   // namespace f4m_140ca9b20

// @f4 0x140ca9b70
// `anonymous namespace'::ResistanceCollection::operator()   actorutils.cpp:424
namespace f4m_140ca9b80 {
// src: PC_PDB_2019 return type, with enumerator names inferred from callback behavior.
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class Actor;
class BGSDamageType;
class ScrapHeap;

// src: reasoned layout from the scatter table lookup and PC_PDB_2019 SetAt signature.
struct ScatterEntry
{
    BGSDamageType const* key;
    int value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScatterEntry* sentinel;
    ScrapHeap* scrapHeap;
    ScatterEntry* entries;

    struct NoOpPreviousValueFunctor {};

    ScatterEntry const* GetAt(ScatterEntry const* buffer, unsigned int hash, void const* key) const;
    void SetAt(unsigned int hash, BGSDamageType const* const& key, int const& value);
};

// src: PC_PDB_2019 scatter table lookup and insertion names.
inline ScatterEntry const* ScatterTable::GetAt(ScatterEntry const* buffer, unsigned int hash, void const* key) const
{
    if (!buffer)
        return nullptr;

    const size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
    ScatterEntry const* entry = &buffer[index];
    // Q14: Keep the lookup result separate from the chain cursor.
    ScatterEntry const* found = nullptr;
    if (entry && entry->next)
    {
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
    }
    return found;
}

namespace
{
// src: PC_PDB_2019 0x140ca9670 and 0x140ca9b80, with member names inferred from use.
class ResistanceCollection
{
public:
    BSContainer::ForEachResult operator()(TESForm const* apForm, unsigned int auiValue) const;

private:
    Actor const* actor;
    mutable ScatterTable resistances;
};
}

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}
bool BSTScatterTableKernel_SetAt(ScatterTable* table, ScatterEntry* entries, unsigned int hash,
                   BGSDamageType const* const& key, int const& value,
                   ScatterTable::NoOpPreviousValueFunctor& previousValue);
void BSTScatterTableBase_Rehash(ScatterTable* table);

// src: PC_PDB_2019 scatter table hash policy name.
inline unsigned int Hash(TESForm const* form)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(form), 0);
    return hash;
}

inline void ScatterTable::SetAt(unsigned int hash, BGSDamageType const* const& key, int const& value)
{
    NoOpPreviousValueFunctor previousValue;
    while (!BSTScatterTableKernel_SetAt(this, entries, hash, key, value, previousValue))
        BSTScatterTableBase_Rehash(this);
}

// src: PC_PDB_2019 0x140ca9b80
BSContainer::ForEachResult ResistanceCollection::operator()(TESForm const* apForm, unsigned int auiValue) const
{
    // src: modding community form type identifier for BGSDamageType.
    const unsigned char damageTypeForm = 0x0c;
    if (apForm && auiValue && apForm->cFormType == damageTypeForm)
    {
        ScatterTable* table = &resistances;
        BGSDamageType const* const pdamageType = reinterpret_cast<BGSDamageType const*>(apForm);
        int resistance = 0;
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(apForm), 0);

            ScatterEntry const* found = table->GetAt(table->entries, hash, apForm);
            if (found)
                resistance = found->value;
        }

        const int value = resistance + static_cast<int>(auiValue);
        const unsigned int insertHash = Hash(apForm);
        table->SetAt(insertHash, pdamageType, value);
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_140ca9b80

// @f4 0x140ca9cb0
// BSTScatterTableEntry<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140ca9cc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ca9cc0

// @f4 0x140ca9da0
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140ca9db0 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140ca9db0

// @f4 0x140ca9ef0
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140ca9f00 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<ActorValueInfo&,float> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleActorValueInfoFloatItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleActorValueInfoFloatItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleActorValueInfoFloatItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_140ca9f00

// @f4 0x140ca9f80
// BGSEquipSlot::ConditionRequired   bgsequipslot.h:67
namespace f4m_140ca9f90 {
class ActorValueInfo;
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this function reads.
class BGSEquipSlot {
public:
    bool ConditionRequired(const ActorValueInfo* apActorValue) const;

    uint8_t pad00[0x20];
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> kParentSlots;   // 0x20
    uint32_t uiFlags;                                              // 0x38
    const ActorValueInfo* pConditionActorValue;                    // 0x40
};

// src: PC_PDB_2019 (functor roles).  Reasoned: the base-slot walk skips parents of slots flagged 0x2.
struct CheckSlotFunctor {
    bool operator()(const BGSEquipSlot* apSlot) const { return !((apSlot->uiFlags >> 1) & 1); }
};

struct ConditionSlotFunctor {
    BSContainer::ForEachResult operator()(const BGSEquipSlot* apSlot) const
    {
        return apSlot->pConditionActorValue != rpActorValue ? BSContainer::kContinue : BSContainer::kStop;
    }
    const ActorValueInfo* const& rpActorValue;
};

// The out-of-line instance of BGSEquipSlot::ForEachBaseSlot for these two functors.
extern BSContainer::ForEachResult BGSEquipSlot_ForEachBaseSlot(const BGSEquipSlot* apSlot, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit);

inline BSContainer::ForEachResult ForEachParent(const BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>& arSlots, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BGSEquipSlot* const* ppSlot = arSlots.size == 0 ? nullptr : static_cast<BGSEquipSlot* const*>(arSlots.data);
    BGSEquipSlot* const* ppEnd = arSlots.size == 0 ? nullptr : static_cast<BGSEquipSlot* const*>(arSlots.data) + arSlots.size;
    for (; ppSlot != ppEnd; ++ppSlot) {
        eResult = BGSEquipSlot_ForEachBaseSlot(*ppSlot, arCheck, arVisit);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}

inline BSContainer::ForEachResult ForEachBaseSlot(const BGSEquipSlot* apSlot, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit)
{
    if (apSlot->kParentSlots.size != 0) {
        if (!arCheck(apSlot)) {
            return BSContainer::kContinue;
        }
        return ForEachParent(apSlot->kParentSlots, arCheck, arVisit);
    }
    return arVisit(apSlot);
}

// src: PC_PDB_2019 0x140ca9f90
bool BGSEquipSlot::ConditionRequired(const ActorValueInfo* apActorValue) const {
    const ConditionSlotFunctor kVisit = {apActorValue};
    const CheckSlotFunctor kCheck = {};
    return ForEachBaseSlot(this, kCheck, kVisit) == BSContainer::kStop;
}
}   // namespace f4m_140ca9f90

// @f4 0x140caa030
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_140caa040 {
void BGSObjectInstance_ctor(void* member, uint32_t zero, uint32_t unused);

struct Slot_140caa040
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t pad1c;
    void* unk20;
};

struct SlotTable_140caa040
{
    void* unk00;
    Slot_140caa040* slots;
};

void BSTArray_ConstructDefaultItems(SlotTable_140caa040* table, uint32_t index, uint32_t count)
{
    Slot_140caa040* slot = table->slots + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            BGSObjectInstance_ctor(slot, 0, 0);
            slot->unk10 = 0;
            slot->unk18 = 0xffffffff;
            slot->unk20 = 0;
        }
        ++slot;
    }
}
}   // namespace f4m_140caa040

// @f4 0x140caa170
// BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTa   bstscattertable.h:301
namespace f4m_140caa180 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140caa180

// @f4 0x140caa1f0
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:1133
namespace f4m_140caa200 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140caa200

// @f4 0x140caa290
// AIProcess::GetEquippedItems   aiprocess.h:1372
namespace f4m_140caa2a0 {
struct FUN_140caa2a0_Owner;
struct FUN_140caa2a0_Target;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(FUN_140caa2a0_Owner* owner);
FUN_140caa2a0_Target* AIProcess_GetEquippedItemArray(FUN_140caa2a0_Owner* owner);
void BSSpinLock_Lock(BSSpinLock* lock, int spins);
void BSTArray_CopyTo(FUN_140caa2a0_Target* target, void* argument);

// Forwards the argument to the owner's target while holding the owner's lock, when it has one.
void AIProcess_GetEquippedItems(FUN_140caa2a0_Owner* owner, void* argument)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(owner);
    if (lock) {
        BSSpinLock_Lock(lock, 0);
    }
    FUN_140caa2a0_Target* target = AIProcess_GetEquippedItemArray(owner);
    if (target) {
        BSTArray_CopyTo(target, argument);
    }
    if (lock) {
        lock->Unlock();
    }
}
}   // namespace f4m_140caa2a0

// @f4 0x140caa320
// BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTa   bstscattertable.h:236
namespace f4m_140caa330 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_140caa330

// @f4 0x140caa3a0
// bhkCharacterController::GetPosition   bhkcharactercontroller.inl:143
namespace f4m_140caa3b0 {
extern __m128 vHk2BSScaleSC_f;

struct Object
{
    virtual void unknown000() {}
    virtual void unknown008() {}
    virtual void unknown010() {}
    virtual void unknown018() {}
    virtual void unknown020() {}
    virtual void unknown028() {}
    virtual void unknown030() {}
    virtual void unknown038() {}
    virtual void unknown040() {}
    virtual void unknown048() {}
    virtual void unknown050() {}
    virtual void unknown058() {}
    virtual void unknown060() {}
    virtual void unknown068() {}
    virtual void unknown070() {}
    virtual void unknown078() {}
    virtual void unknown080() {}
    virtual void unknown088() {}
    virtual void unknown090() {}
    virtual void unknown098() {}
    virtual void unknown0a0() {}
    virtual void unknown0a8() {}
    virtual void unknown0b0() {}
    virtual void unknown0b8() {}
    virtual void unknown0c0() {}
    virtual void unknown0c8() {}
    virtual void unknown0d0() {}
    virtual void unknown0d8() {}
    virtual void unknown0e0() {}
    virtual void unknown0e8() {}
    virtual void unknown0f0() {}
    virtual void unknown0f8() {}
    virtual void unknown100() {}
    virtual void unknown108() {}
    virtual void unknown110() {}
    virtual void unknown118() {}
    virtual void unknown120() {}
    virtual void unknown128() {}
    virtual void unknown130() {}
    virtual void unknown138() {}
    virtual void unknown140() {}
    virtual void unknown148() {}
    virtual void unknown150() {}
    virtual void unknown158() {}
    virtual void unknown160() {}
    virtual void unknown168() {}
    virtual void unknown170() {}
    virtual void unknown178() {}
    virtual void unknown180() {}
    virtual void unknown188() {}
    virtual void unknown190() {}
    virtual void unknown198(__m128* values, uint8_t flag) {}
};

void bhkCharacterController_GetPosition(Object* object, __m128* result)
{
    __m128 values;
    object->unknown198(&values, 1);
    *result = _mm_mul_ps(vHk2BSScaleSC_f, values);
}
}   // namespace f4m_140caa3b0

// @f4 0x140caa3d0
// BSTScatterTableDefaultHashPolicy<BGSDamageType const *>::Hash   bstscattertable.h:1634
namespace f4m_140caa3e0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140caa3e0

// @f4 0x140caa490
// BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTa   bstscattertable.h:148
namespace f4m_140caa4a0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140caa4a0

// @f4 0x140caa4a0
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_140caa4b0 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_140caa4b0

// @f4 0x140caa4b0
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_140caa4c0 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_140caa4c0

// @f4 0x140caa4c0
// ActorUtils::ArmorRatingVisitorBase::PostProcess   actorutils.h:112
namespace f4m_140caa4d0 {
namespace ActorUtils {
    class ArmorRatingVisitorBase;
}

// src: RTTI (slot 1 of ActorUtils::ArmorRatingVisitorBase's vtable); the function's name is not known. It does nothing (an empty virtual function).
void ActorUtils_ArmorRatingVisitorBase_PostProcess(ActorUtils::ArmorRatingVisitorBase* object)
{
}
}   // namespace f4m_140caa4d0

// @f4 0x140caa4d0
// BSTArray<EquippedItem,BSScrapArrayAllocator>::QAllocSize   bstarray.inl:367
namespace f4m_140caa4e0 {
// The object this getter reads.
struct UnkObject_140caa4e0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
    int32_t unk10;  // +0x10
};

int32_t BSTArray_QAllocSize(UnkObject_140caa4e0 *object)
{
    return object->unk10;
}
}   // namespace f4m_140caa4e0

// @f4 0x140caa4e0
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_140caa4f0 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_140caa4f0

// @f4 0x140caa4f0
// ActorValue::QIGNORE_PLAYER_WHILE_FRENZIED   actorvalue.h:323
namespace f4m_140caa500 {
extern const uint64_t* BSTSingletonImplicit_QInstance_2();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot418() {
    return BSTSingletonImplicit_QInstance_2()[131];
}
}   // namespace f4m_140caa500

// @f4 0x140caa580
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:916
namespace f4m_140caa590 {
// Element of the hashed array (0x18 bytes).
struct Node140caa590 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140caa590 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140caa590* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_2(Cls140caa590*, Node140caa590*, int, Node140caa590*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls140caa590::BSTScatterTableBase_Rehash()
{
    uint32_t count = f04;
    Node140caa590* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140caa590* data = (Node140caa590*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node140caa590), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140caa590* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140caa590* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_2(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace f4m_140caa590

// @f4 0x140caa650
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140caa660 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140caa660

// @f4 0x140caa6d0
// BSTObjectArena<BSTTuple<ActorValueInfo const &,float>,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140caa6e0 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_140caa6e0

// @f4 0x140caa760
// BSTArray<EquippedItem,BSScrapArrayAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140caa770 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_140caa770

// @f4 0x140caa7b0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTa   bstscattertable.h:370
namespace f4m_140caa7c0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140caa7c0

// @f4 0x140caa900
// BSTScatterTableBase<BSTScatterTableTraits<BGSDamageType const *,int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSDamageType const *>,BSTScatterTableScrapAllocator<BSTScatterTabl   bstscattertable.h:1077
namespace f4m_140caa910 {
struct HashMap_140caa910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140caa910* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140caa910* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140caa910* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140caa910

// @f4 0x140caa990
// BSTArray<EquippedItem,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_140caa9a0 {
void* BSTArray_ConstructDefaultItems(void* self, uint32_t auiStart, uint32_t auiCount);
void BSTArray_DestructItems(void* self, uint32_t auiStart, uint32_t auiCount);
bool BSScrapArrayAllocator_Allocate(void* self, uint32_t auiCount, uint32_t auiItemSize);
extern "C" bool BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

class EquipCountedObject
{
public:
    virtual ~EquipCountedObject();

    long lRefCount;
};

class EquipInstanceObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    long lRefCount;
};

class EquipOwningPointer
{
public:
    void DecRefCount()
    {
        EquipCountedObject* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (lNewCount == 0)
                delete pObject;
        }
    }

    EquipCountedObject* m_pObject;
};

class EquipInstancePointer
{
public:
    void DecRefCount()
    {
        EquipInstanceObject* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (!lNewCount)
                pObject->DeleteThis();
        }
    }

    EquipInstanceObject* m_pObject;
};

class EquippedItem
{
public:
    void Destroy()
    {
        pInstance.DecRefCount();
        pOwner.DecRefCount();
    }

    uint32_t uiUnk00;
    uint32_t uiUnk04;
    EquipOwningPointer pOwner;
    uint32_t uiUnk10;
    uint32_t uiUnk14;
    uint32_t uiUnk18;
    uint32_t uiUnk1C;
    EquipInstancePointer pInstance;
};

class EquippedArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    bool BSTArray_SetSize(uint32_t aiNewSize);

    __forceinline void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        EquippedItem* pItem = static_cast<EquippedItem*>(data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t uiLeft = aiCount;
        do
        {
            pItem->Destroy();
            ++pItem;
        } while (--uiLeft);
    }
};

bool EquippedArray::BSTArray_SetSize(uint32_t aiNewSize)
{
    bool bResult = true;

    if (aiNewSize == 0)
    {
        if (data != NULL)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (!capacity)
                bResult = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(EquippedItem));
            else
                bResult = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(EquippedItem));

            if (bResult)
                BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_DestructItems(this, aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_ConstructDefaultItems(this, size, aiNewSize - size);
        }
    }

    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140caa9a0

// @f4 0x140caaae0
// ActorUtils::ArmorRatingVisitorBase::ShouldProcess   actorutils.h:111
namespace f4m_140caaaf0 {
namespace ActorUtils {
class ArmorRatingVisitorBase {
public:
    virtual bool ActorUtils_ArmorRatingVisitorBase_ShouldProcess() const;
};

bool ArmorRatingVisitorBase::ActorUtils_ArmorRatingVisitorBase_ShouldProcess() const
{
    return true;
}
}
}   // namespace f4m_140caaaf0

// @f4 0x140caaaf0
// BSTArray<BGSKeyword *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_140caab00 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140caab00 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin(Owner_140caab00* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140caab00

// @f4 0x140caab10
// BSTArray<EquippedItem,BSScrapArrayAllocator>::begin   bstarray.inl:286
namespace f4m_140caab20 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_begin_2(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_140caab20

// @f4 0x140caab30
// BSTArray<BGSKeyword *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_140caab40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140caab40

// @f4 0x140caab60
// BSTArray<EquippedItem,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_140caab70 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint64_t* BSTArray_end_2(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk18;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk08;
        uint64_t multiplier = static_cast<uint64_t>(count) * 5;
        *dest = base + (multiplier << 3);
    }

    return dest;
}
}   // namespace f4m_140caab70

// @f4 0x142a9ad80
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9ad90 {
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
}   // namespace f4m_142a9ad90

// @f4 0x142a9adb0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9adc0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9adc0

// @f4 0x142a9adc0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9add0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9add0

// @f4 0x142a9add0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9ade0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9ade0

// @f4 0x142a9ade0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9adf0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9adf0

// @f4 0x142a9adf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9ae00 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9ae00

// @f4 0x142a9ae00
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9ae10 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9ae10

// @f4 0x142a9ae20
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9ae30 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9ae30

// @f4 0x142a9ae40
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9ae50 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9ae50

// @f4 0x142a9ae50
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9ae60 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9ae60

// @f4 0x142a9ae70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9ae80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9ae80

// @f4 0x142a9ae90
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a9aea0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a9aea0

// @f4 0x142a9aeb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9aec0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9aec0

// @f4 0x142a9aed0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9aee0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9aee0

// @f4 0x142a9afd0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9afe0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6bc14;
extern float DAT_145a6bc18;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6bc14 = fBS2HkScaleSC_f;
	DAT_145a6bc18 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9afe0

// @f4 0x142a9b000
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9b010 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6bc04;
extern float DAT_145a6bc08;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6bc04 = fHk2BSScaleSC;
	DAT_145a6bc08 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9b010

// @f4 0x142bd7410
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7420 {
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
void DestroyNiPtrArray_142bd7420() {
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
}   // namespace f4m_142bd7420

// @f4 0x142bd7470
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7480 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7480

// @f4 0x142bd7480
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd7490 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd7490

// @f4 0x142bd7490
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd74a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd74a0

// @f4 0x142bd74a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd74b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd74b0

// @f4 0x142bd74b0
// `anonymous namespace'::`dynamic atexit destructor for 'fVertibirdAvoidNodeSizeS''
namespace f4m_142bd74c0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fVertibirdAvoidNodeSize" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143788bb8;

void SettingDestructor_fVertibirdAvoidNodeSize()
{
    DAT_143788bb8 = &DAT_142c4a930;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143788bb8);

    Setting_dtor(&DAT_143788bb8);
}
}   // namespace f4m_142bd74c0

// @f4 0x142bd74f0
// `anonymous namespace'::`dynamic atexit destructor for 'fVertibirdAvoidNodeSpacingS''
namespace f4m_142bd7500 {
class INISettingCollection {
public:
    virtual void Reserved00() = 0;
    virtual void Reserved01() = 0;
    virtual void RegisterSetting(void* setting) = 0;
};

template <class Collection>
class SettingT {
public:
    SettingT() {}
    virtual void Reserved00();
};

extern SettingT<INISettingCollection> DAT_143788bd0;
extern INISettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(void* object);

void destroy_fVertibirdAvoidNodeSpacingS() {
    new (&DAT_143788bd0) SettingT<INISettingCollection>();
    SettingT_InitCollection();
    SettingT_pCollection->RegisterSetting(&DAT_143788bd0);
    return Setting_dtor(&DAT_143788bd0);
}
}   // namespace f4m_142bd7500
