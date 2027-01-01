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

// @f4 0x1409cb080
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409cb090 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409cb090

// @f4 0x1409cb0d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409cb0e0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409cb0e0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409cb0e0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409cb0e0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409cb0e0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry1409cb0e0** item)
{
    EntryManager1409cb0e0* manager = DAT_1458cd0a0;
    Entry1409cb0e0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409cb0e0

// @f4 0x1409cb140
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1409cb150 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1409cb150

// @f4 0x1409cb1a0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1409cb1b0 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_op_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_1409cb1b0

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

// @f4 0x1409cb2e0
// PowerArmor::IsPowerArmorBattery   powerarmor.cpp:1314
namespace f4m_1409cb2f0 {
// src: reasoned name unknown; kept as the placeholder.
// True when a form of one of three types carries the keyword PowerArmor_GetBatteryKeyword returns.

struct Keyword1409cb2f0;

Keyword1409cb2f0* PowerArmor_GetBatteryKeyword();

// The keyword list embedded in a form; its second virtual function tests for one keyword.
class KeywordForm1409cb2f0
{
public:
    virtual void v00();
    virtual bool HasKeyword(Keyword1409cb2f0* keyword, void* instanceData);
};

struct Form1409cb2f0
{
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01b[0x80 - 0x1b];
    KeywordForm1409cb2f0 keywords80;
    uint8_t unk088[0x130 - 0x88];
    KeywordForm1409cb2f0 keywords130;
    KeywordForm1409cb2f0 keywords138;
};

bool PowerArmor_IsPowerArmorBattery(Form1409cb2f0* form)
{
    if (form)
    {
        if ((form->formType == 0x30 && form->keywords80.HasKeyword(PowerArmor_GetBatteryKeyword(), 0)) ||
            (form->formType == 0x2c && form->keywords138.HasKeyword(PowerArmor_GetBatteryKeyword(), 0)) ||
            (form->formType == 0x23 && form->keywords130.HasKeyword(PowerArmor_GetBatteryKeyword(), 0)))
            return true;
    }
    return false;
}
}   // namespace f4m_1409cb2f0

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

// @f4 0x1409cb700
// PowerArmor::GetInternalBodyPartForDamage   powerarmor.cpp:1110
namespace f4m_1409cb710 {
// addr: 0x1409cb710
// src: public symbol PowerArmor::GetInternalBodyPartForDamage(apActor, apBodyPart)

enum LIMB_1409cb710 { };
class BodyPart_1409cb710;

class BodyPartData_1409cb710 {
public:
    BodyPart_1409cb710* BGSBodyPartData_GetBodyPart(LIMB_1409cb710 aeLimb) const;   // body part for a limb
};

class Race_1409cb710 {
public:
    BodyPartData_1409cb710* TESRace_GetBodyPartData() const;   // race body part data
};

struct ActorValueInfo_1409cb710 {
    char pad[0x170];
    int iType;                                  // +0x170
};

struct BodyPartEntry_1409cb710 {
    char pad[0x100];
    ActorValueInfo_1409cb710* pActorValue;      // +0x100
    char pad2[0x0d];
    unsigned char ucLimb;                       // +0x115
};

class ActorValueOwner_1409cb710 {
public:
    virtual ~ActorValueOwner_1409cb710();
    virtual float GetActorValue(const ActorValueInfo_1409cb710& akInfo);
};

struct Actor_1409cb710 {
    char pad[0x58];
    ActorValueOwner_1409cb710 kValueOwner;      // +0x58
    char pad2[0x418 - 0x60];
    Race_1409cb710* pRace;                      // +0x418
};

BodyPart_1409cb710* PowerArmor_GetInternalBodyPartForDamage(Actor_1409cb710* apActor, BodyPartEntry_1409cb710* apBodyPart)
{
    if (!apActor || !apBodyPart)
        return 0;
    ActorValueInfo_1409cb710* pActorValue = apBodyPart->pActorValue;
    if (!pActorValue || pActorValue->iType != 5)
        return 0;
    if (apActor->kValueOwner.GetActorValue(*pActorValue) > 0.0f)
        return 0;
    Race_1409cb710* pRace = apActor->pRace;
    if (!pRace)
        return 0;
    BodyPartData_1409cb710* pParts = pRace->TESRace_GetBodyPartData();
    if (!pParts)
        return 0;
    return pParts->BGSBodyPartData_GetBodyPart((LIMB_1409cb710)apBodyPart->ucLimb);
}
}   // namespace f4m_1409cb710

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

// @f4 0x1409cbe80
// PowerArmor::HandleAddWornItem   powerarmor.cpp:1596
namespace f4m_1409cbe90 {
extern "C" void* GetPowerArmorConditionProtectedByArmor_f(void* arg);
extern "C" void* ExtraDataList_GetInstanceData(void* arg);
extern "C" void* PowerArmor_GetArmorKeyword();
extern "C" bool BaseExtraList_HasExtra(void* arg, uint8_t code);
extern "C" void BSReadWriteLock_LockForRead(void* arg);
extern "C" void BSReadWriteLock_UnlockRead(void* arg);
extern "C" float ExtraDataList_GetHealthPerc(void* arg);

extern float DAT_142c4b7a8;

struct Inner_1409cbe90
{
    virtual void unk00();
    virtual bool unk08(void* a, void* b);
};

struct Target_1409cbe90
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
    virtual void unk48(void* arg, float value);
};

struct Arg0_1409cbe90
{
    uint64_t unk00;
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
    Target_1409cbe90 target;
};

struct Arg1_1409cbe90
{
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
    Inner_1409cbe90 inner;
};

struct Arg2_1409cbe90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void PowerArmor_HandleAddWornItem(Arg0_1409cbe90* arg0, Arg1_1409cbe90* arg1, Arg2_1409cbe90* arg2)
{
    void* handle = GetPowerArmorConditionProtectedByArmor_f(arg0);
    if (!handle)
        return;

    Inner_1409cbe90* inner = &arg1->inner;
    bool accepted = inner->unk08(PowerArmor_GetArmorKeyword(), ExtraDataList_GetInstanceData(arg2));

    float value2;
    if (accepted)
    {
        void* slot = &arg2->unk20;
        BSReadWriteLock_LockForRead(slot);
        bool flag = BaseExtraList_HasExtra(&arg2->unk08, 0x25);
        if (slot)
            BSReadWriteLock_UnlockRead(slot);
        float value;
        if (flag)
            value = ExtraDataList_GetHealthPerc(arg2) * DAT_142c4b7a8;
        else
            value = DAT_142c4b7a8;
        value2 = value;
        arg0->target.unk48(handle, value2);
    }
    else
    {
        value2 = 0.0f;
        arg0->target.unk48(handle, value2);
    }
}
}   // namespace f4m_1409cbe90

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

// @f4 0x1409cc7c0
// PowerArmor::HandleLeaveHigh   powerarmor.cpp:1663
namespace f4m_1409cc7d0 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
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
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() { this->value = 0; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};

class Actor;
class TESRace;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool SetMarkerReserved(unsigned int aiMarkerIndex, Actor *apActor, bool abVal, bool abAllowOverwriting) throw();
};

class BSReadWriteLock {
public:
  unsigned state[2];
  void LockForWrite() throw();
  void UnlockWrite() throw();
};
struct BSAutoWriteLock {
  BSReadWriteLock *lock;
  explicit BSAutoWriteLock(BSReadWriteLock &arLock) throw() : lock(&arLock) { lock->LockForWrite(); }
  ~BSAutoWriteLock() throw() {
    if (lock)
      lock->UnlockWrite();
  }
};
class BaseExtraList {
public:
  void *entries[3];
  bool RemoveExtra(unsigned char acType) throw();
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  char GetPowerArmorState() const throw();
  bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR> &arPowerArmorFurnitureHandle) const throw();
  void RemoveExtra(unsigned char acType) throw() {
    BSAutoWriteLock write(ExtraRWLock);
    ExtraData.RemoveExtra(acType);
  }
};

class Actor : public TESObjectREFR {
public:
  char refState[0x100 - 0x30];
  ExtraDataList *pExtraList;   // 100
};

class BGSDynamicPersistenceManager {
public:
  bool DemoteReference(TESObjectREFR *apRef, TESForm *apOwner, bool abAllowActors) throw();
};
extern BGSDynamicPersistenceManager *DAT_1458d0888;

enum PROCESS_TYPE {};
class TESRace : public TESForm {};

namespace PowerArmor {
TESRace *GetPowerArmorRace() throw();
void SwitchFromPowerArmorFurnitureLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride) throw();
void SwitchFromPowerArmorActorLoaded(Actor &arWearer, PROCESS_TYPE aProcessTypeOverride) throw();
void DoActorToFurnitureSwap(Actor &arWearer, TESObjectREFR &arFurniture, PROCESS_TYPE aProcessTypeOverride) throw();
void HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType);
}

// src: PC_PDB_2019 0x1409cc7d0
void PowerArmor::HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType) {
  char cState = arWearer.pExtraList->GetPowerArmorState();
  if (cState == 3 || cState == 4) {
    arWearer.pExtraList->RemoveExtra(0xcd);
    arWearer.pExtraList->RemoveExtra(0xce);
    BSPointerHandle<TESObjectREFR> harmorFurniture;
    arWearer.pExtraList->GetPowerArmorHandle(harmorFurniture);
    NiPointer<TESObjectREFR> sparmorFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(harmorFurniture, sparmorFurniture);
    if (sparmorFurniture) {
      sparmorFurniture->SetMarkerReserved(0, &arWearer, false, true);
      if (cState == 3) {
        BGSDynamicPersistenceManager *pmanager = DAT_1458d0888;
        pmanager->DemoteReference(sparmorFurniture, GetPowerArmorRace(), false);
      }
    }
    if (cState == 3) {
      SwitchFromPowerArmorFurnitureLoaded(arWearer, aNewProcessType);
    } else if (cState == 4) {
      if (sparmorFurniture) {
        DoActorToFurnitureSwap(arWearer, *sparmorFurniture, aNewProcessType);
        SwitchFromPowerArmorActorLoaded(arWearer, aNewProcessType);
      }
    }
  }
  if (cState != 2)
    arWearer.pExtraList->RemoveExtra(0xbb);
}
}   // namespace f4m_1409cc7d0

// @f4 0x1409ccb80
// PowerArmor::IsExitLocationClear   powerarmor.cpp:1195
namespace f4m_1409ccb90 {
class TESWorldSpace
{
public:
    bool GetHasBorderRegion() const;
};

class ExtraDataList
{
public:
    bool GetCanExitPowerArmor() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
};

class TESObjectCELL
{
public:
    char pad00[0x10];
    uint32_t uiFormFlags;

    bool QFormFlag4() const { return (uiFormFlags >> 4) & 1; }
};

class TESObjectREFR
{
public:
    virtual void Slot000();
    virtual void Slot001();
    virtual void Slot002();
    virtual void Slot003();
    virtual void Slot004();
    virtual void Slot005();
    virtual void Slot006();
    virtual void Slot007();
    virtual void Slot008();
    virtual void Slot009();
    virtual void Slot010();
    virtual void Slot011();
    virtual void Slot012();
    virtual void Slot013();
    virtual void Slot014();
    virtual void Slot015();
    virtual void Slot016();
    virtual void Slot017();
    virtual void Slot018();
    virtual void Slot019();
    virtual void Slot020();
    virtual void Slot021();
    virtual void Slot022();
    virtual void Slot023();
    virtual void Slot024();
    virtual void Slot025();
    virtual void Slot026();
    virtual void Slot027();
    virtual void Slot028();
    virtual void Slot029();
    virtual void Slot030();
    virtual void Slot031();
    virtual void Slot032();
    virtual void Slot033();
    virtual void Slot034();
    virtual void Slot035();
    virtual void Slot036();
    virtual void Slot037();
    virtual void Slot038();
    virtual void Slot039();
    virtual void Slot040();
    virtual void Slot041();
    virtual void Slot042();
    virtual void Slot043();
    virtual void Slot044();
    virtual void Slot045();
    virtual void Slot046();
    virtual void Slot047();
    virtual void Slot048();
    virtual void Slot049();
    virtual void Slot050();
    virtual void Slot051();
    virtual void Slot052();
    virtual void Slot053();
    virtual void Slot054();
    virtual void Slot055();
    virtual void Slot056();
    virtual void Slot057();
    virtual void Slot058();
    virtual void Slot059();
    virtual void Slot060();
    virtual void Slot061();
    virtual void Slot062();
    virtual void Slot063();
    virtual void Slot064();
    virtual void Slot065();
    virtual void Slot066();
    virtual void Slot067();
    virtual void Slot068();
    virtual void Slot069();
    virtual void Slot070();
    virtual void Slot071();
    virtual void Slot072();
    virtual void Slot073();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual float Slot103();
    virtual float Slot104();

    TESWorldSpace* GetWorldspace();

    char pad08[0xb8 - 8];
    TESObjectCELL* parentCell;
    NiPoint3 angle;
    char padcc[4];
    NiPoint3 location;
    char paddc[0x100 - 0xdc];
    BSTSmartPointer<ExtraDataList> spExtraList;
};

class bhkNPCollisionObject
{
public:
    bool IsBodyKeyframed() const;
};

class bhkCharacterController
{
public:
    bhkNPCollisionObject* GetSupportBody() const;
};

class Actor : public TESObjectREFR
{
public:
    int Actor_GetProcessLevel() const;
    bhkCharacterController* GetCharController() const;
};

class PlayerRegionState
{
public:
    bool CurrentBorderRegionPointTest(const NiPoint3& arPoint);

    char pad00[0x60];
    bool bInBorderRegion;
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct ExitBlockedFunctor
{
    const NiPoint3A* pPosition;
    bool* pBlocked;
};

class LoadedReferenceTable
{
public:
    void BSTScatterTableBase_ForEachImpl(ExitBlockedFunctor& arFunctor);
};

class LoadedReferenceMap
{
public:
    uint32_t GetCount();

    BSReadWriteLock Lock;
    char pad08[8];
    LoadedReferenceTable Table;
};

class LoadedReferenceOwner
{
public:
    char pad00[0x150];
    LoadedReferenceMap LoadedRefs;
};

class PlayerCharacter : public Actor
{
};

namespace PowerArmor
{
    NiPoint3A GetExitLocation(const Actor& arActor);
    bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** appHitRefrOut);
}

namespace InteractionUtils
{
    bool InteractionUtils_SphereCast(const NiPoint3& arStart, const NiPoint3& arEnd, bool abFlag, const TESObjectREFR& arIgnore, float afHeight, float afRadius, bool abFlag2, TESObjectREFR** appHitRefrOut, bool abFlag3);
}

extern bool DAT_143795e18;
extern Actor* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_f;
extern PlayerRegionState* DAT_1458d3300;
extern LoadedReferenceOwner* pLoadedReferenceCollection;

// src: PC_PDB_2019 0x1409ccb90
bool PowerArmor::IsExitLocationClear(const Actor& arActor, TESObjectREFR** appHitRefrOut)
{
    bool bblocked = !arActor.spExtraList->GetCanExitPowerArmor();
    if (arActor.Actor_GetProcessLevel() == 0)
    {
        if (bblocked == false)
        {
            if (!arActor.parentCell || arActor.parentCell->QFormFlag4())
                bblocked = true;
            else
            {
                NiPoint3A exitPosition = GetExitLocation(arActor);
                if (DAT_143795e18 && (&arActor == TESObjectREFR_pPlayerRefr || arActor.parentCell == pPlayer_f->parentCell) && !DAT_1458d3300->bInBorderRegion && pPlayer_f->GetWorldspace() && pPlayer_f->GetWorldspace()->GetHasBorderRegion())
                    bblocked = !DAT_1458d3300->CurrentBorderRegionPointTest(exitPosition);
                if (!bblocked)
                {
                    LoadedReferenceMap* pmap = &pLoadedReferenceCollection->LoadedRefs;
                    if (pmap && pmap->GetCount())
                    {
                        ExitBlockedFunctor functor = { &exitPosition, &bblocked };
                        pmap->Lock.LockForRead();
                        pmap->Table.BSTScatterTableBase_ForEachImpl(functor);
                        pmap->Lock.UnlockRead();
                    }
                    if (!bblocked)
                    {
                        TESObjectREFR& arRef = const_cast<Actor&>(arActor);
                        bblocked = InteractionUtils::InteractionUtils_SphereCast(arActor.location, exitPosition, false, arActor, arRef.Slot103(), arRef.Slot104(), false, appHitRefrOut, true);
                    }
                }
            }
        }
        bhkCharacterController* pcontroller = arActor.GetCharController();
        if (!bblocked && (!pcontroller || !pcontroller->GetSupportBody() || pcontroller->GetSupportBody()->IsBodyKeyframed()))
            bblocked = true;
    }
    else
        bblocked = false;
    return !bblocked;
}
}   // namespace f4m_1409ccb90

// @f4 0x1409ccdc0
// PowerArmor::IsLimbCoveredByPowerArmor   powerarmor.cpp:1267
namespace f4m_1409ccdd0 {
class Actor;
class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
	LIMB_NONE = -1
};
}

class BGSBodyPart {
public:
	char unk000[0x100];
	ActorValueInfo* pActorValue;
};

class BGSBodyPartData {
public:
	BGSBodyPart* GetBodyPart(BGSBodyPartDefs::LIMB_ENUM aeLimb) const;
};

class TESRace {
public:
	BGSBodyPartData* GetBodyPartData() const;
};

class Actor {
public:
	char unk000[0x418];
	TESRace* pRace;
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor& arActor);
bool PowerArmor_IsLimbCoveredByPowerArmor(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb);
}

struct LimbCoveredFunctor {
	ActorValueInfo** ppLimbCondition;
	const BGSBodyPartDefs::LIMB_ENUM* pLimb;
	bool* pLimbCovered;
};

void TESObjectREFR_ForEachEquippedItem(const Actor* apActor, LimbCoveredFunctor* apFunctor);

inline ActorValueInfo* GetLimbCondition(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb)
{
	if (arActor.pRace && arActor.pRace->GetBodyPartData()) {
		BGSBodyPart* pPart = arActor.pRace->GetBodyPartData()->GetBodyPart(arLimb);
		if (pPart)
			return pPart->pActorValue;
	}
	return 0;
}

// src: PC_PDB_2019 0x1409ccdd0
bool PowerArmor::PowerArmor_IsLimbCoveredByPowerArmor(const Actor& arActor, const BGSBodyPartDefs::LIMB_ENUM& arLimb)
{
	bool blimbCovered = false;
	if (QActorInPowerArmor(arActor)) {
		ActorValueInfo* plimbCondition = GetLimbCondition(arActor, arLimb);
		if (plimbCondition) {
			LimbCoveredFunctor kFunctor = { &plimbCondition, &arLimb, &blimbCovered };
			TESObjectREFR_ForEachEquippedItem(&arActor, &kFunctor);
		} else {
			return true;
		}
	}
	return blimbCovered;
}
}   // namespace f4m_1409ccdd0

// @f4 0x1409cce70
// PowerArmor::InitiatePowerArmorEnter   powerarmor.cpp:2401
namespace f4m_1409cce80 {
class Actor;
class TESObjectREFR;
class TESObjectARMO;
class ExtraDataList;
class PlayerCamera;

struct BSHandleRefObjectView
{
    void** m_vtable;
    volatile long m_refCount;
};

struct BSPointerHandleView
{
    uint32_t m_value;
};

struct NiPointerActorView
{
    Actor* m_object;
    NiPointerActorView() : m_object(0) {}
    ~NiPointerActorView() throw() {}
};

extern "C" {
    extern int BSUntypedPointerHandle_hNull;
    extern uint8_t DAT_143758918;
    extern PlayerCamera* DAT_1458ceb28;

    bool ExtraDataList_GetPowerArmorHandle(ExtraDataList* apList, BSPointerHandleView* apHandle);
    void ExtraDataList_CreatePowerArmorExtraData(ExtraDataList* apList);
    char ExtraDataList_GetPowerArmorState(ExtraDataList* apList);
    void ExtraDataList_SetPowerArmorState(ExtraDataList* apList, char acState);
    void PowerArmor_SwitchFromPowerArmorActorLoaded(Actor* apActor, int aeProcessType);
    int Actor_GetProcessLevel(Actor* apActor);
    bool TESObjectREFR_IsCellAttached(Actor* apActor);
    TESObjectARMO* PowerArmor_GetPowerArmorArmorObject(Actor* apActor, bool abInactive);
    void PreloadSwitchToPowerArmor(Actor* apActor, TESObjectARMO* apArmor, TESObjectREFR* apFurniture);
    bool PlayerCamera_GetCameraTarget(PlayerCamera* apCamera, NiPointerActorView* apTarget);
    uint32_t PlayerCamera_SetReferenceCollisionGroupToCamera(TESObjectREFR* apFurniture);
    void ExtraDataList_SetPowerArmorCollisionGroup(ExtraDataList* apList, uint32_t auGroup);
    void LevelFurniture_f(TESObjectREFR* apFurniture);
}

static inline void releaseRefr(Actor* apRefr) throw()
{
    BSHandleRefObjectView* rc = (BSHandleRefObjectView*)((uint8_t*)apRefr + 0x20);
    long prev = _InterlockedExchangeAdd(&rc->m_refCount, -1);
    if (((prev - 1) & 0x3ff) == 0)
        ((void (__fastcall*)(BSHandleRefObjectView*))rc->m_vtable[1])(rc);
}

namespace PowerArmor {

// src: PC_PDB_2019 0x1409cce80
void InitiatePowerArmorEnter(Actor& arWearer, TESObjectREFR& arArmorFurniture, bool abInstant)
{
    Actor* wearer = &arWearer;
    TESObjectREFR* furniture = &arArmorFurniture;
    bool instant = abInstant;

    BSPointerHandleView hinactiveArmorHandle;
    hinactiveArmorHandle.m_value = 0;
    ExtraDataList_GetPowerArmorHandle(*(ExtraDataList**)((uint8_t*)wearer + 0x100), &hinactiveArmorHandle);
    if (hinactiveArmorHandle.m_value == (uint32_t)BSUntypedPointerHandle_hNull)
        ExtraDataList_CreatePowerArmorExtraData(*(ExtraDataList**)((uint8_t*)wearer + 0x100));

    int state = ExtraDataList_GetPowerArmorState(*(ExtraDataList**)((uint8_t*)wearer + 0x100));
    if (state < 2)
    {
        ExtraDataList_SetPowerArmorState(*(ExtraDataList**)((uint8_t*)wearer + 0x100), 1);
    }
    else if (state == 5)
    {
        PowerArmor_SwitchFromPowerArmorActorLoaded(wearer, state - 1);
    }

    if (!instant)
    {
        int processLevel = Actor_GetProcessLevel(wearer);
        if (DAT_143758918 != (uint8_t)instant && processLevel == 0 && TESObjectREFR_IsCellAttached(wearer))
        {
            TESObjectARMO* armor = PowerArmor_GetPowerArmorArmorObject(wearer, false);
            if (armor != 0)
                PreloadSwitchToPowerArmor(wearer, armor, furniture);
        }

        NiPointerActorView spcameraTarget;
        PlayerCamera_GetCameraTarget(DAT_1458ceb28, &spcameraTarget);
        Actor* cameraTarget = spcameraTarget.m_object;
        if (cameraTarget == wearer)
        {
            uint32_t group = PlayerCamera_SetReferenceCollisionGroupToCamera(furniture);
            ExtraDataList_SetPowerArmorCollisionGroup(*(ExtraDataList**)((uint8_t*)wearer + 0x100), group);
            cameraTarget = spcameraTarget.m_object;
        }

        if (cameraTarget != 0)
        {
            releaseRefr(cameraTarget);
        }
    }

    LevelFurniture_f(furniture);
}

} // namespace PowerArmor
}   // namespace f4m_1409cce80

// @f4 0x1409cdf80
// PowerArmor::PlaySoundAtPlayer   powerarmor.cpp:1097
namespace f4m_1409cdf90 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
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
    virtual unsigned char vf142();
    uint8_t pad8[0xc8];
    unsigned char md0; // +0xd0
};

struct StackObj40
{
    unsigned int m0; // +0x0
    uint8_t m4;
    uint8_t m4_hi; // +0x4
};

extern Object2* pPlayer_f;
void* BSSoundHandle_Play(void*);
void* BSSoundHandle_SetPosition(void*, void*);
void* BSAudioManager_QInstance(Object*);
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);

void PowerArmor_PlaySoundAtPlayer(Object* apArg1)
{
    StackObj40 tmp;
    tmp.m0 = 0xffffffff;
    tmp.m4 = 0x0; tmp.m4_hi = 0x0;
    void* value;
    if (apArg1 != 0)
    {
        value = &apArg1->m20;
    }
    else
    {
        value = 0;
    }
    void* result = BSAudioManager_QInstance(apArg1);
    BSAudioManager_GetSoundHandle(result, &tmp, value, 0.0f, 0x10, 0);
    unsigned char result3 = pPlayer_f->vf142();
    if (result3 != 0)
    {
        BSSoundHandle_SetPosition(&tmp, &pPlayer_f->md0);
    }
    BSSoundHandle_Play(&tmp);
}
}   // namespace f4m_1409cdf90

// @f4 0x1409ce310
// PowerArmor::ResetActorInPowerArmor   powerarmor.cpp:3074
namespace f4m_1409ce320 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESBoundObject;
class TESObjectARMO;
class ExtraDataList;
class TESObjectREFR;
class BSTSmallArrayHeapAllocatorCore;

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
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw() {
    if (aHandle.value) {
      unsigned index = aHandle.value & 0x1fffff;
      unsigned age = aHandle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
        spSmartPointerOut.Set(0);
      }
    } else
      spSmartPointerOut.Set(0);
    return spSmartPointerOut.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;
extern const ObjectRefHandle BSUntypedPointerHandle_hNull;

extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *self) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self) throw();

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char buffer[Bytes];
  };
  void Deallocate() throw() { BSTSmallArrayHeapAllocatorCore_Deallocate(reinterpret_cast<BSTSmallArrayHeapAllocatorCore *>(this)); }
};
struct SmallArray {
  BSTSmallArrayHeapAllocator<16> alloc;
  BSTArrayBase base;
  SmallArray() throw() {
    alloc.capacity = 0;
    alloc.local = 1;
    BSTArrayBase_ctor(&base);
  }
  ~SmallArray() throw() {
    if (alloc.local || alloc.heap) {
      alloc.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
};
struct RemoveItemData {
  SmallArray stackData;
  TESBoundObject *object;
  int count;
  int reason;
  TESObjectREFR *otherContainer;
  void *dropLoc;
  void *rotate;
  RemoveItemData(TESBoundObject *apObject, int aiCount, int aeReason, TESObjectREFR *apOther) throw()
      : object(apObject), count(aiCount), reason(aeReason), otherContainer(apOther), dropLoc(0), rotate(0) {}
};

class BSReadWriteLock {
public:
  unsigned state[2];
};
class BaseExtraList {
public:
  void *entries[3];
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self) throw();
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self) throw();
extern bool BaseExtraList_RemoveExtra(BaseExtraList *self, unsigned char acType) throw();
struct WriteGuard {
  BSReadWriteLock *lock;
  explicit WriteGuard(BSReadWriteLock &r) throw() : lock(&r) { BSReadWriteLock_LockForWrite(lock); }
  ~WriteGuard() throw() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class ExtraDataList {
public:
  void *references;
  BaseExtraList ExtraData;
  BSReadWriteLock ExtraRWLock;
  void Remove(unsigned char type) throw() {
    WriteGuard write(ExtraRWLock);
    BaseExtraList_RemoveExtra(&ExtraData, type);
  }
};
extern bool ExtraDataList_GetPowerArmorHandle(const ExtraDataList *self, ObjectRefHandle &arPowerArmorFurnitureHandle) throw();

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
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
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual void v22();
  virtual void v23();
  virtual void v24();
  virtual void v25();
  virtual void v26();
  virtual void v27();
  virtual void v28();
  virtual void v29();
  virtual void v30();
  virtual void v31();
  virtual void v32();
  virtual void v33();
  virtual void v34();
  virtual void v35();
  virtual void v36();
  virtual void v37();
  virtual void v38();
  virtual void v39();
  virtual void v40();
  virtual void v41();
  virtual void v42();
  virtual void v43();
  virtual void v44();
  virtual void v45();
  virtual void v46();
  virtual void v47();
  virtual void v48();
  virtual void v49();
  virtual void v50();
  virtual void v51();
  virtual void v52();
  virtual void v53();
  virtual void v54();
  virtual void v55();
  virtual void v56();
  virtual void v57();
  virtual void v58();
  virtual void v59();
  virtual void v60();
  virtual void v61();
  virtual void v62();
  virtual void v63();
  virtual void v64();
  virtual void v65();
  virtual void v66();
  virtual void v67();
  virtual void v68();
  virtual void v69();
  virtual void v70();
  virtual void v71();
  virtual void v72();
  virtual void v73();
  virtual void v74();
  virtual void v75();
  virtual void v76();
  virtual void v77();
  virtual void v78();
  virtual void v79();
  virtual void v80();
  virtual void v81();
  virtual void v82();
  virtual void v83();
  virtual void v84();
  virtual void v85();
  virtual void v86();
  virtual void v87();
  virtual void v88();
  virtual void v89();
  virtual void v90();
  virtual void v91();
  virtual void v92();
  virtual void v93();
  virtual void v94();
  virtual void v95();
  virtual void v96();
  virtual void v97();
  virtual void v98();
  virtual void v99();
  virtual void v100();
  virtual void v101();
  virtual void v102();
  virtual void v103();
  virtual void v104();
  virtual void v105();
  virtual void v106();
  virtual void v107();
  virtual void v108();
  virtual ObjectRefHandle RemoveItem(RemoveItemData &arData);
  virtual void v110();
  virtual void v111();
  virtual void v112();
  virtual void v113();
  virtual void SetEquipStateLocked(TESBoundObject *apObject, bool abLock);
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
  virtual void ResetInventory(bool abLeveledOnly);
  char pad30[0x100 - 0x30];
  ExtraDataList *spExtraList; // 0x100
  void Enable(bool aResetInventory) throw();
  ObjectRefHandle DoRemoveItem(RemoveItemData &arData) throw() { return RemoveItem(arData); }
  void DoSetEquipStateLocked(TESBoundObject *apObject, bool abLock) throw() { SetEquipStateLocked(apObject, abLock); }
  void DoResetInventory(bool abLeveledOnly) throw() { ResetInventory(abLeveledOnly); }
};
class Actor : public TESObjectREFR {};

namespace PowerArmor {
TESObjectARMO *GetPowerArmorArmorObject(Actor &arForActor, bool abIgnoreInArmor) throw();
}
extern void TransferWornArmorToFurniture(TESObjectREFR *apArmorFurniture, Actor &arWearer, TESObjectARMO &arPowerArmorObject) throw();

namespace PowerArmor {
// src: PC_PDB_2019 0x1409ce320
void ResetActorInPowerArmor(Actor &arWearer, bool abRemoveItems) {
  ObjectRefHandle harmorfurniture(BSUntypedPointerHandle_hNull);
  ExtraDataList_GetPowerArmorHandle(arWearer.spExtraList, harmorfurniture);
  NiPointer<TESObjectREFR> spfurnref;
  RefManager::GetSmartPointer(harmorfurniture, spfurnref);
  if (spfurnref.ptr) {
    spfurnref.ptr->spExtraList->Remove(0x35);
    spfurnref.ptr->Enable(true);
    spfurnref.ptr->DoResetInventory(false);
  }
  if (abRemoveItems) {
    TESObjectARMO *armor = GetPowerArmorArmorObject(arWearer, false);
    arWearer.DoSetEquipStateLocked(reinterpret_cast<TESBoundObject *>(armor), false);
    RemoveItemData data(reinterpret_cast<TESBoundObject *>(armor), 1, 0, 0);
    arWearer.DoRemoveItem(data);
    TransferWornArmorToFurniture(0, arWearer, *armor);
  }
  arWearer.spExtraList->Remove(0xbb);
}
} // namespace PowerArmor
}   // namespace f4m_1409ce320

// @f4 0x1409cf540
// PowerArmor::HandleFurniture3DLoad   powerarmor.cpp:2909
namespace f4m_1409cf550 {
void PowerArmor_SyncFurnitureVisualsToInventory(void*, int, int, int);

void PowerArmor_HandleFurniture3DLoad(void* apArg1)
{
    PowerArmor_SyncFurnitureVisualsToInventory(apArg1, 0, 0, 0);
}
}   // namespace f4m_1409cf550

// @f4 0x1409cf9f0
// PowerArmor::GetMobilityCrippled   powerarmor.cpp:610
namespace f4m_1409cfa00 {
struct ReferenceNode;

struct ReferenceSettings
{
    static const size_t TargetOffset = 0x190;

    ReferenceNode* GetTarget() const
    {
        const char* storage = reinterpret_cast<const char*>(this);
        return *reinterpret_cast<ReferenceNode* const*>(storage + TargetOffset);
    }
};

ReferenceSettings* BSTSingletonImplicit_QInstance();

struct AlignmentTest
{
    struct Operations
    {
        void (*reset)(AlignmentTest*);
        void (*update)(AlignmentTest*);
        float (*compareDirection)(AlignmentTest*, ReferenceNode*);
    };

    const Operations* operations;
};

struct AlignmentQuery
{
    static const size_t AlignmentTestOffset = 0x58;

    bool PowerArmor_GetMobilityCrippled();
};

bool AlignmentQuery::PowerArmor_GetMobilityCrippled()
{
    bool aligned = false;
    ReferenceSettings* settings = BSTSingletonImplicit_QInstance();
    char* storage = reinterpret_cast<char*>(this);
    const AlignmentTest::Operations* operations =
        *reinterpret_cast<const AlignmentTest::Operations* const*>(storage + AlignmentTestOffset);
    ReferenceNode* target = settings->GetTarget();
    AlignmentTest* test = reinterpret_cast<AlignmentTest*>(storage + AlignmentTestOffset);
    if (!(operations->compareDirection(test, target) > -0.99f))
        aligned = true;
    return aligned;
}
}   // namespace f4m_1409cfa00

// @f4 0x1409d03a0
// <lambda_3e8e006e7d638fa8c5a051c91483335e>::operator()   aiprocess.h:1380
namespace f4m_1409d03b0 {
class VisitedItem;

void BSTArray_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_3e8e006e_op_call(VisitedItem* const& item)
{
    BSTArray_Add(item);
    return 1;
}
}   // namespace f4m_1409d03b0

// @f4 0x1409d03d0
// <lambda_bce2b7a5d7c84cbc012dca820802e613>::operator()   aiprocess.h:1395
namespace f4m_1409d03e0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item to its handler and asks for the next.
uint32_t lambda_bce2b7a5_op_call(VisitedItem* const& item)
{
    BSTArray_Add_2(item);
    return 1;
}
}   // namespace f4m_1409d03e0

// @f4 0x1409d0420
// PowerArmor::ResetModLimbConditionActorValues   powerarmor.cpp:113
namespace f4m_1409d0430 {
extern "C" void* BSTSingletonImplicit_QInstance();
extern "C" uint64_t pModLimbConditionActorValuesA;
extern "C" uint64_t DAT_145a5f5d8;
extern "C" uint64_t DAT_145a5f5e0;
extern "C" uint64_t DAT_145a5f5e8;
extern "C" uint64_t DAT_145a5f5f0;
extern "C" uint64_t DAT_145a5f5f8;

extern "C" void PowerArmor_ResetModLimbConditionActorValues()
{
    uint8_t* p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    pModLimbConditionActorValuesA = *reinterpret_cast<uint64_t*>(p + 0x198);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_145a5f5d8 = *reinterpret_cast<uint64_t*>(p + 0x1A0);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_145a5f5e0 = *reinterpret_cast<uint64_t*>(p + 0x1A8);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_145a5f5e8 = *reinterpret_cast<uint64_t*>(p + 0x1B0);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_145a5f5f0 = *reinterpret_cast<uint64_t*>(p + 0x1B8);
    p = reinterpret_cast<uint8_t*>(BSTSingletonImplicit_QInstance());
    DAT_145a5f5f8 = *reinterpret_cast<uint64_t*>(p + 0x1C0);
}
}   // namespace f4m_1409d0430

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

// @f4 0x1409d04f0
// `anonymous namespace'::GetArmorDamageResistance   powerarmor.cpp:174
namespace f4m_1409d0500 {
class TESForm;

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        unsigned int i;
        float f;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T* operator->() const { return current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> DamageTypeArray;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    unsigned int uiRefCount;
};

class TESObjectARMO
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        void* pEnchantments;
        void* pMaterialSwapA;
        void* pBlockBashData;
        void* pKeywords;
        DamageTypeArray* pDamageTypesA;
        DamageTypeArray* pActorValuesA;
        float fWeight;
        float fColorRemappingIndex;
        unsigned int uiValue;
        unsigned int uiHealth;
        unsigned int eStaggerRating;
        unsigned short usRating;
        unsigned short usIndex;
    };

    unsigned short GetArmorRating(const InstanceData* apData) const { return apData ? apData->usRating : data.usRating; }

    unsigned char pad000[0x250];
    InstanceData data;
};

class HitData
{
public:
    unsigned char pad00[0x88];
    DamageTypeArray* pDamageTypesA;
};

// `anonymous namespace'::GetArmorDamageResistance (PowerArmor.cpp): the armor rating of the armor instance
// plus its resistance to each damage type of the hit.
// src: PC_PDB_2019 0x1409d0500
float GetArmorDamageResistance_f(const HitData& arHitData, TESObjectARMO& arArmorObj, const TESObjectARMO::InstanceData& arArmorInstance)
{
    float fResistance = arArmorObj.GetArmorRating(&arArmorInstance);
    if (const DamageTypeArray* pHitTypes = arHitData.pDamageTypesA)
    {
        DamageTypeArray::const_iterator pHit = pHitTypes->begin();
        DamageTypeArray::const_iterator pHitEnd = pHitTypes->end();
        for (; pHit != pHitEnd; ++pHit)
        {
            TESForm* pDamageType = pHit->first;
            if (const DamageTypeArray* pResistTypes = arArmorInstance.pDamageTypesA)
            {
                DamageTypeArray::const_iterator pResist = pResistTypes->begin();
                DamageTypeArray::const_iterator pResistEnd = pResistTypes->end();
                for (; pResist != pResistEnd; ++pResist)
                {
                    bool bContinue = true;   // ForEach-style result: stop after the first matching entry
                    if (pDamageType == pResist->first)
                    {
                        fResistance += pResist->second.i;
                        bContinue = false;
                    }
                    if (!bContinue)
                        break;
                }
            }
        }
    }
    return fResistance;
}
}   // namespace f4m_1409d0500

// @f4 0x1409d05a0
// <lambda_df568f18541b45a21491b5a12813e931>::<lambda_df568f18541b45a21491b5a12813e931>   powerarmor.cpp:196
namespace f4m_1409d05b0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_df568f18_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1409d05b0

// @f4 0x1409d0630
// <lambda_f1e13723063e08eff8ec9aa4633260da>::<lambda_f1e13723063e08eff8ec9aa4633260da>   powerarmor.cpp:184
namespace f4m_1409d0640 {
class StandIn {
public:
    void* ptr1;
    void* ptr2;
    void* ptr3;
};

void* lambda_f1e13723_ctor(void* rcx, void* rdx, void* r8, void* r9)
{
    StandIn* obj = static_cast<StandIn*>(rcx);
    obj->ptr1 = rdx;
    obj->ptr2 = r8;
    obj->ptr3 = r9;
    return rcx;
}
}   // namespace f4m_1409d0640

// @f4 0x1409d0650
// <lambda_f1e13723063e08eff8ec9aa4633260da>::operator()   powerarmor.cpp:184
namespace f4m_1409d0660 {
// src: reasoned name. A visitor adding a count to a float total when it meets the wanted object.
struct CountAdder {
    void** wanted;  // 00
    float* total;   // 08
    bool* found;    // 10
};

// src: reasoned name (one instance of a visitor template). For the wanted object, adds the count to the total and
// marks it found; asks for the next object until found.
bool lambda_f1e13723_op_call(CountAdder* adder, void* object, uint32_t count)
{
    if (*adder->wanted == object) {
        *adder->total += static_cast<float>(count);
        *adder->found = true;
    }
    return *adder->found == false;
}
}   // namespace f4m_1409d0660

// @f4 0x1409d0ad0
// <lambda_e1854635be5744bf6b16bf55cd4f0800>::operator()   powerarmor.cpp:257
namespace f4m_1409d0ae0 {
struct SubObj
{
    virtual void vf0();
    virtual bool vf1(void*, bool);
};

extern "C" void* PowerArmor_GetArmorKeyword();
unsigned char TESObjectARMO_Protects(__int64, __int64, int);
int BGSInventoryItem_ForEachStack(__int64, __int64);

int lambda_e1854635_op_call(__int64 self, __int64 item)
{
    int result;
    struct { __int64 q[5]; } lframe;
    __int64 obj;
    __declspec(align(16)) __int64 parmorObj;
    unsigned char ok1;
    unsigned int zero;
    __int64 p0;
    __int64 vtbl;
    __int64 avInfo;
    __int64 armor;
    unsigned char ok2;
    __int64 f8;
    __int64 framePtr;
    int uistackcount;
    __int64 f16;
    __int64 armorAddr;
    __int64 countAddr;
    __int64 f24;

    obj = *(__int64*)item;
    if (obj != 0) {
        if (*(unsigned char*)((char*)obj + 26) == 29) {
            parmorObj = obj;
            ok1 = ((SubObj*)((char*)parmorObj + 528))->vf1(PowerArmor_GetArmorKeyword(), false);
            if (ok1 != 0) {
                p0 = *(__int64*)((char*)self);
                zero = 0;
                vtbl = *(__int64*)((char*)p0);
                avInfo = *(__int64*)((char*)vtbl + 256);
                armor = parmorObj;
                ok2 = TESObjectARMO_Protects(armor, avInfo, (int)zero);
                if (ok2 != 0) {
                    f8 = *(__int64*)((char*)self + 8);
                    framePtr = (__int64)&lframe;
                    uistackcount = 0;
                    *(__int64*)((char*)&lframe) = f8;
                    f16 = *(__int64*)((char*)self + 16);
                    *(__int64*)((char*)&lframe + 8) = f16;
                    armorAddr = (__int64)&parmorObj;
                    *(__int64*)((char*)&lframe + 16) = armorAddr;
                    countAddr = (__int64)&uistackcount;
                    *(__int64*)((char*)&lframe + 24) = countAddr;
                    f24 = *(__int64*)((char*)self + 24);
                    *(__int64*)((char*)&lframe + 32) = f24;

                    BGSInventoryItem_ForEachStack(item, framePtr);
                    result = 0;
                    goto exit_fn;
                }
            }
        }
    }
    result = 1;
exit_fn:
    return result;
}
}   // namespace f4m_1409d0ae0

// @f4 0x1409d1120
// <lambda_24d552ec28b89d37f140c5c7dce6084c>::operator()   powerarmor.cpp:392
namespace f4m_1409d1130 {
typedef unsigned char (*Callback)(__int64, __int64, int);
__int64 PowerArmor_GetArmorKeyword(__int64, __int64, int);
void BSTArray_Add_3(__int64, __int64, int);

int lambda_24d552ec_op_call(__int64 obj, __int64 obj2)
{
    __int64 ptr;
    unsigned int value;
    __int64 ptr2;
    unsigned int index;
    unsigned char flag;
    ptr = *(__int64*)obj2;
    if (*(unsigned char*)((char*)ptr + 0x1a) == 29) {
        value = *(int*)((char*)*(__int64*)obj + 0x14);
        if (*(int*)((char*)ptr + 0x14) != (int)value) {
            if (((Callback)*(__int64*)((char*)*(__int64*)((char*)ptr + 0x210) + 8))(ptr + 528, PowerArmor_GetArmorKeyword(obj, obj2, value), 0) != 0) {
                ptr2 = *(__int64*)((char*)obj2 + 8);
                index = 0;
                again:
                if (ptr2 != 0) {
                    flag = (*(unsigned char*)((char*)ptr2 + 0x24) & 7) != 0;
                    if (flag == 0) {
                        ++index;
                    }
                    ptr2 = *(__int64*)((char*)ptr2 + 0x10);
                    if (flag == 0) goto again;
                }
                BSTArray_Add_3(*(__int64*)((char*)obj + 8), *(__int64*)obj2, index);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409d1130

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

// @f4 0x1409d13f0
// PowerArmor::GetFirstRequiredItem   powerarmor.cpp:448
namespace f4m_1409d1400 {
// src: PC_PDB_2019 0x1409d1400

class TESForm
{
public:
    void* vtable;
    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
    uint8_t pad1B;
    uint32_t pad1C;
};

class BGSPickupPutdownSounds
{
public:
    void* vtable;
    void* pickupSound;
    void* putdownSound;
};

class TESDescription
{
public:
    void* vtable;
    uint32_t fileOffset;
    uint32_t pad0C;
    void* descriptionText;
};

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t i;
        float f;
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        return size == 0 ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return size == 0 ? 0 : static_cast<T*>(this->data) + size;
    }
};

class BGSConstructibleObject : public TESForm, public BGSPickupPutdownSounds, public TESDescription
{
public:
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequiredItemA;
};

namespace PowerArmor
{
    TESForm* GetFirstRequiredItem(BGSConstructibleObject& arConstructObject);
}

TESForm* PowerArmor::GetFirstRequiredItem(BGSConstructibleObject& arConstructObject)
{
    TESForm* result = 0;
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* requiredItems =
        arConstructObject.pRequiredItemA;
    if (requiredItems)
    {
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = requiredItems->begin();
        if (it != requiredItems->end())
        {
            result = it->first;
        }
    }
    return result;
}
}   // namespace f4m_1409d1400

// @f4 0x1409d1430
// <lambda_0b2ee2bbcd12c52496e08ccd2df818dc>::<lambda_0b2ee2bbcd12c52496e08ccd2df818dc>   powerarmor.cpp:454
namespace f4m_1409d1440 {
void* lambda_0b2ee2bb_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1409d1440

// @f4 0x1409d1440
// <lambda_0b2ee2bbcd12c52496e08ccd2df818dc>::operator()   powerarmor.cpp:451
namespace f4m_1409d1450 {
// src: reasoned name. Stores the value through the held pointer and returns 0.
uint32_t lambda_0b2ee2bb_op_call(void*** holder, void* value)
{
    **holder = value;
    return 0;
}
}   // namespace f4m_1409d1450

// @f4 0x1409d1450
// PowerArmor::GetItemRequiredToConstructMod   powerarmor.cpp:463
namespace f4m_1409d1460 {
class TESForm {
public: unsigned char base[0x10];unsigned int flags,formID;unsigned short unknown;unsigned char formType;unsigned char reserved[5];
 inline bool IsDeleted() const {return (flags>>5)&1;}
};
class TESBoundObject:public TESForm {};
class BGSConstructibleObject:public TESForm {public:unsigned char components[0x60-sizeof(TESForm)];TESForm* created;};
namespace BGSMod {namespace Attachment {class Mod:public TESForm {};}}
template<class T,class A> class BSTArray:public A,public BSTArrayBase {
public:inline T* begin(){if(size==0) return 0;return static_cast<T*>(data);}
 inline T* end(){if(size==0) return 0;return static_cast<T*>(data)+size;}
};
class TESDataHandler {public:unsigned char forms[0xdd0];BSTArray<BGSConstructibleObject*,BSTArrayHeapAllocator> recipes;};
extern TESDataHandler* DAT_1458cf080;
namespace PowerArmor {
TESForm* GetFirstRequiredItem(BGSConstructibleObject&);
struct RequiredItemFinder {
 const BGSMod::Attachment::Mod& mod;
 TESBoundObject* result;
 inline int operator()(BGSConstructibleObject* recipe) {
  if(!recipe) return 1;
  if(recipe->formType==0x8f && !recipe->IsDeleted() && recipe->created && recipe->created->formID==mod.formID) {
   TESForm* item=GetFirstRequiredItem(*recipe);
   if(item) result=static_cast<TESBoundObject*>(item);
  }
  return result==0;
 }
};
// src: PC_PDB_2019 0x1409d1460
TESBoundObject* GetItemRequiredToConstructMod(const BGSMod::Attachment::Mod& mod)
{
 RequiredItemFinder find={mod,0};
 for(BGSConstructibleObject* recipe:DAT_1458cf080->recipes) {
  if(!find(recipe)) break;
 }
 return find.result;
}
}
}   // namespace f4m_1409d1460

// @f4 0x1409d1530
// <lambda_af355c13c65c76f03114d427f24dce2f>::operator()   powerarmor.cpp:466
namespace f4m_1409d1540 {
uint64_t PowerArmor_GetFirstRequiredItem(uint64_t, uint64_t, uint64_t);

struct ObservedLayout2 {
    uint8_t unknown0[16];
    uint32_t field10;
    uint8_t unknown14[6];
    uint8_t field1a;
    uint8_t unknown1b[69];
    uint64_t field60;
};

struct ObservedLayout1 {
    uint64_t field0;
    uint64_t field8;
};

uint64_t lambda_af355c13_op_call(const ObservedLayout1* typed1, const ObservedLayout2* typed2)
{
    if (!(reinterpret_cast<uintptr_t>(typed2) == 0)) {
        const uint8_t value141 = typed2->field1a;
        if (!(value141 != 0x8f)) {
            const uint32_t value201 = typed2->field10;
            if (!((static_cast<uint8_t>((value201 >> 5)) & 1) != 0)) {
                const uint64_t value301 = typed2->field60;
                if (!(value301 == 0)) {
                    const uint64_t value391 = typed1->field0;
                    const uint32_t value421 = *reinterpret_cast<const uint32_t*>(value391 + 0x14);
                    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(value301 + 0x14);
                    if (!(value451 != value421)) {
                        const uint64_t callResult541 = PowerArmor_GetFirstRequiredItem(reinterpret_cast<uintptr_t>(typed2), reinterpret_cast<uintptr_t>(typed2), value301);
                        if (!(callResult541 == 0)) {
                            const uint64_t value641 = typed1->field8;
                            *reinterpret_cast<uint64_t*>(value641) = callResult541;
                        }
                    }
                }
            }
        }
    }
    const uint64_t value711 = typed1->field8;
    const uint64_t value771 = *reinterpret_cast<const uint64_t*>(value711);
    return static_cast<uint8_t>(value771 == static_cast<uint64_t>(0));
}
}   // namespace f4m_1409d1540

// @f4 0x1409d15a0
// <lambda_2bab55caa95e0141d1cf3a3e6b412da1>::operator()   powerarmor.cpp:551
namespace f4m_1409d15b0 {
class Checker_1409d15b0
{
public:
    virtual void v0();
    virtual bool Check(void* arg, int flag);
};

struct Object_1409d15b0
{
    char pad00[0x210];
    Checker_1409d15b0 checker;  // 0x210
};

struct ObjectArray_1409d15b0 : public BSScrapArrayAllocator
{
    BSTArrayBase base;          // 0x18
};

struct Collector_1409d15b0
{
    ObjectArray_1409d15b0* array;

    int lambda_2bab55ca_op_call(Object_1409d15b0* object);
};

void* PowerArmor_GetFrameKeyword() throw();

int Collector_1409d15b0::lambda_2bab55ca_op_call(Object_1409d15b0* object)
{
    if (object->checker.Check(PowerArmor_GetFrameKeyword(), 0))
    {
        ObjectArray_1409d15b0* a = array;
        uint32_t capacity = a->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(a);
        uint32_t index = a->base.AddUninitialized(functor, capacity, sizeof(Object_1409d15b0*));
        if (index != 0xffffffff)
        {
            Object_1409d15b0** slot = (Object_1409d15b0**)a->data + index;
            if (slot)
                *slot = object;
        }
    }
    return 1;
}
}   // namespace f4m_1409d15b0

// @f4 0x1409d1670
// <lambda_0b2b5b05dbe7f9244cfdb28b92cf6234>::operator()   powerarmor.cpp:562
namespace f4m_1409d1680 {
extern "C" void BGSKeywordForm_ForEachKeyword(void* self, void* args);

struct Cls_1409d1680 {
    void* unk00;
    void* unk08;
    char* unk10;
};

extern "C" bool lambda_0b2b5b05_op_call(Cls_1409d1680* self, uint8_t* arg)
{
    struct {
        void* a;
        void* b;
        uint8_t** c;
        void* d;
    } args;
    args.a = self->unk00;
    args.b = self->unk08;
    args.c = &arg;
    args.d = self->unk10;
    BGSKeywordForm_ForEachKeyword(arg + 0x208, &args);
    return *self->unk10 == 0;
}
}   // namespace f4m_1409d1680

// @f4 0x1409d16f0
// <lambda_37cea51c85ada6037d909beedf08c8ce>::operator()   powerarmor.cpp:587
namespace f4m_1409d1700 {
struct Form;
struct SceneObject;
struct FormList;
struct SceneChildren;

struct SceneLookup
{
    FormList* const* allowedForms;
    bool* found;
    SceneObject** matchedObject;
};

struct SceneVisitor : SceneLookup
{
    SceneObject* const* candidate;

    SceneVisitor(const SceneLookup& lookup, SceneObject* const& object)
        : SceneLookup(lookup), candidate(&object)
    {
    }
};

void BGSKeywordForm_ForEachKeyword_2(SceneChildren* children, const SceneVisitor& visitor);

struct SceneObject
{
    SceneChildren& Children()
    {
        return *reinterpret_cast<SceneChildren*>(reinterpret_cast<char*>(this) + 0x208);
    }
};

bool lambda_37cea51c_op_call(const SceneLookup& lookup, SceneObject* object)
{
    SceneVisitor visitor(lookup, object);
    BGSKeywordForm_ForEachKeyword_2(&object->Children(), visitor);
    return !*lookup.found;
}
}   // namespace f4m_1409d1700

// @f4 0x1409d1770
// <lambda_310473cb723b3db0ec3b752ab367edf5>::operator()   powerarmor.cpp:564
namespace f4m_1409d1780 {
class TESForm;
class BGSKeyword;

BGSKeyword* PowerArmor_GetFrameKeyword();                                 // returns the global keyword form if it is set
bool TESObjectREFR_WornHasKeyword(TESForm* a_form, BGSKeyword* a_keyword);  // keyword test on a form

// src: reasoned name; per-keyword visitor that takes the first keyword (other than the global one)
// the form has, writes the paired value out and stops the walk
struct FindFirstMatchingKeywordFunctor
{
    TESForm* form;       // 00
    void** result;       // 08
    void** value;        // 10
    bool* found;         // 18

    bool operator()(BGSKeyword* a_keyword);
};

bool FindFirstMatchingKeywordFunctor::operator()(BGSKeyword* a_keyword)
{
    if (a_keyword != PowerArmor_GetFrameKeyword() && TESObjectREFR_WornHasKeyword(form, a_keyword)) {
        *result = *value;
        *found = true;
    }
    return !*found;
}
}   // namespace f4m_1409d1780

// @f4 0x1409d17f0
// <lambda_0eff4c807139b30f0fec7fb320a1a39d>::operator()   powerarmor.cpp:589
namespace f4m_1409d1800 {
// addr: 0x1409d1800
// src: public symbol PC_PDB_2019 0x1409d1800
// lambda operator()(apKeyword)

class KeywordList_1409d1800 {
public:
    virtual void vf0();
    virtual bool Matches(void* apKeyword, int a2);
};

struct Entry_1409d1800 {
    char pad[0x1a];
    uint8_t type;
    char pad2[0x210 - 0x1b];
    KeywordList_1409d1800 list;
};

struct Holder_1409d1800 {
    char pad[0x20];
    Entry_1409d1800** data;
    char pad2[8];
    uint32_t size;
    bool empty() /* size test */ { return size == 0; }
    Entry_1409d1800** begin() /* first slot */ { if (empty()) return 0; return data; }
    Entry_1409d1800** end() /* past last slot */ { if (empty()) return 0; return data + size; }
};

struct Lambda_1409d1800 {
    Holder_1409d1800** holder;
    bool* found;
    void** out;
    void** src;

};

uint32_t lambda_0eff4c80_op_call(Lambda_1409d1800* self, void* apKeyword) {
    Holder_1409d1800& h = **self->holder;
    bool r = false;
    Entry_1409d1800** it = h.begin();
    Entry_1409d1800** end = h.end();
    for (; it != end; ++it) {
        Entry_1409d1800* e = *it;
        if (e->type == 0x1d && e->list.Matches(apKeyword, 0)) {
            r = true;
            break;
        }
    }
    *self->found = r;
    if (*self->found) {
        *self->out = *self->src;
    }
    return !*self->found;
}
}   // namespace f4m_1409d1800

// @f4 0x1409d18b0
// PowerArmor::GetBatteryObject   powerarmor.cpp:627
namespace f4m_1409d18c0 {
class BSScrapArrayAllocator {
public:
    void Deallocate() throw();
    void* heap;
    void** data;
    uint32_t capacity;
};

struct ScrapPtrArray_1409d18c0 : BSScrapArrayAllocator {
    BSTArrayBase entries;
};

struct Inner_1409d18c0 {
    char pad00[0x68];
    uint32_t count;             // 0x68
};

struct Owner_1409d18c0 {
    char pad00[0xf8];
    Inner_1409d18c0* inner;     // 0xf8

    void* PowerArmor_GetBatteryObject();
};

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor&, uint32_t, uint32_t) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void* PowerArmor_GetBatteryKeyword() throw();
int TESObjectREFR_GetKeywordItemCount(Owner_1409d18c0* target, void* context, uint32_t a, uint32_t b, ScrapPtrArray_1409d18c0* out) throw();

void* Owner_1409d18c0::PowerArmor_GetBatteryObject()
{
    void* result = 0;
    Owner_1409d18c0* target = 0;
    if (inner && inner->count != 0)
        target = this;

    ScrapPtrArray_1409d18c0 found;
    found.heap = 0;
    found.data = 0;
    found.capacity = 0;
    BSTArrayBase_ctor(&found.entries);
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&found);
        BSTArrayBase_InitialReserve(&found.entries, allocate, 1, sizeof(void*));
    }

    if (target)
    {
        if (TESObjectREFR_GetKeywordItemCount(target, PowerArmor_GetBatteryKeyword(), 0, 0, &found))
            result = *found.data;
    }
    if (found.data)
    {
        found.Deallocate();
        found.entries.size = 0;
    }
    BSTArrayBase_dtor(&found.entries);
    return result;
}
}   // namespace f4m_1409d18c0

// @f4 0x1409d1990
// PowerArmor::RestoreBattery   powerarmor.cpp:658
namespace f4m_1409d19a0 {
struct Actor;
struct ActorValueInfo;

// Field names and order from the game's type information. // src: PDB 1.10.155
struct ActorValue
{
	ActorValueInfo* pABSORB_CHANCE;
	ActorValueInfo* pACTION_POINTS;
	ActorValueInfo* pAGGRESSION;
	ActorValueInfo* pAGILITY;
	ActorValueInfo* pAIM_STABILITY;
	ActorValueInfo* pALCHEMY;
	ActorValueInfo* pANIMATION_MULT;
	ActorValueInfo* pARMOR_PERKS;
	ActorValueInfo* pASSISTANCE;
	ActorValueInfo* pATTACK_DAMAGE_MULT;
	ActorValueInfo* pBLINDNESS;
	ActorValueInfo* pBLOCK;
	ActorValueInfo* pBLOODY_MESS;
	ActorValueInfo* pBOW_SPEED_BONUS;
	ActorValueInfo* pBOW_STAGGER_BONUS;
	ActorValueInfo* pBRAIN_CONDITION;
	ActorValueInfo* pCARRY_WEIGHT;
	ActorValueInfo* pCHARISMA;
	ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
	ActorValueInfo* pCONFIDENCE;
	ActorValueInfo* pCRITICAL_CHANCE;
	ActorValueInfo* pDAMAGE_RESISTANCE;
	ActorValueInfo* pDEAFNESS;
	ActorValueInfo* pENCHANTING;
	ActorValueInfo* pENDURANCE;
	ActorValueInfo* pENDURANCE_CONDITION;
	ActorValueInfo* pEXPERIENCE;
	ActorValueInfo* pHEALTH;
	ActorValueInfo* pHEAL_RATE_MULT;
	ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
	ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
	ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
	ActorValueInfo* pINTELLIGENCE;
	ActorValueInfo* pINVISIBILITY;
	ActorValueInfo* pKARMA;
	ActorValueInfo* pLEFT_ATTACK_CONDITION;
	ActorValueInfo* pLEFT_ITEM_CHARGE;
	ActorValueInfo* pLEFT_MOBILITY_CONDITION;
	ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
	ActorValueInfo* pLOCKPICKING;
	ActorValueInfo* pLUCK;
	ActorValueInfo* pMASS;
	ActorValueInfo* pMELEE_DAMAGE;
	ActorValueInfo* pMORALITY;
	ActorValueInfo* pMOVEMENT_NOISE_MULT;
	ActorValueInfo* pNIGHT_EYE_BONUS;
	ActorValueInfo* pPERCEPTION;
	ActorValueInfo* pPERCEPTION_CONDITION;
	ActorValueInfo* pPICKPOCKET;
	ActorValueInfo* pPOISON_RESISTANCE;
	ActorValueInfo* pPOWER_ARMOR_BATTERY;
};

ActorValue* BSTSingletonImplicit_QInstance();
bool Actor_IsActorValueDamaged(Actor* arWearer, const ActorValueInfo* arInfo);
void Actor_HandleRestoreActorValue(Actor* arWearer, const ActorValueInfo* arInfo, float afSecondsElapsed);
bool Actor_UpdateRegenDelay(Actor* arWearer, const ActorValueInfo* arInfo, float afSecondsElapsed);

// PowerArmor::RestoreBattery  // src: PDB 1.10.155
void PowerArmor_RestoreBattery(Actor* arWearer, float afDelta)
{
	ActorValue* values = BSTSingletonImplicit_QInstance();
	bool updated = Actor_UpdateRegenDelay(arWearer, values->pPOWER_ARMOR_BATTERY, afDelta);
	values = BSTSingletonImplicit_QInstance();
	if (Actor_IsActorValueDamaged(arWearer, values->pPOWER_ARMOR_BATTERY) && !updated)
	{
		values = BSTSingletonImplicit_QInstance();
		Actor_HandleRestoreActorValue(arWearer, values->pPOWER_ARMOR_BATTERY, afDelta);
	}
}
}   // namespace f4m_1409d19a0

// @f4 0x1409d1a10
// PowerArmor::GetInventoryObjectFirstStackExtra   powerarmor.cpp:671
namespace f4m_1409d1a20 {
struct Object;
struct Entry;

struct Object
{
    uint8_t unknown000[0x8];
    Entry* unknown008;
};

struct Entry
{
    uint8_t unknown000[0x18];
    void* unknown018;
};

extern uint64_t DAT_1458d4980;
void InventoryInterface_Handle_ctor(uint8_t*, uint64_t, void*);
void InventoryInterface_Handle_dtor(uint8_t*);  // TableId_Lookup (src: f4decomp symbol map)
Object* BGSInventoryInterface_RequestInventoryItem(uint64_t, uint8_t*);  // BGSInventoryInterface::RequestInventoryItem (src: PDB 1.10.155)
bool TESObjectREFR_MakeInventoryChanges(void*);  // TESObjectREFR::MakeInventoryChanges (src: PDB 1.10.155)
uint64_t TESObjectREFR_GetHandle(void*, uint8_t*);

namespace PowerArmor {
    void* GetInventoryObjectFirstStackExtra(void*, void*);
}

// src: PDB 1.10.155 (function name, parameter names)
void* PowerArmor::GetInventoryObjectFirstStackExtra(void* ref, void* object)
{
    bool flag;
    uint64_t value;
    Object* object2;
    void* entry;
    uint8_t count[8];
    uint8_t index[8];

    entry = NULL;
    flag = TESObjectREFR_MakeInventoryChanges(ref);
    if (flag)
    {
        value = TESObjectREFR_GetHandle(ref, index);
        InventoryInterface_Handle_ctor(count, value, object);
        object2 = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, count);
        if (object2 != NULL)
        {
            entry = object2->unknown008->unknown018;
        }
        InventoryInterface_Handle_dtor(count);
    }
    return entry;
}
}   // namespace f4m_1409d1a20

// @f4 0x1409d1a90
// PowerArmor::RepositionFurnitureOnExit   powerarmor.cpp:690
namespace f4m_1409d1aa0 {
// src: PC_PDB_2019 0x1409d1aa0

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& r) : x(r.x), y(r.y), z(r.z) {}
};

class TESWorldSpace;
class TESObjectCELL;

class NiAVObject {
public:
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual NiAVObject* vfn06(); // +0x30

    uint8_t unk08[0x108 - 0x08];
    union {
        uint64_t uiFlags;
        struct {
            uint64_t unk0_13 : 14;
            uint64_t bBit14 : 1;
        };
    }; // +0x108
    uint8_t unk110[0x1A0 - 0x110];
    float f1A0; // +0x1A0
    float f1A4; // +0x1A4
    uint8_t unk1A8[0x1B4 - 0x1A8];
    float f1B4; // +0x1B4
};

class TESObjectREFR {
public:
    void SetLocationOnReference(const NiPoint3& arPos);
    void SetAngleOnReferenceZ(float afAngle);
    TESWorldSpace* GetWorldspace();
    static void MoveRefToNewSpace(TESObjectREFR* apRef, TESObjectCELL* apCell, TESWorldSpace* apWorld);

    virtual void vfn00(); virtual void vfn01(); virtual void vfn02(); virtual void vfn03();
    virtual void vfn04(); virtual void vfn05(); virtual void vfn06(); virtual void vfn07();
    virtual void vfn08(); virtual void vfn09(); virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29(); virtual void vfn30(); virtual void vfn31();
    virtual void vfn32(); virtual void vfn33(); virtual void vfn34(); virtual void vfn35();
    virtual void vfn36(); virtual void vfn37(); virtual void vfn38(); virtual void vfn39();
    virtual void vfn40(); virtual void vfn41(); virtual void vfn42(); virtual void vfn43();
    virtual void vfn44(); virtual void vfn45(); virtual void vfn46(); virtual void vfn47();
    virtual void vfn48(); virtual void vfn49(); virtual void vfn50(); virtual void vfn51();
    virtual void vfn52(); virtual void vfn53(); virtual void vfn54(); virtual void vfn55();
    virtual void vfn56(); virtual void vfn57(); virtual void vfn58(); virtual void vfn59();
    virtual void vfn60(); virtual void vfn61(); virtual void vfn62(); virtual void vfn63();
    virtual void vfn64(); virtual void vfn65(); virtual void vfn66(); virtual void vfn67();
    virtual void vfn68(); virtual void vfn69(); virtual void vfn70(); virtual void vfn71();
    virtual void vfn72(); virtual void vfn73(); virtual void vfn74(); virtual void vfn75();
    virtual void vfn76(); virtual void vfn77(); virtual void vfn78(); virtual void vfn79();
    virtual void Update3DPosition(bool abWarp); // +0x280 (80)
    virtual void vfn81(); virtual void vfn82(); virtual void vfn83(); virtual void vfn84();
    virtual void vfn85(); virtual void vfn86(); virtual void vfn87(); virtual void vfn88();
    virtual void vfn89(); virtual void vfn90(); virtual void vfn91(); virtual void vfn92();
    virtual void vfn93(); virtual void vfn94(); virtual void vfn95(); virtual void vfn96();
    virtual void vfn97(); virtual void vfn98(); virtual void vfn99(); virtual void vfn100();
    virtual void vfn101(); virtual void vfn102(); virtual void vfn103(); virtual void vfn104();
    virtual void vfn105(); virtual void vfn106(); virtual void vfn107(); virtual void vfn108();
    virtual void vfn109(); virtual void vfn110(); virtual void vfn111(); virtual void vfn112();
    virtual void vfn113(); virtual void vfn114(); virtual void vfn115(); virtual void vfn116();
    virtual void vfn117(); virtual void vfn118(); virtual void vfn119(); virtual void vfn120();
    virtual void vfn121(); virtual void vfn122(); virtual void vfn123(); virtual void vfn124();
    virtual void vfn125(); virtual void vfn126(); virtual void vfn127(); virtual void vfn128();
    virtual void vfn129(); virtual void vfn130(); virtual void vfn131(); virtual void vfn132();
    virtual void vfn133(); virtual void vfn134(); virtual void vfn135(); virtual void vfn136();
    virtual void vfn137(); virtual void vfn138(); virtual void vfn139();
    virtual NiAVObject* Get3D(); // +0x460 (140)
    virtual void vfn141(); virtual void vfn142(); virtual void vfn143(); virtual void vfn144();
    virtual void vfn145(); virtual void vfn146(); virtual void vfn147(); virtual void vfn148();
    virtual void vfn149(); virtual void vfn150(); virtual void vfn151(); virtual void vfn152();
    virtual void vfn153(); virtual void vfn154(); virtual void vfn155(); virtual void vfn156();
    virtual void vfn157(); virtual void vfn158(); virtual void vfn159(); virtual void vfn160();
    virtual void vfn161(); virtual void vfn162(); virtual void vfn163(); virtual void vfn164();
    virtual void vfn165(); virtual void vfn166(); virtual void vfn167(); virtual void vfn168();
    virtual void vfn169(); virtual void vfn170(); virtual void vfn171(); virtual void vfn172();
    virtual void vfn173(); virtual void vfn174(); virtual void vfn175(); virtual void vfn176();
    virtual void vfn177(); virtual void vfn178(); virtual void vfn179(); virtual void vfn180();
    virtual void vfn181(); virtual void vfn182(); virtual void vfn183(); virtual void vfn184();
    virtual void vfn185(); virtual void vfn186(); virtual void vfn187(); virtual void vfn188();
    virtual void vfn189(); virtual void vfn190(); virtual void vfn191(); virtual void vfn192();
    virtual void vfn193(); virtual void vfn194(); virtual void vfn195(); virtual void vfn196();
    virtual void vfn197(); virtual void vfn198();
    virtual float vfn199(); // +0x638 (199)

    uint8_t unk08[0xB8 - 0x08];
    TESObjectCELL* pParentCell; // +0xB8
    uint8_t unkC0[0xD0 - 0xC0];
    NiPoint3 Location; // +0xD0
};

class Actor : public TESObjectREFR {
public:
    void DisableCollision() const;
};

namespace PowerArmor {

// src: PC_PDB_2019 0x1409d1aa0
void RepositionFurnitureOnExit(Actor& arWearer, TESObjectREFR& arFurniture)
{
    NiPoint3 pos = arWearer.Location;
    arWearer.DisableCollision();
    arFurniture.SetLocationOnReference(pos);
    arFurniture.SetAngleOnReferenceZ(arWearer.vfn199());
    NiAVObject* p3D = arFurniture.Get3D();
    if (p3D) {
        arFurniture.Update3DPosition(true);
        if (static_cast<uint8_t>(p3D->uiFlags >> 14) & 1) {
            NiAVObject* pParent = p3D->vfn06();
            if (pParent) {
                pParent->f1B4 = 1.0f;
                pParent->f1A4 = 1.0f;
                (&pParent->f1A0)[0] = 1.0f;
                pParent->uiFlags |= 0x2000000000ULL;
            }
        }
    }
    TESObjectCELL* pCell = arWearer.pParentCell;
    if (arFurniture.pParentCell != pCell) {
        TESObjectREFR::MoveRefToNewSpace(&arFurniture, pCell, arWearer.GetWorldspace());
    }
}

} // namespace PowerArmor
}   // namespace f4m_1409d1aa0

// @f4 0x1409d1fa0
// <lambda_eaddc55d6b713f36a1347fcb9b0bcf8e>::operator()   powerarmor.cpp:741
namespace f4m_1409d1fb0 {
class KindVisitContext;

// src: reasoned name. A form as seen here: its type byte at +0x1a.
struct TypedForm {
    char unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned name. A visitor holding its context.
struct FormTypeVisitor {
    KindVisitContext* context;  // 00
};

void BSTArray_Add_4(KindVisitContext* context, TypedForm** form);  // handles a form of the type

// src: reasoned name (one instance of a visitor template). Hands forms of type 0x1d to the context; always asks for
// the next one.
uint32_t lambda_eaddc55d_op_call(FormTypeVisitor* visitor, TypedForm** form)
{
    if ((*form)->formType == 0x1d) {
        BSTArray_Add_4(visitor->context, form);
    }
    return 1;
}
}   // namespace f4m_1409d1fb0

// @f4 0x1409d1fe0
// <lambda_e4c182457dda5b23734be0af26052416>::operator()   powerarmor.cpp:749
namespace f4m_1409d1ff0 {
// The inline-buffer array's constructors and teardown.  src: traced callees
extern "C" void BSTArrayBase_ctor(void* arrayBase);
extern "C" void BSTArrayBase_dtor(void* arrayBase);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);

// The allocator flags of a small array.  src: RTTI (class key)
struct BSTSmallArrayFlags {
    enum { kInlineBuffer = 0x80000000u };
};

// The inline-buffer allocator of a small array.  src: RTTI
template <class T, uint32_t N>
struct BSTSmallArrayHeapAllocator {
    uint32_t capacityAndFlags;  // 0x00
    uint32_t unknown004;        // 0x04
    union {
        T inlineBuffer[N];  // 0x08
        void* heapBlock;    // 0x08
    };
};

// An array whose first elements live inside the object.  src: reasoned name
template <class T, uint32_t N>
struct BSTSmallArray {
    BSTSmallArrayHeapAllocator<T, N> allocator;  // 0x00
    BSTArrayBase base;                           // 0x18

    T* data()
    {
        return (allocator.capacityAndFlags & BSTSmallArrayFlags::kInlineBuffer) != 0
                   ? allocator.inlineBuffer
                   : static_cast<T*>(allocator.heapBlock);
    }
    T& operator[](uint32_t index) { return data()[index]; }
    uint32_t size() const { return base.size; }
};

// Starts an inline-buffer array: mark the buffer live and reset the count.
template <class T, uint32_t N>
inline void StartSmallArray(BSTSmallArray<T, N>* array)
{
    uint32_t& flags = array->allocator.capacityAndFlags;
    flags &= BSTSmallArrayFlags::kInlineBuffer;
    flags |= BSTSmallArrayFlags::kInlineBuffer;
    BSTArrayBase_ctor(&array->base);
}

// Tears an inline-buffer array down, releasing a heap block when there is one.
template <class T, uint32_t N>
inline void FinishSmallArray(BSTSmallArray<T, N>* array)
{
    if ((array->allocator.capacityAndFlags & BSTSmallArrayFlags::kInlineBuffer) != 0 ||
        array->allocator.heapBlock != 0) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}

// The reference the transfer applies to.  src: reasoned name
struct TESObjectREFR {
    void** vtable;  // 0x000
};

// The object that owns the reference.  src: reasoned name
struct QuickContainerOwner {
    void* reference;  // +0x000
};

// The source the transfer copies from.  src: reasoned name
struct TransferSource {
    void* entry;  // +0x00
};

// The parameters of one transfer.  src: reasoned name (same shape as the
// sibling HUDQuickContainer transfer)
struct ItemListArgs {
    BSTSmallArray<uint32_t, 4> items;  // 0x00
    void* entry;                       // 0x20
    int32_t value;                     // 0x28
    int32_t mode;                      // 0x2C
    void* unknown030;                  // 0x30
    void* unknown038;                  // 0x38
    void* unknown040;                  // 0x40
};

// Moves one quick-container entry onto the owner's reference.
// src: reasoned name
int lambda_e4c18245_op_call(QuickContainerOwner* self, TransferSource* source)
{
    ItemListArgs args;
    void* entry = source->entry;
    StartSmallArray(&args.items);
    args.entry = entry;

    args.value = 1;
    args.mode = 0;
    args.unknown030 = NULL;
    args.unknown038 = NULL;
    args.unknown040 = NULL;

    TESObjectREFR* ref = static_cast<TESObjectREFR*>(self->reference);
    int32_t ignored;
    reinterpret_cast<void(__fastcall*)(TESObjectREFR*, int32_t*, ItemListArgs*)>(
        ref->vtable[0x368 / sizeof(void*)])(ref, &ignored, &args);

    FinishSmallArray(&args.items);

    return 1;
}
}   // namespace f4m_1409d1ff0

// @f4 0x1409d2090
// PowerArmor::InitializeBatteryValue   powerarmor.cpp:804
namespace f4m_1409d20a0 {
// src: PC_PDB_2019 0x1409d20a0

class TESObjectREFR;
class TESBoundObject;
class ExtraDataList;
class ActorValue;

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue {
public:
    char reserved[0x190];
    uint64_t index;
};

class BGSInventoryList {
public:
    char reserved[0x68];
    uint32_t count;
};

class TESObjectREFR {
public:
    char reserved[0xf8];
    BGSInventoryList* pInventoryList;
};

class TESBoundObject {
};

extern float DAT_14372a848;
extern const float DAT_142c4b1f0;

class ExtraDataList {
public:
    float GetHealthPerc() const;
};

class TESForm {
public:
    virtual ~TESForm();
    char reserved[0x50];
};

class ActorValueOwner {
public:
    virtual void unknown0() = 0;
    virtual void unknown1() = 0;
    virtual void unknown2() = 0;
    virtual void unknown3() = 0;
    virtual void unknown4() = 0;
    virtual void unknown5() = 0;
    virtual void ModActorValue(int aMode, uint64_t aIndex, float aValue) = 0;
    virtual void unknown7() = 0;
    virtual void unknown8() = 0;
    virtual void SetActorValue(uint64_t aIndex, float aValue) = 0;
};

class Actor : public TESForm, public ActorValueOwner {
};

namespace PowerArmor {
    TESBoundObject* GetBatteryObject(TESObjectREFR& aRef);
    const ExtraDataList* GetInventoryObjectFirstStackExtra(TESObjectREFR& aRef, TESBoundObject& aObject);

    void InitializeBatteryValue(Actor& arActor, TESObjectREFR* apArmorFurniture)
    {
        TESBoundObject* pBattery = apArmorFurniture ? GetBatteryObject(*apArmorFurniture) : nullptr;
        float fHealth = 0.0f;
        float fFull = DAT_14372a848;
        ActorValue& rValue = BSTSingletonImplicit<ActorValue>::QInstance();
        arActor.SetActorValue(rValue.index, fFull);
        if (pBattery) {
            BGSInventoryList* pList = apArmorFurniture->pInventoryList;
            if (pList && pList->count) {
                const ExtraDataList* pExtra = GetInventoryObjectFirstStackExtra(*apArmorFurniture, *pBattery);
                if (pExtra) {
                    fHealth = pExtra->GetHealthPerc();
                    if (fHealth >= 0.0f) {
                        fFull = DAT_14372a848;
                        ActorValue& rValue2 = BSTSingletonImplicit<ActorValue>::QInstance();
                        arActor.ModActorValue(2, rValue2.index, fFull * fHealth - fFull);
                    }
                }
            }
        } else if (apArmorFurniture) {
            ActorValue& rValue3 = BSTSingletonImplicit<ActorValue>::QInstance();
            arActor.SetActorValue(rValue3.index, DAT_142c4b1f0);
        }
    }
}
}   // namespace f4m_1409d20a0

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

// @f4 0x1409d2900
// PowerArmor::EventHandler::ProcessEvent   powerarmor.cpp:1038
namespace f4m_1409d2910 {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

class TBO_InstanceData;

// src: PC_PDB_2019 (ExtraDataList::SetCanExitPowerArmor)
class ExtraDataList {
public:
    void SetCanExitPowerArmor(bool abCanExit);
};

// The form part of a reference: the form type lies at 0x1a.  src: PC_PDB_2019 (TESForm)
class Unknown1409d2910Form {
public:
    virtual ~Unknown1409d2910Form();

    void* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t iInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint32_t unk1c;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

// The keyword interface of a reference.  src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase {
public:
    virtual void Unk00();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};


// src: PC_PDB_2019 (TESObjectREFR); only the members this function reads
class TESObjectREFR : public Unknown1409d2910Form, public IKeywordFormBase {
public:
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
    ExtraDataList* pExtraList;

    // The reference as an actor (form type 0x41), or null.
    Actor* AsActor() { return cFormType == 0x41 ? reinterpret_cast<Actor*>(this) : nullptr; }
};

// A reference-counted pointer.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// Sent when a reference leaves a trigger.  src: PC_PDB_2019 (TESTriggerLeaveEvent)
struct TESTriggerLeaveEvent {
    NiPointer<TESObjectREFR> hTrigger;
    NiPointer<TESObjectREFR> hActionRef;
};

// The keyword the trigger must carry.
const BGSKeyword* PowerArmor_GetPreventExitTriggerKeyword();

namespace PowerArmor {

bool QActorInPowerArmor(const Actor& arActor);  // src: PC_PDB_2019 0x1409cc980

// src: PC_PDB_2019 (PowerArmor::EventHandler); only the sink this function belongs to is modelled
class EventHandler : public BSTEventSink<TESTriggerLeaveEvent> {
public:
    virtual BSEventNotifyControl ProcessEvent(const TESTriggerLeaveEvent& arEvent, BSTEventSource<TESTriggerLeaveEvent>*);
};

// Lets an actor in power armor exit it again when it leaves a trigger that carries the keyword.
// src: PC_PDB_2019 0x1409d2910
BSEventNotifyControl EventHandler::ProcessEvent(const TESTriggerLeaveEvent& arEvent, BSTEventSource<TESTriggerLeaveEvent>*)
{
    TESObjectREFR* pTrigger = arEvent.hTrigger.get();
    if (pTrigger && arEvent.hActionRef.get() && pTrigger->HasKeyword(PowerArmor_GetPreventExitTriggerKeyword(), nullptr)
        && arEvent.hActionRef->AsActor() && QActorInPowerArmor(*arEvent.hActionRef->AsActor())) {
        arEvent.hActionRef->pExtraList->SetCanExitPowerArmor(true);
    }
    return BSEventNotify_Continue;
}

}
}   // namespace f4m_1409d2910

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

// @f4 0x1409d2a10
// PowerArmor::EventHandler::RemoveListener   powerarmor.cpp:878
namespace f4m_1409d2a20 {
extern "C" void BSSpinLock_Lock(BSSpinLock* self, uint32_t flag);
extern "C" void TESObjectREFR_Events_UnregisterForHit(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTriggerEnter(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTriggerLeave(void* self);

struct Cls_1409d2a20 {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    BSSpinLock lock;
    uint32_t unk20;
};

struct RefCount_1409d2a20 {
    volatile long unk00;
    volatile long refCount;
};

extern "C" void PowerArmor_EventHandler_RemoveListener(Cls_1409d2a20* self)
{
    BSSpinLock* lock = &self->lock;
    BSSpinLock_Lock(lock, 0);
    if (self->unk20 == 1) {
        TESObjectREFR_Events_UnregisterForHit(self);
        TESObjectREFR_Events_UnregisterForTriggerEnter(&self->unk08);
        TESObjectREFR_Events_UnregisterForTriggerLeave(&self->unk10);
    }
    --self->unk20;
    if (lock != nullptr) {
        RefCount_1409d2a20* rc = reinterpret_cast<RefCount_1409d2a20*>(lock);
        long val = rc->refCount;
        long next = val - 1;
        if (next == 0) {
            rc->unk00 = next;
            _mm_mfence();
            _InterlockedCompareExchange(&rc->refCount, next, val);
        } else {
            _InterlockedDecrement(&rc->refCount);
        }
    }
}
}   // namespace f4m_1409d2a20

// @f4 0x1409d2a90
// PowerArmor::ApplyDamageToBatteryItem   powerarmor.cpp:897
namespace f4m_1409d2aa0 {
// addr: 0x1409d2aa0
// src: public symbol PC_PDB_2019 0x1409d2aa0
// PowerArmor::ApplyDamageToBatteryItem(arArmorFurniture, afBatteryHealth)

class TESBoundObject_1409d2aa0;
class TESObjectREFR_1409d2aa0;

extern TESBoundObject_1409d2aa0* PowerArmor_GetBatteryObject(TESObjectREFR_1409d2aa0* refr) throw();
extern bool TESObjectREFR_MakeInventoryChanges(TESObjectREFR_1409d2aa0* refr) throw();
extern void TESObjectREFR_FindAndWriteStackDataForInventoryItem(TESObjectREFR_1409d2aa0* refr, TESBoundObject_1409d2aa0* item, void* cmp, void* wr, bool (*fn)(void*, void*), bool split) throw();
extern bool CompareObjectFormTypes_2(void*, void*);

extern const char DAT_142c5c928;
extern const char DAT_142d11050;

class CheckStackIDFunctor_1409d2aa0 {
public:
    const void* vptr;
    uint32_t stackID;
};

class SetHealthFunctor_1409d2aa0 {
public:
    const void* vptr;
    bool shouldModify;
    bool shouldSplit;
    uint8_t pad0c[4];
    float health;
};

class BGSInventoryList_1409d2aa0 {
public:
    uint8_t pad00[0x68];
    uint32_t count;
};

class TESObjectREFR_1409d2aa0 {
public:
    uint8_t pad00[0xf8];
    BGSInventoryList_1409d2aa0* list;
};

void PowerArmor_ApplyDamageToBatteryItem(TESObjectREFR_1409d2aa0* arArmorFurniture, float afBatteryHealth) throw()
{
    TESBoundObject_1409d2aa0* battery = PowerArmor_GetBatteryObject(arArmorFurniture);
    BGSInventoryList_1409d2aa0* list = arArmorFurniture->list;
    if (list && list->count != 0 && battery) {
        if (TESObjectREFR_MakeInventoryChanges(arArmorFurniture)) {
            CheckStackIDFunctor_1409d2aa0 findFirstStack;
            SetHealthFunctor_1409d2aa0 setHealthFunctor;
            setHealthFunctor.health = afBatteryHealth;
            findFirstStack.vptr = &DAT_142c5c928;
            setHealthFunctor.vptr = &DAT_142d11050;
            findFirstStack.stackID = 0;
            setHealthFunctor.shouldModify = true;
            setHealthFunctor.shouldSplit = true;
            TESObjectREFR_FindAndWriteStackDataForInventoryItem(arArmorFurniture, battery, &findFirstStack, &setHealthFunctor, CompareObjectFormTypes_2, true);
        }
    }
}
}   // namespace f4m_1409d2aa0

// @f4 0x1409d2b40
// `anonymous namespace'::GetEquippedObjectExtra   powerarmor.cpp:1057
namespace f4m_1409d2b50 {
extern "C" void* TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void InventoryInterface_Handle_ctor(void* out, void* a, void* b);
extern "C" void* BGSInventoryInterface_RequestInventoryItem(void* self, void* key);
extern "C" void BGSInventoryItem_ForEachStack_2(void* self, void* out);
extern "C" void InventoryInterface_Handle_dtor(void* self);
extern "C" void* DAT_1458d4980;

struct Cls_1409d2b50 {
    uint8_t unk00[0x18];
    void* unk18;
};

struct Key_1409d2b50 {
    void* unk00;
    uint16_t unk08;
    uint8_t unk0a[6];
    void* unk10;
    void* unk18;
};

extern "C" void* GetEquippedObjectExtra_f(void* self, void* arg)
{
    void* result = nullptr;
    if (arg != nullptr) {
        uint8_t buf60[8];
        void* rax = TESObjectREFR_GetHandle(self, buf60);
        uint8_t key58[8];
        InventoryInterface_Handle_ctor(key58, rax, arg);
        void* found = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, key58);
        Key_1409d2b50 key;
        key.unk00 = nullptr;
        key.unk08 = 0;
        key.unk10 = arg;
        key.unk18 = nullptr;
        if (found != nullptr) {
            BGSInventoryItem_ForEachStack_2(found, &key);
            void* p = key.unk00;
            if (p != nullptr) {
                result = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x18);
            }
        }
        InventoryInterface_Handle_dtor(key58);
    }
    return result;
}
}   // namespace f4m_1409d2b50

// @f4 0x1409d2be0
// `anonymous namespace'::GetEquippedObjectInstanceExtra   powerarmor.cpp:1082
namespace f4m_1409d2bf0 {
struct BSReadWriteLock_1409d2bf0
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_1409d2bf0
{
    explicit BSAutoWriteLock_1409d2bf0(BSReadWriteLock_1409d2bf0* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock_1409d2bf0() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock_1409d2bf0* lock;
};

struct Result_1409d2bf0;

struct Inner_1409d2bf0
{
    Result_1409d2bf0* BaseExtraList_GetExtraData(uint8_t id) throw();
};

struct Data_1409d2bf0
{
    char pad00[8];
    Inner_1409d2bf0 inner;            // 0x08
    char pad09[0x20 - 0x9];
    BSReadWriteLock_1409d2bf0 lock;   // 0x20
};

Data_1409d2bf0* GetEquippedObjectExtra_f() throw();

Result_1409d2bf0* GetEquippedObjectInstanceExtra_f()
{
    Data_1409d2bf0* d = GetEquippedObjectExtra_f();
    if (d)
    {
        Result_1409d2bf0* result;
        {
            BSAutoWriteLock_1409d2bf0 guard(&d->lock);
            result = d->inner.BaseExtraList_GetExtraData(0x35);
        }
        return result;
    }
    return 0;
}
}   // namespace f4m_1409d2bf0

// @f4 0x1409d2d70
// <lambda_8a9b185313098e3d93c3ebf43e880ed5>::operator()   powerarmor.cpp:1279
namespace f4m_1409d2d80 {
extern "C" bool TESObjectARMO_Protects(void* a, void* b, uint32_t c);
extern "C" void* BGSKeywordForm_GetFormAsKeywordForm(void* self);
extern "C" void* PowerArmor_GetArmorKeyword();
extern "C" bool BGSInventoryItem_Stack_HasKeyword(void* a, void* b, void* c);

struct Cls_1409d2d80 {
    void** unk00;
    uint32_t* unk08;
    uint8_t* unk10;
};

struct Sub_1409d2d80 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" int lambda_8a9b1853_op_call(Cls_1409d2d80* self, Sub_1409d2d80** value)
{
    Sub_1409d2d80* ptr = *value;
    if (ptr != nullptr && ptr->unk1a == 0x1d) {
        void** v = self->unk00;
        if (TESObjectARMO_Protects(ptr, *v, 0)) {
            if (*self->unk08 == 1U) {
                Sub_1409d2d80* p = *value;
                void* rsi;
                if (p != nullptr) {
                    rsi = BGSKeywordForm_GetFormAsKeywordForm(p);
                } else {
                    rsi = nullptr;
                }
                void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(value) + 8);
                void* rax = PowerArmor_GetArmorKeyword();
                bool r = BGSInventoryItem_Stack_HasKeyword(rbx, rax, rsi);
                *self->unk10 = r;
                return 0;
            }
            *self->unk10 = 1;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_1409d2d80

// @f4 0x1409d2e20
// `anonymous namespace'::LevelFurniture   powerarmor.cpp:1327
namespace f4m_1409d2e30 {
struct Matrix { float v0; float v1; float v2; float v3; float v4; float v5; float v6; float v7; float v8; float v9; float v10; float v11; };
struct Object { void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; Matrix matrix; };
struct Owner {
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void Method27();
    virtual void Method28();
    virtual void Method29();
    virtual void Method30();
    virtual void Method31();
    virtual void Method32();
    virtual void Method33();
    virtual void Method34();
    virtual void Method35();
    virtual void Method36();
    virtual void Method37();
    virtual void Method38();
    virtual void Method39();
    virtual void Method40();
    virtual void Method41();
    virtual void Method42();
    virtual void Method43();
    virtual void Method44();
    virtual void Method45();
    virtual void Method46();
    virtual void Method47();
    virtual void Method48();
    virtual void Method49();
    virtual void Method50();
    virtual void Method51();
    virtual void Method52();
    virtual void Method53();
    virtual void Method54();
    virtual void Method55();
    virtual void Method56();
    virtual void Method57();
    virtual void Method58();
    virtual void Method59();
    virtual void Method60();
    virtual void Method61();
    virtual void Method62();
    virtual void Method63();
    virtual void Method64();
    virtual void Method65();
    virtual void Method66();
    virtual void Method67();
    virtual void Method68();
    virtual void Method69();
    virtual void Method70();
    virtual void Method71();
    virtual void Method72();
    virtual void Method73();
    virtual void Method74();
    virtual void Method75();
    virtual void Method76();
    virtual void Method77();
    virtual void Method78();
    virtual void Method79();
    virtual void Method80();
    virtual void Method81();
    virtual void Method82();
    virtual void Method83();
    virtual void Method84();
    virtual void Method85();
    virtual void Method86();
    virtual void Method87();
    virtual void Method88();
    virtual void Method89();
    virtual void Method90();
    virtual void Method91();
    virtual void Method92();
    virtual void Method93();
    virtual void Method94();
    virtual void Method95();
    virtual void Method96();
    virtual void Method97();
    virtual void Method98();
    virtual void Method99();
    virtual void Method100();
    virtual void Method101();
    virtual void Method102();
    virtual void Method103();
    virtual void Method104();
    virtual void Method105();
    virtual void Method106();
    virtual void Method107();
    virtual void Method108();
    virtual void Method109();
    virtual void Method110();
    virtual void Method111();
    virtual void Method112();
    virtual void Method113();
    virtual void Method114();
    virtual void Method115();
    virtual void Method116();
    virtual void Method117();
    virtual void Method118();
    virtual void Method119();
    virtual void Method120();
    virtual void Method121();
    virtual void Method122();
    virtual void Method123();
    virtual void Method124();
    virtual void Method125();
    virtual void Method126();
    virtual void Method127();
    virtual void Method128();
    virtual void Method129();
    virtual void Method130();
    virtual void Method131();
    virtual void Method132();
    virtual void Method133();
    virtual void Method134();
    virtual void Method135();
    virtual void Method136();
    virtual void Method137();
    virtual void Method138();
    virtual void Method139();
    virtual Object* GetObject();
    void* field08;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
    void* field50;
    void* field58;
    void* field60;
    void* field68;
    void* field70;
    void* field78;
    void* field80;
    void* field88;
    void* field90;
    void* field98;
    void* fieldA0;
    void* fieldA8;
    void* fieldB0;
    void* fieldB8;
    void* fieldC0;
    float angle;
};
void NiMatrix3_FromEulerAnglesZXY(Matrix*, float, float, float);
void TESObjectREFR_SetOrientation(Owner*, Matrix*);
void LevelFurniture_f(Owner* owner)
{
    Object* object = owner->GetObject();
    if (object) {
        Matrix matrix;
        NiMatrix3_FromEulerAnglesZXY(&matrix, owner->angle, 0.0f, 0.0f);
        object->matrix.v0 = matrix.v0;
        object->matrix.v1 = matrix.v1;
        object->matrix.v2 = matrix.v2;
        object->matrix.v3 = matrix.v3;
        object->matrix.v4 = matrix.v4;
        object->matrix.v5 = matrix.v5;
        object->matrix.v6 = matrix.v6;
        object->matrix.v7 = matrix.v7;
        object->matrix.v8 = matrix.v8;
        object->matrix.v9 = matrix.v9;
        object->matrix.v10 = matrix.v10;
        object->matrix.v11 = matrix.v11;
        TESObjectREFR_SetOrientation(owner, &matrix);
    }
}
}   // namespace f4m_1409d2e30

// @f4 0x1409d2f00
// `anonymous namespace'::MoveItemToPlayerInventory   powerarmor.cpp:1346
namespace f4m_1409d2f10 {
class TESObjectREFR;
class TESBoundObject;

// ITEM_ACQUIRE_TYPE  // src: PDB 1.10.155
enum ITEM_ACQUIRE_TYPE
{
    AQUIRE_TYPE_CONTAINER = 5
};

// ITEM_REMOVE_REASON  // src: PDB 1.10.155
enum ITEM_REMOVE_REASON
{
    IRR_STORE_IN_CONTAINER = 4
};

// BSPointerHandle<TESObjectREFR>  // src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int uiHandle;
};

// TESObjectREFR::RemoveItemData  // src: PDB 1.10.155
struct RemoveItemData
{
    // BSTArray<unsigned int, BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
    struct StackData
    {
        unsigned int uiCapacity : 31;            // 0x00
        unsigned int uiUsingInternalBuffer : 1;  // 0x00:31
        union
        {
            void* pExternal;                     // 0x08
            unsigned int uiStack[4];
        };
        BSTArrayBase base;                       // 0x18
    } stackData;                                 // 0x00

    TESBoundObject* pObject;                     // 0x20
    int iNumber;                                 // 0x28
    int eReason;                                 // 0x2c
    TESObjectREFR* pOtherContainer;              // 0x30
    void* pDropLoc;                              // 0x38
    void* pRotate;                               // 0x40
};

struct ScopedInventoryChangeMessageContext;

// PlayerCharacter::ScopedInventoryChangeMessageContext::ScopedInventoryChangeMessageContext
// src: PDB 1.10.155
void PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(ScopedInventoryChangeMessageContext* apThis, bool abFlag, bool abOther);

// PlayerCharacter::ScopedInventoryChangeMessageContext  // src: PDB 1.10.155
struct ScopedInventoryChangeMessageContext
{
    bool bSuppressMessages;
    bool bSuppressAudio;

    ScopedInventoryChangeMessageContext(bool abMessages, bool abAudio)
    {
        PlayerCharacter_ScopedInventoryChangeMessageContext_ctor(this, abMessages, abAudio);
    }
};

// TESObjectREFR  // src: PDB 1.10.155
class TESObjectREFR
{
public:
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void v98() {}
    virtual void v99() {}
    virtual void v100() {}
    virtual void v101() {}
    virtual void v102() {}
    virtual void v103() {}
    virtual void v104() {}
    virtual void v105() {}
    virtual void v106() {}
    virtual void v107() {}
    virtual void v108() {}
    virtual void RemoveItem(BSPointerHandle* apOutHandle, RemoveItemData* apData);  // src: PDB 1.10.155
};

// TESBoundObject  // src: PDB 1.10.155
class TESBoundObject
{
public:
    virtual void v00() {}
    virtual void v01() {}
    virtual void v02() {}
    virtual void v03() {}
    virtual void v04() {}
    virtual void v05() {}
    virtual void v06() {}
    virtual void v07() {}
    virtual void v08() {}
    virtual void v09() {}
    virtual void v10() {}
    virtual void v11() {}
    virtual void v12() {}
    virtual void v13() {}
    virtual void v14() {}
    virtual void v15() {}
    virtual void v16() {}
    virtual void v17() {}
    virtual void v18() {}
    virtual void v19() {}
    virtual void v20() {}
    virtual void v21() {}
    virtual void v22() {}
    virtual void v23() {}
    virtual void v24() {}
    virtual void v25() {}
    virtual void v26() {}
    virtual void v27() {}
    virtual void v28() {}
    virtual void v29() {}
    virtual void v30() {}
    virtual void v31() {}
    virtual void v32() {}
    virtual void v33() {}
    virtual void v34() {}
    virtual void v35() {}
    virtual void v36() {}
    virtual void v37() {}
    virtual void v38() {}
    virtual void v39() {}
    virtual void v40() {}
    virtual void v41() {}
    virtual void v42() {}
    virtual void v43() {}
    virtual void v44() {}
    virtual void v45() {}
    virtual void v46() {}
    virtual void v47() {}
    virtual void v48() {}
    virtual void v49() {}
    virtual void v50() {}
    virtual void v51() {}
    virtual void v52() {}
    virtual void v53() {}
    virtual void v54() {}
    virtual void v55() {}
    virtual void v56() {}
    virtual void v57() {}
    virtual void v58() {}
    virtual void v59() {}
    virtual void v60() {}
    virtual void v61() {}
    virtual void v62() {}
    virtual void v63() {}
    virtual void v64() {}
    virtual void v65() {}
    virtual void v66() {}
    virtual void v67() {}
    virtual void v68() {}
    virtual void v69() {}
    virtual void v70() {}
    virtual void v71() {}
    virtual void v72() {}
    virtual void v73() {}
    virtual void v74() {}
    virtual void v75() {}
    virtual void v76() {}
    virtual void v77() {}
    virtual void v78() {}
    virtual void v79() {}
    virtual void v80() {}
    virtual void v81() {}
    virtual void v82() {}
    virtual void v83() {}
    virtual void v84() {}
    virtual void v85() {}
    virtual void v86() {}
    virtual void v87() {}
    virtual void v88() {}
    virtual void v89() {}
    virtual void v90() {}
    virtual void v91() {}
    virtual void v92() {}
    virtual void v93() {}
    virtual void v94() {}
    virtual void v95() {}
    virtual void v96() {}
    virtual void v97() {}
    virtual void HandleRemoveItemFromContainer(TESObjectREFR* apFromContainer);  // src: PDB 1.10.155
};

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>>  // src: PDB 1.10.155
struct ItemStackAllocatorFunctor
{
    const void* pVftable;
    RemoveItemData::StackData* pAllocator;
};

extern const unsigned char DAT_142c52e70[];  // ItemStackAllocatorFunctor vftable  // src: PDB 1.10.155
extern TESObjectREFR* pPlayer_f;         // pPlayer.m_pObject  // src: PDB 1.10.155
extern bool InventoryUpdateData_bSuppressInventoryUpdateMessages;                   // InventoryUpdateData::bSuppressInventoryUpdateMessages
                                             // src: PDB 1.10.155

// PlayerCharacter::ScopedInventoryChangeMessageContext::~ScopedInventoryChangeMessageContext
// src: PDB 1.10.155
void PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(ScopedInventoryChangeMessageContext* apThis);

// PlayerCharacter::AddPlayerAddItemEvent  // src: PDB 1.10.155
void PlayerCharacter_AddPlayerAddItemEvent(TESObjectREFR* apPlayer, TESBoundObject* apItem, TESObjectREFR* apPlayerAgain,
                   TESObjectREFR* apFromContainer, ITEM_ACQUIRE_TYPE aeAcquireType);

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);

// BSTArrayBase::~BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_dtor(BSTArrayBase* apBase);

// BSTSmallArrayHeapAllocatorCore::Deallocate  // src: PDB 1.10.155
void BSTSmallArrayHeapAllocatorCore_Deallocate(RemoveItemData::StackData* apAllocator);

// MoveItemToPlayerInventory: takes one item out of a container reference and hands it to the player.
// src: PDB 1.10.155
void MoveItemToPlayerInventory_f(TESObjectREFR* arFromContainerRef, TESBoundObject* arItem, unsigned int auiStackID)
{
    TESObjectREFR* arFromContainerRefa;
    ScopedInventoryChangeMessageContext scopedMessageContext(true, false);

    InventoryUpdateData_bSuppressInventoryUpdateMessages = true;
    PlayerCharacter_AddPlayerAddItemEvent(pPlayer_f, arItem, pPlayer_f, arFromContainerRef, AQUIRE_TYPE_CONTAINER);

    TESObjectREFR* pPlayer = pPlayer_f;   // pPlayer.m_pObject
    RemoveItemData data;

    data.stackData.uiCapacity = 0;
    data.stackData.uiUsingInternalBuffer |= 1;
    BSTArrayBase_ctor(&data.stackData.base);
    data.pOtherContainer = pPlayer;
    data.pObject = arItem;
    data.iNumber = 1;
    data.eReason = IRR_STORE_IN_CONTAINER;
    data.pDropLoc = nullptr;
    data.pRotate = nullptr;

    if (auiStackID != 0xFFFFFFFFu)
    {
        ItemStackAllocatorFunctor arFunctor;
        arFunctor.pVftable = DAT_142c52e70;
        arFunctor.pAllocator = &data.stackData;

        unsigned int uiIndex = data.stackData.base.AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
            data.stackData.uiCapacity, sizeof(unsigned int));
        if (uiIndex != 0xFFFFFFFFu)
        {
            unsigned int* pElement = (data.stackData.uiUsingInternalBuffer ? data.stackData.uiStack
                                                                           : static_cast<unsigned int*>(data.stackData.pExternal)) + uiIndex;
            if (pElement != nullptr)
                *pElement = auiStackID;
        }
    }

    arFromContainerRef->RemoveItem(reinterpret_cast<BSPointerHandle*>(&arFromContainerRefa), &data);
    arItem->HandleRemoveItemFromContainer(arFromContainerRef);

    InventoryUpdateData_bSuppressInventoryUpdateMessages = false;
    if (data.stackData.uiUsingInternalBuffer != 0 || data.stackData.pExternal != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&data.stackData);
        data.stackData.base.size = 0;
    }
    BSTArrayBase_dtor(&data.stackData.base);
    PlayerCharacter_ScopedInventoryChangeMessageContext_dtor(&scopedMessageContext);
}
}   // namespace f4m_1409d2f10

// @f4 0x1409d3060
// `anonymous namespace'::RemoveModGeometry   powerarmor.cpp:1367
namespace f4m_1409d3070 {
struct Subject;
struct Entry;
struct VisitContext
{
    Subject** subject;
};

struct EntryArray
{
    void* allocator;
    Entry** entries;
    uint64_t capacity;
    uint32_t count;

    Entry** Iterator(uint32_t index) const
    {
        Entry** position = 0;
        if (count)
            position = entries + index;
        return position;
    }
};

uint32_t lambda_c8558838_op_call(VisitContext* context, Entry* entry);

void RemoveModGeometry_f(Subject* subject, const EntryArray* array)
{
    if (!subject)
        return;

    VisitContext context = { &subject };
    Entry** begin = array->Iterator(0);
    Entry** end = array->Iterator(array->count);
    for (Entry** entry = begin; entry != end; ++entry)
    {
        if (lambda_c8558838_op_call(&context, *entry) != 1)
            break;
    }
}
}   // namespace f4m_1409d3070

// @f4 0x1409d3250
// <lambda_0c6a0be47b04cebf90df7aeae8dbbc8f>::operator()   powerarmor.cpp:1376
namespace f4m_1409d3260 {
// src: PC_PDB_2019 0x1409d3260 (declaration types; members are read and written at byte offsets)

extern uint8_t BSConnectPoint_ChildOrigin_TagS[];
uint32_t AddUnique_f(uint8_t*, uint8_t*);
uint8_t* BGSObjectInstanceExtra_GetModFromID(uint32_t);
uint8_t* NiObjectNET_GetExtraData(uint8_t*, uint8_t*);

uint32_t lambda_0c6a0be4_op_call(uint64_t a0, uint64_t a1)
{
    uint8_t* a1_in = (uint8_t*)a1;
    uint64_t v0;
    uint64_t v1;
    uint8_t* v2;
    uint8_t* v3;
    uint8_t* v4;
    uint8_t* v5;
    uint8_t* v6;
    uint8_t* v7;
    uint8_t* v8;
    uint64_t t0;
    uint64_t r1;
    uint8_t* r2;
    uint32_t t3;
    uint8_t* r4;
    uint64_t t5;
    uint32_t r6;
    uint64_t t7;
    uint64_t t8;
    uint32_t r9;
    a1 = (uint64_t)a1_in;
    if (((uint64_t)a1_in != (uint64_t)0)) {
        t0 = *(uint64_t*)(a1_in);
        r1 = ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x40))(a1_in);
        if ((r1 != (uint64_t)0)) {
            r2 = NiObjectNET_GetExtraData(a1_in, BSConnectPoint_ChildOrigin_TagS);
            if (((uint64_t)r2 != (uint64_t)0)) {
                t3 = *(uint32_t*)(r2 + 0x28);
                if ((t3 != 0)) {
                    r4 = BGSObjectInstanceExtra_GetModFromID(t3);
                    if (((uint64_t)r4 == *(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)a0)))) {
                        t5 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
                        r6 = AddUnique_f((uint8_t*)t5, (uint8_t*)&a1);
                        if ((*(uint8_t*)(r2 + 0x2d) != (uint8_t)0x0)) {
                            t7 = *(uint64_t*)(r2 + 0x20);
                            a1 = t7;
                            if ((t7 != (uint64_t)0)) {
                                t8 = *(uint64_t*)((uint8_t*)(uint8_t*)a0 + 0x8);
                                r9 = AddUnique_f((uint8_t*)t8, (uint8_t*)&a1);
                                v0 = (uint64_t)r9;
                            } else {
                                v0 = (uint64_t)0;
                            }
                            v1 = v0;
                        } else {
                            v1 = (uint64_t)r6;
                        }
                        v2 = (uint8_t*)v1;
                    } else {
                        v2 = r4;
                    }
                    v3 = v2;
                } else {
                    v3 = r2;
                }
                v4 = r2;
                v5 = v3;
            } else {
                v4 = 0;
                v5 = 0;
            }
            v6 = v4;
            v7 = v5;
        } else {
            v6 = a1_in;
            v7 = 0;
        }
        v8 = v6;
    } else {
        v8 = 0;
    }
    return 1;
}
}   // namespace f4m_1409d3260

// @f4 0x1409d3300
// <lambda_e17eb040f897c21b0bf9868f134878b6>::operator()   powerarmor.cpp:1404
namespace f4m_1409d3310 {
typedef uint64_t (*MemberCallback1409d3310_18)(uint64_t, uint8_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
uint64_t BGSMod_DetachParentsAddedByNode(uint64_t, uint64_t);
uint64_t TaskQueueInterface_QueueNodeDetach(uint64_t, uint64_t);
class DispatchInterface1409d3310_59 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t TaskQueueInterface_pInstance;

uint32_t lambda_e17eb040_op_call(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2);
    (*reinterpret_cast<const MemberCallback1409d3310_18*>(value101 + 0x168))(arg2, 1);
    outputValue1 = arg2;
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(value391);
    BGSMod_DetachParentsAddedByNode(reinterpret_cast<uintptr_t>(&outputValue1), value471);
    const uint64_t value551 = TaskQueueInterface_pInstance;
    TaskQueueInterface_QueueNodeDetach(value551, arg2);
    const uint64_t value701 = outputValue1;
    if (!(value701 == 0)) {
        const uint32_t atomicValue801 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value701)->value));
        if (!(atomicValue801 != 0)) {
            const uint64_t value861 = *reinterpret_cast<const uint64_t*>(value701);
            reinterpret_cast<DispatchInterface1409d3310_59*>(value701)->Invoke();
        }
    }
    return 1;
}
}   // namespace f4m_1409d3310

// @f4 0x1409d3380
// `anonymous namespace'::GetModConstructedByObject   powerarmor.cpp:1426
namespace f4m_1409d3390 {
// src: reasoned name. What the request is given: the subject and where to put the answer.
struct SubjectAnswerContext {
    void* subject;  // 00
    void** answer;  // 08
};

extern void* DAT_1458cf080;  // the handler

void TESDataHandler_ForEachFormOfType(void* handler, uint32_t request, SubjectAnswerContext* context);  // runs the request

// src: reasoned name. Runs request 0x8f for the subject and returns its answer (null when none).
void* GetModConstructedByObject_f(void* subject)
{
    void* answer = 0;
    SubjectAnswerContext context = {subject, &answer};
    TESDataHandler_ForEachFormOfType(DAT_1458cf080, 0x8f, &context);
    return answer;
}
}   // namespace f4m_1409d3390

// @f4 0x1409d3490
// <lambda_6471e187f9244662b607171cac63bd0e>::operator()   powerarmor.cpp:1510
namespace f4m_1409d34a0 {
extern "C" void* PowerArmor_GetArmorKeyword();
extern "C" void BGSObjectInstance_ctor(void* out, void* self, uint32_t flags);
extern "C" void ActorEquipManager_EquipObject(void* a, void* b, void* c, uint32_t d, uint32_t e, void* f, uint8_t g, uint8_t h, uint8_t i, uint8_t j, uint8_t k);
extern "C" void* DAT_1459d75c8;

struct Out_1409d34a0 {
    uint8_t unk00[8];
    void* ptr;
};

struct RefCounted_1409d34a0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" int lambda_6471e187_op_call(void** self, void** param)
{
    void* rsi = *param;
    if (rsi != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(rsi) + 0x1a) == 0x1d) {
        void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rsi) + 0x210);
        void* rax = PowerArmor_GetArmorKeyword();
        bool ok = reinterpret_cast<bool(*)(void*, void*, uint32_t)>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8))(
            reinterpret_cast<uint8_t*>(rsi) + 0x210, rax, 0);
        if (ok) {
            Out_1409d34a0 out;
            BGSObjectInstance_ctor(&out, rsi, 0);
            void* rdx = *self;
            void* rcx = DAT_1459d75c8;
            ActorEquipManager_EquipObject(rcx, rdx, &out, 0, 1, nullptr, 0, 0, 1, 0, 0);
            RefCounted_1409d34a0* rc = static_cast<RefCounted_1409d34a0*>(out.ptr);
            if (rc != nullptr) {
                if (_InterlockedDecrement(&rc->refCount) == 0) {
                    void** vtbl = *reinterpret_cast<void***>(rc);
                    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0])(rc, 1);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409d34a0

// @f4 0x1409d3580
// `anonymous namespace'::GetPowerArmorConditionProtectedByArmor   powerarmor.cpp:1536
namespace f4m_1409d3590 {
typedef uint64_t (*Callback0R)(void);
extern uint8_t pModLimbConditionActorValuesA[];
extern uint64_t TESObjectARMO_Protects(uint64_t, uint64_t, uint64_t);
extern uint64_t BGSBodyPartData_GetBodyPart(uint64_t, uint64_t);
extern uint64_t BGSBodyPartData_GetBodyPart_2(uint64_t, uint64_t);
extern uint64_t TESRace_GetBodyPartData(uint64_t);

int64_t GetPowerArmorConditionProtectedByArmor_f(int64_t *argument1,uint64_t argument2)
{
  char value1;
  uint64_t value2;
  uint64_t value3;
  int64_t value4;
  int64_t *value5;
  int64_t value6;
  uint32_t value7;

  value6 = 0;
  value2 = ((Callback0R)(*(uint64_t *)(*argument1 + 0x488)))();
  value2 = TESRace_GetBodyPartData((uint64_t)(value2));
  value3 = TESRace_GetBodyPartData((uint64_t)(argument1[0x83]));
  value7 = 0;
  value5 = (int64_t *)pModLimbConditionActorValuesA;
  do {
    if (value6 != 0) {
      return value6;
    }
    value4 = BGSBodyPartData_GetBodyPart_2((uint64_t)(value2), (uint64_t)(*value5));
    value4 = BGSBodyPartData_GetBodyPart((uint64_t)(value3), (uint64_t)(*(uint8_t *)(value4 + 0x115)));
    if ((value4 != 0) &&
       (value1 = (char)(TESObjectARMO_Protects((uint64_t)(argument2), (uint64_t)(*(uint64_t *)(value4 + 0x100)), (uint64_t)(0))), value1 != '\0')) {
      value6 = *value5;
    }
    value7 = value7 + 1;
    value5 = value5 + 1;
  } while (value7 < 6);
  return value6;
}
}   // namespace f4m_1409d3590

// @f4 0x1409d3640
// `anonymous namespace'::UnloadPowerArmorPreloadData   powerarmor.cpp:1560
namespace f4m_1409d3650 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        BSReadWriteLock_LockForWrite(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

struct LockTarget_1409d3650 {
    uint8_t unk00[8];
    uint8_t data08[0x18];
    BSReadWriteLock lock20;
};

struct Obj_1409d3650 {
    uint8_t unk00[0x100];
    LockTarget_1409d3650* ptr100;
};

extern "C" void BaseExtraList_RemoveExtra(void* p, uint8_t flag);

void UnloadPowerArmorPreloadData_f(Obj_1409d3650* self) {
    {
        LockTarget_1409d3650* t = self->ptr100;
        AutoWriteLock guard(&t->lock20);
        BaseExtraList_RemoveExtra(t->data08, 0xcd);
    }
    {
        LockTarget_1409d3650* t = self->ptr100;
        AutoWriteLock guard(&t->lock20);
        BaseExtraList_RemoveExtra(t->data08, 0xce);
    }
}
}   // namespace f4m_1409d3650

// @f4 0x1409d3c10
// <lambda_f59a42b8d14daf2c78cd4857e7e0e363>::operator()   powerarmor.cpp:1965
namespace f4m_1409d3c20 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;

struct Object
{
    Object3* __restrict m0; // +0x0
    Object5* m8; // +0x8
    Object6* m10; // +0x10
    Object7* m18; // +0x18
    void* m20; // +0x20
    Object8* m28; // +0x28
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0x2];
    unsigned char m1a; // +0x1a
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object7
{
    int m0; // +0x0
};

struct Object8
{
    int m0; // +0x0
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

unsigned char BGSBipedObjectForm_FillsMatchingBipedSlots(void*, void*);
void* BGSBipedObjectForm_GetFormAsBipedObject(void*, Object2*, void*);
__declspec(noalias) void* BGSInventoryItem_ForEachStack_3(Object2*, void*);

int lambda_f59a42b8_op_call(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    void* value = apArg1->m0;
    apArg1->m0->m0 = (Object4*)apArg2->m0;
    if (apArg1->m0->m0 != 0 && apArg1->m0->m0->m1a == 0x1d)
    {
        void* result = BGSBipedObjectForm_GetFormAsBipedObject(apArg1->m0->m0, apArg2, value);
        if (result != 0)
        {
            unsigned char result2 = BGSBipedObjectForm_FillsMatchingBipedSlots(result, apArg1->m8->m0);
            if (result2 != 0)
            {
                if (apArg1->m0->m0->m14 == apArg1->m10->m14)
                {
                    Object7* value4 = apArg1->m18;
                    tmp.m10 = apArg2;
                    value4->m0 = 0;
                    tmp.m0 = (*(decltype(apArg1->m20)*)((char*)apArg1 + 0x20));
                    tmp.m8 = apArg1->m28;
                    tmp.m18 = apArg1->m18;
                    BGSInventoryItem_ForEachStack_3(apArg2, &tmp);
                    return apArg1->m28->m0;
                }
                apArg1->m18->m0 = 0;
                apArg1->m28->m0 = 0;
            }
        }
    }
    return apArg1->m28->m0;
}
}   // namespace f4m_1409d3c20

// @f4 0x1409d3d00
// <lambda_b13e0143e9b63f930d20df032f94bda3>::operator()   powerarmor.cpp:1797
namespace f4m_1409d3d10 {
// src: PC_PDB_2019 0x1409d3d10 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c49db8[];
uint32_t BSTArrayBase_AddUninitialized(uint8_t*, uint8_t*, uint32_t, uint32_t);

uint32_t lambda_b13e0143_op_call(uint8_t* a0, uint8_t* a1)
{
    uint64_t l18[2];
    uint64_t t0;
    uint32_t t1;
    uint32_t r2;
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)) + 0x60) != (uint64_t)0)) {
        if ((*(uint32_t*)(a1 + 0x14) == *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)) + 0x60) + 0x14))) {
            t0 = *(uint64_t*)(a0 + 0x8);
            t1 = *(uint32_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
            *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c49db8;
            *(uint64_t*)((uint8_t*)l18 + 0x8) = t0;
            r2 = BSTArrayBase_AddUninitialized((uint8_t*)(t0 + (uint64_t)0x18), ((uint8_t*)l18), t1, 8);
            if (((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + ((uint64_t)r2 * (uint64_t)8)) != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)(*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) + ((uint64_t)r2 * (uint64_t)8))) = (uint64_t)a1;
            }
            return 0;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}
}   // namespace f4m_1409d3d10

// @f4 0x1409d3db0
// <lambda_c7ee205f72f55a45f6252b95a8f0b404>::operator()   powerarmor.cpp:1842
namespace f4m_1409d3dc0 {
class BGSKeyword;

// src: PDB 1.10.155
BGSKeyword* BGSKeyword_GetTypedKeywordByIndex(int aeKeywordType, unsigned short ausIndex);

// src: PDB 1.10.155
struct BGSTypedKeywordValue
{
	unsigned short KeywordIndex;  // 0
};

namespace BGSMod
{
	namespace Attachment
	{
		// src: PDB 1.10.155
		struct Mod
		{
			unsigned char pad00[0xC0];     // 0
			BGSTypedKeywordValue AttachPoint;  // C0
		};
	}
}

// Closure of the attach-point match test run over a mod's attach keywords.
// src: PDB 1.10.155
struct AttachPointMatchFunctor
{
	BGSMod::Attachment::Mod** ppMod;  // 0
	bool* pbAttachesToArmor;          // 8
};

// <lambda_c7ee205f72f55a45f6252b95a8f0b404>::operator(), src: PDB 1.10.155
bool lambda_c7ee205f_op_call(AttachPointMatchFunctor* apFunctor, BGSKeyword* apKeyword)
{
	if (apKeyword == BGSKeyword_GetTypedKeywordByIndex(2, (*apFunctor->ppMod)->AttachPoint.KeywordIndex))
		*apFunctor->pbAttachesToArmor = true;
	return !*apFunctor->pbAttachesToArmor;
}
}   // namespace f4m_1409d3dc0

// @f4 0x1409d3e40
// <lambda_16dcd3313f3ac4855e74c8d5c7ccc6b5>::operator()   powerarmor.cpp:1859
namespace f4m_1409d3e50 {
class TESBoundObject;
class TESObjectREFR;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

// A form; only the form ID is used here.  src: RTTI (class key)
class TESForm {
public:
    uint8_t pad[0x14];
    uint32_t formID;  // 0x14
};

// src: mangled name of PowerArmor::GetItemRequiredToConstructMod
namespace BGSMod {
    namespace Attachment {
        class Mod : public TESForm {
        public:
            uint8_t pad18[0xc0 - 0x18];
            uint16_t attachPointIndex;  // 0xc0
        };
    }
}

// src: modding community
class BGSKeyword {
public:
    enum KeywordType {
        kAttachPoint = 2
    };
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aType, uint16_t aIndex);
};

namespace PowerArmor {
    bool IsPowerArmorBattery(const TESBoundObject* apObject);
    TESBoundObject* GetItemRequiredToConstructMod(const BGSMod::Attachment::Mod& arMod);
}

// `anonymous namespace'::MoveItemToPlayerInventory (PowerArmor.cpp)
void MoveItemToPlayerInventory_f(TESObjectREFR* apContainer, TESBoundObject* apItem, bool abSilent);

// A BSTArray<const BGSMod::Attachment::Mod*, BSScrapArrayAllocator>.
class BSScrapModArray {
public:
    __forceinline void PushBack(const BGSMod::Attachment::Mod* apMod)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(const BGSMod::Attachment::Mod*));
        new (&((const BGSMod::Attachment::Mod**)allocator.data)[index]) const BGSMod::Attachment::Mod*(apMod);
    }

    BSScrapArrayAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x18
};

// The references captured by the lambda.
struct ModAttachPointLambdaCaptures {
    const BGSMod::Attachment::Mod** ppNewMod;  // 0x00
    bool* pbAttachPointFound;                   // 0x08
    const TESBoundObject* pArmor;               // 0x10
    bool* pbBatteryRequired;                    // 0x18
    TESObjectREFR* pContainer;                  // 0x20
    bool* pbAddNewMod;                          // 0x28
    BSScrapModArray* pRemovedMods;              // 0x30
};

// src: PC_PDB_2019 0x1409d3e50
// <lambda_16dcd3313f3ac4855e74c8d5c7ccc6b5>::operator() (PowerArmor.cpp): for an installed mod on the same attach point as the
// new one, refunds the item that built it (or notes that a battery is needed), and queues it for removal unless it is the new mod.
BSContainer::ForEachResult lambda_16dcd331_op_call(const ModAttachPointLambdaCaptures* apCaptures, const BGSMod::Attachment::Mod& arMod, uint8_t)
{
    BGSKeyword* pAttachPoint = BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, arMod.attachPointIndex);
    if (pAttachPoint == BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint, (*apCaptures->ppNewMod)->attachPointIndex)) {
        *apCaptures->pbAttachPointFound = true;
        TESBoundObject* pItem = PowerArmor::GetItemRequiredToConstructMod(arMod);
        if (pItem) {
            if (PowerArmor::IsPowerArmorBattery(apCaptures->pArmor))
                *apCaptures->pbBatteryRequired = true;
            else
                MoveItemToPlayerInventory_f(apCaptures->pContainer, pItem, false);
        }
        if ((*apCaptures->ppNewMod)->formID == arMod.formID)
            *apCaptures->pbAddNewMod = false;
        else
            apCaptures->pRemovedMods->PushBack(&arMod);
    }
    return *apCaptures->pbAttachPointFound ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_1409d3e50

// @f4 0x1409d3f60
// <lambda_5cdb3bfc37bd389e7c6310f4e7ffd934>::operator()   powerarmor.cpp:1977
namespace f4m_1409d3f70 {
class ExtraDataList
{
public:
    bool CompareListForContainer(const ExtraDataList& arOther) const;
};

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        char pad0[0x18];
        ExtraDataList* pExtra;
        uint32_t uiCount;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;
};

struct StackCountFunctor
{
    ExtraDataList** ppExtra;
    uint32_t* pResult;
    const BGSInventoryItem* pItem;
    uint32_t* pCount;

    uint32_t operator()(const BGSInventoryItem::Stack& arStack) const;
};

// src: PC_PDB_2019 0x1409d3f70
uint32_t StackCountFunctor::operator()(const BGSInventoryItem::Stack& arStack) const
{
    if (*ppExtra && (*ppExtra)->CompareListForContainer(*arStack.pExtra))
        *pResult = 0;
    else if (pItem->GetStackAt(0)->uiCount > 1)
    {
        *pCount = 0;
        *pResult = 0;
    }
    if (*pResult == 1)
        ++*pCount;
    return *pResult;
}
}   // namespace f4m_1409d3f70

// @f4 0x1409d3fe0
// <lambda_f1c3714ae8fde35fe60d6e96150765f4>::operator()   powerarmor.cpp:2126
namespace f4m_1409d3ff0 {
// src: PDB 1.10.155 - types and names from PowerArmor.obj
struct Actor;
struct TBO_InstanceData;

struct TBO_InstanceData
{
    virtual void dtr_TBO_InstanceData(__int64 flags) = 0; // +0: first virtual slot (deleting destructor)
    long refCount; // +8: intrusive reference count
};

struct InstanceDataPointer
{
    TBO_InstanceData* pPtr; // +0
};

struct BGSObjectInstance
{
    void* pObject;                  // +0
    InstanceDataPointer spInstanceData; // +8
};

struct ComponentHolder
{
    void* pad0;    // +0
    Actor* pActor; // +8
};

struct BoundObjectStub
{
    ComponentHolder* pComponent; // +0
};

extern "C" unsigned __int64 DAT_1459d75c8;

extern "C" void __fastcall BGSObjectInstance_ctor(BGSObjectInstance* pInstance, void* pObject, void* pInstanceData);

extern "C" void __fastcall ActorEquipManager_UnequipObject(
    void* pManager,
    Actor* pActor,
    BGSObjectInstance* pObject,
    unsigned int a4,
    void* a5,
    unsigned int a6,
    bool a7,
    bool a8,
    bool a9,
    bool a10,
    void* a11);

// src: PDB 1.10.155 - <lambda>::operator() from PowerArmor.obj
__int64 __fastcall lambda_f1c3714a_op_call(void* apObject, void* a2)
{
    BGSObjectInstance arObject;
    BGSObjectInstance_ctor(&arObject, a2, nullptr);

    Actor* pActor = ((BoundObjectStub*)apObject)->pComponent->pActor;
    ActorEquipManager_UnequipObject(
        (void*)DAT_1459d75c8,
        pActor,
        &arObject,
        1u,
        nullptr,
        0xFFFFFFFF,
        false,
        true,
        false,
        false,
        nullptr);

    TBO_InstanceData* pPtr = arObject.spInstanceData.pPtr;
    if (pPtr != nullptr && _InterlockedDecrement(&pPtr->refCount) == 0)
    {
        pPtr->dtr_TBO_InstanceData(1);
    }
    return 1;
}
}   // namespace f4m_1409d3ff0

// @f4 0x1409d4080
// <lambda_f8b318cc075cbeb1599a5495f4f3f1ce>::operator()   powerarmor.cpp:2137
namespace f4m_1409d4090 {
// src: reasoned name. An element: its kind byte at +0x1a, the part used for kind 0x1d at +0x2a8.
struct KindedElement090 {
    char unk000[0x1a];
    uint8_t kind;      // 01A
    char unk01B[0x28d];
    char part[1];      // 2A8
};

void BSTArray_ForEach(void* part, void* context);  // visits the part

// src: reasoned name (one instance of a visitor template). Visits the part of elements of kind 0x1d with the
// visitor's context; asks to continue.
uint32_t lambda_f8b318cc_op_call(void* const* visitor, KindedElement090* element)
{
    if (element->kind == 0x1d) {
        char* part = element->part;
        if (part) {
            BSTArray_ForEach(part, *visitor);
        }
    }
    return 1;
}
}   // namespace f4m_1409d4090

// @f4 0x1409d4670
// <lambda_0d312ab52cf6aea1da5aa7a5f2aa4db2>::operator()   powerarmor.cpp:2216
namespace f4m_1409d4680 {
extern "C" void BSReadWriteLock_LockForRead(void* lock);
extern "C" void BSReadWriteLock_UnlockRead(void* lock);
extern "C" void* BaseExtraList_GetExtraData(void* table, uint8_t index);
extern "C" void BGSObjectInstanceExtra_Queue(void* object, void* first, void* second, bool flag);
extern "C" bool TESObjectARMO_Protects(void* object, void* extra, void* unused);
extern "C" bool PowerArmor_IsPowerArmorBattery(void* object);
extern "C" void* GetModConstructedByObject_f(void* object);
extern "C" void Attachment_Mod_Queue(void* object, void* first, void* second, bool flag);
extern "C" void* TESObjectREFR_pPlayerRefr;

// A visited object; the byte at +0x1a selects the handling path.  src: reasoned name
struct VisitedObject {
    char pad00[0x1a];
    uint8_t type;  // +0x1a
};

// The spin lock that guards a table.  src: reasoned name
struct SpinLock {
    uint32_t owningThread;  // +0x00
    uint32_t count;         // +0x04
};

// The table owner: a table pointer, a bit set and its lock.  src: reasoned name
struct TableOwner {
    void* table;        // +0x00
    char bits[0x18];    // +0x08
    SpinLock lock;      // +0x20
};

// The visitor's per-call data.  src: reasoned name
struct VisitData {
    VisitedObject* object;  // +0x00
    TableOwner* owner;      // +0x08
};

// The state the visitor matches against.  src: reasoned name
struct VisitState {
    void* first;    // +0x00
    void* second;   // +0x08
    void* third;    // +0x10
    void** fourth;  // +0x18
    uint8_t* flag;  // +0x20
};

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard {
public:
    explicit LockGuard(SpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(m_lock); }
    ~LockGuard() { if (m_lock != NULL) BSReadWriteLock_UnlockRead(m_lock); }

private:
    SpinLock* m_lock;
};

// The owner reached through the visitor data.  src: reasoned name
struct VisitOwner {
    char pad00[0x18];
    TableOwner* owner;  // +0x18
};

// Compares the visited object with the state.  src: reasoned name
int MatchObject(VisitState* self, VisitData* data)
{
    VisitedObject* object = data->object;
    if (object == NULL)
        return 1;

    if (object->type == 0x1d) {
        TableOwner* owner = ((VisitOwner*)data->owner)->owner;
        void* found;
        {
            LockGuard guard(owner->lock);
            found = BaseExtraList_GetExtraData(owner->bits, 0x35);
        }
        if (found != NULL)
            BGSObjectInstanceExtra_Queue(found, self->first, self->second, self->third == TESObjectREFR_pPlayerRefr);

        if (TESObjectARMO_Protects(data->object, *self->fourth, NULL))
            *self->flag = 1;
    } else if (PowerArmor_IsPowerArmorBattery(object)) {
        void* thing = GetModConstructedByObject_f(object);
        if (thing != NULL)
            Attachment_Mod_Queue(thing, self->first, self->second, self->third == TESObjectREFR_pPlayerRefr);
    }

    return 1;
}
}   // namespace f4m_1409d4680

// @f4 0x1409d4770
// `anonymous namespace'::DemandAndSetTextureDegrade   powerarmor.cpp:2275
namespace f4m_1409d4780 {
struct TESModel : BaseFormComponent
{
    BSFixedString cModel;
    void* pTexturesA;
    void* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;

    virtual const char* GetModel();
};

struct NiNode : NiRefObject
{
};

struct ModelArgs
{
    int eLODFadeMult;
    unsigned int uiLoadLevel;
    unsigned char cFlags;
    unsigned char padding[7];
};

struct ModelEntryData
{
    NiNode* m_pObject;
};

struct ModelEntry
{
    unsigned char padding[0x20];
    ModelEntryData Data;
};

struct ModelHandle
{
    ModelEntry* pEntry;
};

struct ModelEntryBucket
{
    ModelEntry* entries[3];
};

struct ModelReleaseQueue
{
    ModelEntryBucket Buckets[512];
    volatile unsigned int uiStep;
};

struct ModelEntryDB
{
    unsigned char padding[0x88700];
    ModelReleaseQueue ReleaseQueue;
};

extern "C" ModelEntryDB* DAT_1458cd0a0;
extern "C" __declspec(thread) unsigned ModelLoader_uiTextureLoadLevel;
extern "C" int BSFixedString_QLength(BSFixedString* apString);
extern "C" int BSModelDB_Demand(const char* apName, ModelHandle* apHandle, ModelArgs* apArgs);
extern "C" char BSResource_EntryDBBaseUtil_ReleaseEntryAction(ModelEntry* apEntry);
extern "C" void BSResource_EntryQueue_Push(ModelEntryBucket* apBucket, ModelEntry* apEntry, int aiIndex);
extern "C" void BSShaderUtil_SetTexturesCanDegrade(NiNode* apNode, bool abDegrade);

namespace
{
    // src: PC_PDB_2019 0x1409d4780
    bool DemandAndSetTextureDegrade(TESModel& arModel, bool abDegrade)
    {
        bool bResult = false;
        if (BSFixedString_QLength(&arModel.cModel) != 0)
        {
            ModelArgs argstype;
            argstype.eLODFadeMult = 3;
            argstype.uiLoadLevel = ModelLoader_uiTextureLoadLevel;
            argstype.cFlags = (argstype.cFlags & 0xc0) | 0x2c;

            ModelHandle handle;
            const char* modelName = arModel.GetModel();
            handle.pEntry = nullptr;
            if (BSModelDB_Demand(modelName, &handle, &argstype) == 0)
            {
                bResult = true;
                ModelEntry* pEntry = handle.pEntry;
                NiNode* pObject = pEntry->Data.m_pObject;
                if (pObject != nullptr)
                {
                    pObject->IncRefCount();
                    BSShaderUtil_SetTexturesCanDegrade(pObject, abDegrade);
                    pObject->DecRefCount();
                }
            }

            ModelEntry* pEntry = handle.pEntry;
            if (pEntry != nullptr)
            {
                ModelEntryDB* pDB = DAT_1458cd0a0;
                if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry))
                {
                    unsigned int uiIndex = pDB->ReleaseQueue.uiStep + 511;
                    uiIndex &= 0x1ff;
                    ModelEntryBucket* buckets = pDB->ReleaseQueue.Buckets;
                    BSResource_EntryQueue_Push(buckets + uiIndex, pEntry, uiIndex);
                }
            }
        }
        return bResult;
    }
}
}   // namespace f4m_1409d4780

// @f4 0x1409d4b40
// <lambda_2fc8e0afe104ef433ec6e091d5037af1>::operator()   powerarmor.cpp:2520
namespace f4m_1409d4b50 {
extern "C" float DAT_142c48d60;

struct Cls_1409d4b50 {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct Vtbl_1409d4b50 {
    void* unk00;
    void* fn08;
    uint8_t unk10[0x20];
    void* fn30;
};

extern "C" uint32_t lambda_2fc8e0af_op_call(Cls_1409d4b50* self, void* arg)
{
    void* obj = self->unk10;
    Vtbl_1409d4b50* vtbl = *reinterpret_cast<Vtbl_1409d4b50**>(reinterpret_cast<uint8_t*>(obj) + 0x58);
    float xmm0 = reinterpret_cast<float(*)(void*)>(vtbl->fn08)(reinterpret_cast<uint8_t*>(obj) + 0x58);

    uint8_t* base = *reinterpret_cast<uint8_t**>(self);
    uint32_t* idxPtr = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    float* arr = *reinterpret_cast<float**>(base + 8);
    uint32_t idx = *idxPtr;
    arr[idx] = xmm0;

    uint32_t idx2 = *idxPtr;
    float val = arr[idx2];
    if (!(val > 0.0f)) {
        void* obj2 = self->unk10;
        Vtbl_1409d4b50* vtbl2 = *reinterpret_cast<Vtbl_1409d4b50**>(reinterpret_cast<uint8_t*>(obj2) + 0x58);
        float f = DAT_142c48d60 - val;
        reinterpret_cast<void(*)(void*, int, void*, float)>(vtbl2->fn30)(reinterpret_cast<uint8_t*>(obj2) + 0x58, 2, arg, f);
    }

    uint32_t* cnt = *reinterpret_cast<uint32_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    ++*cnt;
    return 1;
}
}   // namespace f4m_1409d4b50

// @f4 0x1409d4bf0
// <lambda_a360cf6a089c6d190af3eedea3427eea>::operator()   powerarmor.cpp:2540
namespace f4m_1409d4c00 {
struct Item;

// Receiver of per-item values.
class ValueSink
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void SetValue(uint32_t kind, Item* item, float value);
};

struct ValueOwner
{
    uint8_t pad00[0x58];
    ValueSink sink;  // 0x58
};

// Array of floats: header word, then the items.
struct FloatList
{
    void* unk00;
    float* values;  // 0x08
};

extern const float DAT_142c48d60;

// Walks items alongside a list of values, reporting each non-positive value (offset) to the owner.
struct ValueVisitor
{
    FloatList* list;
    uint32_t* index;     // 0x08
    ValueOwner* owner;   // 0x10

    uint32_t lambda_a360cf6a_op_call(Item* item);
};

uint32_t ValueVisitor::lambda_a360cf6a_op_call(Item* item)
{
    float value = list->values[*index];
    if (!(value > 0.0f))
        owner->sink.SetValue(2, item, value - DAT_142c48d60);
    ++*index;
    return 1;
}
}   // namespace f4m_1409d4c00

// @f4 0x1409d4c60
// <lambda_053df5611f1db8de2536db32f57770f7>::operator()   powerarmor.cpp:2875
namespace f4m_1409d4c70 {
// A lock that many readers or one writer can hold.  src: modding community (BSReadWriteLock)
struct BSReadWriteLock {
    void BSReadWriteLock_LockForRead() throw();
    void BSReadWriteLock_UnlockRead() throw();
};

// Holds a lock for reading for as long as it lives.
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& toLock) throw() : lock(&toLock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock() throw()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

struct Target;

// One piece of extra data.
struct BSExtraData {
    void BGSObjectInstanceExtra_Queue_2(Target* target) throw();
};

// The list the extra data is kept in.
struct BaseExtraList {
    BSExtraData* BaseExtraList_GetExtraData(uint8_t type) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// Extra data with its lock.  src: modding community (ExtraDataList layout)
struct ExtraDataList {
    // Finds the extra data of a type, or null.
    BSExtraData* GetByType(uint8_t type) throw()
    {
        BSAutoReadLock locker(lock);
        return extraData.BaseExtraList_GetExtraData(type);
    }

    uint64_t unk00;
    BaseExtraList extraData;
    BSReadWriteLock lock;
};

struct ObjectPart;

// What the target is told about objects that are not of form type 0x1D.
struct ObjectPart {
    void Attachment_Mod_Queue_2(void* unk1, void* unk2, uint32_t unk3) throw();
};

// A form that can be held in an inventory.
struct TESBoundObject {
    bool PowerArmor_IsPowerArmorBattery() throw();
    ObjectPart* GetModConstructedByObject_f() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

// One stack of an inventory item.  src: modding community (BGSInventoryItem::Stack layout)
struct InventoryStack {
    uint64_t unk00;
    uint64_t unk08;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

// An object in an inventory with its stacks.  src: modding community
struct BGSInventoryItem {
    TESBoundObject* object;
    InventoryStack* stackData;
};

// What the visitor passes on.
struct Target {
    uint64_t unk00;
    void* unk08;
    void* unk10;
};

// Visits inventory items on behalf of a target.
struct ItemVisitor {
    uint32_t lambda_053df561_op_call(BGSInventoryItem& item);

    Target* target;
};

// For an item of form type 0x1D, hands the target to the item's extra data of type 0x35; for other items that
// pass PowerArmor_IsPowerArmorBattery, hands the target's two pointers to the part GetModConstructedByObject_f gives.  Always answers 1 (go on).
uint32_t ItemVisitor::lambda_053df561_op_call(BGSInventoryItem& item)
{
    TESBoundObject* object = item.object;
    if (object) {
        if (object->formType == 0x1D) {
            BSExtraData* data = item.stackData->extra->GetByType(0x35);
            if (data) {
                data->BGSObjectInstanceExtra_Queue_2(target);
            }
        } else if (object->PowerArmor_IsPowerArmorBattery()) {
            ObjectPart* part = object->GetModConstructedByObject_f();
            if (part) {
                part->Attachment_Mod_Queue_2(target->unk08, target->unk10, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_1409d4c70

// @f4 0x1409d4d30
// <lambda_1574ab7ffc6a62619c496628e606c90a>::operator()   powerarmor.cpp:2943
namespace f4m_1409d4d40 {
// A BSScrapArray of pointers: the allocator first, then the element count.
struct PointerScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Collects every visited item into an array.
struct ItemCollector {
    PointerScrapArray* items;
};

// Appends item; always asks the visit to continue.
uint32_t lambda_1574ab7f_op_call(ItemCollector* collector, void* item) {
    PointerScrapArray* items = collector->items;
    uint32_t capacity = items->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&items->allocator);
    uint32_t index = items->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<void**>(items->allocator.data)[index]) void*(item);
    }
    return 1;
}
}   // namespace f4m_1409d4d40

// @f4 0x1409d4e50
// <lambda_fde4714dd9868beeeac228be915a043a>::operator()   powerarmor.cpp:2985
namespace f4m_1409d4e60 {
// src: PC_PDB_2019 0x1409d4e60
// Original source file: Game/AI/PowerArmor.cpp

struct TESBoundObject {
    unsigned char pad[0x1a];
    unsigned char formType;
};

struct Item {
    TESBoundObject* pobj;
};

struct PowerArmorClosure {
    void* field0;
    void* field8;
    void* field10;
    void* field18;
    void* field20;
};

struct VisitContext {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
};

struct Mod;
struct NiNode;
struct BGSObjectInstanceExtra;
struct CullFormGeometryFunctor {
    Mod** pcoreMod;
};

extern "C" void BGSInventoryItem_ForEachStack_4(Item*, VisitContext*);
extern "C" bool PowerArmor_IsPowerArmorBattery(const TESBoundObject*);
extern "C" Mod* GetModConstructedByObject_f(TESBoundObject*);
extern "C" void Attachment_Mod_TryAttach3DRecurse(Mod*, NiNode*, const char*, const void*);
extern "C" void BGSObjectInstanceExtra_AddMod(BGSObjectInstanceExtra*, const Mod&, int, bool, bool);
extern "C" int NiNode_ForEachChild(NiNode*, const CullFormGeometryFunctor&);

int lambda_fde4714d_op_call(PowerArmorClosure* self, Item* arItem)
{
    TESBoundObject* pobj = arItem->pobj;
    if (!pobj)
        return true;

    if (pobj->formType == 0x1d) {
        void** nodeSlot = (void**)self->field0;
        if (!*nodeSlot)
            return true;
        VisitContext ctx;
        ctx.a = self->field8;
        ctx.b = arItem;
        ctx.c = self->field10;
        ctx.d = &pobj;
        ctx.e = nodeSlot;
        ctx.f = self->field18;
        BGSInventoryItem_ForEachStack_4(arItem, &ctx);
        return true;
    }

    if (PowerArmor_IsPowerArmorBattery(pobj)) {
        Mod* pcoreMod = GetModConstructedByObject_f(pobj);
        if (pcoreMod) {
            NiNode* node = *(NiNode**)self->field0;
            if (node)
                Attachment_Mod_TryAttach3DRecurse(pcoreMod, node, 0, 0);
            BGSObjectInstanceExtra* extra = *(BGSObjectInstanceExtra**)self->field18;
            BGSObjectInstanceExtra_AddMod(extra, *pcoreMod, 0, true, true);
        }
        NiNode* node2 = *(NiNode**)self->field0;
        if (node2 && *(bool*)self->field20) {
            CullFormGeometryFunctor functor;
            functor.pcoreMod = &pcoreMod;
            NiNode_ForEachChild(node2, functor);
        }
    }
    return true;
}
}   // namespace f4m_1409d4e60

// @f4 0x1409d5120
// <lambda_e35733d49f77f38f5ed0597dcb83298c>::operator()   powerarmor.cpp:3042
namespace f4m_1409d5130 {
class Arg1;
struct Object;
struct Type2_0;
struct Type3_0;
struct Result1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual unsigned __int64 V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45(unsigned char);
};

struct Object
{
	Type2_0* p0;
};

struct Type2_0
{
	Type3_0* p0;
};

struct Type3_0
{
	char pad00[0x14];
	unsigned int u14;
};

struct Result1
{
	char pad00[0x28];
	unsigned int u28;
};

extern char BSConnectPoint_ChildOrigin_TagS[];
Result1* NiObjectNET_GetExtraData(Arg1*, void*);

unsigned int lambda_e35733d4_op_call(Object* apThis, Arg1* apArg1)
{
	if (apArg1)
	{
	unsigned __int64 r0 = apArg1->V8();
	if (r0)
	{
	Result1* r1 = NiObjectNET_GetExtraData(apArg1, BSConnectPoint_ChildOrigin_TagS);
	if (r1)
	{
	Type3_0* v0 = (Type3_0*)apThis->p0->p0;
	if (r1->u28 == apThis->p0->p0->u14)
	{
	apArg1->V45(1);
	}
	}
	}
	}
	return 1;
}
}   // namespace f4m_1409d5130

// @f4 0x1409d51b0
// <lambda_ce0f86c7af4c298660dc1373472b6b35>::operator()   powerarmor.cpp:3010
namespace f4m_1409d51c0 {
struct Object;
struct Type1_0;
struct Type2_8;
struct Type3_10;

struct Object
{
	Type1_0* p0;
	Type2_8* p8;
	Type3_10* p10;
};

struct Type1_0
{
	unsigned __int64 u0;
};

struct Type2_8
{
	unsigned __int64 u0;
};

struct Type3_10
{
	unsigned __int64 u0;
};

unsigned char Attachment_Mod_TryAttach3DRecurse(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
void BGSObjectInstanceExtra_AddMod(unsigned __int64, unsigned __int64, unsigned int, unsigned char, unsigned char);

unsigned int lambda_ce0f86c7_op_call(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned char r0 = Attachment_Mod_TryAttach3DRecurse(auiArg1, apThis->p0->u0, 0, apThis->p8->u0);
	if ((unsigned char)r0)
	{
	BGSObjectInstanceExtra_AddMod(apThis->p10->u0, auiArg1, 0, 1, 1);
	}
	return 1;
}
}   // namespace f4m_1409d51c0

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

// @f4 0x1409d54d0
// <lambda_9b45627d313426539d5fe5fa7caef8fd>::operator()   powerarmor.cpp:3309
namespace f4m_1409d54e0 {
struct Actor;
struct Form
{
    void* dispatch;
    void* sources;
    uint32_t flags;
    uint32_t id;
    uint16_t state;
    uint8_t type;
};

struct ExtraDataList
{
    void* records;
    void* types;
    void* metadata;
};

struct InventoryLock
{
    uint32_t threadId;
    uint32_t depth;
};

struct StackData
{
    void* next;
    ExtraDataList extras;
    InventoryLock lock;
};

struct StackReference
{
    void* inventory;
    void* entry;
    void* metadata;
    StackData* stack;
};

struct InventoryEntry
{
    Form* form;
    StackReference* reference;
};

struct ActorReference
{
    Actor* actor;
};

struct Collection;
struct InventoryVisitor
{
    ActorReference* owner;
    Collection* collection;
    Form** selected;
};

extern const void* DAT_142c5c928[];
extern const void* DAT_142d11288[];
extern char CompareObjects_2;

struct CheckStackId
{
    const void* dispatch;
    uint32_t stackId;
};

struct RemoveLeveledExtra
{
    const void* dispatch;
    bool remove;
    bool preserve;
};

void BSReadWriteLock_LockForRead(InventoryLock* lock);
void BSReadWriteLock_UnlockRead(InventoryLock* lock);
bool BaseExtraList_HasExtra(const ExtraDataList* extras, uint8_t type);
void TESObjectREFR_FindAndWriteStackDataForInventoryItem(Actor* owner, Form* form, CheckStackId* check, RemoveLeveledExtra* action,
                  const void* filter, bool update);
void BSTArray_Add_5(Collection* collection, Form* form, StackReference* reference);
bool PowerArmor_IsPowerArmorBattery(Form* form);

struct ExtraDataGuard
{
    InventoryLock* lock;

    void Enter(InventoryLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

uint32_t lambda_9b45627d_op_call(InventoryVisitor* visitor, const InventoryEntry& entry)
{
    Form* form = entry.form;
    if (form && form->type == 0x1d)
    {
        StackData* stack = entry.reference->stack;
        ExtraDataGuard guard;
        guard.Enter(&stack->lock);
        const bool hasLeveledExtra = BaseExtraList_HasExtra(&stack->extras, 0x2e);
        guard.Leave();

        if (hasLeveledExtra)
        {
            ActorReference* owner = visitor->owner;
            Form* baseForm = entry.form;
            CheckStackId check = { DAT_142c5c928, 0 };
            RemoveLeveledExtra remove = { DAT_142d11288, true, false };
            TESObjectREFR_FindAndWriteStackDataForInventoryItem(owner->actor, baseForm, &check, &remove, &CompareObjects_2, true);
        }
        BSTArray_Add_5(visitor->collection, form, entry.reference);
    }
    else if (PowerArmor_IsPowerArmorBattery(form))
    {
        *visitor->selected = form;
    }
    return 1;
}
}   // namespace f4m_1409d54e0

// @f4 0x1409d5600
// <lambda_53e9ad9373d83ffc909bc9e4a83a700d>::operator()   powerarmor.cpp:3334
namespace f4m_1409d5610 {
struct ActorData;
struct Inventory;
struct InstanceData;
struct EquipSlot;
struct RefCounted;
struct ObjB;
struct VTableBig;
struct TESForm;

struct Actor
{
    ActorData* m0;
    void* m8;
};

struct ActorData
{
    uint8_t pad0[0xf8];
    Inventory* mf8;
};

struct Inventory
{
    uint8_t pad0[0x78];
    uint8_t lock78;
};

struct InstanceData
{
    void* m0;
};

struct EquipSlot
{
    void* m0;
};

struct RefCounted
{
    virtual void destroy(int);
    int refCount;
};

struct ObjB
{
    void* m0;
};

struct VTableBig
{
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {} virtual void v41() {} virtual void v42() {} virtual void v43() {}
    virtual void v44() {} virtual void v45() {} virtual void v46() {} virtual void v47() {}
    virtual void v48() {} virtual void v49() {} virtual void v50() {} virtual void v51() {}
    virtual void v52() {} virtual void v53() {} virtual void v54() {} virtual void v55() {}
    virtual void v56() {} virtual void v57() {} virtual void v58() {} virtual void v59() {}
    virtual void v60() {} virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void v64() {} virtual void v65() {} virtual void v66() {} virtual void v67() {}
    virtual void v68() {} virtual void v69() {} virtual void v70() {} virtual void v71() {}
    virtual void v72() {} virtual void v73() {} virtual void v74() {} virtual void v75() {}
    virtual void v76() {} virtual void v77() {} virtual void v78() {} virtual void v79() {}
    virtual void v80() {} virtual void v81() {} virtual void v82() {} virtual void v83() {}
    virtual void v84() {} virtual void v85() {} virtual void v86() {} virtual void v87() {}
    virtual void v88() {} virtual void v89() {} virtual void v90() {} virtual void v91() {}
    virtual void v92() {} virtual void v93() {} virtual void v94() {} virtual void v95() {}
    virtual void v96() {} virtual void v97() {} virtual void v98() {} virtual void v99() {}
    virtual void v100() {} virtual void v101() {} virtual void v102() {} virtual void v103() {}
    virtual void v104() {} virtual void v105() {} virtual void v106() {} virtual void v107() {}
    virtual void v108() {}
    virtual void call368(void*, void*);
};

struct Functor
{
    void* vt;
    void* alloc;
};

struct ObjInst
{
    void* form;
    void* ref;
};

struct Lambda2
{
    void* pc;
    void* pd;
};

struct Lambda1
{
    void* pa;
    void* pb;
};

struct Low
{
    volatile uint32_t flags;
    uint32_t pad04;
    void* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;
    uint32_t pad1c;
    void* f0;
    uint32_t f8;
    uint32_t fc;
    void* g0;
    uint64_t g8;
    uint64_t h0;
    uint64_t spare48;
    Low() {}
};

extern void* DAT_1459d75c8;
extern unsigned char DAT_142c52e70[];
void BSTArrayBase_ctor(void*);
void BSTArrayBase_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void BSReadWriteLock_UnlockRead(void*);
void BSReadWriteLock_LockForRead(void*);
void* TESObjectREFR_HasContainer(void*) throw();
void* BGSInventoryItem_GetScratchItem() throw();
void BSTArray_ForEach_2(void*, void*);
void TESContainer_ForEachContainerObject(void*, void*);
void BGSObjectInstance_ctor(void*, TESForm*, InstanceData*);
bool ActorEquipManager_EquipObject(void*, void*, void*, int, int, EquipSlot*, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);

uint32_t lambda_53e9ad93_op_call(Actor* apArg1, TESForm** apArg2)
{
    Functor functor;
    ObjInst inst;
    Lambda2 l2;
    Lambda1 l1;
    Low low;
    uint32_t uistackcount;
    void* outparam;
    uint32_t f = low.flags & 0x80000000;
    void* first = apArg1->m0;
    void* form = *apArg2;
    f |= 0x80000000;
    low.flags = f;
    uistackcount = 0;
    BSTArrayBase_ctor(&low.size);
    uint32_t count = low.flags;
    count &= 0x7fffffff;
    functor.vt = DAT_142c52e70;
    functor.alloc = &low;
    low.f0 = form;
    low.f8 = 1;
    low.fc = 4;
    low.g0 = first;
    low.g8 = 0;
    low.h0 = 0;
    uint32_t index = BSTArrayBase_AddUninitialized(&low.size, &functor, count, 4);
    if (index != 0xffffffff)
    {
        uint32_t* slot = (*(uint32_t*)&low.flags & 0x80000000) == 0 ? (uint32_t*)low.data : (uint32_t*)&low.data;
        uint32_t* elem = slot + index;
        if (elem != 0)
        {
            *elem = 0;
        }
    }
    VTableBig* root = *(VTableBig**)apArg1->m8;
    root->call368(&outparam, &low);
    ActorData* actor = apArg1->m0;
    l1.pa = apArg2;
    l1.pb = &uistackcount;
    void* inventory = actor->mf8;
    if (inventory != 0)
    {
        void* lock = (uint8_t*)inventory + 0x78;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_ForEach_2((uint8_t*)inventory + 0x58, &l1);
        if (lock != 0)
        {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
    else
    {
        ObjB* scratch = (ObjB*)TESObjectREFR_HasContainer(actor);
        if (scratch != 0)
        {
            void* scratchItem = BGSInventoryItem_GetScratchItem();
            l2.pc = scratchItem;
            l2.pd = &l1;
            TESContainer_ForEachContainerObject(scratch, &l2);
        }
    }
    InstanceData* instanceData = 0;
    BGSObjectInstance_ctor(&inst, *apArg2, instanceData);
    EquipSlot* slot = 0;
    ActorEquipManager_EquipObject(DAT_1459d75c8, apArg1->m0, &inst, uistackcount, 1, slot, 0, 0, 0, 0, 0);
    RefCounted* ref = (RefCounted*)inst.ref;
    if (ref != 0)
    {
        if (_InterlockedDecrement((long*)&ref->refCount) == 0)
        {
            ref->destroy(1);
        }
    }
    if ((*(uint32_t*)&low.flags & 0x80000000) != 0 || low.data != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(&low);
        low.size = 0;
    }
    BSTArrayBase_dtor(&low.size);
    return 1;
}
}   // namespace f4m_1409d5610

// @f4 0x1409d5aa0
// <lambda_037cda4001602e94609d4fb6ad97afc8>::operator()   powerarmor.cpp:3340
namespace f4m_1409d5ab0 {
struct Node_1409d5ab0 {
    uint64_t unk00;                       
    uint64_t unk08;                       
    Node_1409d5ab0* next;                 
};

struct Source_1409d5ab0 {
    uint64_t unk00;                       
    void* unk08;                          
};

struct Target_1409d5ab0 {
    uint64_t unk00;                       
    Node_1409d5ab0* nodes;                
};

struct Context_1409d5ab0 {
    Source_1409d5ab0* source;             
    uint32_t* counter;                    
};

bool BGSInventoryItem_Stack_op_equals(void* source, Node_1409d5ab0* node);
uint32_t BGSInventoryItem_GetStackCount(Target_1409d5ab0* target);

int lambda_037cda40_op_call(Context_1409d5ab0* context, Target_1409d5ab0* target)
{
    Source_1409d5ab0* source = context->source;
    int result = 1;
    if (target->unk00 == source->unk00)
    {
        Node_1409d5ab0* node = target->nodes;
        uint32_t* counter = context->counter;
        while (result == 1)
        {
            if (!node)
                break;
            if (BGSInventoryItem_Stack_op_equals(source->unk08, node))
                result = 0;
            else
                ++*counter;
            node = node->next;
        }
        if (context->counter[0] >= BGSInventoryItem_GetStackCount(target))
            context->counter[0] = 0;
    }
    return result;
}
}   // namespace f4m_1409d5ab0

// @f4 0x1409d5d50
// <lambda_8668ebd2aa7400067419c532a6b8e0de>::operator()   powerarmor.cpp:3345
namespace f4m_1409d5d60 {
extern "C" bool BGSInventoryItem_Stack_op_equals(void* self);

struct FUN_1409d5d60_Struct {
    void* unk00;
    uint32_t* unk08;
    uint32_t* unk10;
};

extern "C" uint32_t lambda_8668ebd2_op_call(FUN_1409d5d60_Struct* self)
{
    void* vtable = self->unk00;
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 8);
    if (BGSInventoryItem_Stack_op_equals(obj)) {
        *self->unk08 = 0;
        return *self->unk08;
    }
    ++(*self->unk10);
    return *self->unk08;
}
}   // namespace f4m_1409d5d60

// @f4 0x1409d5da0
// `anonymous namespace'::RemoveModComponentItems   powerarmor.cpp:3875
namespace f4m_1409d5db0 {
struct HandleRefObject_1409d5db0
{
    virtual void v0();
    virtual void DeleteThis();
    volatile long count;              // 0x08
};

struct TESObjectREFR_1409d5db0
{
    char pad00[0x20];
    HandleRefObject_1409d5db0 handleRefObject;   // 0x20
};

struct SmartPtr_14000ac90
{
    TESObjectREFR_1409d5db0* ptr;
};

bool ResolveHandle_14000ac90(const uint32_t* handle, SmartPtr_14000ac90& out);

struct Provider_1409d5db0;
void ExtraDataList_GetPowerArmorHandle(Provider_1409d5db0* provider, uint32_t* handle);

struct Callback_1409d5db0
{
    SmartPtr_14000ac90* sp;
};

struct Target_1409d5db0;
void BSTArray_ForEach_3(Target_1409d5db0* target, Callback_1409d5db0* cb);

extern uint32_t BSUntypedPointerHandle_hNull;

struct Owner_1409d5db0
{
    char pad[0x100];
    Provider_1409d5db0* provider;       // 0x100

    void RemoveModComponentItems_f(Target_1409d5db0* target);
};

void Owner_1409d5db0::RemoveModComponentItems_f(Target_1409d5db0* target)
{
    uint32_t handle = BSUntypedPointerHandle_hNull;
    ExtraDataList_GetPowerArmorHandle(provider, &handle);
    SmartPtr_14000ac90 sp;
    sp.ptr = 0;
    ResolveHandle_14000ac90(&handle, sp);
    if (sp.ptr)
    {
        Callback_1409d5db0 cb;
        cb.sp = &sp;
        BSTArray_ForEach_3(target, &cb);
    }
    TESObjectREFR_1409d5db0* refr = sp.ptr;
    if (refr)
    {
        HandleRefObject_1409d5db0* o = &refr->handleRefObject;
        if ((_InterlockedDecrement(&o->count) & 0x3ff) == 0)
            o->DeleteThis();
    }
}
}   // namespace f4m_1409d5db0

// @f4 0x1409d5e40
// <lambda_a24e71dfee30a4d2293477ade870068e>::operator()   powerarmor.cpp:3882
namespace f4m_1409d5e50 {
extern unsigned __int64 DAT_1458cf080;

struct FormArray1409d5e50 {
    unsigned char reserved[0xdd0];
    void* data;
    unsigned char gap[8];
    unsigned int size;

    bool empty() const { return size == 0; }
    unsigned long long** begin() const { return empty() ? 0 : static_cast<unsigned long long**>(data); }
    unsigned long long** end() const { return empty() ? 0 : static_cast<unsigned long long**>(data) + size; }
};

struct FormProbe1409d5e50 {
    const void** modOut;
    bool* found;
    const void* formVftable;
};

extern "C" int lambda_5211d430_op_call(FormProbe1409d5e50* probe, unsigned long long* candidate);

// src: PC_PDB_2019 0x1409d5e50
int lambda_a24e71df_op_call(const void** pmod, const void* pmoda)
{
    bool bfound = false;
    FormProbe1409d5e50 apForm;
    apForm.modOut = &pmoda;
    apForm.found = &bfound;
    apForm.formVftable = *pmod;

    FormArray1409d5e50* list = reinterpret_cast<FormArray1409d5e50*>(DAT_1458cf080);
    unsigned long long** pBuffer = list->begin();
    unsigned long long** v2 = list->end();
    while (pBuffer != v2) {
        unsigned long long* candidate = *pBuffer;
        if (candidate && lambda_5211d430_op_call(&apForm, candidate) == 0)
            break;
        ++pBuffer;
    }
    return 1;
}
}   // namespace f4m_1409d5e50

// @f4 0x1409d6070
// <lambda_4e3d5fb052ad6477b6b3b71fb5ca5d1d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409d6080 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_4e3d5fb0_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409d6080

// @f4 0x1409d60f0
// <lambda_b3d464ed4d7f98236d770fe2a91eca08>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409d6100 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry_3(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_b3d464ed_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409d6100

// @f4 0x1409d6170
// <lambda_74592beae2826dd855a2ad141d2bac55>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1409d6180 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_74592bea_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409d6180

// @f4 0x1409d6220
// <lambda_2f6b4ae0943504510d56330ce44943fd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409d6230 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2f6b4ae0_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409d6230

// @f4 0x1409d6240
// <lambda_2f6b4ae0943504510d56330ce44943fd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409d6250 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_2f6b4ae0(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409d6250

// @f4 0x1409d6290
// <lambda_564212a72decfb7e3add930dafec787b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409d62a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_564212a7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409d62a0

// @f4 0x1409d62e0
// <lambda_564212a72decfb7e3add930dafec787b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409d62f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_564212a7(ManagedObject* const& object)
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
}   // namespace f4m_1409d62f0

// @f4 0x1409d6340
// <lambda_79fd7b9c7c7de2a1bf0f78f7b1d3ad8c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1409d6350 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409d6350 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409d6350 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409d6350* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry1409d6350* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_79fd7b9c_op_call(void* context, Entry1409d6350** item)
{
    EntryManager1409d6350* manager = DAT_1458cd0a0;
    Entry1409d6350* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409d6350

// @f4 0x1409d6390
// <lambda_79fd7b9c7c7de2a1bf0f78f7b1d3ad8c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1409d63a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_79fd7b9c(ManagedObject* const& object)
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
}   // namespace f4m_1409d63a0

// @f4 0x1409d6450
// <lambda_42a971d6a26adad64becb5a404152d12>::operator()   aiprocess.h:1441
namespace f4m_1409d6460 {
struct SlotRecord {
    uint8_t unknown_00[0x1A];
    uint8_t kind;              // +0x1A
};

struct NodeRecord {
    void*      payload;        // +0x00
    void**     slot;           // +0x08
};

extern void BSTArray_Add(void* value, void* item);

// the second parameter is forwarded to the notification call
int lambda_42a971d6_op_call(NodeRecord* node, SlotRecord** recordPtr)
{
    unsigned char value = *(unsigned char*)node->payload;
    if ((*recordPtr)->kind == value)
        BSTArray_Add(*node->slot, recordPtr);
    return 1;
}
}   // namespace f4m_1409d6460

// @f4 0x1409d6490
// <lambda_725ad6b96f63f4331d06b6f090ad1e6b>::operator()   aiprocess.h:1453
namespace f4m_1409d64a0 {
class VisitedItem;

void BSTArray_Add_2(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_725ad6b9_op_call(VisitedItem* const* const& holder)
{
    BSTArray_Add_2(*holder);
    return 1;
}
}   // namespace f4m_1409d64a0

// @f4 0x1409d64c0
// <lambda_41933b2e48bd6a975122981dcd6c8075>::operator()   tesobjectrefr.h:1072
namespace f4m_1409d64d0 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_e1854635_op_call(void*, void*);
int lambda_41933b2e_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_e1854635_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1409d64d0

// @f4 0x1409d6520
// <lambda_cbfb5b9540d0924d0fcbc99a025bb9c6>::operator()   tesobjectrefr.h:1072
namespace f4m_1409d6530 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int lambda_24d552ec_op_call(void*, void*);
int lambda_cbfb5b95_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return lambda_24d552ec_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1409d6530

// @f4 0x1409d6590
// <lambda_4115239cb0da0968171072338a81dffd>::operator()   tesobjectrefr.h:1042
namespace f4m_1409d65a0 {
struct InventoryForm
{
    const void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;
};

struct QuantityDisplay
{
    uint8_t displayState[0x20];
    uint32_t quantity;
};

struct Selection
{
    InventoryForm* form;
    QuantityDisplay* display;

    void Set(InventoryForm* selected, uint32_t count)
    {
        form = selected;
        if (display)
            display->quantity = count < 1 ? 1 : count;
    }
};

struct Entry
{
    uint32_t count;
    InventoryForm* form;
};

struct SelectionArray;
void BSTArray_Add_4(SelectionArray* array, const Selection* selection);

struct SelectionVisitor
{
    Selection* selection;
    SelectionArray** output;

    uint32_t lambda_4115239c_op_call(const Entry* entry);
};

uint32_t SelectionVisitor::lambda_4115239c_op_call(const Entry* entry)
{
    if (entry)
    {
        selection->Set(entry->form, entry->count);
        const Selection* selected = selection;
        if (selected->form->formType == 0x1d)
            BSTArray_Add_4(*output, selected);
    }
    return 1;
}
}   // namespace f4m_1409d65a0

// @f4 0x1409d6610
// <lambda_fdcdf72a6163c4eb4356d1af411aac53>::operator()   tesobjectrefr.h:1072
namespace f4m_1409d6620 {
struct BGSInventoryItem; // src: PDB 1.10.155

signed char __fastcall BGSInventoryItem_IsEquipped(BGSInventoryItem* item, __int64 a2); // BGSInventoryItem::IsEquipped // src: PDB 1.10.155
__int64 __fastcall lambda_8a9b1853_op_call(const BGSInventoryItem* obj, __int64 a2); // src: PDB 1.10.155

struct BGSInventoryItem // src: PDB 1.10.155
{
    const BGSInventoryItem* pObject; // offset 0x0
};

__int64 __fastcall lambda_fdcdf72a_op_call(const BGSInventoryItem* arItem, BGSInventoryItem* a2) // src: PDB 1.10.155
{
    if (BGSInventoryItem_IsEquipped(a2, 0LL)) {
        return lambda_8a9b1853_op_call(arItem->pObject, (__int64)a2);
    }
    return 1LL;
}
}   // namespace f4m_1409d6620

// @f4 0x1409d6880
// <lambda_76959bb453a389eea44ebf3125539cc5>::operator()   tesobjectrefr.h:1062
namespace f4m_1409d6890 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int FindPowerArmorUnwearablesConditionFunctor_op_call(void*, void*);
int lambda_76959bb4_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return FindPowerArmorUnwearablesConditionFunctor_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_1409d6890

// @f4 0x1409d68e0
// <lambda_d6afe4bd9225fbda3d2ff941e4b6bf4e>::operator()   powerarmor.cpp:2338
namespace f4m_1409d68f0 {
extern "C" void BGSInventoryItem_ForEachStack_5(void* self, void* out);

struct Node_1409d68f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern "C" int32_t lambda_d6afe4bd_op_call(void* self, Node_1409d68f0** nodePtr)
{
    Node_1409d68f0* node = *nodePtr;
    if (node != nullptr && node->unk1a == 0x1D) {
        Node_1409d68f0* local = node;
        void* out[2];
        out[0] = &local;
        out[1] = *reinterpret_cast<void**>(self);
        BGSInventoryItem_ForEachStack_5(nodePtr, out);
    }
    return 1;
}
}   // namespace f4m_1409d68f0

// @f4 0x1409d6bf0
// <lambda_efda3b11bb9378803fb83cc71c756e49>::operator()   bgsobjectinstanceextra.h:177
namespace f4m_1409d6c00 {
struct Arg2;
struct Object;
struct Type2_0;
struct Arg1;
struct Type4_8;
struct Type5_8;
struct Type6_0;
struct Type7_10;

struct Arg2
{
	char pad00[0x6];
	unsigned char u6;
};

struct Object
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	unsigned char u0;
};

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

struct Type4_8
{
	Type6_0* p0;
	Type5_8* p8;
	Type7_10* p10;
};

struct Type5_8
{
	unsigned __int64 u0;
};

struct Type6_0
{
	unsigned __int64 u0;
};

struct Type7_10
{
	unsigned __int64 u0;
};

unsigned char Attachment_Mod_TryAttach3DRecurse(Arg1*, unsigned __int64, unsigned int, unsigned __int64);
void BGSObjectInstanceExtra_AddMod(unsigned __int64, Arg1*, unsigned int, unsigned char, unsigned char);

unsigned int lambda_efda3b11_op_call(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	if (!apArg2->u6)
	{
	if (!apThis->p0->u0 || !((unsigned char)(apArg1->u10 >> 7) & 1))
	{
	Type4_8* v0 = apThis->p8;
	unsigned char r0 = Attachment_Mod_TryAttach3DRecurse(apArg1, v0->p0->u0, 0, v0->p8->u0);
	if ((unsigned char)r0)
	{
	BGSObjectInstanceExtra_AddMod(v0->p10->u0, apArg1, 0, 1, 1);
	}
	}
	}
	return 1;
}
}   // namespace f4m_1409d6c00

// @f4 0x1409d6d60
// <lambda_58ed5df11555e4062e98e3f38a8aa22f>::operator()   powerarmor.cpp:2338
namespace f4m_1409d6d70 {
extern "C" void BGSInventoryItem_ForEachStack_6(void* self, void* out);

struct Node_1409d68f0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
};

extern "C" int32_t lambda_58ed5df1_op_call(void* self, Node_1409d68f0** nodePtr)
{
    Node_1409d68f0* node = *nodePtr;
    if (node != nullptr && node->unk1a == 0x1D) {
        Node_1409d68f0* local = node;
        void* out[2];
        out[0] = &local;
        out[1] = *reinterpret_cast<void**>(self);
        BGSInventoryItem_ForEachStack_6(nodePtr, out);
    }
    return 1;
}
}   // namespace f4m_1409d6d70

// @f4 0x1409d6dd0
// <lambda_37ec90b426004a8611af253c1ec30da4>::operator()   powerarmor.cpp:2343
namespace f4m_1409d6de0 {
// addr: 0x1409d6e90
// src: reasoned, PC_PDB_2019 0x1409d6e90
// PowerArmor lambda operator(), checks a stack entry and forwards it


struct Stack_1409d6e90
{
    bool IsBit4Set() const { return ((uiFlags >> 4) & 1) != 0; }
    bool HasLowBits() const { return (uiFlags & 7) != 0; }

    char pad00[0x24];
    uint16_t uiFlags;    // 0x24
};

extern "C" void* PowerArmor_GetArmorKeyword();

struct Checker_1409d6e90
{
    virtual void Unk00();
    virtual bool Check(void* apItem, int aiArg);
};

struct Handler_1409d6e90
{
    void BSTArray_ForEach(void* apArg);
};

struct Owner_1409d6e90
{
    char pad000[0x210];
    Checker_1409d6e90 checker;     // 0x210
    char pad218[0x2A8 - 0x218];
    Handler_1409d6e90 handler;     // 0x2A8
};

struct Lambda_1409d6e90
{
    Owner_1409d6e90** ppOwner;
    void* pArg;

    unsigned int lambda_37ec90b4_op_call(const Stack_1409d6e90& arStack) const;
};

unsigned int Lambda_1409d6e90::lambda_37ec90b4_op_call(const Stack_1409d6e90& arStack) const
{
    if (!arStack.IsBit4Set())
    {
        if (!arStack.HasLowBits())
            return 1;
        if (!*ppOwner)
            return 1;
        if ((*ppOwner)->checker.Check(PowerArmor_GetArmorKeyword(), 0))
            return 1;
    }
    if (*ppOwner)
    {
        Handler_1409d6e90* handler = &(*ppOwner)->handler;
        if (handler)
            handler->BSTArray_ForEach(pArg);
    }
    return 1;
}
}   // namespace f4m_1409d6de0

// @f4 0x1409d6e80
// <lambda_08bf08a3c40a5b32615eaf268d2b727f>::operator()   powerarmor.cpp:2343
namespace f4m_1409d6e90 {
// addr: 0x1409d6e90
// src: reasoned, PC_PDB_2019 0x1409d6e90
// PowerArmor lambda operator(), checks a stack entry and forwards it


struct Stack_1409d6e90
{
    bool IsBit4Set() const { return ((uiFlags >> 4) & 1) != 0; }
    bool HasLowBits() const { return (uiFlags & 7) != 0; }

    char pad00[0x24];
    uint16_t uiFlags;    // 0x24
};

extern "C" void* PowerArmor_GetArmorKeyword();

struct Checker_1409d6e90
{
    virtual void Unk00();
    virtual bool Check(void* apItem, int aiArg);
};

struct Handler_1409d6e90
{
    void BSTArray_ForEach_4(void* apArg);
};

struct Owner_1409d6e90
{
    char pad000[0x210];
    Checker_1409d6e90 checker;     // 0x210
    char pad218[0x2A8 - 0x218];
    Handler_1409d6e90 handler;     // 0x2A8
};

struct Lambda_1409d6e90
{
    Owner_1409d6e90** ppOwner;
    void* pArg;

    unsigned int lambda_08bf08a3_op_call(const Stack_1409d6e90& arStack) const;
};

unsigned int Lambda_1409d6e90::lambda_08bf08a3_op_call(const Stack_1409d6e90& arStack) const
{
    if (!arStack.IsBit4Set())
    {
        if (!arStack.HasLowBits())
            return 1;
        if (!*ppOwner)
            return 1;
        if ((*ppOwner)->checker.Check(PowerArmor_GetArmorKeyword(), 0))
            return 1;
    }
    if (*ppOwner)
    {
        Handler_1409d6e90* handler = &(*ppOwner)->handler;
        if (handler)
            handler->BSTArray_ForEach_4(pArg);
    }
    return 1;
}
}   // namespace f4m_1409d6e90

// @f4 0x1409d6f30
// <lambda_85c388a5a647838e272ac69713364c01>::operator()   aiprocess.h:1441
namespace f4m_1409d6f40 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_85c388a5_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1409d6f40

// @f4 0x1409d6f80
// <lambda_60a61ec4169da8f3a5fdf8978faf5d3c>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409d6f90 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_b13e0143_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_b13e0143_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_60a61ec4_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_60a61ec4_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409d6f90

// @f4 0x1409d7000
// <lambda_e8c66abf8a83a94cc9d6b45c0db6d7fc>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409d7010 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_16dcd331_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_16dcd331_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_e8c66abf_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_e8c66abf_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409d7010

// @f4 0x1409d7090
// <lambda_35866f85ef43ff42c78627d4f2c9cad3>::operator()   tesobjectrefr.h:1042
namespace f4m_1409d70a0 {
struct BaseForm {
    void* vtable;
    void* field08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
};

struct CountedItem {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    uint32_t count;
};

struct VisitParam {
    uint32_t count;
    BaseForm* form;
};

struct VisitContext {
    BaseForm* form;
    CountedItem* item;
};

struct NameHolder {
    void* first;
};

struct VisitClosure {
    VisitContext* context;
    NameHolder* holder;
};

struct ApplyArgs {
    BaseForm** form;
    void* first;
};

void BGSInventoryItem_ForEachStack_5(VisitContext* context, ApplyArgs* args);

// lambda_35866f85_op_call: records the visited form and count, and applies it when it is the expected form type.
int32_t lambda_35866f85_op_call(VisitClosure* self, VisitParam* param)
{
    if (param) {
        VisitContext* context = self->context;
        BaseForm* paramForm = param->form;
        uint32_t count = param->count;
        context->form = paramForm;
        if (context->item) {
            if (count < 1)
                count = 1;
            context->item->count = count;
        }
        VisitContext* current = self->context;
        BaseForm* form = current->form;
        if (form && form->formType == 0x1d) {
            BaseForm* local = form;
            ApplyArgs args;
            args.first = self->holder->first;
            args.form = &local;
            BGSInventoryItem_ForEachStack_5(current, &args);
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1409d70a0

// @f4 0x1409d7130
// <lambda_ae2713e47b8f378d156f999d039746bb>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409d7140 {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm_1403546d0
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm_1403546d0* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_1403546d0
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_1403546d0;

int32_t lambda_1574ab7f_op_call(Target_1403546d0* target, LookupForm_1403546d0* form, bool option);

struct VisitContext_1403546d0
{
    bool* filtered;
    Target_1403546d0* target;

    int32_t Visit(LookupForm_1403546d0* form, const Entry_1403546d0* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = lambda_1574ab7f_op_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_1403546d0
{
    VisitContext_1403546d0* context;

    int32_t lambda_ae2713e4_op_call(const Entry_1403546d0* entry);
};

int32_t EntryVisitor_1403546d0::lambda_ae2713e4_op_call(const Entry_1403546d0* entry)
{
    int32_t result = 1;
    LookupForm_1403546d0* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_1409d7140

// @f4 0x1409d71b0
// <lambda_576f6a9b9417e41451e7eb2d9e92d4d9>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_1409d71c0 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int lambda_efda3b11_op_call(void* object, void* found, uint32_t* source);

int lambda_576f6a9b_op_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return lambda_efda3b11_op_call(*object, found, source);
    return 1;
}
}   // namespace f4m_1409d71c0

// @f4 0x1409d7220
// <lambda_329ee52b442c1c53a5f5ef8234d93bf8>::operator()   tesobjectrefr.h:1042
namespace f4m_1409d7230 {
struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t version;
    uint8_t type;
};

struct ItemSelection
{
    uint32_t quantity;
    Form* form;
};

struct StackData
{
    void* dispatch;
    void* next;
    void* instanceData;
    void* extraData;
    uint32_t quantity;
};

struct SelectedItem
{
    Form* form;
    StackData* stack;

    void Set(Form* selectedForm, uint32_t quantity)
    {
        form = selectedForm;
        if (stack)
        {
            stack->quantity = quantity < 1 ? 1 : quantity;
        }
    }
};

struct SelectionContext;
struct ActorVisit
{
    Form* const* actor;
    SelectionContext* context;
};

void BGSInventoryItem_ForEachStack_6(SelectedItem* item, const ActorVisit& visit);

struct ItemVisitor
{
    SelectedItem* item;
    SelectionContext** context;

    uint32_t lambda_329ee52b_op_call(const ItemSelection* selection);
};

uint32_t ItemVisitor::lambda_329ee52b_op_call(const ItemSelection* selection)
{
    if (selection)
    {
        item->Set(selection->form, selection->quantity);
        SelectedItem* selectedItem = item;
        Form* form = selectedItem->form;
        if (form && form->type == 0x1d)
        {
            SelectionContext** visitContext = context;
            Form* actor = form;
            ActorVisit visit;
            visit.context = *visitContext;
            visit.actor = &actor;
            BGSInventoryItem_ForEachStack_6(selectedItem, visit);
        }
    }
    return 1;
}
}   // namespace f4m_1409d7230

// @f4 0x1409d72a0
// BSTArray<BGSMod::Attachment::Mod const *,BSScrapArrayAllocator>::Add<BGSMod::Attachment::Mod *>   bstarray.inl:629
namespace f4m_1409d72b0 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_Add_6(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_1409d72b0

// @f4 0x1409d7300
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Add<TESBoundObject *,BGSInventoryItem::Stack const &>   bstarray.inl:641
namespace f4m_1409d7310 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall BGSInventoryItem_ctor(void* a1, void* a2, void* a3);

struct Functor_1409d7310 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add_5(void* pThis, void* a2, void* a3) {
    Functor_1409d7310 functor;
    functor.m_o0 = &DAT_142c4a948;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x10);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != static_cast<uint32_t>(-1)) {
        uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x10;
        if (elem) {
            BGSInventoryItem_ctor(elem, a2, a3);
        }
    }
    return idx;
}
}   // namespace f4m_1409d7310

// @f4 0x1409d7390
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::Add<TESObjectARMO *,unsigned int>   bstarray.inl:641
namespace f4m_1409d73a0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// A 16-byte item: a pointer and a 32-bit value.
struct ScrapPairItem {
    void* first;      // 00
    uint32_t second;  // 08

    ScrapPairItem(void* a_first, uint32_t a_second) : first(a_first), second(a_second) {}
};

// A scrap array of such items.
struct ScrapPairArray_1409d73a0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_3(void* a_first, uint32_t a_second);
};

// Appends an item built from the two values; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t ScrapPairArray_1409d73a0::BSTArray_Add_3(void* a_first, uint32_t a_second)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ScrapPairItem));
    if (index != 0xFFFFFFFF)
        new (&static_cast<ScrapPairItem*>(data)[index]) ScrapPairItem(a_first, a_second);
    return index;
}
}   // namespace f4m_1409d73a0

// @f4 0x1409d7400
// AddUnique<NiAVObject *,BSScrapArrayAllocator>   bstarrayalg.h:351
namespace f4m_1409d7410 {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    void* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_f(FunctorArray* array, ScriptFunctor* const& entry)
{
    uint32_t found = array->Find(entry);
    if (found == UINT32_MAX)
        found = array->Append(entry);
    return found;
}
}   // namespace f4m_1409d7410

// @f4 0x1409d74f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ConstructItems<BGSInventoryItem const &>   bstarray.inl:1352
namespace f4m_1409d7500 {
void BGSInventoryItem_ctor_2(void* item, void* context);

struct Slot
{
    void* unk00;
    void* unk08;
};

struct SlotArray
{
    Slot* slots;
};

void BSTArray_ConstructItems(SlotArray* array, uint32_t index, uint32_t count, void* context)
{
    Slot* slot = &array->slots[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
            BGSInventoryItem_ctor_2(slot, context);
        ++slot;
    }
}
}   // namespace f4m_1409d7500

// @f4 0x1409d7570
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ConstructItems<TESBoundObject *,BGSInventoryItem::Stack const &>   bstarray.inl:1366
namespace f4m_1409d7580 {
void BGSInventoryItem_ctor(void* item, void* arg1, void* arg2);

struct Item16_1409d7580 {
    void* unk00;
    void* unk08;
};

struct ItemArrayOwner_1409d7580 {
    Item16_1409d7580* items;
};

void BSTArray_ConstructItems_2(ItemArrayOwner_1409d7580* owner, uint32_t startIndex, uint32_t count, void* arg1, void* arg2)
{
    Item16_1409d7580* item = &owner->items[startIndex];
    for (uint32_t i = 0; i < count; ++i) {
        if (item != 0) {
            BGSInventoryItem_ctor(item, arg1, arg2);
        }
        ++item;
    }
}
}   // namespace f4m_1409d7580

// @f4 0x1409d7610
// Find<NiAVObject *,ArrayEqualFunctor<NiAVObject *,NiAVObject *>,BSScrapArrayAllocator,NiAVObject *>   bstarrayalg.h:197
namespace f4m_1409d7620 {
int32_t Find_f(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1409d7620

// @f4 0x1409d7660
// Find<NiAVObject *,BSScrapArrayAllocator,NiAVObject *>   bstarrayalg.h:220
namespace f4m_1409d7670 {
// Lookup by object pointer among the handle slots of the owner.
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

// Finds the index of the slot whose object pointer matches the key's, or -1.
int Find_2(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1409d7670

// @f4 0x1409d76b0
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::QueueAddonsFunctor>   bstarray.h:688
namespace f4m_1409d76c0 {
struct Visitor_1409d76c0;

// A 16-byte entry.
struct Entry_1409d76c0
{
    uint64_t unk00;
    uint64_t unk08;
};

uint32_t QueueAddonsFunctor_op_call(Visitor_1409d76c0* visitor, Entry_1409d76c0* entry); // 1 to continue

struct List_1409d76c0
{
    uint32_t BSTArray_ForEach(Visitor_1409d76c0* visitor);

    Entry_1409d76c0* begin() { return size == 0 ? NULL : entries; }
    Entry_1409d76c0* end() { return size == 0 ? NULL : entries + size; }

    Entry_1409d76c0* entries; // 0x00
    uint64_t         unk08;
    uint32_t         size;    // 0x10
};

// Visits every entry until the visitor returns something other than 1, and returns that.
uint32_t List_1409d76c0::BSTArray_ForEach(Visitor_1409d76c0* visitor)
{
    uint32_t result = 1;
    for (Entry_1409d76c0& entry : *this)
    {
        result = QueueAddonsFunctor_op_call(visitor, &entry);
        if (result != 1)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409d76c0

// @f4 0x1409d7720
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SetAddonTextureDegradeFunctor>   bstarray.h:688
namespace f4m_1409d7730 {
// addr: 0x1409d7730
// src: reasoned, PC_PDB_2019 0x1409d7730
// BSTArray<TESObjectARMO::ArmorAddon>::ForEach with SetAddonTextureDegradeFunctor


enum SEX_1409d7730
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

class TESModel_1409d7730;

bool DemandAndSetTextureDegrade_f(TESModel_1409d7730* apModel, void* apData);

class TESObjectARMA_1409d7730
{
public:
    TESModel_1409d7730* TESObjectARMA_GetBipedTESModel(SEX_1409d7730 aeSex);
    TESModel_1409d7730* TESObjectARMA_GetBipedTESModel1stPerson(SEX_1409d7730 aeSex);
};

struct ArmorAddon_1409d7730
{
    uint16_t usIndex;           // 0x00
    TESObjectARMA_1409d7730* pArmorAddon; // 0x08
};

enum ForEachResult_1409d7730
{
    kStop = 0,
    kContinue = 1
};

struct SetAddonTextureDegradeFunctor_1409d7730
{
    SEX_1409d7730 eSex;       // 0x00
    bool bResult;   // 0x04

    ForEachResult_1409d7730 operator()(const ArmorAddon_1409d7730& arAddon)
    {
        TESObjectARMA_1409d7730* pAddon = arAddon.pArmorAddon;
        if (pAddon)
        {
            TESModel_1409d7730* pModel = pAddon->TESObjectARMA_GetBipedTESModel(eSex);
            if (pModel)
                bResult = DemandAndSetTextureDegrade_f(pModel, 0);
            pModel = pAddon->TESObjectARMA_GetBipedTESModel1stPerson(eSex);
            if (pModel)
                bResult = DemandAndSetTextureDegrade_f(pModel, 0);
        }
        return bResult ? kContinue : kStop;
    }
};

struct Array_1409d7730
{
    ArmorAddon_1409d7730* pData;    // 0x00
    uint32_t uiCapacity;            // 0x08
    uint32_t uiPad;                 // 0x0c
    uint32_t uiSize;                // 0x10

    ForEachResult_1409d7730 BSTArray_ForEach_4(SetAddonTextureDegradeFunctor_1409d7730& arFunctor) const;
    bool empty() const { return uiSize == 0; }
    ArmorAddon_1409d7730* begin() const { return empty() ? 0 : pData; }
    ArmorAddon_1409d7730* end() const { return empty() ? 0 : pData + uiSize; }
};

ForEachResult_1409d7730 Array_1409d7730::BSTArray_ForEach_4(SetAddonTextureDegradeFunctor_1409d7730& arFunctor) const
{
    ForEachResult_1409d7730 eResult = kContinue;
    ArmorAddon_1409d7730* pIter = begin();
    ArmorAddon_1409d7730* pEnd = end();
    for (; pIter != pEnd; ++pIter)
    {
        eResult = arFunctor(*pIter);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1409d7730

// @f4 0x1409d77f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_037cda4001602e94609d4fb6ad97afc8> >   bstarray.h:712
namespace f4m_1409d7800 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor) const;
};

class TESBoundObject;

class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        unsigned char pad00[0x10];
        Stack* pNextStack;
    };

    unsigned int GetStackCount() const;

    template <class Functor>
    __forceinline BSContainer::ForEachResult ForEachStack(const Functor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        Stack* pStack = pStackData;
        while (pStack)
        {
            arFunctor(*pStack, eResult);
            pStack = pStack->pNextStack;
            if (eResult == BSContainer::kContinue)
                continue;
            break;
        }
        return eResult;
    }

    TESBoundObject* pObject;
    Stack* pStackData;
};

// BGSInventoryItem::Stack::IsUIEqual
bool BGSInventoryItem_Stack_op_equals(const BGSInventoryItem::Stack* apStack, const BGSInventoryItem::Stack* apOther);

// Counts the stacks before the first one that looks the same in the UI as the reference item's stack.
struct CountStacksBeforeFunctor
{
    __forceinline void operator()(const BGSInventoryItem::Stack& arStack, BSContainer::ForEachResult& arResult) const
    {
        if (BGSInventoryItem_Stack_op_equals(rItem.pStackData, &arStack))
            arResult = BSContainer::kStop;
        else
            ++ruiCount;
    }

    const BGSInventoryItem& rItem;
    unsigned int& ruiCount;
};

// The lambda in PowerArmor.cpp: finds the stack index of the reference item among the inventory's items of the same form.
struct FindStackIndexFunctor
{
    __forceinline BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arItem.pObject == rItem.pObject)
        {
            CountStacksBeforeFunctor kCounter = { rItem, ruiCount };
            eResult = arItem.ForEachStack(kCounter);
            if (ruiCount >= arItem.GetStackCount())
                ruiCount = 0;
        }
        return eResult;
    }

    const BGSInventoryItem& rItem;
    unsigned int& ruiCount;
};

// src: PC_PDB_2019 0x1409d7800
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<FindStackIndexFunctor>(const FindStackIndexFunctor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_1409d7800

// @f4 0x1409d78e0
// BGSInventoryList::ForEach<<lambda_037cda4001602e94609d4fb6ad97afc8> >   bgsinventorylist.h:151
namespace f4m_1409d78f0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_2(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_2(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d78f0

// @f4 0x1409d7930
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_053df5611f1db8de2536db32f57770f7> >   bstarray.h:712
namespace f4m_1409d7940 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_053df561_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_5(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_053df561_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7940

// @f4 0x1409d79a0
// BGSInventoryList::ForEach<<lambda_053df5611f1db8de2536db32f57770f7> >   bgsinventorylist.h:151
namespace f4m_1409d79b0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_5(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_2(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_5(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d79b0

// @f4 0x1409d79f0
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::ForEach<<lambda_0b2b5b05dbe7f9244cfdb28b92cf6234> >   bstarray.h:700
namespace f4m_1409d7a00 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

class BGSKeyword;
class TESRace;
class EnchantmentItem;
class DestructibleObjectData;
class BGSEquipSlot;
class BGSSoundDescriptorForm;
class BGSImpactDataSet;
class BGSMaterialType;
class BGSInstanceNamingRules;
class BGSTransform;
class BGSMaterialSwap;

// PowerArmor::GetFrameKeyword (unbound in f4decomp_symbols.json)
extern "C" BGSKeyword* PowerArmor_GetFrameKeyword();

class TESObjectREFR
{
public:
    bool WornHasKeyword(BGSKeyword* apKeyword) const;
};

namespace BGSMod
{
    namespace Template
    {
        class Items : public BaseFormComponent
        {
        public:
            void* pItems;
            uint32_t uiCount;
            uint32_t uiAlloc;
            void* pExtra;
        };
    }
}

class BGSPreviewTransform : public BaseFormComponent
{
public:
    BGSTransform* pTransform;
};

class BGSSoundTagComponent : public BaseFormComponent
{
public:
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    struct BOUND_DATA
    {
        int16_t sMinX;
        int16_t sMinY;
        int16_t sMinZ;
        int16_t sMaxX;
        int16_t sMaxY;
        int16_t sMaxZ;
    };

    BOUND_DATA BoundData;
    BGSMod::Template::Items ObjectTemplate;
    BGSPreviewTransform PreviewTransform;
    BGSSoundTagComponent SoundTagComponent;
};

struct BGSLocalizedString
{
    BSFixedString cString;
};

struct BGSLocalizedStringDL
{
    uint32_t uiID;
};

class TESFullName : public BaseFormComponent
{
public:
    BGSLocalizedString FullName;
};

class TESRaceForm : public BaseFormComponent
{
public:
    TESRace* pFormRace;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    EnchantmentItem* pFormEnchanting;
    uint16_t usAmountofEnchantment;
    uint16_t usCastingType;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    DestructibleObjectData* pData;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    BGSSoundDescriptorForm* pPickupSound;
    BGSSoundDescriptorForm* pPutdownSound;
};

class TESModel : public BaseFormComponent
{
public:
    BSFixedString Model;
    void* pTextures;
    void* pAddons;
    uint32_t* pMaterials;
    uint32_t uiHash;
    uint32_t uiFlags;
};

class TESModelTextureSwap : public TESModel
{
};

class TESModelRDT : public TESModel
{
};

class BGSModelMaterialSwap : public TESModelTextureSwap
{
public:
    BGSMaterialSwap* pSwapForm;
    float fColorRemappingIndex;
};

class TESTexture : public BaseFormComponent
{
public:
    BSFixedString TextureName;
};

class TESIcon : public TESTexture
{
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    TESIcon Icon;
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT ConstraintTemplate;
};

class BGSEquipType : public BaseFormComponent
{
public:
    BGSEquipSlot* pEquipSlot;
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint32_t uiBipedObjectSlots;
    uint32_t uiArmorType;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    BGSImpactDataSet* pBlockBashImpactDataSet;
    BGSMaterialType* pAltBlockMaterialType;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual BGSKeyword* GetDefaultKeyword() const;

    template <class Functor>
    void ForEachKeyword(const Functor& aFunctor) const
    {
        for (uint32_t i = 0; i < uiNumKeywords; ++i)
        {
            if (aFunctor(pKeywordsA[i]) == BSContainer::Stop)
                i = uiNumKeywords;
        }
    }

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESDescription : public BaseFormComponent
{
public:
    uint32_t uiFileOffset;
    uint32_t uiChunkOffset;
    BGSLocalizedStringDL DescriptionText;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    BGSInstanceNamingRules* pInstanceNamingRules;
};

class TESObjectARMO :
    public TESBoundObject,
    public TESFullName,
    public TESRaceForm,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public TESBipedModelForm,
    public BGSEquipType,
    public BGSBipedObjectForm,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        T* pCur;
    };

    T* begin() const { return !this->size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& aFunctor) const;
};

struct ArmorFindFunctor
{
    TESObjectREFR* pRef;
    TESObjectARMO** ppOut;
    bool* pbFound;
};

struct KeywordMatchFunctor
{
    TESObjectREFR* pRef;
    TESObjectARMO* pArmor;
    TESObjectARMO** ppOut;
    bool* pbFound;

    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword) const
    {
        if (apKeyword != PowerArmor_GetFrameKeyword() && pRef->WornHasKeyword(apKeyword))
        {
            *ppOut = pArmor;
            *pbFound = true;
        }
        return *pbFound ? BSContainer::Stop : BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x1409d7a00
template <>
template <>
BSContainer::ForEachResult BSTArray<TESObjectARMO*, BSScrapArrayAllocator>::ForEach<ArmorFindFunctor>(const ArmorFindFunctor& aFunctor) const
{
    BSContainer::ForEachResult eRes = BSContainer::Continue;
    iterator it = { begin() };
    TESObjectARMO** pEnd = end();
    for (; it.pCur != pEnd; ++it.pCur)
    {
        TESObjectARMO* pArmor = *it.pCur;
        KeywordMatchFunctor kMatch;
        kMatch.pRef = aFunctor.pRef;
        kMatch.pArmor = pArmor;
        kMatch.ppOut = aFunctor.ppOut;
        kMatch.pbFound = aFunctor.pbFound;
        pArmor->ForEachKeyword(kMatch);
        BGSKeyword* pDefault = pArmor->GetDefaultKeyword();
        if (pDefault && pDefault != PowerArmor_GetFrameKeyword() && kMatch.pRef->WornHasKeyword(pDefault))
        {
            *kMatch.ppOut = pArmor;
            *kMatch.pbFound = true;
        }
        eRes = *aFunctor.pbFound ? BSContainer::Stop : BSContainer::Continue;
        if (eRes != BSContainer::Continue)
            break;
    }
    return eRes;
}
}   // namespace f4m_1409d7a00

// @f4 0x1409d7b40
// BSTArray<CALCED_OBJECT,BSScrapArrayAllocator>::ForEach<<lambda_0c015b9e2f523639f2e2c4146b6bb570> >   bstarray.h:700
namespace f4m_1409d7b50 {
struct Element
{
    uint8_t unknown000[0x58];
};

class Visitor
{
public:
    uint32_t lambda_0c015b9e_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_6(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_6(Visitor* visitor)
{
    Element* element = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    uint32_t result = 1;
    while (element != end)
    {
        result = visitor->lambda_0c015b9e_op_call(element);
        if (result != 1)
            break;
        ++element;
    }
    return result;
}
}   // namespace f4m_1409d7b50

// @f4 0x1409d8080
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::ForEach<<lambda_6da538b705a8d3c27e2963d7bcbb7bc2> >   bstarray.h:700
namespace f4m_1409d7bc0 {
struct Element
{
    uint8_t unknown000[0x10];
};

class Visitor
{
public:
    uint32_t lambda_6da538b7_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_7(Visitor* visitor);

    uint8_t unknown000[0x8];
    Element* data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_7(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_6da538b7_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d7bc0

// @f4 0x1409d8ae0
// BGSInventoryList::ForEach<<lambda_f59a42b8d14daf2c78cd4857e7e0e363> >   bgsinventorylist.h:151
namespace f4m_1409d8af0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_8(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_3(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_8(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8af0

// @f4 0x1409d8bf0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_fdcdf72a6163c4eb4356d1af411aac53> >   bstarray.h:712
namespace f4m_1409d8c00 {
struct Item16_FUN_1409d8c00 { void* a; void* b; };

bool BGSInventoryItem_IsEquipped(Item16_FUN_1409d8c00* item, void* arg);
int lambda_8a9b1853_op_call(void* context, Item16_FUN_1409d8c00* item);

struct Visitor_FUN_1409d8c00
{
    void* context;

    int operator()(Item16_FUN_1409d8c00* item)
    {
        if (BGSInventoryItem_IsEquipped(item, 0))
            return lambda_8a9b1853_op_call(context, item);
        return 1;
    }
};

struct ItemArray_FUN_1409d8c00
{
    Item16_FUN_1409d8c00* data;     // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0C;
    uint32_t size;                  // 0x10

    Item16_FUN_1409d8c00* begin() { return size == 0 ? 0 : data; }
    Item16_FUN_1409d8c00* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_9(Visitor_FUN_1409d8c00& visit);
};

int ItemArray_FUN_1409d8c00::BSTArray_ForEach_9(Visitor_FUN_1409d8c00& visit)
{
    Item16_FUN_1409d8c00* it = begin();
    Item16_FUN_1409d8c00* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d8c00

// @f4 0x1409d8c80
// BGSInventoryList::ForEach<<lambda_fdcdf72a6163c4eb4356d1af411aac53> >   bgsinventorylist.h:151
namespace f4m_1409d8c90 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_9(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_4(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_9(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8c90

// @f4 0x1409d8cd0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_fde4714dd9868beeeac228be915a043a> >   bstarray.h:712
namespace f4m_1409d8ce0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t lambda_fde4714d_op_call(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t BSTArray_ForEach_10(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = lambda_fde4714d_op_call(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1409d8ce0

// @f4 0x1409d8d40
// BGSInventoryList::ForEach<<lambda_fde4714dd9868beeeac228be915a043a> >   bgsinventorylist.h:151
namespace f4m_1409d8d50 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForRead();  // LockForRead
    void BSReadWriteLock_UnlockRead();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->BSReadWriteLock_UnlockRead();
        }
    }

    BSReadWriteLock* lock;
};

class LockedVisitor;

struct LockedContainer;

// Walks the guarded container with the visitor. The game keeps no unwind state across this call, so it is
// declared as not throwing.
void BSTArray_ForEach_10(LockedContainer* container, LockedVisitor& visitor) throw();

// src: reasoned name. An owner keeping a container at +0x58 behind a reader/writer lock at +0x78.
struct LockedContainerOwner {
    char unk00[0x58];
    char container[0x20];  // 58
    BSReadWriteLock lock;  // 78
};

// src: reasoned name (one instance of a locked-container visit template). Visits the container while holding the
// read lock.
void BGSInventoryList_ForEach_5(LockedContainerOwner* owner, LockedVisitor& visitor)
{
    BSAutoReadLock locker(&owner->lock);
    BSTArray_ForEach_10(reinterpret_cast<LockedContainer*>(owner->container), visitor);
}
}   // namespace f4m_1409d8d50

// @f4 0x1409d8d90
// BSTArray<TESForm *,BSTArrayHeapAllocator>::ForEach<PowerArmor::CheckOutfitKeywordFunctor>   bstarray.h:676
namespace f4m_1409d8da0 {
struct Keyword;

struct KeywordCollection
{
    virtual ~KeywordCollection();
    virtual bool HasKeyword(const Keyword* keyword, void* context);
};

struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t changeFlags;
    uint8_t formType;

    KeywordCollection* ArmorKeywords()
    {
        const size_t keywordsOffset = 0x210;
        return reinterpret_cast<KeywordCollection*>(reinterpret_cast<char*>(this) + keywordsOffset);
    }
};

struct FormArray
{
    Form** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    Form** Begin() const { return !size ? 0 : entries; }
    Form** End() const { return !size ? 0 : entries + size; }
};

enum VisitResult { Stop, Continue };

struct ArmorKeywordVisitor
{
    const Keyword* keyword;
    bool found;

    VisitResult Visit(Form* form)
    {
        if (form->formType == 0x1d && form->ArmorKeywords()->HasKeyword(keyword, 0))
            found = true;
        return found ? Stop : Continue;
    }
};

VisitResult BSTArray_ForEach_11(const FormArray* forms, ArmorKeywordVisitor& visitor)
{
    Form** current = forms->Begin();
    Form** end = forms->End();
    VisitResult result = Continue;
    for (; current != end; ++current)
    {
        result = visitor.Visit(*current);
        if (result != Continue)
            break;
    }
    return result;
}
}   // namespace f4m_1409d8da0

// @f4 0x1409d8e30
// ActorValue::ForEachActorValue<<lambda_2fc8e0afe104ef433ec6e091d5037af1> >   actorvalue.h:330
namespace f4m_1409d8f30 {
// ActorValue_ForEachActorValue: hands the actor values of one type to lambda_2fc8e0af_op_call with the visitor until it answers 0. For the
// condition type the list is ActorValue's condition values; otherwise every actor value form of that type (or of any
// type for 10), leaving out those with flag bit 1. Names after CommonLibF4 (ActorValueInfo.h, TESDataHandler.h,
// TESForms.h); the classes are private stand-ins (untouched ranges by offset), BSTArray from include/.

class Visitor;

class TESForm
{
};

class ActorValueInfo : public TESForm
{
public:
    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    uint8_t unknown000[0x16c];
    uint32_t flags;
    int32_t avType;
};

template <class T>
struct PointerArray
{
    bool empty() const { return base.size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(allocator.data); }
    T** end() { return empty() ? 0 : static_cast<T**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class ActorValue
{
public:
    uint8_t unknown000[0x438];
    PointerArray<ActorValueInfo> conditionActorValues;
};

const uint32_t kAVIF = 0x62;   // the actor value form type (CommonLibF4 TESForms.h)

class TESDataHandler
{
public:
    uint8_t unknown000[0x68];
    PointerArray<TESForm> formArrays[kAVIF + 1];
};

const int32_t kCondition = 5;   // AVType (CommonLibF4 ActorValueInfo.h)
const int32_t kAnyType = 10;

ActorValue* BSTSingletonImplicit_QInstance();          // ActorValue::GetSingleton (src: CommonLibF4 id 405390)
extern TESDataHandler* DAT_1458cf080;  // TESDataHandler::singleton (src: CommonLibF4 id 711558)
int lambda_2fc8e0af_op_call(Visitor* visitor, ActorValueInfo* info);

void ActorValue_ForEachActorValue(Visitor* visitor, int32_t type)
{
    if (type == kCondition)
    {
        for (ActorValueInfo* info : BSTSingletonImplicit_QInstance()->conditionActorValues)
        {
            if (info && !lambda_2fc8e0af_op_call(visitor, info))
                return;
        }
    }
    else
    {
        for (TESForm* form : DAT_1458cf080->formArrays[kAVIF])
        {
            ActorValueInfo* info = static_cast<ActorValueInfo*>(form);
            if (info && (type == kAnyType || info->avType == type) && !info->IsFlagSet(1))
            {
                if (!lambda_2fc8e0af_op_call(visitor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409d8f30

// @f4 0x1409d8f10
// ActorValue::ForEachActorValue<<lambda_a360cf6a089c6d190af3eedea3427eea> >   actorvalue.h:330
namespace f4m_1409d8e40 {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
    virtual void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    virtual void ModBaseActorValue(const ActorValueInfo& arInfo, float afDelta);
    virtual void RestoreActorValue(int aeModifier, const ActorValueInfo& arInfo, float afDelta);
};

class Actor
{
public:
    uint8_t uiFormHeader[0x58];
    ActorValueOwner kActorValueOwner;
};

// The saved value of every actor value, in actor value order.
struct SavedActorValues
{
    uint64_t uiHeader;
    float* pValues;
};

// Restores each actor value of an actor whose saved value is not positive.
struct RestoreSavedValueFunctor
{
    void operator()(const ActorValueInfo& arInfo) const
    {
        const float fSaved = rSaved.pValues[rIndex];
        if (!(fSaved > 0.0f))
            pActor->kActorValueOwner.RestoreActorValue(2, arInfo, fSaved - 1.0f);
        ++rIndex;
    }

    SavedActorValues& rSaved;
    uint32_t& rIndex;
    Actor* pActor;
};

// Calls the functor for each actor value form of the requested type.
struct ForEachFormOfTypeFunctor
{
    const int* pType;
    const RestoreSavedValueFunctor* pFunctor;
};

class TESDataHandler
{
public:
    void TESDataHandler_ForEachFormOfType_2(int aeFormType, const ForEachFormOfTypeFunctor& arFunctor);
};

extern TESDataHandler* DAT_1458cf080;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? static_cast<T*>(0) : static_cast<T*>(data) + size); }
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static void ActorValue_ForEachActorValue_2(const RestoreSavedValueFunctor& arFunctor, int aeType);

    ActorValueInfo* pNamedValues[0x87];
    BSTArray<ActorValueInfo*> kIndexedValues;
};

// Type 5 walks the indexed actor value list; any other type walks the actor value forms of that type.
void ActorValue::ActorValue_ForEachActorValue_2(const RestoreSavedValueFunctor& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        for (ActorValueInfo* pInfo : QInstance().kIndexedValues)
        {
            if (pInfo)
                arFunctor(*pInfo);
        }
    }
    else
    {
        ForEachFormOfTypeFunctor kVisitor = { &aeType, &arFunctor };
        DAT_1458cf080->TESDataHandler_ForEachFormOfType_2(0x62, kVisitor);
    }
}
}   // namespace f4m_1409d8e40

// @f4 0x1409d9000
// `anonymous namespace'::ForEachArmorAddonToBeReequipped<`anonymous namespace'::QueueAddonsFunctor>   powerarmor.cpp:2336
namespace f4m_1409d9010 {
uint64_t TESObjectREFR_HasContainer();
uint64_t BGSInventoryItem_GetScratchItem();
uint64_t TESContainer_ForEachContainerObject_2(uint64_t, uint64_t);
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t BSTArray_ForEach_12(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

void ForEachArmorAddonToBeReequipped_f(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState2 = arg2;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSReadWriteLock_LockForRead(value1 + 0x78);
        const uint64_t callResult2 = BSTArray_ForEach_12(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState2));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = BSReadWriteLock_UnlockRead(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = TESObjectREFR_HasContainer();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = BGSInventoryItem_GetScratchItem();
        localState1.value1 = callResult2;
        localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
        const uint64_t callResult3 = TESContainer_ForEachContainerObject_2(callResult1, reinterpret_cast<uintptr_t>(&localState1));
        return;
    }
    return;
}
}   // namespace f4m_1409d9010

// @f4 0x1409d9090
// `anonymous namespace'::ForEachArmorAddonToBeReequipped<`anonymous namespace'::SetAddonTextureDegradeFunctor>   powerarmor.cpp:2336
namespace f4m_1409d90a0 {
uint64_t TESObjectREFR_HasContainer();
uint64_t BGSInventoryItem_GetScratchItem();
uint64_t TESContainer_ForEachContainerObject_3(uint64_t, uint64_t);
uint64_t BSReadWriteLock_LockForRead(uint64_t);
uint64_t BSTArray_ForEach_13(uint64_t, uint64_t);
uint64_t BSReadWriteLock_UnlockRead(uint64_t);

void ForEachArmorAddonToBeReequipped_2(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0xf8);
    localState2 = arg2;
    if (!(value1 == 0)) {
        const uint64_t callResult1 = BSReadWriteLock_LockForRead(value1 + 0x78);
        const uint64_t callResult2 = BSTArray_ForEach_13(value1 + 0x58, reinterpret_cast<uintptr_t>(&localState2));
        if (!(value1 + 0x78 == 0)) {
            const uint64_t callResult3 = BSReadWriteLock_UnlockRead(value1 + 0x78);
            return;
        }
        return;
    }
    const uint64_t callResult1 = TESObjectREFR_HasContainer();
    if (!(callResult1 == 0)) {
        const uint64_t callResult2 = BGSInventoryItem_GetScratchItem();
        localState1.value1 = callResult2;
        localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
        const uint64_t callResult3 = TESContainer_ForEachContainerObject_3(callResult1, reinterpret_cast<uintptr_t>(&localState1));
        return;
    }
    return;
}
}   // namespace f4m_1409d90a0

// @f4 0x1409d9120
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_1574ab7ffc6a62619c496628e606c90a> >   bgsobjectinstanceextra.h:175
namespace f4m_1409d9130 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_1409d9130

// @f4 0x1409d9150
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_16dcd3313f3ac4855e74c8d5c7ccc6b5> >   bgsobjectinstanceextra.h:175
namespace f4m_1409d9160 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_2(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_1409d9160

// @f4 0x1409d9180
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_b13e0143e9b63f930d20df032f94bda3> >   bgsobjectinstanceextra.h:175
namespace f4m_1409d9190 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_3(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_3(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_3(object, &holderPtr);
}
}   // namespace f4m_1409d9190

// @f4 0x1409d91b0
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_ce0f86c7af4c298660dc1373472b6b35> >   bgsobjectinstanceextra.h:175
namespace f4m_1409d91c0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_4(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_4(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_4(object, &holderPtr);
}
}   // namespace f4m_1409d91c0

// @f4 0x1409d91e0
// NiNode::ForEachChild<<lambda_0c6a0be47b04cebf90df7aeae8dbbc8f> >   ninode.inl:64
namespace f4m_1409d91f0 {
// addr: 0x1409d91f0
// src: PC_PDB_2019 0x1409d91f0
// src: public symbol name NiNode::ForEachChild, PC_PDB_2019 0x1409d91f0

class BSFixedString_1409d91f0
{
public:
    const char* data;
};

class BSGeometry_1409d91f0;

enum ForEachResult_1409d91f0
{
    FER_STOP_1409d91f0 = 0,
    FER_CONTINUE_1409d91f0 = 1
};

// Extra data naming the mod a part of the model came from.
class ModPartExtraData_1409d91f0
{
public:
    void* __vftable;
    char m_pad[0x18];
    class NiAVObject_1409d91f0* pAttachedObject;    // +0x20
    unsigned int uiModID;                   // +0x28
    char m_pad2C;
    bool bHasAttachedObject;                // +0x2d
};

// Vtable up to the slot this function calls.
class NiAVObject_1409d91f0
{
public:
    virtual ~NiAVObject_1409d91f0();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual BSGeometry_1409d91f0* IsGeometry();
};

ModPartExtraData_1409d91f0* NiObjectNET_GetExtraData(const NiAVObject_1409d91f0* apObject, const BSFixedString_1409d91f0& arName);

class Mod_1409d91f0;
Mod_1409d91f0* BGSObjectInstanceExtra_GetModFromID(unsigned int auiModID);

class ObjectArray_1409d91f0;
unsigned int AddUnique_f(ObjectArray_1409d91f0& arArray, NiAVObject_1409d91f0* const& arItem);

template <class T>
class NiPointer_1409d91f0
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray_1409d91f0
{
public:
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

extern BSFixedString_1409d91f0 BSConnectPoint_ChildOrigin_TagS;

// Collects every geometry child, and its attached object, that came from the captured mod.
struct CollectModGeometryFunctor_1409d91f0
{
    Mod_1409d91f0* const& rpMod;
    ObjectArray_1409d91f0& rObjects;

    ForEachResult_1409d91f0 operator()(NiAVObject_1409d91f0* apChild) const
    {
        NiAVObject_1409d91f0* pObject = apChild;
        if (apChild->IsGeometry())
        {
            const ModPartExtraData_1409d91f0* pExtra = NiObjectNET_GetExtraData(apChild, BSConnectPoint_ChildOrigin_TagS);
            if (pExtra && pExtra->uiModID && BGSObjectInstanceExtra_GetModFromID(pExtra->uiModID) == rpMod)
            {
                AddUnique_f(rObjects, pObject);
                if (pExtra->bHasAttachedObject)
                {
                    pObject = pExtra->pAttachedObject;
                    if (pObject)
                    {
                        AddUnique_f(rObjects, pObject);
                    }
                }
            }
        }
        return FER_CONTINUE_1409d91f0;
    }
};

class NiNode_1409d91f0 : public NiAVObject_1409d91f0
{
public:
    ForEachResult_1409d91f0 NiNode_ForEachChild_2(const CollectModGeometryFunctor_1409d91f0& aFunctor) const;

    char m_pad[0x120 - 0x08];
    NiTObjectArray_1409d91f0<NiPointer_1409d91f0<NiAVObject_1409d91f0> > m_kChildren;  // +0x120
};

ForEachResult_1409d91f0 NiNode_1409d91f0::NiNode_ForEachChild_2(const CollectModGeometryFunctor_1409d91f0& aFunctor) const
{
    ForEachResult_1409d91f0 eResult = FER_CONTINUE_1409d91f0;
    for (unsigned int i = 0; eResult == FER_CONTINUE_1409d91f0 && i < m_kChildren.GetSize(); ++i)
    {
        NiPointer_1409d91f0<NiAVObject_1409d91f0> spChild = m_kChildren.GetAt(i);
        if (spChild)
            eResult = aFunctor(spChild);
    }
    return eResult;
}
}   // namespace f4m_1409d91f0

// @f4 0x1409d92b0
// NiNode::ForEachChild<<lambda_e35733d49f77f38f5ed0597dcb83298c> >   ninode.inl:64
namespace f4m_1409d92c0 {
class BSGeometry;
class NiExtraData;

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// Vtable of NiObject/NiAVObject up to the slots this function calls; the other slots are not named here.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual BSGeometry* IsGeometry();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void SetAppCulled(bool abCulled);
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class NiAVObject : public NiObjectNET
{
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
};

template <class T>
class NiTObjectArray
{
public:
    void* __vftable;
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int i) const { return m_pBase[i]; }
};

class TESForm
{
public:
    void* __vftable;
    char m_pad08[0x14 - 0x08];
    unsigned int formID;  // +0x14
};

// Extra data that tags a geometry with the form it belongs to.
class FormIDExtraData
{
public:
    char m_pad[0x28];
    unsigned int formID;  // +0x28
};

extern BSFixedString BSConnectPoint_ChildOrigin_TagS;  // extra data name

class NiNode : public NiAVObject
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachChild(const T& aFunctor) const;

    char m_pad[0x120 - 0x08];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;  // +0x120
};

// src: PC_PDB_2019 0x1409d92c0
template <class T>
BSContainer::ForEachResult NiNode::ForEachChild(const T& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    for (unsigned int i = 0; eResult == BSContainer::FER_CONTINUE && i < m_kChildren.GetSize(); ++i)
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
        {
            eResult = aFunctor(pChild);
        }
    }
    return eResult;
    return BSContainer::FER_CONTINUE;
}

// The lambda: culls every geometry child whose extra data names the captured form.
struct CullFormGeometryFunctor
{
    TESForm* const& pForm;

    BSContainer::ForEachResult operator()(NiAVObject* pChild) const
    {
        if (pChild->IsGeometry())
        {
            const FormIDExtraData* pExtra = (const FormIDExtraData*)pChild->GetExtraData(BSConnectPoint_ChildOrigin_TagS);
            if (pExtra && pExtra->formID == pForm->formID)
            {
                pChild->SetAppCulled(true);
            }
        }
        return BSContainer::FER_CONTINUE;
    }
};

template BSContainer::ForEachResult NiNode::ForEachChild<CullFormGeometryFunctor>(const CullFormGeometryFunctor&) const;
}   // namespace f4m_1409d92c0

// @f4 0x1409d9350
// TESContainer::ForEachContainerObject<<lambda_126c710e02340d8a1951d1fc0ba13b75> >   tescontainer.h:183
namespace f4m_1409d9530 {
struct Form;

struct InventoryEntry
{
    uint32_t quantity;
    Form* form;
};

struct InventoryStack
{
    const void* methods;
    uint32_t references;
    InventoryStack* next;
    void* extraData;
    uint32_t quantity;

    uint32_t& Quantity()
    {
        return quantity;
    }
};

struct EntrySelection
{
    Form* form;
    InventoryStack* stack;

    void Set(Form* selectedForm, uint32_t quantity)
    {
        form = selectedForm;
        if (stack)
            stack->Quantity() = quantity < 1 ? 1 : quantity;
    }
};

struct VisitContext;

enum VisitStatus
{
    Stop,
    Continue
};

VisitStatus lambda_053df561_op_call(VisitContext*, EntrySelection*);

struct EntryVisitor
{
    EntrySelection* selection;
    VisitContext* context;

    static VisitStatus Visit(const InventoryEntry* entry, EntryVisitor* visitor)
    {
        VisitStatus status = Continue;
        if (entry)
        {
            visitor->selection->Set(entry->form, entry->quantity);
            status = lambda_053df561_op_call(visitor->context, visitor->selection);
        }
        return status;
    }
};

struct InventoryEntries
{
    void* allocator;
    InventoryEntry** entries;
    uint32_t count;
};

VisitStatus TESContainer_ForEachContainerObject_4(InventoryEntries* inventory, EntryVisitor* visitor)
{
    VisitStatus status = Continue;
    for (uint32_t index = 0; index < inventory->count; ++index)
    {
        status = EntryVisitor::Visit(inventory->entries[index], visitor);
        if (status != Continue)
            index = inventory->count;
    }
    return status;
}
}   // namespace f4m_1409d9530

// @f4 0x1409d93e0
// TESContainer::ForEachContainerObject<<lambda_329ee52b442c1c53a5f5ef8234d93bf8> >   tescontainer.h:183
namespace f4m_1409d9400 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TBO_InstanceData;
class BGSKeyword;
class ExtraDataList;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer {
public:
    void* pFiles;  // meaning unknown
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};

class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESRaceForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESBipedModelForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
};

class BGSEquipType : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESDescription : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    class ArmorAddon;
    class InstanceData {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
    };

    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* pTemplate;
};

namespace {
struct SetAddonTextureDegradeFunctor;
}

BGSKeyword* PowerArmor_GetArmorKeyword();  // PowerArmor::GetFrameKeyword
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SetAddonTextureDegradeFunctor>
void BSTArray_ForEach_4(BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* apArray, const SetAddonTextureDegradeFunctor& arFunctor);

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        // Flag 0x10 of usFlags; its meaning is unknown.
        bool IsFlag10Set() const { return (usFlags & 0x10) != 0; }

        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const Stack* pStack = spStackData.pPtr; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack.pPtr)
            result = arFunc(*pStack);
        return result;
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class ContainerObject {
public:
    uint32_t uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
    template<class F> BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);
};

// Visitor and capture names below are guesses from their use.
struct StackTextureDegradeVisitor {
    TESObjectARMO*& rArmor;
    const SetAddonTextureDegradeFunctor& rFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.IsFlag10Set()) {
            if (!(arStack.usFlags & 7))
                return BSContainer::kContinue;
            if (rArmor->HasKeyword(PowerArmor_GetArmorKeyword(), 0))
                return BSContainer::kContinue;
        }
        BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* pAddons = &rArmor->ModelArray;
        if (pAddons)
            BSTArray_ForEach_4(pAddons, rFunctor);
        return BSContainer::kContinue;
    }
};

struct ItemTextureDegradeVisitor {
    const SetAddonTextureDegradeFunctor& rFunctor;
};

struct ContainerTextureDegradeVisitor {
    BGSInventoryItem& item;
    ItemTextureDegradeVisitor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* apEntry) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (apEntry) {
            uint32_t uiCount = apEntry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = apEntry->pObject;
            if (current.spStackData.pPtr)
                current.spStackData.pPtr->uiCount = uiCount < 1 ? 1 : uiCount;
            TESBoundObject* pObject = item.pObject;
            if (pObject && pObject->cFormType == 0x1d) {
                TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pObject);
                StackTextureDegradeVisitor kVisitor = { pArmor, functor.rFunctor };
                result = item.ForEachStack(kVisitor);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x1409d9400
// src: reasoned capture names for the current armor-addon visitor
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerTextureDegradeVisitor>(const ContainerTextureDegradeVisitor& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        result = arFunc(pContainerObjectsA[i]);
        if (result != kContinue)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_1409d9400

// @f4 0x1409d9510
// TESContainer::ForEachContainerObject<<lambda_35866f85ef43ff42c78627d4f2c9cad3> >   tescontainer.h:183
namespace f4m_1409d9890 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class TBO_InstanceData;
class BGSKeyword;
class ExtraDataList;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileContainer {
public:
    void* pFiles;  // meaning unknown
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESObject : public TESForm {
};

class TESBoundObject : public TESObject {
public:
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
};

class TESFullName : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESRaceForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class TESEnchantableForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESBipedModelForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    uint64_t uiUnknown38;  // meaning unknown
    uint64_t uiUnknown40;  // meaning unknown
    uint64_t uiUnknown48;  // meaning unknown
    uint64_t uiUnknown50;  // meaning unknown
    uint64_t uiUnknown58;  // meaning unknown
    uint64_t uiUnknown60;  // meaning unknown
    uint64_t uiUnknown68;  // meaning unknown
    uint64_t uiUnknown70;  // meaning unknown
    uint64_t uiUnknown78;  // meaning unknown
    uint64_t uiUnknown80;  // meaning unknown
    uint64_t uiUnknown88;  // meaning unknown
    uint64_t uiUnknown90;  // meaning unknown
    uint64_t uiUnknown98;  // meaning unknown
    uint64_t uiUnknownA0;  // meaning unknown
    uint64_t uiUnknownA8;  // meaning unknown
    uint64_t uiUnknownB0;  // meaning unknown
    uint64_t uiUnknownB8;  // meaning unknown
    uint64_t uiUnknownC0;  // meaning unknown
    uint64_t uiUnknownC8;  // meaning unknown
    uint64_t uiUnknownD0;  // meaning unknown
    uint64_t uiUnknownD8;  // meaning unknown
    uint64_t uiUnknownE0;  // meaning unknown
    uint64_t uiUnknownE8;  // meaning unknown
    uint64_t uiUnknownF0;  // meaning unknown
    uint64_t uiUnknownF8;  // meaning unknown
    uint64_t uiUnknown100;  // meaning unknown
};

class BGSEquipType : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSBlockBashData : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class TESDescription : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class BGSInstanceNamingRulesForm : public BaseFormComponent {
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const = 0;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;

    BGSKeyword** pKeywordsA;
    uint32_t uiNumKeywords;
};

class TESObjectARMO : public TESBoundObject, public TESFullName, public TESRaceForm, public TESEnchantableForm,
                      public BGSDestructibleObjectForm, public BGSPickupPutdownSounds, public TESBipedModelForm,
                      public BGSEquipType, public BGSBipedObjectForm, public BGSBlockBashData, public BGSKeywordForm,
                      public TESDescription, public BGSInstanceNamingRulesForm {
public:
    class ArmorAddon;
    class InstanceData {
    public:
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
    };

    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* pTemplate;
};

namespace {
struct QueueAddonsFunctor;
}

BGSKeyword* PowerArmor_GetArmorKeyword();  // PowerArmor::GetFrameKeyword
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::QueueAddonsFunctor>
void BSTArray_ForEach(BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* apArray, const QueueAddonsFunctor& arFunctor);

class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class BGSInventoryItem {
public:
    class Stack : public BSIntrusiveRefCounted {
    public:
        virtual ~Stack();

        // Flag 0x10 of usFlags; its meaning is unknown.
        bool IsFlag10Set() const { return (usFlags & 0x10) != 0; }

        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    template <class F>
    BSContainer::ForEachResult ForEachStack(const F& arFunc) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (const Stack* pStack = spStackData.pPtr; result == BSContainer::kContinue && pStack; pStack = pStack->spNextStack.pPtr)
            result = arFunc(*pStack);
        return result;
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

class ContainerObject {
public:
    uint32_t uiCount;
    TESBoundObject* pObject;
};

class TESContainer : public BaseFormComponent {
public:
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visitor and capture names below are guesses from their use.
struct StackAddonVisitor {
    TESObjectARMO*& rArmor;
    const QueueAddonsFunctor& rFunctor;

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (!arStack.IsFlag10Set()) {
            if (!(arStack.usFlags & 7))
                return BSContainer::kContinue;
            if (rArmor->HasKeyword(PowerArmor_GetArmorKeyword(), 0))
                return BSContainer::kContinue;
        }
        BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>* pAddons = &rArmor->ModelArray;
        if (pAddons)
            BSTArray_ForEach(pAddons, rFunctor);
        return BSContainer::kContinue;
    }
};

struct ItemAddonVisitor {
    const QueueAddonsFunctor& rFunctor;
};

struct ContainerItemVisitor {
    BGSInventoryItem& item;
    ItemAddonVisitor& functor;

    BSContainer::ForEachResult operator()(const ContainerObject* apEntry) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (apEntry) {
            uint32_t uiCount = apEntry->uiCount;
            BGSInventoryItem& current = item;
            current.pObject = apEntry->pObject;
            if (current.spStackData.pPtr)
                current.spStackData.pPtr->uiCount = uiCount < 1 ? 1 : uiCount;
            TESBoundObject* pObject = item.pObject;
            if (pObject && pObject->cFormType == 0x1d) {
                TESObjectARMO* pArmor = static_cast<TESObjectARMO*>(pObject);
                StackAddonVisitor kVisitor = { pArmor, functor.rFunctor };
                result = item.ForEachStack(kVisitor);
            }
        }
        return result;
    }
};

// src: reasoned; TESContainer walk that queues the armor addons of every armor (form type 0x1d) item
BSContainer::ForEachResult TESContainer_ForEachContainerObject_2(TESContainer& arContainer, const ContainerItemVisitor& arFunc)
{
    using namespace BSContainer;
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < arContainer.uiNumContainerObjects; ++i) {
        result = arFunc(arContainer.pContainerObjectsA[i]);
        if (result != kContinue)
            i = arContainer.uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_1409d9890

// @f4 0x1409d9640
// TESContainer::ForEachContainerObject<<lambda_4115239cb0da0968171072338a81dffd> >   tescontainer.h:183
namespace f4m_1409d9360 {
struct Form
{
    uint8_t pad00[0x1a];
    uint8_t type;
    uint8_t pad1b[5];
};

struct ItemStack
{
    uint8_t pad00[0x20];
    uint32_t count;
};

// src: PDB 1.10.155
struct InventoryItem
{
    Form* object;
    ItemStack* stack;
};

struct InventoryItemEntry
{
    int32_t index;
    uint8_t pad04[4];
    Form* item;
};

struct InventoryItemList
{
    uint8_t pad00[8];
    InventoryItemEntry** entries;
    int32_t count;
    uint8_t pad14[4];
};

struct InventoryState
{
    InventoryItem* ritem;
    void** output;
};

extern "C" InventoryItem* BSTArray_Add_4(void* array, const InventoryItem* item);

// src: PDB 1.10.155
uint32_t TESContainer_ForEachContainerObject_5(InventoryItemList* list, InventoryState* state)
{
    uint32_t index = 0;
    uint32_t next = 1;
    if (static_cast<uint32_t>(list->count) > index)
    {
        next = index + 1;
        do
        {
            InventoryItemEntry* entry = list->entries[index];
            if (entry != nullptr)
            {
                int32_t itemIndex = entry->index;
                InventoryItem* ritem = state->ritem;
                ritem->object = entry->item;
                ItemStack* stack = ritem->stack;
                if (stack != nullptr)
                {
                    if (static_cast<uint32_t>(itemIndex) < next)
                        itemIndex = static_cast<int32_t>(next);
                    stack->count = static_cast<uint32_t>(itemIndex);
                }
                if (state->ritem->object->type == 0x1d)
                    BSTArray_Add_4(*state->output, state->ritem);
            }
            ++index;
        } while (index < static_cast<uint32_t>(list->count));
        return next;
    }
    return 1;
}
}   // namespace f4m_1409d9360

// @f4 0x1409d96e0
// TESContainer::ForEachContainerObject<<lambda_4ddb51757e6f22918fa54d8bc90c8c03> >   tescontainer.h:183
namespace f4m_1409d9650 {
struct VisitTarget
{
    uint8_t unk00[0x20];
    uint32_t count;
};

struct VisitEntry
{
    uint32_t count;
    void* node;
};

struct VisitCursor
{
    void* node;
    VisitTarget* target;

    void Set(void* newNode, uint32_t newCount)
    {
        node = newNode;
        if (target)
            target->count = newCount < 1 ? 1 : newCount;
    }
};

struct NodeVisitor;
int lambda_fde4714d_op_call(NodeVisitor* visitor, VisitCursor* cursor);

struct VisitClosure
{
    VisitCursor* cursor;
    NodeVisitor* visitor;

    int operator()(VisitEntry* entry) const
    {
        int result = 1;
        if (entry)
        {
            cursor->Set(entry->node, entry->count);
            result = lambda_fde4714d_op_call(visitor, cursor);
        }
        return result;
    }
};

struct VisitEntryList
{
    void* unk00;
    VisitEntry** entries;
    uint32_t size;

    int TESContainer_ForEachContainerObject_6(VisitClosure& closure);
};

// Points the cursor at each entry's node in turn and runs the visitor on it until the visitor stops.
int VisitEntryList::TESContainer_ForEachContainerObject_6(VisitClosure& closure)
{
    int result = 1;
    for (uint32_t i = 0; i < size; ++i)
    {
        result = closure(entries[i]);
        if (result != 1)
            i = size;
    }
    return result;
}
}   // namespace f4m_1409d9650

// @f4 0x1409d9770
// TESContainer::ForEachContainerObject<<lambda_50683bdc7245fe8f4d6d78d7880810ce> >   tescontainer.h:183
namespace f4m_1409d96e0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_0d312ab5_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_0d312ab5_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_7(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d96e0

// @f4 0x1409d9800
// TESContainer::ForEachContainerObject<<lambda_79eb443c31c37feb6824bf992050d44d> >   tescontainer.h:183
namespace f4m_1409d9770 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_f59a42b8_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_f59a42b8_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_8(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d9770

// @f4 0x1409d9890
// TESContainer::ForEachContainerObject<<lambda_999589915ba8db7a762a447ada56f336> >   tescontainer.h:183
namespace f4m_1409d9800 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_037cda40_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_037cda40_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d9800

// @f4 0x1409d9920
// TESContainer::ForEachContainerObject<<lambda_bbf2af62908943f1d12c601ac459bdcf> >   tescontainer.h:183
namespace f4m_1409d95c0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_6471e187_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_6471e187_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_9(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d95c0

// @f4 0x1409d99b0
// TESContainer::ForEachContainerObject<<lambda_c3f739a547425ec10693978b8282ce76> >   tescontainer.h:183
namespace f4m_1409d99c0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t lambda_9b45627d_op_call(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = lambda_9b45627d_op_call(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t TESContainer_ForEachContainerObject_10(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1409d99c0

// @f4 0x1409d9a40
// TESContainer::ForEachContainerObject<<lambda_c8ab5a5653ae13debfb0d2dd3c7163a6> >   tescontainer.h:183
namespace f4m_1409d9a50 {
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;};
class TESBoundObject:public TESForm {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* get()const{return pPtr;}T* operator->()const{return pPtr;}};
class ExtraDataList;
class BGSInventoryItem {
public:class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 bool HasFlagBit(unsigned int bit)const {return ((usFlags>>bit)&1)!=0;}
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Descriptive names for the source lambda and its reference captures.
struct FindFlaggedArmorStack {
 BGSInventoryItem*& foundItem;BGSInventoryItem::Stack*& foundStack;
 BSContainer::ForEachResult operator()(BGSInventoryItem& item)const {
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x1d) {
   BGSInventoryItem*& itemOutput=foundItem;
   BGSInventoryItem::Stack*& stackOutput=foundStack;
   BGSInventoryItem::Stack* current=item.spStackData.get();
   do {
    if(!current)break;
    if(current->HasFlagBit(5)) {itemOutput=&item;stackOutput=current;}
    current=current->spNextStack.get();
   }while(itemOutput==0);
  }
  return BSContainer::kContinue;
 }
};
struct ContainerArmorStackVisitor {
 BGSInventoryItem& item;FindFlaggedArmorStack& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x1409d9a50
// src: reasoned names for the armor stack visitor and its captures
template<>BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerArmorStackVisitor>(const ContainerArmorStackVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_1409d9a50

// @f4 0x1409d9e00
// TESObjectREFR::ForEachEquippedItem<<lambda_24d552ec28b89d37f140c5c7dce6084c> >   tesobjectrefr.h:1068
namespace f4m_1409d9e10 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409d9e10 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock1409d9e10* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock1409d9e10* lock) throw();

struct ReadLockGuard1409d9e10 {
    EntryLock1409d9e10* lock;
    ReadLockGuard1409d9e10(EntryLock1409d9e10* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1409d9e10()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409d9e10 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409d9e10 {
    uint8_t unk00[0x58];
    Entry1409d9e10* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409d9e10 lock;

    inline Entry1409d9e10* Begin() { return !count ? 0 : entries; }
    inline Entry1409d9e10* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409d9e10 {
    uint8_t unk00[0xf8];
    EntryList1409d9e10* list;
};

struct EntryVisitor1409d9e10;

bool BGSInventoryItem_IsEquipped(Entry1409d9e10* entry, void* filter) throw();
uint32_t lambda_24d552ec_op_call(EntryVisitor1409d9e10* visitor, Entry1409d9e10* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409d9e10(EntryOwner1409d9e10* owner, EntryVisitor1409d9e10* visitor)
{
    EntryList1409d9e10* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409d9e10 guard(&list->lock);
    struct { Entry1409d9e10* p; } it;
    it.p = list->Begin();
    Entry1409d9e10* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_24d552ec_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409d9e10

// @f4 0x1409d9eb0
// TESObjectREFR::ForEachEquippedItem<<lambda_8a9b185313098e3d93c3ebf43e880ed5> >   tesobjectrefr.h:1068
namespace f4m_1409d9ec0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409d9ec0 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock1409d9ec0* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock1409d9ec0* lock) throw();

struct ReadLockGuard1409d9ec0 {
    EntryLock1409d9ec0* lock;
    ReadLockGuard1409d9ec0(EntryLock1409d9ec0* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1409d9ec0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409d9ec0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409d9ec0 {
    uint8_t unk00[0x58];
    Entry1409d9ec0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409d9ec0 lock;

    inline Entry1409d9ec0* Begin() { return !count ? 0 : entries; }
    inline Entry1409d9ec0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409d9ec0 {
    uint8_t unk00[0xf8];
    EntryList1409d9ec0* list;
};

struct EntryVisitor1409d9ec0;

bool BGSInventoryItem_IsEquipped(Entry1409d9ec0* entry, void* filter) throw();
uint32_t lambda_8a9b1853_op_call(EntryVisitor1409d9ec0* visitor, Entry1409d9ec0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409d9ec0(EntryOwner1409d9ec0* owner, EntryVisitor1409d9ec0* visitor)
{
    EntryList1409d9ec0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409d9ec0 guard(&list->lock);
    struct { Entry1409d9ec0* p; } it;
    it.p = list->Begin();
    Entry1409d9ec0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_8a9b1853_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409d9ec0

// @f4 0x1409d9f60
// TESObjectREFR::ForEachEquippedItem<<lambda_e1854635be5744bf6b16bf55cd4f0800> >   tesobjectrefr.h:1068
namespace f4m_1409d9f70 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409d9f70 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock1409d9f70* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock1409d9f70* lock) throw();

struct ReadLockGuard1409d9f70 {
    EntryLock1409d9f70* lock;
    ReadLockGuard1409d9f70(EntryLock1409d9f70* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1409d9f70()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409d9f70 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409d9f70 {
    uint8_t unk00[0x58];
    Entry1409d9f70* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409d9f70 lock;

    inline Entry1409d9f70* Begin() { return !count ? 0 : entries; }
    inline Entry1409d9f70* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409d9f70 {
    uint8_t unk00[0xf8];
    EntryList1409d9f70* list;
};

struct EntryVisitor1409d9f70;

bool BGSInventoryItem_IsEquipped(Entry1409d9f70* entry, void* filter) throw();
uint32_t lambda_e1854635_op_call(EntryVisitor1409d9f70* visitor, Entry1409d9f70* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409d9f70(EntryOwner1409d9f70* owner, EntryVisitor1409d9f70* visitor)
{
    EntryList1409d9f70* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409d9f70 guard(&list->lock);
    struct { Entry1409d9f70* p; } it;
    it.p = list->Begin();
    Entry1409d9f70* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (lambda_e1854635_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409d9f70

// @f4 0x1409da010
// TESObjectREFR::ForEachEquippedItem<`anonymous namespace'::FindPowerArmorUnwearablesConditionFunctor>   tesobjectrefr.h:1058
namespace f4m_1409da020 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock1409da020 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock1409da020* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock1409da020* lock) throw();

struct ReadLockGuard1409da020 {
    EntryLock1409da020* lock;
    ReadLockGuard1409da020(EntryLock1409da020* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard1409da020()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry1409da020 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList1409da020 {
    uint8_t unk00[0x58];
    Entry1409da020* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock1409da020 lock;

    inline Entry1409da020* Begin() { return !count ? 0 : entries; }
    inline Entry1409da020* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner1409da020 {
    uint8_t unk00[0xf8];
    EntryList1409da020* list;
};

struct EntryVisitor1409da020;

bool BGSInventoryItem_IsEquipped(Entry1409da020* entry, void* filter) throw();
uint32_t FindPowerArmorUnwearablesConditionFunctor_op_call(EntryVisitor1409da020* visitor, Entry1409da020* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_1409da020(EntryOwner1409da020* owner, EntryVisitor1409da020* visitor)
{
    EntryList1409da020* list = owner->list;
    if (!list)
        return;
    ReadLockGuard1409da020 guard(&list->lock);
    struct { Entry1409da020* p; } it;
    it.p = list->Begin();
    Entry1409da020* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (FindPowerArmorUnwearablesConditionFunctor_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_1409da020

// @f4 0x1409da0c0
// TESDataHandler::ForEachFormOfType<<lambda_0676c622f58f1ca55dadecf387547c7f> >   tesdatahandler.h:413
namespace f4m_1409da0d0 {
// addr: 0x1409da0d0
// src: public symbol PC_PDB_2019 0x1409da0d0
// TESDataHandler::ForEachFormOfType with a lambda taking TESForm*

enum ForEachResult_1409da0d0
{
    kStop = 0,
    kContinue = 1
};

template <class T>
struct Array_1409da0d0
{
    T* pData;            // 0x00
    uint32_t uiCapacity; // 0x08
    uint32_t uiPad;      // 0x0c
    uint32_t uiSize;     // 0x10

    bool empty() const { return uiSize == 0; }
    struct Iterator_1409da0d0
    {
        T* pCur;

        Iterator_1409da0d0(T* apCur) : pCur(apCur) {}
        T& operator*() const { return *pCur; }
        Iterator_1409da0d0& operator++() { ++pCur; return *this; }
        bool operator!=(const Iterator_1409da0d0& arOther) const { return pCur != arOther.pCur; }
    };

    Iterator_1409da0d0 begin() { return Iterator_1409da0d0(empty() ? 0 : pData); }
    Iterator_1409da0d0 end() { return Iterator_1409da0d0(empty() ? 0 : pData + uiSize); }
};

struct TESForm_1409da0d0;

struct Pair_1409da0d0
{
    TESForm_1409da0d0* pKey; // 0x00
    void* pValue;            // 0x08
};

struct TESForm_1409da0d0
{
    char pad00[0x10];
    uint32_t uiFlags;  // 0x10
    uint32_t uiFormID; // 0x14
    char pad18[2];
    uint8_t ucFormType; // 0x1a
    char pad1b[0x35];
    Array_1409da0d0<Pair_1409da0d0>* pList; // 0x50
    char pad58[8];
    TESForm_1409da0d0* pLinked; // 0x60

    bool IsDeleted() const { return (uiFlags >> 5) & 1; }
};

struct Lambda_1409da0d0
{
    TESForm_1409da0d0* pKeyword;
    TESForm_1409da0d0** ppOut;

    ForEachResult_1409da0d0 operator()(TESForm_1409da0d0* apForm) const
    {
        TESForm_1409da0d0* pForm = apForm;
        if (pForm->ucFormType == 0x8f && !pForm->IsDeleted())
        {
            Array_1409da0d0<Pair_1409da0d0>* pList = pForm->pList;
            if (pList)
            {
                Array_1409da0d0<Pair_1409da0d0>::Iterator_1409da0d0 kIter = pList->begin();
                if (kIter != pList->end())
                {
                    TESForm_1409da0d0* pKey = (*kIter).pKey;
                    if (pKey && pKey->uiFormID == pKeyword->uiFormID)
                    {
                        TESForm_1409da0d0* pLinked = pForm->pLinked;
                        if (pLinked && pLinked->ucFormType == 0x90)
                            *ppOut = pLinked;
                    }
                }
            }
        }
        return static_cast<ForEachResult_1409da0d0>(*ppOut == 0);
    }
};

class TESDataHandler_1409da0d0
{
public:
    char pad00[0x68];
    Array_1409da0d0<TESForm_1409da0d0*> kFormArrays[1];

    void TESDataHandler_ForEachFormOfType(int aeType, Lambda_1409da0d0& arFunc);
};

void TESDataHandler_1409da0d0::TESDataHandler_ForEachFormOfType(int aeType, Lambda_1409da0d0& arFunc)
{
    for (TESForm_1409da0d0* pForm : kFormArrays[aeType])
    {
        ForEachResult_1409da0d0 eResult = kContinue;
        if (pForm)
            eResult = arFunc(pForm);
        if (eResult == kStop)
            break;
    }
}
}   // namespace f4m_1409da0d0

// @f4 0x1409da1a0
// TESDataHandler::ForEachFormOfType<<lambda_14c69e2086f2e6cf490d18a93d31e9a0> >   tesdatahandler.h:413
namespace f4m_1409da1b0 {
struct ListItem;

struct ListItemVisitor {
    int lambda_14c69e20_op_call(ListItem* item);
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {};

struct ItemLists {
    void TESDataHandler_ForEachFormOfType_3(int list, ListItemVisitor* visitor);

    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    ItemArray lists[1];
};

// Visits every non-null item of one list until the visitor returns 0.
void ItemLists::TESDataHandler_ForEachFormOfType_3(int list, ListItemVisitor* visitor)
{
    ItemArray& a = lists[list];
    ListItem** it = 0;
    if (a.size) {
        it = (ListItem**)a.data;
    }
    ListItem** end = 0;
    if (a.size) {
        end = (ListItem**)a.data + a.size;
    }
    for (; it != end; ++it) {
        if (*it && !visitor->lambda_14c69e20_op_call(*it)) {
            break;
        }
    }
}
}   // namespace f4m_1409da1b0

// @f4 0x1409da210
// TESDataHandler::ForEachFormOfType<<lambda_2bab55caa95e0141d1cf3a3e6b412da1> >   tesdatahandler.h:413
namespace f4m_1409da220 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_5211d430_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_4(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_5211d430_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1409da220

// @f4 0x1409da280
// TESDataHandler::ForEachFormOfType<<lambda_5211d43015a6aeaf6b12b8eacc684276> >   tesdatahandler.h:413
namespace f4m_1409da290 {
struct Item_1409da290;
int lambda_2bab55ca_op_call(void* visitor, Item_1409da290* item);

struct ItemList_1409da290
{
    Item_1409da290** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Item_1409da290** begin() { return size == 0 ? 0 : data; }
    Item_1409da290** end() { return size == 0 ? 0 : data + size; }
};

struct Owner_1409da290
{
    char pad000[0x68];
    ItemList_1409da290 lists[1];    // 0x68, stride 0x18
};

void TESDataHandler_ForEachFormOfType_5(Owner_1409da290* owner, int listIndex, void* visitor)
{
    ItemList_1409da290& list = owner->lists[listIndex];
    Item_1409da290** it = list.begin();
    Item_1409da290** last = list.end();
    for (; it != last; ++it)
    {
        if (*it && !lambda_2bab55ca_op_call(visitor, *it))
            break;
    }
}
}   // namespace f4m_1409da290

// @f4 0x1409da2f0
// TESDataHandler::ForEachFormOfType<<lambda_6ab38106eafb4672cc0401204f870928> >   tesdatahandler.h:413
namespace f4m_1409da300 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int lambda_2fc8e0af_op_call(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void TESDataHandler_ForEachFormOfType_6(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (lambda_2fc8e0af_op_call(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_1409da300

// @f4 0x1409da380
// TESDataHandler::ForEachFormOfType<<lambda_8d7b9fb9dbe05fc09001fe60411c5d46> >   tesdatahandler.h:413
namespace f4m_1409da510 {
struct Element_1409da510 {
    char pad000[0x16c];
    uint32_t flags; 
    uint32_t kind; 
};

struct Embedded_1409da510 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(int amount, Element_1409da510* element, float value);
};

struct Target_1409da510 {
    char pad000[0x58];
    Embedded_1409da510 sub58; 
};

struct Holder_1409da510 {
    uint64_t unk00; 
    float* values; 
};

struct Source_1409da510 {
    Holder_1409da510* holder; 
    uint32_t* index; 
    Target_1409da510* target; 
};

struct Criteria_1409da510 {
    uint32_t code; 
};

struct Context_1409da510 {
    Criteria_1409da510* criteria; 
    Source_1409da510* source; 
};

struct Entry_1409da510 {
    Element_1409da510** data;
    uint64_t unk08;
    uint32_t size;
    uint32_t unk14;
    Element_1409da510** begin() const { return !size ? 0 : data; }
    Element_1409da510** end() const { return !size ? 0 : data + size; }
};

struct Collection_1409da510 {
    char pad000[0x68];
    Entry_1409da510 entries[1]; 
};

// src: PC_PDB_2019 0x1409da510
void TESDataHandler_ForEachFormOfType_2(Collection_1409da510* collection, int index, Context_1409da510* context)
{
    const Entry_1409da510& rArray = collection->entries[index];
    Element_1409da510** begin = rArray.begin();
    Element_1409da510** end = rArray.end();


    for (Element_1409da510** current = begin; current != end; ++current) {
        Element_1409da510* element = *current;
        if (element == 0)
            continue;

        uint32_t code = context->criteria->code;
        if (code != 10 && element->kind != code)
            continue;
        if ((bool)((element->flags >> 1) & 1))
            continue;

        Source_1409da510* source = context->source;
        uint32_t position = *source->index;
        float value = source->holder->values[position];
        if (!(value > 0.0f))
            source->target->sub58.unk30(2, element, value - 1.0f);
        ++*source->index;
    }
}
}   // namespace f4m_1409da510

// @f4 0x1409da470
// TESDataHandler::ForEachFormOfType<<lambda_9b9aee67d2484279ab02a0f5cf121028> >   tesdatahandler.h:413
namespace f4m_1409da390 {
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
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (TESForm: its flags at 0x10, form ID at 0x14, form type at 0x1a)
class TESForm
{
public:
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }

    char cTESForm[0x10];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

enum ENUM_FORM_ID
{
    FORM_TYPE_OBJECT_MOD = 0x90,   // 'OMOD'
};

// One required item of a recipe (the form and its count).  src: PC_PDB_2019 (BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>)
struct RequiredItem
{
    TESForm* pForm;
    unsigned int uiCount;
};

// src: PC_PDB_2019 (BGSConstructibleObject: its required items at 0x50, its created item at 0x60)
class BGSConstructibleObject : public TESForm
{
public:
    char cCOBJ[0x50 - sizeof(TESForm)];
    BSTArray<RequiredItem>* pRequiredItems;
    void* pConditions;
    TESForm* pCreatedItem;
};

// src: PC_PDB_2019 (TESDataHandler: the form arrays by type at 0x68)
class TESDataHandler
{
public:
    template <class F>
    void ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc);

    char cTESDataHandler[0x68];
    BSTArray<TESForm*> pFormArrayA[159];
};

// The lambda in PowerArmor.cpp that finds the mod a recipe makes from the given item (its first required item).
class lambda_9b9aee67d2484279ab02a0f5cf121028
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (!apForm->IsDeleted())
        {
            BGSConstructibleObject* pRecipe = static_cast<BGSConstructibleObject*>(apForm);
            BSTArray<RequiredItem>* pItems = pRecipe->pRequiredItems;
            if (pItems)
            {
                BSTArray<RequiredItem>::const_iterator it = pItems->begin();
                if (it != pItems->end() && it->pForm && it->pForm->iFormID == rpItem->iFormID)
                {
                    TESForm* pCreated = pRecipe->pCreatedItem;
                    if (pCreated && pCreated->cFormType == FORM_TYPE_OBJECT_MOD)
                        rpMod = pCreated;
                }
            }
        }
        return rpMod ? BSContainer::Stop : BSContainer::Continue;
    }

    TESForm* const& rpItem;
    TESForm*& rpMod;
};

// Skips the empty entries of a form array.
template <class F>
struct NonNullFormVisitor
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        if (apForm)
            return rFunctor(apForm);
        return BSContainer::Continue;
    }

    const F& rFunctor;
};

// Calls the functor for each form of a type until it stops.
// src: PC_PDB_2019 0x1409da390
template <class F>
void TESDataHandler::ForEachFormOfType(ENUM_FORM_ID aeType, const F& arFunc)
{
    const NonNullFormVisitor<F> kVisitor = { arFunc };
    const BSTArray<TESForm*>& kForms = pFormArrayA[aeType];
    for (BSTArray<TESForm*>::const_iterator it = kForms.begin(), itEnd = kForms.end(); it != itEnd; ++it)
    {
        if (kVisitor(*it) == BSContainer::Stop)
            break;
    }
}

template void TESDataHandler::ForEachFormOfType<lambda_9b9aee67d2484279ab02a0f5cf121028>(ENUM_FORM_ID aeType,
                                                                                       const lambda_9b9aee67d2484279ab02a0f5cf121028& arFunc);
}   // namespace f4m_1409da390

// @f4 0x1409da540
// TESDataHandler::ForEachFormOfType<<lambda_af355c13c65c76f03114d427f24dce2f> >   tesdatahandler.h:413
namespace f4m_1409da460 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:
 unsigned char FormType()const{return *reinterpret_cast<const unsigned char*>(reinterpret_cast<const char*>(this)+26);}
 unsigned FormID()const{return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+20);}
 bool TestFlag(unsigned bit)const{
  // src: PC_PDB_2019 TESForm::iFormFlags16; L0521 measured byte-truncated test.
  unsigned flags=*reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+16);
  unsigned char shifted=static_cast<unsigned char>(flags>>bit);return (shifted&1)!=0;
 }
};
class BGSConstructibleObject:public TESForm {public:TESForm* CreatedItem()const{return *reinterpret_cast<TESForm*const*>(reinterpret_cast<const char*>(this)+96);}};
namespace PowerArmor {TESForm* GetFirstRequiredItem(BGSConstructibleObject&);}
class RequiredItemFinder {public:const TESForm*search;TESForm*&found;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x1409da460
// lambda_af355c13c65c76f03114d427f24dce2f capture equivalent RequiredItemFinder.
template<>void TESDataHandler::ForEachFormOfType<RequiredItemFinder>(ENUM_FORM_ID type,const RequiredItemFinder&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(form){
   if(form->FormType()==0x8f&&!form->TestFlag(5)){
    BGSConstructibleObject*recipe=static_cast<BGSConstructibleObject*>(form);
    TESForm*created=recipe->CreatedItem();
    if(created&&created->FormID()==functor.search->FormID()){
     TESForm*required=PowerArmor::GetFirstRequiredItem(*recipe);if(required)functor.found=required;
    }
   }
   result=static_cast<BSContainer::ForEachResult>(functor.found==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace f4m_1409da460

// @f4 0x1409da5f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTSc   bstscattertable.h:1505
namespace f4m_1409da600 {
// Scatter table entry: 0x10 bytes // src: reasoned
struct ScatterEntry {
    uint32_t key;
    uint32_t value;
    ScatterEntry* next;
};

// Scatter table base // src: PDB 1.10.155
struct ScatterTable {
    char pad_00[4];
    uint32_t uiSize;       // +0x04 (number of buckets)
    char pad_08[0x18];
    ScatterEntry* pTable;  // +0x20
};

// Lambda functor (callee) // src: PDB 1.10.155
struct Lambda_Functor;

// Lambda operator() returns int, takes (functor*, key, out_value_ptr) // src: reasoned
int __fastcall lambda_8b84efe2_op_call(Lambda_Functor* aFunctor, uint32_t aKey, uint32_t* apValue);

void __fastcall BSTScatterTableBase_ForEachImpl(ScatterTable* self, const Lambda_Functor* aFunctor) {
    ScatterEntry* end = nullptr;
    ScatterEntry* entries = self->pTable;
    ScatterEntry* current = nullptr;
    ScatterEntry* scanEnd = nullptr;
    int result;

    if (entries != nullptr) {
        current = entries;
        scanEnd = &entries[self->uiSize];
        while (current < scanEnd ? current->next == end : false) {
            ++current;
        }
    }
    if (self->pTable != nullptr) {
        end = &self->pTable[self->uiSize];
    }

    result = 1;
    while (current != end) {
        if (result != 1) {
            break;
        }
        uint32_t key = current->key;
        uint32_t value = current->value;
        result = lambda_8b84efe2_op_call(const_cast<Lambda_Functor*>(aFunctor), key, &value);
        do {
            ++current;
        } while (current < scanEnd && current->next == nullptr);
    }
}
}   // namespace f4m_1409da600

// @f4 0x1409da970
// TESObjectREFR::ForEachInventoryItem<<lambda_9b45627d313426539d5fe5fa7caef8fd> >   tesobjectrefr.h:1031
namespace f4m_1409da980 {
// The lambda of PowerArmor::SwitchToPowerArmor passed in by the caller.  src: PDB 1.10.155
struct SwitchToPowerArmorItemFunctor;

// BGSInventoryItem as this unit only passes its pointer around.  src: PDB 1.10.155
struct BGSInventoryItem;

// The plain container of a reference without an inventory list.  src: PDB 1.10.155
struct TESContainer;

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>, the item array of an inventory list.  src: PDB 1.10.155
struct InventoryItemArray {
    void* items;
    uint32_t capacity;
    uint32_t size;
    char pad70[0x10];
};

// The members of BGSInventoryList this function touches.  src: PDB 1.10.155
struct BGSInventoryList {
    char pad58[0x58];
    InventoryItemArray DataA;  // +0x58
    BSSpinLock RWLock;         // +0x78
};

// The members of TESObjectREFR this function touches.  src: PDB 1.10.155
struct TESObjectREFR {
    char padF8[0xF8];
    BGSInventoryList* pInventoryList;  // +0xF8
};

// The lambda installed over a plain container: the scratch item plus the caller's functor.
struct ContainerItemFunctor {
    BGSInventoryItem* ritem;                            // the item the container list is visited with
    const SwitchToPowerArmorItemFunctor* arFunctor;     // forwarded to the array visit
};

BGSInventoryItem* BGSInventoryItem_GetScratchItem();  // BGSInventoryItem::GetScratchItem  // src: PDB 1.10.155
TESContainer* TESObjectREFR_HasContainer(TESObjectREFR* apRefr);  // TESObjectREFR::HasContainer  // src: PDB 1.10.155
void BSTArray_ForEach_14(InventoryItemArray* apItems, const SwitchToPowerArmorItemFunctor* apFunctor);
// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<SwitchToPowerArmor lambda>  // src: PDB 1.10.155
void TESContainer_ForEachContainerObject_11(TESContainer* apContainer, ContainerItemFunctor* apFunctor);
// TESContainer::ForEachContainerObject<ForEachInventoryItem lambda>  // src: PDB 1.10.155
void BSReadWriteLock_LockForRead(BSSpinLock* apLock);  // BSReadWriteLock::LockForRead  // src: PDB 1.10.155
void BSReadWriteLock_UnlockRead(BSSpinLock* apLock);  // BSReadWriteLock::UnlockRead  // src: PDB 1.10.155

// Visits every inventory item of a reference: the real inventory list under a read lock, or the scratch
// item of the plain container as one entry.  // src: PDB 1.10.155
void TESObjectREFR_ForEachInventoryItem(TESObjectREFR* apRefr, const SwitchToPowerArmorItemFunctor* arFunctor,
                   bool abSkipIfOriginalContainer)
{
    BGSInventoryList* pInventoryList = apRefr->pInventoryList;
    if (pInventoryList != nullptr) {
        BSSpinLock* pRWLock = &pInventoryList->RWLock;
        BSReadWriteLock_LockForRead(pRWLock);
        BSTArray_ForEach_14(&pInventoryList->DataA, arFunctor);
        if (pRWLock != nullptr) {
            BSReadWriteLock_UnlockRead(pRWLock);
        }
    } else if (!abSkipIfOriginalContainer) {
        TESContainer* pContainer = TESObjectREFR_HasContainer(apRefr);
        if (pContainer != nullptr) {
            ContainerItemFunctor arFunc;
            arFunc.ritem = BGSInventoryItem_GetScratchItem();
            arFunc.arFunctor = arFunctor;
            TESContainer_ForEachContainerObject_11(pContainer, &arFunc);
        }
    }
}
}   // namespace f4m_1409da980

// @f4 0x1409dace0
// BGSKeywordForm::ForEachKeyword<<lambda_0eff4c807139b30f0fec7fb320a1a39d> >   bgskeywordform.h:81
namespace f4m_1409dacf0 {
class BGSKeyword;
class TBO_InstanceData;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* ptr) : current(ptr) {}
        const T& operator*() const { return *current; }
        const_iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const const_iterator& other) const { return current != other.current; }

        const T* current;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : (const T*)data); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : (const T*)data + size); }
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(class TESForm* apForm);
    virtual void CopyComponent(BaseFormComponent* apComponent, class TESForm* apForm);
    virtual void CopyComponent(BaseFormComponent* apComponent);
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm : public BaseFormComponent
{
public:
    unsigned char pad08[0x12];
    unsigned char formType;  // 0x1a
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual BGSKeyword* GetDefaultKeyword() const;

    template <class Functor>
    void ForEachKeyword(const Functor& arFunc) const;

    BGSKeyword** pKeywordsA;     // 0x10
    unsigned int uiNumKeywords;  // 0x18
};

class TESObjectARMO : public TESForm
{
public:
    unsigned char pad20[0x1e8];
    BGSKeywordForm keywordForm;  // 0x208
};

class BGSOutfit : public TESForm
{
public:
    BSTArray<TESForm*, BSTArrayHeapAllocator> outfitItems;  // 0x20
};

// The lambda in PowerArmor.cpp: looks for an outfit armor that has the keyword and returns the frame armor if one does.
struct FindFrameArmorFunctor
{
    BSContainer::ForEachResult operator()(BGSKeyword* apKeyword) const
    {
        bool bFound = false;
        const BSTArray<TESForm*, BSTArrayHeapAllocator>* pItems = &poutfit->outfitItems;
        for (BSTArray<TESForm*, BSTArrayHeapAllocator>::const_iterator it = pItems->begin(), itEnd = pItems->end(); it != itEnd; ++it)
        {
            TESForm* pItem = *it;
            if (pItem->formType == 0x1d && static_cast<TESObjectARMO*>(pItem)->keywordForm.HasKeyword(apKeyword, 0))
            {
                bFound = true;
                break;
            }
        }
        bfoundFrame = bFound;
        if (bfoundFrame)
            preturnArmor = apFrameArmor;
        return bfoundFrame ? BSContainer::kStop : BSContainer::kContinue;
    }

    BGSOutfit*& poutfit;
    bool& bfoundFrame;
    TESObjectARMO*& preturnArmor;
    TESObjectARMO*& apFrameArmor;
};

// src: PC_PDB_2019 0x1409dacf0
template <>
void BGSKeywordForm::ForEachKeyword<FindFrameArmorFunctor>(const FindFrameArmorFunctor& arFunc) const
{
    for (unsigned int i = 0; i < uiNumKeywords; ++i)
    {
        if (arFunc(pKeywordsA[i]) == BSContainer::kStop)
            i = uiNumKeywords;
    }
    BGSKeyword* pDefault = GetDefaultKeyword();
    if (pDefault)
        arFunc(pDefault);
}
}   // namespace f4m_1409dacf0

// @f4 0x1409dae50
// BGSKeywordForm::ForEachKeyword<<lambda_310473cb723b3db0ec3b752ab367edf5> >   bgskeywordform.h:81
namespace f4m_1409dae60 {
struct Container_1409dae60 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();   
    void* field08;
    void** items;                 
    uint32_t count;               
};

struct Context_1409dae60 {
    void* outPtr;                 
    void** srcPtr;                
    void** flagPtr;               
    uint8_t* flag;                
};

void* PowerArmor_GetFrameKeyword();
bool TESObjectREFR_WornHasKeyword(void* a, void* b);

void BGSKeywordForm_ForEachKeyword(Container_1409dae60* container, Context_1409dae60* context)
{
    for (uint32_t i = 0; i < container->count; ++i) {
        void* item = container->items[i];
        if (item != PowerArmor_GetFrameKeyword() && TESObjectREFR_WornHasKeyword(context->outPtr, item)) {
            *context->srcPtr = *context->flagPtr;
            *context->flag = 1;
        }
        if (*context->flag)
            i = container->count;
    }

    void* current = container->unk38();
    if (current != 0 && current != PowerArmor_GetFrameKeyword() && TESObjectREFR_WornHasKeyword(context->outPtr, current)) {
        *context->srcPtr = *context->flagPtr;
        *context->flag = 1;
    }
}
}   // namespace f4m_1409dae60

// @f4 0x1409daf10
// BGSTypedKeywordValueArray<2>::ForEachKeyword<<lambda_c7ee205f72f55a45f6252b95a8f0b404> >   bgskeyword.h:463
namespace f4m_1409daf20 {
extern "C" uint64_t BGSKeyword_GetTypedKeywordByIndex(uint32_t a, uint16_t b);

struct Cls_1409daf20 {
    uint16_t* data;
    uint32_t unk08;
};

struct Cls_1409daf20_b {
    void* unk00;
    uint8_t* flag;
};

struct Cls_1409daf20_c {
    uint8_t unk00[0xc0];
    uint16_t unk_c0;
};

extern "C" void BGSTypedKeywordValueArray_ForEachKeyword(Cls_1409daf20* self, Cls_1409daf20_b* other)
{
    uint32_t i = 0;
    if (self->unk08 <= i) {
        return;
    }
    do {
        uint16_t* data = self->data;
        uint16_t v = data[i];
        uint64_t rdi = BGSKeyword_GetTypedKeywordByIndex(2, v);
        Cls_1409daf20_c* p = *reinterpret_cast<Cls_1409daf20_c**>(other->unk00);
        uint64_t rax = BGSKeyword_GetTypedKeywordByIndex(2, p->unk_c0);
        if (rdi == rax) {
            *other->flag = 1;
        }
        if (*other->flag != 0) {
            break;
        }
        ++i;
    } while (i < self->unk08);
}
}   // namespace f4m_1409daf20

// @f4 0x1409daf90
// BGSObjectInstanceExtra::ForEachMod<<lambda_098d265c109de2d3d8a4846d07080129> >   bgsobjectinstanceextra.h:162
namespace f4m_1409dafa0 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &copy);
}
}   // namespace f4m_1409dafa0

// @f4 0x1409dafb0
// BGSObjectInstanceExtra::ForEachMod<<lambda_1bb09c1e3394ebe5756f47550603c307> >   bgsobjectinstanceextra.h:162
namespace f4m_1409dafc0 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_3(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_2(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_3(owner, &copy);
}
}   // namespace f4m_1409dafc0

// @f4 0x1409dafd0
// BGSObjectInstanceExtra::ForEachMod<<lambda_1f7c5a07d6bbfc037b6407cd62c446ae> >   bgsobjectinstanceextra.h:162
namespace f4m_1409dafe0 {
struct MaterialData;
struct MaterialVisitor;

void BGSObjectInstanceExtra_ForEachModIndexData_2(MaterialData* data, MaterialVisitor* const& visitor);

void BGSObjectInstanceExtra_ForEachMod_3(MaterialData* data, MaterialVisitor* visitor)
{
    MaterialVisitor* activeVisitor = visitor;
    BGSObjectInstanceExtra_ForEachModIndexData_2(data, activeVisitor);
}
}   // namespace f4m_1409dafe0

// @f4 0x1409daff0
// BGSObjectInstanceExtra::ForEachMod<<lambda_efda3b11bb9378803fb83cc71c756e49> >   bgsobjectinstanceextra.h:162
namespace f4m_1409db000 {
class ValueOwner;
class PassedValue;

void BGSObjectInstanceExtra_ForEachModIndexData_4(ValueOwner* owner, PassedValue** value);  // works on the value through its address

// src: reasoned name (one instance of a by-value wrapper template). Passes the value on by address.
void BGSObjectInstanceExtra_ForEachMod_4(ValueOwner* owner, PassedValue* value)
{
    PassedValue* copy = value;
    BGSObjectInstanceExtra_ForEachModIndexData_4(owner, &copy);
}
}   // namespace f4m_1409db000

// @f4 0x1409db010
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_576f6a9b9417e41451e7eb2d9e92d4d9> >   bgsobjectinstanceextra.h:144
namespace f4m_1409db020 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_1409db020 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_1409db020 {
    uint32_t formId;    
    uint16_t unk04;     
    uint8_t unk06;      
    uint8_t unk07;      
};

struct FormRecord_1409db020 {
    void* unk00;        
    void* unk08;        
    uint32_t flags;     
    uint32_t unk14;     
    uint16_t unk18;     
    uint8_t unk1a;      
};

struct Inner_1409db020 {
    void** unk00;       
    void** unk08;       
    void** unk10;       
};

struct Context_1409db020 {
    uint8_t* unk00;     
    Inner_1409db020* unk08;   
};

struct TableOwner_1409db020 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_1409db020* table;   
};

bool Attachment_Mod_TryAttach3DRecurse(FormRecord_1409db020* record, void* a, int c, void* b);
void BGSObjectInstanceExtra_AddMod(void* a, FormRecord_1409db020* record, int b, uint8_t c, uint8_t d);

void BGSObjectInstanceExtra_ForEachModIndexData_4(void* object, void* contextPtr)
{
    TableOwner_1409db020* owner = (TableOwner_1409db020*)object;
    Context_1409db020** context = (Context_1409db020**)contextPtr;
    RecordTable_1409db020* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_1409db020* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_1409db020*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    count = 0;

scan:
    for (uint32_t index = 0; index < count; ++index)
    {
        TableEntry_1409db020* entry = &entries[index];
        FormRecord_1409db020* record = (FormRecord_1409db020*)BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record == 0)
            continue;

        Context_1409db020* ctx = *context;
        if (entry->unk06 != 0)
            continue;
        if (*ctx->unk00 != 0)
        {
            uint32_t flags = record->flags;
            if ((uint8_t)(flags >> 7) & 1)
                continue;
        }

        Inner_1409db020* inner = ctx->unk08;
        if (Attachment_Mod_TryAttach3DRecurse(record, *inner->unk00, 0, *inner->unk08))
        {
            BGSObjectInstanceExtra_AddMod(*inner->unk10, record, 0, 1, 1);
        }
    }
}
}   // namespace f4m_1409db020

// @f4 0x1409db120
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_60a61ec4169da8f3a5fdf8978faf5d3c> >   bgsobjectinstanceextra.h:144
namespace f4m_1409db130 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_b13e0143_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_3(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_b13e0143_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409db130

// @f4 0x1409db210
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_ae2713e47b8f378d156f999d039746bb> >   bgsobjectinstanceextra.h:144
namespace f4m_1409db220 {
// The target's name is unknown; no RTTI or string in the executable identifies it.
// BGSObjectInstanceExtra_ForEachModIndexData (standards Q9).

namespace {

struct Record {
    uint32_t data;
};

struct Entry {
    uint32_t id;
    uint8_t type;
    uint8_t reserved0;
    uint8_t flags;
    uint8_t reserved1;
};

struct Table {
    uint8_t* data;
    uint32_t first;
};

struct Inner {
    uint8_t enabled;
};

struct Holder {
    Inner* inner;
    void* sink;
};

struct Flags {
    uint8_t padding[0x10];
    uint32_t bits;
};

} // namespace

extern "C" {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
uint32_t lambda_1574ab7f_op_call(void* sink, void* object, uint8_t type);
}

void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* arg2)
{
    Table* table = *reinterpret_cast<Table**>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    if (!table)
        return;

    uint8_t* base = table->data;
    uint32_t count;
    uint8_t* entries;

    if (base)
    {
        uint8_t* rec = base + table->first;
        if (rec)
        {
            uint32_t total = 0;
            uint32_t seen = 0;
            while (seen < 1)
            {
                const Record* r = reinterpret_cast<const Record*>(rec);
                uint8_t marker = reinterpret_cast<const uint8_t*>(r)[3];
                if (marker == 0)
                {
                    entries = base + total;
                    count = (r->data >> 3) & 0x1fffff;
                    goto found;
                }
                if (marker == 0xff)
                    break;
                total += r->data & 0xffffff;
                ++seen;
                rec += 4;
            }
        }
    }
    entries = 0;
    count = 0;

found:
    for (uint32_t i = 0; i < count; ++i)
    {
        const Entry* e = reinterpret_cast<const Entry*>(entries) + i;
        void* object = BGSObjectInstanceExtra_GetModFromID(e->id);
        if (!object)
            continue;
        Holder* holder = *reinterpret_cast<Holder**>(arg2);
        if (e->flags != 0)
            continue;
        if (holder->inner->enabled)
        {
            uint8_t bit = (uint8_t)(reinterpret_cast<const Flags*>(object)->bits >> 7);
            if ((bit & 1) != 0) continue;
        }
        uint8_t type = e->type;
        if (!lambda_1574ab7f_op_call(holder->sink, object, type))
            break;
    }
}
}   // namespace f4m_1409db220

// @f4 0x1409db300
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_e8c66abf8a83a94cc9d6b45c0db6d7fc> >   bgsobjectinstanceextra.h:144
namespace f4m_1409db310 {
struct Header {
    uint32_t size : 24;
    uint32_t tag : 8;
};

struct Item {
    uint32_t id;
    uint8_t arg;
    uint8_t field_05;
    uint8_t skip;
    uint8_t field_07;
};

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int lambda_16dcd331_op_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_2(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
        if (header) {
            uint32_t sum = 0;
            for (uint32_t i = 0; i < 1; i++) {
                if (header->tag == 0) {
                    items = reinterpret_cast<Item*>(data + sum);
                    count = header->size >> 3;
                    found = true;
                    break;
                }
                if (header->tag == 0xff)
                    break;
                sum += header->size;
                header++;
            }
        }
    }
    if (!found) {
        items = 0;
        count = 0;
    }
    for (uint32_t index = 0; index < count; index++) {
        Item* item = &items[index];
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!lambda_16dcd331_op_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace f4m_1409db310

// @f4 0x1409db420
// BGSTypedFormValuePair::ForEachPair<<lambda_f1e13723063e08eff8ec9aa4633260da> >   tesform.h:1571
namespace f4m_1409db430 {
struct TESForm;

namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1
    };
}

namespace BGSTypedFormValuePair
{
    union SharedVal
    {
        uint32_t ui;
        int32_t i;
        float f;
    };
}

template <typename T1, typename T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct FormValueAccumulator
{
    TESForm* const& targetForm;
    float& totalValue;
    bool& foundMatch;

    BSContainer::ForEachResult operator()(const TESForm* apForm, BGSTypedFormValuePair::SharedVal aVal) const
    {
        if (targetForm == apForm)
        {
            totalValue += static_cast<float>(aVal.ui);
            foundMatch = true;
        }
        return foundMatch ? BSContainer::kStop : BSContainer::kContinue;
    }
};

template <typename T>
struct BSTArray
{
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ptr = 0) : p(ptr) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
    };

    T* pData;
    uint32_t uiAllocSize;
    uint32_t uiReserved;
    uint32_t uiSize;

    const_iterator begin() const { return const_iterator(uiSize == 0 ? 0 : pData); }
    const_iterator end() const { return const_iterator(uiSize == 0 ? 0 : pData + uiSize); }
};

namespace BGSTypedFormValuePair
{
    // src: PC_PDB_2019 0x1409db430
    void ForEachPair(
        const FormValueAccumulator& arFunc,
        const BSTArray<BSTTuple<TESForm*, SharedVal> >* apPairs)
    {
        if (apPairs)
        {
            for (const auto& rPair : *apPairs)
            {
                if (arFunc(rPair.first, rPair.second) == BSContainer::kStop)
                {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_1409db430

// @f4 0x1409dbd00
// BSScrapArray<float>::BSScrapArray<float>   bsscraparray.inl:23
namespace f4m_1409dbd10 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409dbd10 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409dbd10* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1409dbd10* Cls1409dbd10::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1409dbd10

// @f4 0x1409dbd30
// BSScrapArray<TESForm *>::BSScrapArray<TESForm *>   bsscraparray.inl:35
namespace f4m_1409dbd40 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor_2(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1409dbd40

// @f4 0x1409dbda0
// BSScrapArray<TESObjectARMO *>::BSScrapArray<TESObjectARMO *>   bsscraparray.inl:35
namespace f4m_1409dbdb0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSScrapArray_ctor_3(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1409dbdb0

// @f4 0x1409dbe10
// BSScrapArray<BSTTuple<TESObjectARMO *,unsigned int> >::BSScrapArray<BSTTuple<TESObjectARMO *,unsigned int> >   bsscraparray.inl:35
namespace f4m_1409dbe20 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 16-byte items.
ScrapArray10* BSScrapArray_ctor_4(ScrapArray10* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 0x10);
    return array;
}
}   // namespace f4m_1409dbe20

// @f4 0x1409dbe80
// BSTArray<float,BSScrapArrayAllocator>::BSTArray<float,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_1409dbe90 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409dbe90 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409dbe90* BSTArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls1409dbe90* Cls1409dbe90::BSTArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_1409dbe90

// @f4 0x1409dbeb0
// BSTArray<TESForm *,BSScrapArrayAllocator>::BSTArray<TESForm *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1409dbec0 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor_2(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1409dbec0

// @f4 0x1409dbf20
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::BSTArray<TESObjectARMO *,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1409dbf30 {
// A BSTArray of 0x8-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray8 : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_ctor(BSTArrayBase* base);  // BSTArrayBase's constructor (empty)
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::BSScrapArray(uint32_t), one instance of the template, written out as a
// free function). Starts empty on the scrap heap and reserves room for the given number of 8-byte items.
ScrapArray8* BSTArray_ctor_3(ScrapArray8* array, uint32_t count)
{
    array->heap = 0;
    array->data = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InitialReserve(array, allocator, count, 8);
    return array;
}
}   // namespace f4m_1409dbf30

// @f4 0x1409dbf90
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:56
namespace f4m_1409dbfa0 {
// BSTArrayBase constructor (zeroes the size).
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
// Allocates room for the first count items through the functor (does nothing for zero).
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// One 16-byte element.
struct ScrapArrayEntry {
    uint64_t unk00;
    uint64_t unk08;
};

struct ScrapEntryArray : BSScrapArrayAllocator, BSTArrayBase {
    ScrapEntryArray* BSTArray_ctor_4(uint32_t count);
};

// Constructs an empty scrap-heap array with room reserved for count entries.
ScrapEntryArray* ScrapEntryArray::BSTArray_ctor_4(uint32_t count) {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(ScrapArrayEntry));
    return this;
}
}   // namespace f4m_1409dbfa0

// @f4 0x1409dc000
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_1409dc010 {
// A BSTArray of 16-byte entries: the heap block, its capacity and the element count.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(uint32_t* count);
bool BSTArrayBase_InitialReserve(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Constructs the array, then reserves room for capacity entries of 16 bytes.
EntryArray* BSTArray_ctor_5(EntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InitialReserve(&array->size, &allocator, capacity, 16);
    return array;
}
}   // namespace f4m_1409dc010

// @f4 0x1409dc140
// `anonymous namespace'::FindPowerArmorUnwearablesConditionFunctor::FindPowerArmorUnwearablesConditionFunctor   powerarmor.cpp:2091
namespace f4m_1409dc150 {
void BSTArrayBase_ctor(void* member); // constructor

struct Object_1409dc150
{
    Object_1409dc150* FindPowerArmorUnwearablesConditionFunctor_ctor(void* a, void* b, bool flag); // constructor

    void*    a;      // 0x00
    void*    b;      // 0x08
    struct Range
    {
        void Clear()
        {
            first = NULL;
            last = NULL;
            count = 0;
        }
        void*    first; // 0x10
        void*    last;  // 0x18
        uint32_t count; // 0x20
    } range;
    uint8_t  member[8]; // 0x28
    bool     flag;   // 0x30
};

Object_1409dc150* Object_1409dc150::FindPowerArmorUnwearablesConditionFunctor_ctor(void* x, void* y, bool f)
{
    a = x;
    b = y;
    range.Clear();
    BSTArrayBase_ctor(member);
    flag = f;
    return this;
}
}   // namespace f4m_1409dc150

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

// @f4 0x1409dc250
// BSScrapArray<TESObjectARMO *>::~BSScrapArray<TESObjectARMO *>
namespace f4m_1409dc260 {
struct TESObjectARMO;  // TESObjectARMO
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectARMO*, BSScrapArrayAllocator>
struct TESObjectARMOPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectARMOPtrArrayScrap::BSScrapArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace f4m_1409dc260

// @f4 0x1409dc280
// BSScrapArray<BSTTuple<TESObjectARMO *,unsigned int> >::~BSScrapArray<BSTTuple<TESObjectARMO *,unsigned int> >
namespace f4m_1409dc290 {
// The block of a BSTArray on the scrap heap: the heap, then the data.
struct BSScrapArrayAllocator {
    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

// A BSTArray on the scrap heap allocator.
struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray* array);  // frees the allocator's block
void BSTArrayBase_dtor(BSTArrayBase* base);    // BSTArrayBase destructor

// src: reasoned name (BSTArray destructor: frees the block, clears the size, destroys the base)
void BSScrapArray_dtor_2(BSScrapArray* array)
{
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(array);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_1409dc290

// @f4 0x1409dc2b0
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::~BSTArray<TESObjectARMO *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1409dc2c0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1409dc2c0

// @f4 0x1409dc2e0
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::~BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_1409dc2f0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_1409dc2f0

// @f4 0x1409dc3c0
// `anonymous namespace'::FindPowerArmorUnwearablesConditionFunctor::~FindPowerArmorUnwearablesConditionFunctor
namespace f4m_1409dc3d0 {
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
void FindPowerArmorUnwearablesConditionFunctor_dtor(ScrapArrayOwner10* owner)
{
    ScrapArrayParts* array = &owner->array;
    if (array->allocator.data) {
        BSScrapArrayAllocator_Deallocate(&array->allocator);
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
}
}   // namespace f4m_1409dc3d0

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

// @f4 0x1409dc550
// PowerArmor::CheckOutfitKeywordFunctor::operator()   powerarmor.cpp:509
namespace f4m_1409dc560 {
class FormMatchContext;

// src: reasoned name. The form's matcher at +0x210 (virtual slot 1).
class FormMatcher {
public:
    virtual void Unk00();
    virtual bool Matches(FormMatchContext* context, void* extra);  // 01 (reasoned name)
};

// src: reasoned name. A form as seen here: its type byte at +0x1a and its matcher at +0x210.
struct MatchedForm {
    char unk000[0x1a];
    uint8_t formType;   // 01A
    char unk01B[0x1f5];
    FormMatcher matcher;  // 210
};

// src: reasoned name. A visitor: the context and whether a match was found.
struct FormMatchVisitor {
    FormMatchContext* context;  // 00
    bool found;                 // 08
};

// src: reasoned name (one instance of a visitor template). Marks a match for a type-0x1d form whose matcher accepts
// the context; asks for the next form until one is found.
bool PowerArmor_CheckOutfitKeywordFunctor_op_call(FormMatchVisitor* visitor, MatchedForm* form)
{
    if (form->formType == 0x1d && form->matcher.Matches(visitor->context, 0)) {
        visitor->found = true;
    }
    return visitor->found == false;
}
}   // namespace f4m_1409dc560

// @f4 0x1409dc590
// `anonymous namespace'::FindPowerArmorUnwearablesConditionFunctor::operator()   powerarmor.cpp:2098
namespace f4m_1409dc5a0 {
class Actor;
class ActorValueInfo;

// src: reasoned names (the form type values of armor and weapon forms)
enum
{
    ARMO_ID = 0x1d,
    WEAP_ID = 0x2b
};

// src: reasoned names (the weapon types this function accepts)
enum
{
    WEAPON_TYPE_NONE = -1,
    WEAPON_TYPE_HAND_TO_HAND_MELEE = 0
};

class TBO_InstanceData
{
};

// Only the virtual this function calls is named: slots 74-86 are placeholders.
class TESBoundObject : public TESForm
{
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual TBO_InstanceData* GetBaseInstanceData() const;   // slot 87 (+0x2b8)
};

class TESObjectARMO : public TESBoundObject
{
public:
    bool Protects(const ActorValueInfo& arActorValue, bool abCheckAddons) const;
};

class TESObjectWEAP : public TESBoundObject
{
public:
    struct InstanceData : public TBO_InstanceData
    {
        char unk000[0x137];
        signed char eType;   // 0x137
    };
};

// src: reasoned name (downcast checked by form type)
inline TESObjectWEAP* AsWeapon(TESForm* apForm)
{
    return apForm->cFormType == WEAP_ID ? static_cast<TESObjectWEAP*>(apForm) : 0;
}

class BGSInventoryItem
{
public:
    class Stack;

    // src: reasoned name (the function reads the object through an accessor: the value is taken before the array grows)
    TESBoundObject* QObject() const { return pObject; }

    TESBoundObject* pObject;   // 0x00
    Stack* spStackData;        // 0x08
};

namespace BSContainer
{
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

// Only the member this function uses: the game's Add for a temporary (its kept copies do not test the new index).
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    uint32_t Add(T&& arItem)
    {
        uint32_t uiIndex = AddUninitialized();
        ::new (&static_cast<T*>(data)[uiIndex]) T(static_cast<T&&>(arItem));
        return uiIndex;
    }

private:
    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }
};

namespace
{
// Collects the worn items that fit a power armor condition value: built from (value, actor, flag) and run over the
// actor's equipped items.
class FindPowerArmorUnwearablesConditionFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    const ActorValueInfo* pActorValue;      // 0x00
    Actor* pActor;                          // 0x08
    BSScrapArray<TESBoundObject*> Found;    // 0x10
    bool bFindUnprotecting;                 // 0x30
};

// With the flag clear it keeps the armor that protects the value. With the flag set it keeps the armor that does not,
// and the weapons whose type is none or hand to hand.
// src: PC_PDB_2019 0x1409dc5a0
BSContainer::ForEachResult FindPowerArmorUnwearablesConditionFunctor::operator()(const BGSInventoryItem& arItem)
{
    if (arItem.QObject())
    {
        if (arItem.QObject()->cFormType == ARMO_ID)
        {
            const bool bProtects = static_cast<TESObjectARMO*>(arItem.QObject())->Protects(*pActorValue, false);
            if ((bProtects && !bFindUnprotecting) || (!bProtects && bFindUnprotecting))
            {
                Found.Add(arItem.QObject());
            }
        }
        else if (bFindUnprotecting && arItem.QObject()->cFormType == WEAP_ID)
        {
            const TESObjectWEAP::InstanceData* pData =
                static_cast<const TESObjectWEAP::InstanceData*>(AsWeapon(arItem.QObject())->GetBaseInstanceData());
            if (pData && (pData->eType == WEAPON_TYPE_NONE || pData->eType == WEAPON_TYPE_HAND_TO_HAND_MELEE))
            {
                Found.Add(arItem.QObject());
            }
        }
    }
    return BSContainer::CONTINUE;
}
}
}   // namespace f4m_1409dc5a0

// @f4 0x1409dc670
// `anonymous namespace'::QueueAddonsFunctor::operator()   powerarmor.cpp:2053
namespace f4m_1409dc680 {
class TESModel;
class TESObjectARMA;
class TESQueuedHandles;
class QueuedResourceCollection;

struct ArmorAddon
{
    void* armor;
    TESObjectARMA* addon;
};

struct QueuedHandlesPointer
{
    TESQueuedHandles* handles;
};

struct ArgsType
{
    uint32_t contextLow;
    uint32_t contextHigh;
    uint8_t flags;
};

QueuedHandlesPointer* BSAutoQueuedResourceCollection_op_arrow(QueuedResourceCollection*);
void TESModelDB_TESQueuedHandles_AddRequest(TESQueuedHandles*, TESModel*, const ArgsType&);
TESModel* TESObjectARMA_GetBipedTESModel(TESObjectARMA*, int);
TESModel* TESObjectARMA_GetBipedTESModel1stPerson(TESObjectARMA*, int);
TESModel* TESObjectARMA_GetFacebonesTESModel(TESObjectARMA*, int);

struct QueueAddonsFunctor
{
    QueuedResourceCollection* resources;
    int sex;
    uint8_t queueFirstPerson;

    int QueueAddonsFunctor_op_call(const ArmorAddon& arArmorAddon);
};

int QueueAddonsFunctor::QueueAddonsFunctor_op_call(const ArmorAddon& arArmorAddon)
{
    ArgsType args;
    TESObjectARMA* addon = arArmorAddon.addon;
    if (addon)
    {
        TESModel* model = TESObjectARMA_GetBipedTESModel(addon, sex);
        uint32_t empty = 0;
        if (model)
        {
            args.contextLow = empty;
            args.contextHigh = empty;
            args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
            QueuedHandlesPointer* queued = BSAutoQueuedResourceCollection_op_arrow(resources);
            TESModelDB_TESQueuedHandles_AddRequest(queued->handles, model, args);
        }
        if (queueFirstPerson != static_cast<uint8_t>(empty))
        {
            TESModel* firstPerson = TESObjectARMA_GetBipedTESModel1stPerson(addon, sex);
            if (firstPerson)
            {
                QueuedResourceCollection* collection = resources;
                args.contextLow = empty;
                args.contextHigh = empty;
                args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
                QueuedHandlesPointer* queued = BSAutoQueuedResourceCollection_op_arrow(collection);
                TESModelDB_TESQueuedHandles_AddRequest(queued->handles, firstPerson, args);
            }
        }
        TESModel* facebones = TESObjectARMA_GetFacebonesTESModel(addon, sex);
        if (facebones)
        {
            args.contextLow = empty;
            args.contextHigh = empty;
            args.flags = static_cast<uint8_t>((args.flags & 0xed) | 0x2d);
            QueuedHandlesPointer* queued = BSAutoQueuedResourceCollection_op_arrow(resources);
            TESModelDB_TESQueuedHandles_AddRequest(queued->handles, facebones, args);
        }
    }
    return 1;
}
}   // namespace f4m_1409dc680

// @f4 0x1409dc790
// `anonymous namespace'::SetAddonTextureDegradeFunctor::operator()   powerarmor.cpp:2306
namespace f4m_1409dc7a0 {
uint64_t TESObjectARMA_GetBipedTESModel(uint64_t, uint32_t);
uint64_t TESObjectARMA_GetBipedTESModel1stPerson(uint64_t, uint32_t);
uint64_t DemandAndSetTextureDegrade_f(uint64_t, uint32_t);

bool SetAddonTextureDegradeFunctor_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value221 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult271 = TESObjectARMA_GetBipedTESModel(value101, value221);
        if (!(callResult271 == 0)) {
            const uint64_t callResult421 = DemandAndSetTextureDegrade_f(callResult271, 0);
            *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(callResult421);
        }
        const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg1);
        const uint64_t callResult551 = TESObjectARMA_GetBipedTESModel1stPerson(value101, value501);
        if (!(callResult551 == 0)) {
            const uint64_t callResult701 = DemandAndSetTextureDegrade_f(callResult551, 0);
            *reinterpret_cast<uint8_t*>(arg1 + 0x4) = static_cast<uint8_t>(callResult701);
        }
    }
    const uint8_t value801 = *reinterpret_cast<const uint8_t*>(arg1 + 0x4);
    return value801 != static_cast<uint8_t>(0);
}
}   // namespace f4m_1409dc7a0

// @f4 0x1409dc810
// BSTEventSink<TESTriggerEnterEvent>::`scalar deleting destructor'
namespace f4m_1409dc820 {
// The event sink's virtual table.
extern const void* const DAT_142d11210[];

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* BSTEventSink_scalar_deleting_destructor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = DAT_142d11210;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, sink, 0);
    }
    return sink;
}
}   // namespace f4m_1409dc820

// @f4 0x1409dc860
// BSTEventSink<TESTriggerLeaveEvent>::`scalar deleting destructor'
namespace f4m_1409dc870 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESTriggerLeaveEvent;

// src: RTTI (BSTEventSink<TESTriggerLeaveEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_scalar_deleting_destructor_2(unsigned int flags);
};

template <>
void* BSTEventSink<TESTriggerLeaveEvent>::BSTEventSink_scalar_deleting_destructor_2(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409dc870

// @f4 0x1409dc8b0
// BSTEventSink<TESHitEvent>::`scalar deleting destructor'
namespace f4m_1409dc8c0 {
struct MemoryManager;
class TESHitEvent;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, int32_t alignment);

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
}

// Receiver interface for an event type.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// Scalar deleting destructor: resets the vtable and frees the object when bit 0 of flags is set.
BSTEventSink<TESHitEvent>* BSTEventSink_scalar_deleting_destructor_3(BSTEventSink<TESHitEvent>* sink, uint8_t flags)
{
    sink->BSTEventSink<TESHitEvent>::~BSTEventSink();
    if (flags & 1)
    {
        FreeMemory(sink);
    }
    return sink;
}
}   // namespace f4m_1409dc8c0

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

// @f4 0x1409dc9e0
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1409dc9f0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_7(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1409dc9f0

// @f4 0x1409dca40
// BSTArray<BGSMod::Attachment::Mod const *,BSScrapArrayAllocator>::Add   bstarray.inl:602
namespace f4m_1409dca50 {
struct Object;
struct Arg1;
struct Elem2_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Arg1
{
	unsigned __int64 u0;
};

struct Elem2_8
{
	unsigned __int64 u0;
};



unsigned int BSTArray_Add_8(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, v0, 8);
	Elem2_8* v1 = (Elem2_8*)&((Elem2_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	}
	return r0;
}
}   // namespace f4m_1409dca50

// @f4 0x1409dcaa0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1409dcab0 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void BGSInventoryItem_ctor_2(void* self, void* src);
extern "C" uint32_t BSTArrayBase_AddUninitialized(void* self, void* functor, uint32_t capacity, uint32_t itemSize);

struct BSTArray_1409dcab0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" uint32_t BSTArray_Add_4(BSTArray_1409dcab0* self, void* src)
{
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &DAT_142c4a948;
    functor.allocator = self;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->size, &functor, self->capacity, 0x10);
    functor.vtable = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        uint8_t* p = reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(index) << 4);
        if (p != nullptr) {
            BGSInventoryItem_ctor_2(p, src);
        }
    }
    return index;
}
}   // namespace f4m_1409dcab0

// @f4 0x1409dcb20
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409dcb30 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409dcb30

// @f4 0x1409dcb60
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1409dcb70 {
// A BSTArray of 0x10-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray10 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x10-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(ScrapArray10* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x10);
}
}   // namespace f4m_1409dcb70

// @f4 0x1409dcba0
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409dcbb0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409dcbb0

// @f4 0x1409dcbd0
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_1409dcbe0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_2(bool enable);
};

void NiCamera::BSTArray_Clear_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409dcbe0

// @f4 0x1409dcc30
// LoadedReferenceMap::GetCount   bgsloadedreferencecollection.h:55
namespace f4m_1409dcc40 {
class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

// BSTHashMap<unsigned int, BSPointerHandle<TESObjectREFR>, BSTDefaultScatterTable>
struct ReferenceMap_1409dcc40
{
    uint32_t size() const { return uiCapacity - uiFree; }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t uiCapacity;            // 0x0c
    uint32_t uiFree;                // 0x10
    uint32_t pad14;
    char pad18[0x18];
};

class LoadedReferenceMap
{
public:
    unsigned int GetCount();

    BSReadWriteLock Lock;           // 0x00
    ReferenceMap_1409dcc40 ReferenceMap;   // 0x08
};

// src: PC_PDB_2019 0x1409dcc40
unsigned int LoadedReferenceMap::GetCount()
{
    BSAutoReadLock guard(&Lock);
    return ReferenceMap.size();
}
}   // namespace f4m_1409dcc40

// @f4 0x1409dcc70
// BSTArray<TESForm *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409dcc80 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1409dcc80 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1409dcc80::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409dcc80

// @f4 0x1409dccb0
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409dccc0 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1409dccc0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_2(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1409dccc0::BSTArray_InitialReserve_2(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409dccc0

// @f4 0x1409dccf0
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409dcd00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_3(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_3(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace f4m_1409dcd00

// @f4 0x1409dcd30
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_1409dcd40 {
// BSTArray_InitialReserve_4: reserves storage for a 16-byte-element BSTArray by allocating
// through a temporary allocator functor.  src: reasoned from the vtable store.

extern "C" void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator,
                              uint32_t count, uint32_t itemSize);

void BSTArray_InitialReserve_4(BSTArrayHeapAllocator* p, uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(p);
    BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(p + 1), functor, count, 0x10);
}
}   // namespace f4m_1409dcd40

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

// @f4 0x1409dce30
// ActorValue::QPOWER_ARMOR_BATTERY   actorvalue.h:241
namespace f4m_1409dce40 {
// src: reasoned name. The object whose pointer at +0x190 is returned.
struct ProvidedState {
    char unk000[0x190];
    void* value;  // 190
};

ProvidedState* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x190.
void* ActorValue_QPOWER_ARMOR_BATTERY()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1409dce40

// @f4 0x1409dce50
// ActorValue::QPOWER_ARMOR_HEAD_CONDITION   actorvalue.h:242
namespace f4m_1409dce60 {
// src: reasoned name. What the getter returns: a record whose word at +0x198 is wanted.
struct GotRecord198 {
    char unk00[0x198];
    void* field;  // 198
};

GotRecord198* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x198 of the source's record.
void* ActorValue_QPOWER_ARMOR_HEAD_CONDITION(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_1409dce60

// @f4 0x1409dce70
// ActorValue::QPOWER_ARMOR_LEFT_ARM_CONDITION   actorvalue.h:244
namespace f4m_1409dce80 {
// src: reasoned name. What the getter returns: a record whose word at +0x1a8 is wanted.
struct GotRecord1a8 {
    char unk00[0x1a8];
    void* field;  // 1a8
};

GotRecord1a8* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1a8 of the source's record.
void* ActorValue_QPOWER_ARMOR_LEFT_ARM_CONDITION(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_1409dce80

// @f4 0x1409dce90
// ActorValue::QPOWER_ARMOR_LEFT_LEG_CONDITION   actorvalue.h:246
namespace f4m_1409dcea0 {
// src: reasoned name. What the getter returns: a record whose word at +0x1b8 is wanted.
struct GotRecord1b8 {
    char unk00[0x1b8];
    void* field;  // 1b8
};

GotRecord1b8* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1b8 of the source's record.
void* ActorValue_QPOWER_ARMOR_LEFT_LEG_CONDITION(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_1409dcea0

// @f4 0x1409dceb0
// ActorValue::QPOWER_ARMOR_RIGHT_ARM_CONDITION   actorvalue.h:245
namespace f4m_1409dcec0 {
// src: reasoned name. What the getter returns: a record whose word at +0x1b0 is wanted.
struct GotRecord1b0 {
    char unk00[0x1b0];
    void* field;  // 1b0
};

GotRecord1b0* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1b0 of the source's record.
void* ActorValue_QPOWER_ARMOR_RIGHT_ARM_CONDITION(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_1409dcec0

// @f4 0x1409dced0
// ActorValue::QPOWER_ARMOR_RIGHT_LEG_CONDITION   actorvalue.h:247
namespace f4m_1409dcee0 {
// src: reasoned name. What the getter returns: a record whose word at +0x1c0 is wanted.
struct GotRecord1c0 {
    char unk00[0x1c0];
    void* field;  // 1c0
};

GotRecord1c0* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1c0 of the source's record.
void* ActorValue_QPOWER_ARMOR_RIGHT_LEG_CONDITION(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_1409dcee0

// @f4 0x1409dcef0
// ActorValue::QPOWER_ARMOR_TORSO_CONDITION   actorvalue.h:243
namespace f4m_1409dcf00 {
// src: reasoned name. What the getter returns: a record whose word at +0x1a0 is wanted.
struct GotRecord1a0 {
    char unk00[0x1a0];
    void* field;  // 1a0
};

GotRecord1a0* BSTSingletonImplicit_QInstance(void* source);  // the record for the source

// src: reasoned name (one instance of a getter template). Returns the word at +0x1a0 of the source's record.
void* ActorValue_QPOWER_ARMOR_TORSO_CONDITION(void* source)
{
    return BSTSingletonImplicit_QInstance(source)->field;
}
}   // namespace f4m_1409dcf00

// @f4 0x1409dcf60
// `anonymous namespace'::FindPowerArmorUnwearablesConditionFunctor::QueueAllFound   powerarmor.cpp:2135
namespace f4m_1409dcf70 {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void FindPowerArmorUnwearablesConditionFunctor_QueueAllFound(Arg* arg);
};

void BSTArray_ForEach_15(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::FindPowerArmorUnwearablesConditionFunctor_QueueAllFound(Arg* arg)
{
    Arg* copy = arg;
    BSTArray_ForEach_15(&member, &copy);
}
}   // namespace f4m_1409dcf70

// @f4 0x1409dcf90
// BSTArray<float,BSScrapArrayAllocator>::SetSize   bstarray.inl:380
namespace f4m_1409dcfa0 {
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<float, BSScrapArrayAllocator>
struct FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool FloatArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSScrapArrayAllocator_Allocate(this, newSize, 4  /* sizeof(float) */);
        } else {
            result = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, 4  /* sizeof(float) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1409dcfa0

// @f4 0x1409dd030
// `anonymous namespace'::FindPowerArmorUnwearablesConditionFunctor::UnequipAllFound   powerarmor.cpp:2124
namespace f4m_1409dd040 {
void* BSTArray_ForEach_16(void* part, void** object);

// src: reasoned; BSTArray_ForEach_16 on the +0x10 part with the address of a copy of the object pointer. Name unknown.
void* FindPowerArmorUnwearablesConditionFunctor_UnequipAllFound(char* object)
{
    void* self = object;
    return BSTArray_ForEach_16(object + 0x10, &self);
}
}   // namespace f4m_1409dd040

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

// @f4 0x1409dd060
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::begin   bstarray.inl:286
namespace f4m_1409dd070 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* BSTArray_begin(SourceStruct* self, uint64_t* dest)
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
}   // namespace f4m_1409dd070

// @f4 0x1409dd080
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::begin   bstarray.inl:286
namespace f4m_1409dd090 {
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
}   // namespace f4m_1409dd090

// @f4 0x1409dd0a0
// BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_1409dd0b0 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1409dd0b0 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_begin_3(Owner_1409dd0b0* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1409dd0b0

// @f4 0x1409dd0c0
// BSTArray<TESObjectARMO *,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1409dd0d0 {
// Private stand-in type for BSTArray_end (Q5 debt until shared headers land).
struct Container {
    char pad0000[8];
    void** items;              // 0x08
    char pad0010[8];
    unsigned int count;        // 0x18
};

// Copies a pointer to the selected element slot (or null when the container
// is empty) into the caller's slot, and returns that slot.
void** BSTArray_end(Container* self, void** out)
{
    if (self->count == 0) {
        *out = NULL;
        return out;
    }

    *out = self->items + self->count;
    return out;
}
}   // namespace f4m_1409dd0d0

// @f4 0x1409dd0f0
// BSTArray<BSTTuple<TESObjectARMO *,unsigned int>,BSScrapArrayAllocator>::end   bstarray.inl:308
namespace f4m_1409dd100 {
// 16-byte array element.
struct PairEntry
{
    uint64_t first;
    uint64_t second;
};

// Iterator over the entries.
struct PairIterator
{
    PairIterator(PairEntry* entry) : entry(entry) {}

    PairEntry* entry;
};

// Array of entries held after a header.
struct PairArray
{
    uint64_t header;
    PairEntry* data;  // 0x08
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;    // 0x18

    PairIterator BSTArray_end_2() const;
};

// Returns the end iterator; an empty array yields a null one.
PairIterator PairArray::BSTArray_end_2() const
{
    return PairIterator(size == 0 ? 0 : data + size);
}
}   // namespace f4m_1409dd100

// @f4 0x1409dd120
// BSTArray<Explosion::ExplodedLimb,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_1409dd130 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end_3(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = (uint64_t)count * 3;
        uint64_t base = self->unk_0x00;
        *dest = base + (offset * 8);
    }

    return dest;
}
}   // namespace f4m_1409dd130

// @f4 0x1409dd150
// std::numeric_limits<unsigned char>::max   limits:437
namespace f4m_1409dd160 {
char std_numeric_limits_max()
{
    return -1;
}
}   // namespace f4m_1409dd160

// @f4 0x142a74230
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a74240 {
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
}   // namespace f4m_142a74240

// @f4 0x142a74260
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a74270 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a74270

// @f4 0x142a74270
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a74280 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a74280()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a74280

// @f4 0x142a742c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a742d0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a742d0

// @f4 0x142a742d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a742e0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a742e0

// @f4 0x142a742e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a742f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a742f0

// @f4 0x142a742f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a74300 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a74300

// @f4 0x142a74300
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a74310 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a74310

// @f4 0x142a74310
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a74320 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_6;

void init_MaxKeyValue_6()
{
    atexit_f(&destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a74320

// @f4 0x142a74320
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a74330 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a74330

// @f4 0x142a74340
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a74350 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a74350

// @f4 0x142a74360
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a74370 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a74370

// @f4 0x142a74370
// PowerArmor::`dynamic initializer for 'EventHandlerInstance''   powerarmor.cpp:1046
namespace f4m_142a74380 {
extern volatile uint32_t DAT_143758a0c;
extern volatile uint64_t DAT_143758a08;
extern uint32_t DAT_143758a10;
extern "C" void __cdecl PowerArmor_destroy_EventHandlerInstance();
extern "C" int __cdecl atexit(void (__cdecl* callback)());

// src: PC_PDB_2019 0x142a74380
// Initializes the PowerArmor event handler instance.
void PowerArmor_init_EventHandlerInstance()
{
    DAT_143758a0c = 0;
    (void)DAT_143758a08;
    DAT_143758a10 = 0;
    atexit(PowerArmor_destroy_EventHandlerInstance);
}
}   // namespace f4m_142a74380

// @f4 0x142a743a0
// `anonymous namespace'::`dynamic initializer for 'LoadWatcher''   powerarmor.cpp:156
namespace f4m_142a743b0 {
extern unsigned char DAT_143758940[];
void MainStatus_RegisterForStageEvents(void*);
void atexit_f(void (*)());
void destroy_LoadWatcher();

void init_LoadWatcher()
{
    MainStatus_RegisterForStageEvents(DAT_143758940);
    atexit_f(destroy_LoadWatcher);
}
}   // namespace f4m_142a743b0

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

// @f4 0x142a74480
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a74490 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a74490

// @f4 0x142a744a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a744b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a744b0

// @f4 0x142a744c0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a744d0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a744d0

// @f4 0x142a747f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a74800 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a74800

// @f4 0x142a74810
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a74820 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a74820

// @f4 0x142a74830
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a74840 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a5f644;
extern float DAT_145a5f648;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a5f644 = fBS2HkScaleSC_f;
	DAT_145a5f648 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a74840

// @f4 0x142a74860
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a74870 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a5f634;
extern float DAT_145a5f638;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a5f634 = fHk2BSScaleSC;
	DAT_145a5f638 = fHk2BSScaleSC;
}
}   // namespace f4m_142a74870

// @f4 0x142bc63b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc63c0 {
class FUN_142bc63c0_Counter {
public:
    virtual void Unknown00();
    virtual void Destroy();
    uint32_t refCount;
};

struct FUN_142bc63c0_Slot {
    FUN_142bc63c0_Counter* object;
    void* reserved;
};

extern FUN_142bc63c0_Slot DAT_1458cd038[1];

// Exit-time destructor of a global array of two million smart pointers, released from the last element to the first.
void destroy_HandleEntries()
{
    int index = 0x1fffff;
    FUN_142bc63c0_Slot* slot = DAT_1458cd038;
    do {
        --slot;
        FUN_142bc63c0_Counter* object = slot->object;
        if (object && (_InterlockedDecrement((long*)&object->refCount) & 0x3ff) == 0) {
            object->Destroy();
        }
    } while (--index >= 0);
}
}   // namespace f4m_142bc63c0

// @f4 0x142bc6410
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc6420 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc6420

// @f4 0x142bc6420
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc6430 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc6430

// @f4 0x142bc6430
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc6440 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc6440

// @f4 0x142bc6440
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bc6450 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc6450

// @f4 0x142bc6450
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc6460 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_11()
{
}
}   // namespace f4m_142bc6460

// @f4 0x142bc6460
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc6470 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_12()
{
}
}   // namespace f4m_142bc6470

// @f4 0x142bc6470
// PowerArmor::`dynamic atexit destructor for 'EventHandlerInstance''
namespace f4m_142bc6480 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d11070[];
extern unsigned char DAT_142d11210[];
extern unsigned char DAT_142d11228[];
extern void* PowerArmor_EventHandlerInstance;
extern void* DAT_1437589f8;
extern void* DAT_143758a00;

void* PowerArmor_destroy_EventHandlerInstance()
{
    DAT_143758a00 = DAT_142d11228;
    DAT_1437589f8 = DAT_142d11210;
    PowerArmor_EventHandlerInstance = DAT_142d11070;
    return DAT_142d11070;
}
}   // namespace f4m_142bc6480

// @f4 0x142bc64a0
// `anonymous namespace'::`dynamic atexit destructor for 'LoadWatcher''
namespace f4m_142bc64b0 {
extern void* DAT_143758940;
extern void* DAT_142d110c0[];
extern void* DAT_142c4df38[];
void MainStatus_UnregisterForStageEvents(void* apThis);

void destroy_LoadWatcher()
{
	DAT_143758940 = DAT_142d110c0;
	MainStatus_UnregisterForStageEvents(&DAT_143758940);
	DAT_143758940 = DAT_142c4df38;
}
}   // namespace f4m_142bc64b0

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

// @f4 0x142bc6560
// `PowerArmor::SwitchToPowerArmor'::`102'::`dynamic atexit destructor for 'camTarget''
namespace f4m_142bc6570 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char camTarget_f;
void BSFixedString_dtor(void *object);

void SwitchToPowerArmor_102_destroy_camTarget() { BSFixedString_dtor(&camTarget_f); }
}   // namespace f4m_142bc6570

// @f4 0x142bc6570
// `PowerArmor::SwitchToPowerArmor'::`126'::`dynamic atexit destructor for 'camTarget''
namespace f4m_142bc6580 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char camTarget_2;
void BSFixedString_dtor(void *object);

void SwitchToPowerArmor_126_destroy_camTarget() { BSFixedString_dtor(&camTarget_2); }
}   // namespace f4m_142bc6580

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
