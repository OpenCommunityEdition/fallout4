#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "Actor.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x1409cb2a0
// PowerArmor::ReferenceHasBattery   powerarmor.cpp:1145
namespace f4m_1409cb2b0 {
void* PowerArmor_GetBatteryKeyword(void*);
uint32_t TESObjectREFR_GetKeywordItemCount(void*, void*, int, int, int64_t);

bool PowerArmor_ReferenceHasBattery(void* object)
{
    return TESObjectREFR_GetKeywordItemCount(object, PowerArmor_GetBatteryKeyword(object), 0, 0, 0) != 0;
}
}   // namespace f4m_1409cb2b0

// @f4 0x1409cb3a0
// PowerArmor::GetArmorFurnitureHandle   powerarmor.cpp:1154
namespace f4m_1409cb3b0 {
// src: modding community (ObjectRefHandle: a 32-bit handle to a reference).
struct RefHandleValue {
    uint32_t value;  // 00
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the null reference handle

class HandleSource;

// src: reasoned name. An object whose handle source is at +0x100.
struct HandleSourceOwner {
    char unk000[0x100];
    HandleSource* source;  // 100
};

void ExtraDataList_GetPowerArmorHandle(HandleSource* source, RefHandleValue* handle);  // fills the handle

// src: reasoned name (a getter returning a handle). Starts from the null handle and lets the source fill it.
RefHandleValue* PowerArmor_GetArmorFurnitureHandle(RefHandleValue* handle, HandleSourceOwner* owner)
{
    handle->value = BSUntypedPointerHandle_hNull;
    ExtraDataList_GetPowerArmorHandle(owner->source, handle);
    return handle;
}
}   // namespace f4m_1409cb3b0

// @f4 0x1409cb790
// PowerArmor::GetInternalHeadCondition   powerarmor.cpp:493
namespace f4m_1409cb7a0 {
extern "C" void* TESRace_GetBodyPartData(void* self);
extern "C" void* BGSBodyPartData_GetBodyPart(void* self, int flag);

struct Cls_1409cb7a0 {
    uint8_t unk00[0x418];
    void* ptr418;
};

extern "C" void* PowerArmor_GetInternalHeadCondition(Cls_1409cb7a0* self)
{
    void* a = TESRace_GetBodyPartData(self->ptr418);
    if (a != nullptr) {
        void* b = TESRace_GetBodyPartData(self->ptr418);
        void* c = BGSBodyPartData_GetBodyPart(b, 1);
        if (c != nullptr) {
            return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(c) + 0x100);
        }
    }
    return nullptr;
}
}   // namespace f4m_1409cb7a0

// @f4 0x1409cb7f0
// PowerArmor::DrainPlayerBattery   powerarmor.cpp:1452
namespace f4m_1409cb800 {
struct ActorValueInfo;

// src: PDB 1.10.155
enum ACTOR_VALUE_MODIFIER
{
    AVM_PERMANENT = 0,
    AVM_TEMPORARY = 1,
    AVM_DAMAGE = 2,
};

// src: PDB 1.10.155 (vtable order)
struct ActorValueOwner
{
    virtual ~ActorValueOwner();                                                   // 00
    virtual float GetActorValue(const ActorValueInfo* apInfo) const;              // 08
    virtual float GetPermanentActorValue(const ActorValueInfo* apInfo) const;     // 10
    virtual float GetBaseActorValue(const ActorValueInfo* apInfo) const;          // 18
    virtual void SetBaseActorValue(const ActorValueInfo* apInfo, float afValue);  // 20
    virtual void ModBaseActorValue(const ActorValueInfo* apInfo, float afDelta);  // 28
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo* apInfo, float afDelta); // 30
};

// src: PDB 1.10.155
struct PlayerCharacter;

// src: PDB 1.10.155
struct ActorValue;

struct PowerArmor
{
    static void DrainPlayerBattery(float afAmountToDrain);
};

extern PlayerCharacter* pPlayer_f;  // pPlayer.m_pObject

// src: PDB 1.10.155, BSTSingletonImplicit<ActorValue>::QInstance
ActorValue* BSTSingletonImplicit_QInstance();
// src: PDB 1.10.155, PowerArmor::GetBatteryDamageRateValue
ActorValueInfo* PowerArmor_GetBatteryDamageRateValue();

// Spends part of the fusion core charge keeping the power armor running:
// the requested amount is scaled by the battery's damage rate, and only a
// suit with charge left is drained.
// src: PC_PDB_2019 0x1409cb800
void PowerArmor::DrainPlayerBattery(float afAmountToDrain)
{
    PlayerCharacter* player = pPlayer_f;
    ActorValueInfo* battery = (*reinterpret_cast<ActorValueInfo**>(reinterpret_cast<char*>(BSTSingletonImplicit_QInstance()) + 0x190));
    if ((*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(player) + 0x58)).GetActorValue(battery) > 0.0f)
    {
        const ActorValueInfo* batteryDamageRate = PowerArmor_GetBatteryDamageRateValue();
        if (batteryDamageRate)
            afAmountToDrain = afAmountToDrain * (*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(pPlayer_f) + 0x58)).GetActorValue(batteryDamageRate);

        if (afAmountToDrain > 0.0f)
        {
            PlayerCharacter* drained = pPlayer_f;
            ActorValueInfo* batteryToDrain = (*reinterpret_cast<ActorValueInfo**>(reinterpret_cast<char*>(BSTSingletonImplicit_QInstance()) + 0x190));
            (*reinterpret_cast<ActorValueOwner*>(reinterpret_cast<char*>(drained) + 0x58)).ModActorValue(AVM_DAMAGE, batteryToDrain, -afAmountToDrain);
        }
    }
}
}   // namespace f4m_1409cb800

// @f4 0x1409cc600
// PowerArmor::HandleUnequipArmor   powerarmor.cpp:1614
namespace f4m_1409cc610 {
class ActorValueInfo;  // src: RTTI

class ActorValueOwner  // src: RTTI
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
	virtual void SetBaseActorValue(const ActorValueInfo* a_info, float a_value);  // 48
};

class IKeywordCheck
{
public:
	virtual void Unk00();
	virtual bool HasKeyword(void* a_keyword, void* a_data);  // 08
};

struct EffectSource
{
	uint8_t       unk000[0x210];
	IKeywordCheck keywords;  // 210
};

void* PowerArmor_GetArmorKeyword();

class Actor  // src: RTTI
{
public:
	void DeleteModifiers(const ActorValueInfo& a_info);
	const ActorValueInfo* GetPowerArmorConditionProtectedByArmor_f(EffectSource* a_source);
	void PowerArmor_HandleUnequipArmor(EffectSource* a_source);

	uint8_t         unk00[0x58];
	ActorValueOwner valueOwner;  // 58
};

void Actor::PowerArmor_HandleUnequipArmor(EffectSource* a_source)
{
	if (a_source->keywords.HasKeyword(PowerArmor_GetArmorKeyword(), 0)) {
		const ActorValueInfo* info = GetPowerArmorConditionProtectedByArmor_f(a_source);
		if (info) {
			DeleteModifiers(*info);
			valueOwner.SetBaseActorValue(info, 0.0f);
		}
	}
}
}   // namespace f4m_1409cc610

// @f4 0x1409cf540
// PowerArmor::HandleFurniture3DLoad   powerarmor.cpp:2909
namespace f4m_1409cf550 {
void PowerArmor_SyncFurnitureVisualsToInventory(void*, int, int, int);

void PowerArmor_HandleFurniture3DLoad(void* apArg1)
{
    PowerArmor_SyncFurnitureVisualsToInventory(apArg1, 0, 0, 0);
}
}   // namespace f4m_1409cf550

// @f4 0x1409d04b0
// `anonymous namespace'::CompareObjectFormTypes   powerarmor.cpp:162
namespace f4m_1409d04c0 {
// Match test for the inventory search of the power armor code: the same form, or two forms of the same type.
bool CompareObjectFormTypes_f(const TESForm* first, const TESForm* second)
{
    return first == second || (first && second && first->cFormType == second->cFormType);
}
}   // namespace f4m_1409d04c0

// @f4 0x1409d04e0
// `anonymous namespace'::CompareObjects   powerarmor.cpp:165
namespace f4m_1409d04f0 {
// Same code as 0x14042f280 (matched). Original name unknown.
bool CompareObjects_f(const void* left, const void* right)
{
    return left == right;
}
}   // namespace f4m_1409d04f0

// @f4 0x1409d13c0
// PowerArmor::InitializePowerArmorRaceExtra   powerarmor.cpp:438
namespace f4m_1409d13d0 {
class LinkedObject;
class ComputedValue;

ComputedValue* PowerArmor_GetPowerArmorRace(void* object);                       // computes a value for the object
void* ExtraDataList_SetPowerArmorRace(LinkedObject* linked, ComputedValue* value);  // applies it to the linked object

// src: reasoned name. An object with a linked object at +0x100.
struct LinkOwner {
    char unk000[0x100];
    LinkedObject* linked;  // 100
};

// src: reasoned name. Computes the owner's value and applies it to its linked object.
void* PowerArmor_InitializePowerArmorRaceExtra(LinkOwner* owner)
{
    ComputedValue* value = PowerArmor_GetPowerArmorRace(owner);
    return ExtraDataList_SetPowerArmorRace(owner->linked, value);
}
}   // namespace f4m_1409d13d0

// @f4 0x1409d2870
// PowerArmor::EventHandler::ProcessEvent   powerarmor.cpp:1025
namespace f4m_1409d2880 {
struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xe5];
    void* extraList;
};

struct Actor : TESForm {
};

inline Actor* AsActor(TESForm* form) { return form->formType == 0x41 ? static_cast<Actor*>(form) : 0; }

class ConditionCheck {
public:
    virtual void Unk00();
    virtual bool Evaluate(void* context, void* unused);
};

struct ConditionOwner {
    uint8_t unk00[0x50];
    ConditionCheck check;
};

struct ConditionPair {
    ConditionOwner* owner;
    TESForm* target;
};

void* PowerArmor_GetPreventExitTriggerKeyword();
bool PowerArmor_QActorInPowerArmor(Actor* actor);
void ExtraDataList_SetCanExitPowerArmor(void* extraList, void* unused);

// Visitor: refreshes the target actor when the owner's condition passes; always continues.
uint32_t PowerArmor_EventHandler_ProcessEvent(void* unused, ConditionPair* pair) {
    ConditionOwner* owner = pair->owner;
    if (owner && pair->target) {
        if (owner->check.Evaluate(PowerArmor_GetPreventExitTriggerKeyword(), 0)) {
            if (AsActor(pair->target) && PowerArmor_QActorInPowerArmor(AsActor(pair->target))) {
                ExtraDataList_SetCanExitPowerArmor(pair->target->extraList, 0);
            }
        }
    }
    return 0;
}
}   // namespace f4m_1409d2880

// @f4 0x1409d2990
// PowerArmor::EventHandler::AddListener   powerarmor.cpp:862
namespace f4m_1409d29a0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_1409d29a0 {
    uint8_t sub00[8];
    uint8_t sub08[8];
    uint8_t sub10[8];
    BSSpinLock lock;
    int32_t count;
};

extern "C" {
void TESObjectREFR_Events_RegisterForHit(void* p);
void TESObjectREFR_Events_RegisterForTriggerEnter(void* p);
void TESObjectREFR_Events_RegisterForTriggerLeave(void* p);
}

void PowerArmor_EventHandler_AddListener(Obj_1409d29a0* self) {
    LockGuard guard(&self->lock);
    if (self->count == 0) {
        TESObjectREFR_Events_RegisterForHit(self->sub00);
        TESObjectREFR_Events_RegisterForTriggerEnter(self->sub08);
        TESObjectREFR_Events_RegisterForTriggerLeave(self->sub10);
    }
    ++self->count;
}
}   // namespace f4m_1409d29a0

// @f4 0x1409d5210
// `anonymous namespace'::RemoveArmorFromBiped   powerarmor.cpp:3109
namespace f4m_1409d5220 {
class DispatchInterface1409d5220_2a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BipedAnim_RemovePart(uint64_t, uint32_t, uint8_t);

void RemoveArmorFromBiped_f(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value61 == 0) {
        return;
    } else {
        uint32_t loopValue1 = 0;
        for (;;) {
            const uint64_t value341 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1e0);
            const uint64_t callResult421 = reinterpret_cast<DispatchInterface1409d5220_2a*>(arg1 + 0x1e0)->Invoke(loopValue1);
            if (!(static_cast<uint8_t>(callResult421) == 0)) {
                const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg2);
                BipedAnim_RemovePart(value491, loopValue1, 1);
            }
            loopValue1 = (loopValue1 + 1);
            if (loopValue1 < 0x2c) {
                continue;
            } else {
                return;
            }
        }
    }
}
}   // namespace f4m_1409d5220

// @f4 0x1409dc180
// `anonymous namespace'::LoadWatcher::LoadWatcher   powerarmor.cpp:138
namespace f4m_1409dc190 {
extern void* DAT_142d110c0[];
void MainStatus_RegisterForStageEvents(void* apThis);

void** LoadWatcher_ctor(void** apThis)
{
	*apThis = DAT_142d110c0;
	MainStatus_RegisterForStageEvents(apThis);
	return apThis;
}
}   // namespace f4m_1409dc190

// @f4 0x1409dc3f0
// `anonymous namespace'::LoadWatcher::~LoadWatcher   powerarmor.cpp:143
namespace f4m_1409dc400 {
extern void* DAT_142d110c0[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void LoadWatcher_dtor(void** apThis)
{
	*apThis = DAT_142d110c0;
	MainStatus_UnregisterForStageEvents(apThis);
	*apThis = DAT_142c4df38;
}
}   // namespace f4m_1409dc400

// @f4 0x1409dc900
// PowerArmor::EventHandler::`scalar deleting destructor'
namespace f4m_1409dc910 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d11070[];
extern unsigned char DAT_142d11210[];
extern unsigned char DAT_142d11228[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PowerArmor_EventHandler_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m10 = DAT_142d11228;
    apArg1->m8 = DAT_142d11210;
    apArg1->m0 = DAT_142d11070;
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
}   // namespace f4m_1409dc910

// @f4 0x1409dc970
// `anonymous namespace'::LoadWatcher::`scalar deleting destructor'
namespace f4m_1409dc980 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142d110c0[];
    extern char DAT_142c4df38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void MainStatus_UnregisterForStageEvents(void*);
    void MemoryManager_UpdateInitState(void*, void*);
    void MemoryManager_Deallocate(void*, void*, void*);
}

struct LoadWatcher_scalar_deleting_destructor {
    void* vptr;

    LoadWatcher_scalar_deleting_destructor(int flag);
};

LoadWatcher_scalar_deleting_destructor::LoadWatcher_scalar_deleting_destructor(int flag)
{
    vptr = DAT_142d110c0;
    MainStatus_UnregisterForStageEvents(this);
    vptr = DAT_142c4df38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_1409dc980

// @f4 0x1409dcd70
// `anonymous namespace'::LoadWatcher::ProcessEvent   powerarmor.cpp:149
namespace f4m_1409dcd80 {
struct StateChangeEvent {
    uint32_t state;
};

void PowerArmor_ResetModLimbConditionActorValues(void* sink);

// src: reasoned name (event sink: refreshes when the event's state is 2, then continues dispatch)
uint32_t ProcessStateChangeEvent(void* sink, const StateChangeEvent* event)
{
    if (event->state == 2)
        PowerArmor_ResetModLimbConditionActorValues(sink);
    return 0;
}
}   // namespace f4m_1409dcd80

// @f4 0x1409dd050
// `anonymous namespace'::RemoveLeveledExtraFunctor::WriteDataImpl   powerarmor.cpp:2498
namespace f4m_1409dd060 {
// RemoveLeveledExtraFunctor_WriteDataImpl: 9 bytes, `anonymous namespace'::RemoveLeveledExtraFunctor, virtual function slot 0.
// Tails the extra-data removal over the ExtraDataList held at offset 0x18 of the third argument.
class ExtraDataList;

// The argument block that carries an ExtraDataList pointer at offset 0x18.
struct Unk18 {
    void* unk00;
    void* unk08;
    void* unk10;
    ExtraDataList* unk18;
};

// The extra-data removal this functor tails into.
bool ExtraDataList_RemoveLevelItemExtra(ExtraDataList*);

bool RemoveLeveledExtraFunctor_WriteDataImpl(void* a, void* b, Unk18* c) {
    return ExtraDataList_RemoveLevelItemExtra(c->unk18);
}
}   // namespace f4m_1409dd060

// @f4 0x142a743c0
// PowerArmor::`dynamic initializer for 'bPreloadPAEnter''   powerarmor.cpp:128
namespace f4m_142a743d0 {
extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_pCollection;                // game-settings collection pointer
extern unsigned char PowerArmor_bPreloadPAEnter[];                 // bPreloadPAEnter setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_InitCollection();                    // initialize the game-settings collection
__int64 atexit_f(__int64);          // register an atexit callback
void PowerArmor_destroy_bPreloadPAEnter();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

// Registers the power-armor preload-enter setting with the INI collection. // src: PDB 1.10.155
__int64 PowerArmor_init_bPreloadPAEnter()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();

    void* collection = (void*)SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, PowerArmor_bPreloadPAEnter);

    etMemContextS = savedGuard;

    return atexit_f((__int64)PowerArmor_destroy_bPreloadPAEnter);
}
}   // namespace f4m_142a743d0

// @f4 0x142a74420
// PowerArmor::`dynamic initializer for 'bPreloadPAExit''   powerarmor.cpp:129
namespace f4m_142a74430 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting PowerArmor_bPreloadPAExit;   // INISetting "bPreloadPAExit:GamePlay"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void PowerArmor_destroy_bPreloadPAExit();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPreloadPAExit:GamePlay": registers it with the INISettingCollection.
// src: STRING "bPreloadPAExit:GamePlay" (the key of the setting at PowerArmor_bPreloadPAExit)
void InitINISetting_bPreloadPAExit_GamePlay()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&PowerArmor_bPreloadPAExit);
    etMemContextS = uiSaved;
    atexit_f(PowerArmor_destroy_bPreloadPAExit);
}
}   // namespace f4m_142a74430

// @f4 0x142bc64e0
// PowerArmor::`dynamic atexit destructor for 'bPreloadPAEnter''
namespace f4m_142bc64f0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPreloadPAEnter:GamePlay".
extern SettingT<INISettingCollection> PowerArmor_bPreloadPAEnter;

// Exit-time destructor of the INI setting "bPreloadPAEnter:GamePlay".  src: STRING "bPreloadPAEnter:GamePlay" (the setting's key)
void DestroyINISetting_bPreloadPAEnter_GamePlay()
{
    PowerArmor_bPreloadPAEnter.~SettingT();
}
}   // namespace f4m_142bc64f0

// @f4 0x142bc6520
// PowerArmor::`dynamic atexit destructor for 'bPreloadPAExit''
namespace f4m_142bc6530 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPreloadPAExit:GamePlay".
extern SettingT<INISettingCollection> PowerArmor_bPreloadPAExit;

// Exit-time destructor of the INI setting "bPreloadPAExit:GamePlay".  src: STRING "bPreloadPAExit:GamePlay" (the setting's key)
void DestroyINISetting_bPreloadPAExit_GamePlay()
{
    PowerArmor_bPreloadPAExit.~SettingT();
}
}   // namespace f4m_142bc6530

// @f4 0x142bc6580
// `anonymous namespace'::`dynamic atexit destructor for 'fPowerArmorLimbArmorBase''
namespace f4m_142bc6590 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbArmorBase".
extern SettingT<GameSettingCollection> DAT_143758990;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorBase".  src: STRING "fPowerArmorLimbArmorBase" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorBase()
{
    DAT_143758990.~SettingT();
}
}   // namespace f4m_142bc6590

// @f4 0x142bc65c0
// `anonymous namespace'::`dynamic atexit destructor for 'fPowerArmorLimbArmorDmgReductionExp''
namespace f4m_142bc65d0 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbArmorDmgReductionExp".
extern SettingT<GameSettingCollection> DAT_1437589a8;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorDmgReductionExp".  src: STRING "fPowerArmorLimbArmorDmgReductionExp" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorDmgReductionExp()
{
    DAT_1437589a8.~SettingT();
}
}   // namespace f4m_142bc65d0

// @f4 0x142bc6600
// `anonymous namespace'::`dynamic atexit destructor for 'fPowerArmorLimbArmorFactor''
namespace f4m_142bc6610 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbArmorFactor".
extern SettingT<GameSettingCollection> DAT_143758978;

// Exit-time destructor of the game setting "fPowerArmorLimbArmorFactor".  src: STRING "fPowerArmorLimbArmorFactor" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbArmorFactor()
{
    DAT_143758978.~SettingT();
}
}   // namespace f4m_142bc6610

// @f4 0x142bc6640
// `anonymous namespace'::`dynamic atexit destructor for 'fPowerArmorLimbDamageBase''
namespace f4m_142bc6650 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbDamageBase".
extern SettingT<GameSettingCollection> DAT_143758960;

// Exit-time destructor of the game setting "fPowerArmorLimbDamageBase".  src: STRING "fPowerArmorLimbDamageBase" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbDamageBase()
{
    DAT_143758960.~SettingT();
}
}   // namespace f4m_142bc6650

// @f4 0x142bc6680
// `anonymous namespace'::`dynamic atexit destructor for 'fPowerArmorLimbDamageFactor''
namespace f4m_142bc6690 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbDamageFactor".
extern SettingT<GameSettingCollection> DAT_143758948;

// Exit-time destructor of the game setting "fPowerArmorLimbDamageFactor".  src: STRING "fPowerArmorLimbDamageFactor" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbDamageFactor()
{
    DAT_143758948.~SettingT();
}
}   // namespace f4m_142bc6690

// @f4 0x142bc66c0
// `anonymous namespace'::`dynamic atexit destructor for 'fPowerArmorLimbMaxDamageReduction''
namespace f4m_142bc66d0 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbMaxDamageReduction".
extern SettingT<GameSettingCollection> DAT_1437589d8;

// Exit-time destructor of the game setting "fPowerArmorLimbMaxDamageReduction".  src: STRING "fPowerArmorLimbMaxDamageReduction" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbMaxDamageReduction()
{
    DAT_1437589d8.~SettingT();
}
}   // namespace f4m_142bc66d0

// @f4 0x142bc6700
// `anonymous namespace'::`dynamic atexit destructor for 'fPowerArmorLimbMinDamageReduction''
namespace f4m_142bc6710 {
class Setting;

void SettingT_InitCollection_2();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection_2;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection_2();
        SettingT_pCollection_2->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPowerArmorLimbMinDamageReduction".
extern SettingT<GameSettingCollection> DAT_1437589c0;

// Exit-time destructor of the game setting "fPowerArmorLimbMinDamageReduction".  src: STRING "fPowerArmorLimbMinDamageReduction" (the setting's key)
void DestroyGameSetting_fPowerArmorLimbMinDamageReduction()
{
    DAT_1437589c0.~SettingT();
}
}   // namespace f4m_142bc6710
