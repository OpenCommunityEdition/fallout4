#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include "TESObjectREFR.h"
#include <atomic>
#include "BaseFormComponent.h"
#include "NiPoint3.h"

// @f4 0x140e1b9a0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e1b9b0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1b9b0

// @f4 0x140e1b9f0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e1ba00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140e1ba00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140e1ba00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140e1ba00* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140e1ba00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140e1ba00** item)
{
    EntryManager140e1ba00* manager = DAT_1458cd0a0;
    Entry140e1ba00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140e1ba00

// @f4 0x140e1ba40
// ObjectEquipParams::SaveGame   actorequipmanager.cpp:62
namespace f4m_140e1ba50 {
struct Object_140e1ba50
{
    uint32_t unk00;
    uint32_t unk04;
    void*    unk08;
    void*    unk10;
    uint8_t  unk18;
    uint8_t  unk19;
    uint8_t  unk1a;
    uint8_t  unk1b;
    uint8_t  unk1c;
    uint8_t  unk1d;
};

void BGSSaveGameBuffer_SaveFormID(void* writer, const void* value, bool flag);
void BGSSaveGameBuffer_ExpandBuffer(void* writer, uint32_t size);

struct Writer_140e1ba50
{
    uint32_t unk00;
    uint32_t unk04;
    uint8_t* data;      
    uint32_t capacity;  
    uint32_t used;      
};

inline void WriterU32_140e1ba50(Writer_140e1ba50* writer, uint32_t value)
{
    uint32_t end = writer->used + 4;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    *(uint32_t*)&writer->data[writer->used] = value;
    writer->used = end;
}

inline void WriterByte_140e1ba50(Writer_140e1ba50* writer, uint8_t value)
{
    uint32_t end = writer->used + 1;
    if (end > writer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(writer, end);

    writer->data[writer->used] = value;
    writer->used = end;
}

void ObjectEquipParams_SaveGame(Object_140e1ba50* location, Writer_140e1ba50* writer)
{
    WriterU32_140e1ba50(writer, location->unk04);
    BGSSaveGameBuffer_SaveFormID(writer, location->unk08, false);
    BGSSaveGameBuffer_SaveFormID(writer, location->unk10, false);
    WriterByte_140e1ba50(writer, location->unk18);
    WriterByte_140e1ba50(writer, location->unk19);
    WriterByte_140e1ba50(writer, location->unk1a);
    WriterByte_140e1ba50(writer, location->unk1b);
    WriterByte_140e1ba50(writer, location->unk1d);
}
}   // namespace f4m_140e1ba50

// @f4 0x140e1bb70
// ObjectEquipParams::LoadGame   actorequipmanager.cpp:77
namespace f4m_140e1bb80 {
class BGSEquipSlot:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);};struct Object{unsigned f0,f4;BGSEquipSlot* p8;BGSEquipSlot* p10;unsigned char f18,f19,f1a,f1b,f1c,f1d;void ObjectEquipParams_LoadGame(Buffer*);};
BGSEquipSlot* ReadSlot(Buffer*b){unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);return dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(id));}
void Object::ObjectEquipParams_LoadGame(Buffer*b){b->BGSLoadGameBuffer_LoadDataEndian(&f4,4,4);p8=ReadSlot(b);p10=ReadSlot(b);b->BGSLoadGameBuffer_LoadDataEndian(&f18,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f19,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f1a,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f1b,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f1d,1,1);}
}   // namespace f4m_140e1bb80

// @f4 0x140e1bf70
// ActorEquipManager::EquipSpell   actorequipmanager.cpp:264
namespace f4m_140e1bf80 {
class TESForm;
class Actor;
class SpellItem;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int flags);
    volatile long refCount;

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;

    void BGSObjectInstance_ctor(TESForm* apObject, TBO_InstanceData* apData) throw();
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apData) throw() { BGSObjectInstance_ctor(apObject, apData); }
    ~BGSObjectInstance()
    {
        if (spInstanceData)
            spInstanceData->DecRef();
    }
};

struct MagicEquipParams
{
    const BGSEquipSlot* pEquipSlot;
    bool bQueueEquip;
    bool bForceEquip;
};

class ActorEquipManager
{
public:
    bool EquipSpell(Actor* apActor, SpellItem* apSpell, BGSEquipSlot const* apSlot);

protected:
    const BGSEquipSlot* GetDesiredEquipSlot(Actor* apActor, const BGSObjectInstance& arObject) throw();
    template <class T, class P>
    bool Equip(Actor* apActor, T apItem, P& arParams) throw();
};

// src: PC_PDB_2019 0x140e1bf80
bool ActorEquipManager::EquipSpell(Actor* apActor, SpellItem* apSpell, BGSEquipSlot const* apSlot)
{
    if (!apActor || !apSpell)
        return true;
    const BGSEquipSlot* slot = apSlot ? apSlot : GetDesiredEquipSlot(apActor, BGSObjectInstance((TESForm*)apSpell, 0));
    MagicEquipParams params;
    params.pEquipSlot = slot;
    params.bQueueEquip = false;
    params.bForceEquip = false;
    return Equip<SpellItem*, MagicEquipParams>(apActor, apSpell, params);
}
}   // namespace f4m_140e1bf80

// @f4 0x140e1c030
// ActorEquipManager::EquipSpell   actorequipmanager.cpp:282
namespace f4m_140e1c040 {
extern "C" void* Actor_GetMagicEquipSlot(void* self, uint32_t arg);
extern "C" bool ActorEquipManager_EquipSpell(void* self, void* a, void* b, void* c);

extern "C" bool ActorEquipManager_EquipSpell_2(void* self, void* a, void* b, uint32_t arg)
{
    if (a == nullptr || b == nullptr) {
        return true;
    }
    void* r = Actor_GetMagicEquipSlot(a, arg);
    return ActorEquipManager_EquipSpell(self, a, b, r);
}
}   // namespace f4m_140e1c040

// @f4 0x140e1c320
// ActorEquipManager::UnequipSpell   actorequipmanager.cpp:361
namespace f4m_140e1c330 {
extern "C" void* Actor_GetMagicEquipSlot(void* self, uint32_t index);
extern "C" void ActorEquipManager_UnequipSpell(void* self, void* a, void* b, void* c);

extern "C" void ActorEquipManager_UnequipSpell_2(void* self, void* rdx, void* r8, uint32_t r9d)
{
    if (rdx == nullptr) {
        return;
    }
    if (r8 != nullptr) {
        void* rax = Actor_GetMagicEquipSlot(rdx, r9d);
        ActorEquipManager_UnequipSpell(self, rdx, r8, rax);
    }
}
}   // namespace f4m_140e1c330

// @f4 0x140e1c5d0
// ActorEquipManager::UnequipItem   actorequipmanager.cpp:401
namespace f4m_140e1c5e0 {
struct Arg2;
struct Type1_0;

struct Arg2
{
	Type1_0* p0;
	char pad08[0x8];
	unsigned __int64 u10;
};

struct Type1_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

void ActorEquipManager_UnequipSpell(unsigned __int64, unsigned __int64, Type1_0*, unsigned __int64);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, Arg2*, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

void ActorEquipManager_UnequipItem(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned int auiArg3)
{
	if (auiArg1)
	{
	Type1_0* v0 = apArg2->p0;
	if (apArg2->p0->u1a == 0x19)
	{
	unsigned __int64 v1 = apArg2->u10;
	ActorEquipManager_UnequipSpell(auiArg0, auiArg1, v0, apArg2->u10);
	return;
	}
	unsigned __int64 v2 = apArg2->u10;
	ActorEquipManager_UnequipObject(auiArg0, auiArg1, apArg2, (unsigned int)auiArg3 | 0xffffffff, apArg2->u10, 0xffffffff, (unsigned char)auiArg3, 1, 0, 0, 0);
	}
}
}   // namespace f4m_140e1c5e0

// @f4 0x140e1c640
// ActorEquipManager::UnequipItems   actorequipmanager.cpp:416
namespace f4m_140e1c650 {
extern "C" void BSTArray_ForEach(void* self, void* args);

extern "C" void ActorEquipManager_UnequipItems(void* self, void* a2, void* a3, uint8_t a4)
{
    void* args[3];
    args[0] = self;
    args[1] = &a2;
    args[2] = &a4;
    BSTArray_ForEach(a3, args);
}
}   // namespace f4m_140e1c650

// @f4 0x140e1cbb0
// ActorEquipManager::ToggleEquipSpell   actorequipmanager.cpp:588
namespace f4m_140e1cbc0 {
struct Arg1;
struct Localm18;
class Type2_8;

struct Arg1
{
	char pad00[0x3e8];
	unsigned __int64 a3e8[1];
};

struct Localm18
{
	char pad00[0x8];
	Type2_8* p8;
};

class Type2_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void BGSObjectInstance_ctor(void*, unsigned __int64, unsigned int);
unsigned __int64 ActorEquipManager_GetDesiredEquipSlot(unsigned __int64, Arg1*, void*);
unsigned int Actor_GetMagicCastingSource(Arg1*, unsigned __int64);
unsigned __int64 Actor_GetSelectedSpellPower(Arg1*);
void ActorEquipManager_EquipSpell(unsigned __int64, Arg1*, unsigned __int64, unsigned __int64);
void ActorEquipManager_UnequipSpell(unsigned __int64, Arg1*, unsigned __int64, unsigned __int64);

void ActorEquipManager_ToggleEquipSpell(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Localm18 kLocalm18;
	unsigned __int64 v1;
	v1 = auiArg3;
	if (!auiArg3)
	{
	BGSObjectInstance_ctor(&kLocalm18, auiArg2, 0);
	unsigned __int64 r1 = ActorEquipManager_GetDesiredEquipSlot(auiArg0, apArg1, &kLocalm18);
	Type2_8* v0 = (Type2_8*)kLocalm18.p8;
	if (v0)
	{
	if (!_InterlockedDecrement(&v0->u8))
	{
	v0->V0(1);
	}
	}
	v1 = r1;
	}
	unsigned int r3 = Actor_GetMagicCastingSource(apArg1, v1);
	if (apArg1->a3e8[(int)((unsigned int)r3)] != auiArg2)
	{
	unsigned __int64 r4 = Actor_GetSelectedSpellPower(apArg1);
	if (r4 != auiArg2)
	{
	ActorEquipManager_EquipSpell(auiArg0, apArg1, auiArg2, v1);
	return;
	}
	}
	ActorEquipManager_UnequipSpell(auiArg0, apArg1, auiArg2, v1);
}
}   // namespace f4m_140e1cbc0

// @f4 0x140e1cc80
// ActorEquipManager::IsSlotCurrentlyBeingReplaced   actorequipmanager.cpp:130
namespace f4m_140e1cc90 {
// src: PC_PDB_2019 0x140e1cc90

class TESForm;
class TBO_InstanceData;
class BGSEquipSlot;

class BGSEquipType
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual BGSEquipSlot const* GetEquipSlot(TBO_InstanceData const* apData);

    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);
};

class BGSEquipSlot
{
public:
    bool CheckForSlotConflict(BGSEquipSlot const* apOther) const;
};

extern "C" __declspec(thread) BGSEquipSlot const* DAT_146a8c8c8;

class ActorEquipManager
{
public:
    bool IsSlotCurrentlyBeingReplaced(TESForm* apForm, TBO_InstanceData const* apData) const;
};

// src: PC_PDB_2019 0x140e1cc90
bool ActorEquipManager::IsSlotCurrentlyBeingReplaced(TESForm* apForm, TBO_InstanceData const* apData) const
{
    BGSEquipType* pEquipType = BGSEquipType::GetFormAsEquipType(apForm);
    BGSEquipSlot const* pSlot = pEquipType ? pEquipType->GetEquipSlot(apData) : nullptr;

    if (DAT_146a8c8c8 && DAT_146a8c8c8->CheckForSlotConflict(pSlot))
        return true;

    return false;
}
}   // namespace f4m_140e1cc90

// @f4 0x140e1ccf0
// ActorEquipManager::CanEquip   actorequipmanager.cpp:960
namespace f4m_140e1cd00 {
class Actor;
class ActorValueInfo;
class BGSKeyword;
class ExtraDataList;
class TBO_InstanceData;

class TESForm {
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
  virtual void Unk0A();
  virtual void Unk0B();
  virtual void Unk0C();
  virtual void Unk0D();
  virtual void Unk0E();
  virtual void Unk0F();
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
  virtual void Unk1A();
  virtual void Unk1B();
  virtual void Unk1C();
  virtual void Unk1D();
  virtual void Unk1E();
  virtual void Unk1F();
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
  virtual void Unk2A();
  virtual void Unk2B();
  virtual void Unk2C();
  virtual void Unk2D();
  virtual void Unk2E();
  virtual void Unk2F();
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
  virtual void Unk3A();
  virtual void Unk3B();
  virtual void Unk3C();
  virtual void Unk3D();
  virtual void Unk3E();
  virtual void Unk3F();
  virtual void Unk40();
  virtual void Unk41();
  virtual void Unk42();
  virtual void Unk43();
  virtual void Unk44();
  virtual void Unk45();
  virtual void Unk46();
  virtual void Unk47();
  virtual void Unk48();
  virtual void Unk49();
  virtual void Unk4A();
  virtual void Unk4B();
  virtual void Unk4C();
  virtual void Unk4D();
  virtual void Unk4E();
  virtual void Unk4F();
  virtual void Unk50();
  virtual void Unk51();
  virtual void Unk52();
  virtual void Unk53();
  virtual void Unk54();
  virtual void Unk55();
  virtual void Unk56();
  virtual const TBO_InstanceData *GetBaseInstanceData() const;
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  int GetFormType() const { return formType; }
  bool IsFlag7() const { return (formFlags >> 7) & 1; }
};
class TESBoundObject : public TESForm {};

template <class T> static inline T *FormCast(TESForm *apForm) {
  return apForm && apForm->GetFormType() == T::kTypeID ? static_cast<T *>(apForm) : 0;
}

class TESObjectARMO : public TESBoundObject {
public:
  enum { kTypeID = 0x1d };
  bool Protects(const ActorValueInfo &arCondition, bool abOnly) const throw();
};
class TESObjectMISC : public TESBoundObject {
public:
  enum { kTypeID = 0x23 };
};
class TESObjectWEAP : public TESBoundObject {
public:
  enum { kTypeID = 0x2b };
  class InstanceData {
  public:
    char data[0x137];
    signed char type;
  };
};

class BGSKeywordForm {
public:
  static BGSKeywordForm *GetFormAsKeywordForm(TESForm *apForm) throw();
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    void *vtable;
    long refCount;
    Stack *nextStack;
    ExtraDataList *extra;
    unsigned count;
    unsigned short flags;
    bool IsEquipped() const { return (flags >> 3) & 1; }
    bool HasKeyword(const BGSKeyword *apKeyword,
                    const BGSKeywordForm *apBaseKeywords) const throw();
  };
  TESBoundObject *object;
  Stack *stackData;
  const Stack *GetStackAt(unsigned auiIndex) const throw();
};

class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned &arHandleID) const
      throw();
};

class InventoryInterface {
public:
  class Handle {
  public:
    unsigned id;
  };
};

namespace PowerArmor {
bool QActorInPowerArmor(const Actor &arActor) throw();
const ActorValueInfo *GetInternalHeadCondition(Actor &arActor) throw();
}
namespace ActorUtils {
bool IsIncorrectHealObject(const TESBoundObject &arItemToEquip,
                           const Actor &arActor) throw();
}
extern BGSKeyword *PowerArmor_GetArmorKeyword() throw();
extern bool ExtraDataList_IsBroken(const ExtraDataList *) throw();

extern BGSInventoryInterface *DAT_1458d4980;
extern Actor *TESObjectREFR_pPlayerRefr;
extern BGSKeyword *DAT_1459dc600;

class ActorEquipManager {
public:
  enum CanEquipResult {
    kOK,
    kFail,
    kMiscFlagged,
    kNeedPowerArmor,
    kPowerArmorBlocked,
    kEquipped,
    kBroken,
    kKeyword
  };
  CanEquipResult CanEquip(Actor &arActor,
                          const InventoryInterface::Handle &arhItem,
                          unsigned auiStackID);
};

// src: PC_PDB_2019 0x140e1cd00
ActorEquipManager::CanEquipResult
ActorEquipManager::CanEquip(Actor &arActor,
                            const InventoryInterface::Handle &arhItem,
                            unsigned auiStackID) {
  CanEquipResult result = kOK;
  const BGSInventoryItem *item = DAT_1458d4980->RequestInventoryItem(arhItem.id);
  if (item) {
    const BGSInventoryItem::Stack *stack = item->GetStackAt(auiStackID);
    if (stack && item->object && item->object->GetFormType() != 0x2c) {
      BGSKeywordForm *keywords = BGSKeywordForm::GetFormAsKeywordForm(item->object);
      bool inPowerArmor = PowerArmor::QActorInPowerArmor(arActor);
      if (stack->IsEquipped())
        result = kEquipped;
      else if (ExtraDataList_IsBroken(stack->extra))
        result = kBroken;
      else if (&arActor == TESObjectREFR_pPlayerRefr &&
               stack->HasKeyword(DAT_1459dc600, keywords))
        result = kKeyword;
      TESBoundObject *object = item->object;
      switch (item->object->GetFormType()) {
      case 0x1d: {
        TESObjectARMO *armor = FormCast<TESObjectARMO>(object);
        bool isFrame = stack->HasKeyword(PowerArmor_GetArmorKeyword(), keywords);
        if (!inPowerArmor) {
          if (isFrame)
            result = kNeedPowerArmor;
        } else if (!isFrame) {
          const ActorValueInfo *head = PowerArmor::GetInternalHeadCondition(arActor);
          if (head && armor->Protects(*head, true))
            result = kOK;
          else
            result = kPowerArmorBlocked;
        }
        break;
      }
      case 0x23: {
        TESObjectMISC *misc = FormCast<TESObjectMISC>(object);
        if (misc->GetFormType() == 0x23 && misc->IsFlag7())
          result = kMiscFlagged;
        break;
      }
      case 0x2b: {
        TESObjectWEAP *weapon = FormCast<TESObjectWEAP>(object);
        const TESObjectWEAP::InstanceData *data =
            reinterpret_cast<const TESObjectWEAP::InstanceData *>(
                weapon->GetBaseInstanceData());
        if (inPowerArmor && data && (data->type == -1 || data->type == 0))
          result = kPowerArmorBlocked;
        break;
      }
      case 0x30:
        if (ActorUtils::IsIncorrectHealObject(*object, arActor))
          result = kFail;
        break;
      }
    } else
      result = kFail;
  } else
    result = kFail;
  return result;
}
}   // namespace f4m_140e1cd00

// @f4 0x140e1ced0
// ActorEquipManager::GetDesiredEquipSlot   actorequipmanager.cpp:606
namespace f4m_140e1cee0 {
enum BIPED_OBJECT { BIPED_OBJECT_NONE = -1 };

namespace MagicSystem {
enum SpellType { kSpell, kDisease, kPower, kLesserPower };
enum CastingSource { kLeftHand, kRightHand, kOther, kInstant };
}

enum ENUM_FORM_ID { SPEL = 0x19, SCRL = 0x1a, ARMO = 0x1d, WEAP = 0x2b };

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData() throw();
    long refCount;
};

class TESForm {
public:
    virtual void Unk00() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
    virtual void Unk07() throw();
    virtual void Unk08() throw();
    virtual void Unk09() throw();
    virtual void Unk0A() throw();
    virtual void Unk0B() throw();
    virtual void Unk0C() throw();
    virtual void Unk0D() throw();
    virtual void Unk0E() throw();
    virtual void Unk0F() throw();
    virtual void Unk10() throw();
    virtual void Unk11() throw();
    virtual void Unk12() throw();
    virtual void Unk13() throw();
    virtual void Unk14() throw();
    virtual void Unk15() throw();
    virtual void Unk16() throw();
    virtual void Unk17() throw();
    virtual void Unk18() throw();
    virtual void Unk19() throw();
    virtual void Unk1A() throw();
    virtual void Unk1B() throw();
    virtual void Unk1C() throw();
    virtual void Unk1D() throw();
    virtual void Unk1E() throw();
    virtual void Unk1F() throw();
    virtual void Unk20() throw();
    virtual void Unk21() throw();
    virtual void Unk22() throw();
    virtual void Unk23() throw();
    virtual void Unk24() throw();
    virtual void Unk25() throw();
    virtual void Unk26() throw();
    virtual void Unk27() throw();
    virtual void Unk28() throw();
    virtual void Unk29() throw();
    virtual void Unk2A() throw();
    virtual void Unk2B() throw();
    virtual void Unk2C() throw();
    virtual void Unk2D() throw();
    virtual void Unk2E() throw();
    virtual void Unk2F() throw();
    virtual void Unk30() throw();
    virtual void Unk31() throw();
    virtual void Unk32() throw();
    virtual void Unk33() throw();
    virtual void Unk34() throw();
    virtual void Unk35() throw();
    virtual void Unk36() throw();
    virtual void Unk37() throw();
    virtual void Unk38() throw();
    virtual void Unk39() throw();
    virtual void Unk3A() throw();
    virtual void Unk3B() throw();
    virtual void Unk3C() throw();
    virtual void Unk3D() throw();
    virtual void Unk3E() throw();
    virtual void Unk3F() throw();
    virtual void Unk40() throw();
    virtual void Unk41() throw();
    virtual void Unk42() throw();
    virtual void Unk43() throw();
    virtual void Unk44() throw();
    virtual void Unk45() throw();
    virtual void Unk46() throw();
    virtual void Unk47() throw();
    virtual void Unk48() throw();
    virtual void Unk49() throw();
    virtual void Unk4A() throw();
    virtual void Unk4B() throw();
    virtual void Unk4C() throw();
    virtual void Unk4D() throw();
    virtual void Unk4E() throw();
    virtual void Unk4F() throw();
    virtual void Unk50() throw();
    virtual void Unk51() throw();
    virtual void Unk52() throw();
    virtual void Unk53() throw();
    virtual void Unk54() throw();
    virtual void Unk55() throw();
    virtual void Unk56() throw();
    virtual void Unk57() throw();
    virtual void Unk58() throw();
    virtual void Unk59() throw();
    virtual void Unk5A() throw();
    virtual void Unk5B() throw();
    virtual void Unk5C() throw();
    virtual void Unk5D() throw();
    virtual void Unk5E() throw();
    virtual void Unk5F() throw();
    virtual void Unk60() throw();
    virtual void Unk61() throw();
    virtual void Unk62() throw();
    virtual void Unk63() throw();
    virtual void Unk64() throw();
    virtual void Unk65() throw();
    virtual void Unk66() throw();
    ENUM_FORM_ID GetFormType() const throw() { return static_cast<ENUM_FORM_ID>(formType); }

    void *sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class MagicItem : public TESForm {
public:
    virtual MagicSystem::SpellType GetSpellType() const throw();
};
class SpellItem : public MagicItem {};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent() throw();
    virtual void Unk01() throw();
    virtual void Unk02() throw();
    virtual void Unk03() throw();
    virtual void Unk04() throw();
    virtual void Unk05() throw();
    virtual void Unk06() throw();
};

class BGSEquipSlot : public TESForm {
public:
    struct ParentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
        BGSEquipSlot *operator[](unsigned int auiIndex) const throw() { return static_cast<BGSEquipSlot **>(data)[auiIndex]; }
    };
    ParentArray ParentSlotsA;
    unsigned int uiFlags;
};

class BGSEquipType : public BaseFormComponent {
public:
    virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *apData) const throw();
    static BGSEquipSlot *GetEquipSlotForForm(TESForm *apForm, const TBO_InstanceData *apData) throw();
    BGSEquipSlot *pEquipSlot;
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool TestBodyPartByIndex(BIPED_OBJECT aeIndex) const throw();
};

class TESObjectWEAPPrefix : public TESForm {
    char pad20[0xf0 - 0x20];
};
class TESObjectWEAP : public TESObjectWEAPPrefix, public BGSEquipType {};

class TESObjectARMOPrefix : public TESForm {
    char pad20[0x1e0 - 0x20];
};
class TESObjectARMO : public TESObjectARMOPrefix, public BGSBipedObjectForm {};

class BGSObjectInstance {
public:
    TESForm *pObject;
    TBO_InstanceData *spInstanceData;
    BGSObjectInstance(const BGSObjectInstance &) throw();
    ~BGSObjectInstance() throw() {
        TBO_InstanceData *pdata = spInstanceData;
        if (pdata && _InterlockedDecrement(&pdata->refCount) == 0)
            delete pdata;
    }
};

class AIProcess {
public:
    BGSObjectInstance GetEquippedItem(const BGSEquipSlot *apSlot) const throw();
};

class TESObjectREFR {
public:
    char refrData[0x300];
};
extern BIPED_OBJECT TESObjectREFR_GetShieldObject(TESObjectREFR *self) throw();

class Actor : public TESObjectREFR {
public:
    const BGSEquipSlot *GetMagicEquipSlot(MagicSystem::CastingSource aeSource) const throw();
    AIProcess *currentProcess;
};

class ActorEquipManager {
protected:
    const BGSEquipSlot *GetDesiredEquipSlot(Actor *apEquipper, const BGSObjectInstance &arItem);
};

// src: PC_PDB_2019 0x140e1cee0
const BGSEquipSlot *ActorEquipManager::GetDesiredEquipSlot(Actor *apEquipper, const BGSObjectInstance &arItem) {
    const BGSEquipSlot *pSlot = 0;
    switch (arItem.pObject->GetFormType()) {
    case WEAP:
        pSlot = static_cast<TESObjectWEAP *>(arItem.pObject)->GetEquipSlot(arItem.spInstanceData);
        break;
    case ARMO: {
        BIPED_OBJECT ePipboy = TESObjectREFR_GetShieldObject(apEquipper);
        if (static_cast<TESObjectARMO *>(arItem.pObject)->TestBodyPartByIndex(ePipboy))
            pSlot = BGSEquipType::GetEquipSlotForForm(arItem.pObject, arItem.spInstanceData);
        break;
    }
    case SPEL:
        if (static_cast<SpellItem *>(arItem.pObject)->GetSpellType() == MagicSystem::kPower ||
            static_cast<SpellItem *>(arItem.pObject)->GetSpellType() == MagicSystem::kLesserPower) {
            pSlot = apEquipper->GetMagicEquipSlot(MagicSystem::kOther);
            if (pSlot)
                break;
        }
    case SCRL:
        pSlot = BGSEquipType::GetEquipSlotForForm(arItem.pObject, 0);
        if (pSlot->ParentSlotsA.size > 1 && !(pSlot->uiFlags & 1)) {
            const BGSEquipSlot *pEquipSlot = pSlot;
            bool bEmpty = false;
            for (int i = pEquipSlot->ParentSlotsA.size - 1; i >= 0; --i) {
                pSlot = pEquipSlot->ParentSlotsA[i];
                bEmpty = !apEquipper->currentProcess->GetEquippedItem(pSlot).pObject;
                if (bEmpty)
                    break;
            }
            if (!bEmpty || pSlot == pEquipSlot)
                pSlot = pEquipSlot->ParentSlotsA[pEquipSlot->ParentSlotsA.size - 1];
        }
        break;
    }
    return pSlot;
}
}   // namespace f4m_140e1cee0

// @f4 0x140e1d060
// ActorEquipManager::GetDesiredUnequipSlot   actorequipmanager.cpp:672
namespace f4m_140e1d070 {
uint64_t Actor_GetSelectedSpellPower(uint64_t);
uint64_t AIProcess_ForEachEquippedItem(uint64_t, uint64_t);
uint64_t Actor_GetMagicEquipSlot(uint64_t, uint32_t);

uint64_t ActorEquipManager_GetDesiredUnequipSlot(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    localState2 = 0;
    if (!(arg2 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
        if (!(value2 == 0)) {
            const uint64_t callResult1 = Actor_GetSelectedSpellPower(arg2);
            const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg3);
            if (!(callResult1 != value4)) {
                const uint64_t callResult2 = Actor_GetMagicEquipSlot(arg2, 2);
                return callResult2;
            }
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
            localState1.value2 = reinterpret_cast<uintptr_t>(&localState2);
            localState1.value1 = arg3;
            const uint64_t callResult2 = AIProcess_ForEachEquippedItem(value5, reinterpret_cast<uintptr_t>(&localState1));
            const uint64_t value9 = localState2;
            return value9;
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140e1d070

// @f4 0x140e1d0f0
// ActorEquipManager::UseObject   actorequipmanager.cpp:151
namespace f4m_140e1d100 {
class TESForm;
class BGSKeyword;
class TBO_InstanceData;
class BSFixedString;

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static BGSKeywordForm* GetFormAsKeywordForm(TESForm* apForm);
};

class BGSObjectInstance
{
public:
    TESForm*          pObject;        // +0x00
    TBO_InstanceData* spInstanceData; // +0x08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

struct ObjectEquipParams
{
    uint32_t uiStackID;
    uint32_t uiNumber;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint8_t unk008[0x10];
};

class ActorState
{
public:
    virtual ~ActorState();
    friend class ActorEquipManager;
    uint64_t unk08;

protected:
    bool DoGetMoveModeBits(uint16_t auiBits) const;
};

class AIProcess;
class Actor;

enum DEFAULT_OBJECT
{
    DEFAULT_OBJECT_IDLE_USE_ITEM = 0x2b
};

class AIProcess
{
public:
    bool FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeIdle, TESBoundObject* apObject, TESObjectREFR* apTarget);
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint8_t    unk138[0x1c8];
    AIProcess* pCurrentProcess;  // +0x300
};

class PipboyManager
{
public:
    bool QPipboyActive() const;
    void PlayPipboyCloseAnim(bool abNoAnim);

    uint8_t  unk000[0x1a8];
    uint32_t unk1a8;              // +0x1a8
    uint8_t  unk1ac[0x4];
    TESForm* pItemToUse;          // +0x1b0
    uint8_t  unk1b8[0xe];
    bool     unk1c6;              // +0x1c6
    bool     unk1c7;              // +0x1c7
};

enum UI_MESSAGE_TYPE
{
    UI_MESSAGE_HIDE = 3
};

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& arMenu, UI_MESSAGE_TYPE aeType);
    static UIMessageQueue* GetSingleton();
};

namespace InterfaceStrings
{
    const BSFixedString& QFavoritesMenu();
}

class ActorEquipManager
{
public:
    bool UseObject(Actor* apActor, const BGSObjectInstanceT<TESBoundObject>& arObject, ObjectEquipParams&);
};

extern BGSKeyword*     DAT_1459dcd00;
extern Actor*          TESObjectREFR_pPlayerRefr;
extern PipboyManager*  DAT_1459d9dd0;
extern TESForm*        DAT_1459dcbb0;
extern UIMessageQueue* DAT_1458d0ac8;
inline UIMessageQueue* UIMessageQueue::GetSingleton() { return DAT_1458d0ac8; }

// src: PC_PDB_2019 0x140e1d100
bool ActorEquipManager::UseObject(Actor* apActor, const BGSObjectInstanceT<TESBoundObject>& arObject, ObjectEquipParams&)
{
    bool bUsed = false;
    if (apActor && !apActor->DoGetMoveModeBits(0x400))
    {
        BGSKeywordForm* pKeywordForm = BGSKeywordForm::GetFormAsKeywordForm(arObject.pObject);
        if (pKeywordForm && DAT_1459dcd00 && pKeywordForm->HasKeyword(DAT_1459dcd00, arObject.spInstanceData))
        {
            if (apActor == TESObjectREFR_pPlayerRefr &&
                (DAT_1459d9dd0->QPipboyActive() || DAT_1459d9dd0->unk1c6 || DAT_1459d9dd0->unk1c7 || DAT_1459d9dd0->unk1a8 != 0))
            {
                DAT_1459d9dd0->pItemToUse = arObject.pObject;
                bUsed = DAT_1459dcbb0 != arObject.pObject;
            }
            else
            {
                AIProcess* pProcess = apActor->pCurrentProcess;
                if (pProcess)
                    bUsed = pProcess->FindSpecialIdletoPlay(*apActor, DEFAULT_OBJECT_IDLE_USE_ITEM, (TESBoundObject*)arObject.pObject, 0);
            }

            if (bUsed && apActor == TESObjectREFR_pPlayerRefr)
            {
                DAT_1459d9dd0->PlayPipboyCloseAnim(false);
                UIMessageQueue::GetSingleton()->AddMessage(InterfaceStrings::QFavoritesMenu(), UI_MESSAGE_HIDE);
            }
        }
    }
    return bUsed;
}
}   // namespace f4m_140e1d100

// @f4 0x140e1d240
// ActorEquipManager::RestoreLastOneHandItem   actorequipmanager.cpp:928
namespace f4m_140e1d250 {
unsigned char TESObjectREFR_WearingObject(__int64, __int64, int);
int TESObjectREFR_GetInventoryObjectCount(__int64, __int64);
int TESObjectREFR_GetInventoryItemStack(__int64, __int64);
int Actor_GetMagicCastingSource(__int64, __int64);
void ActorEquipManager_EquipObject(__int64, __int64, __int64, int, int, __int64, unsigned char, unsigned char, unsigned char, unsigned char, unsigned char);
void ActorEquipManager_EquipSpell_2(__int64, __int64, __int64, int);

void ActorEquipManager_RestoreLastOneHandItem(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[1]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1017;
    __int64 v1026;
    __int64 v1027;
    unsigned int v1028;
    __int64 v1029;
    unsigned int v1043;
    __int64 v1044;
    unsigned char v1049;
    __int64 v1058;
    __int64 v1059;
    unsigned int v1060;
    unsigned int v1065;
    __int64 v1074;
    __int64 v1075;
    unsigned int v1080;
    unsigned int v1089;
    __int64 v1090;
    unsigned int v1091;
    __int64 v1092;
    __int64 v1093;
    unsigned int v1094;
    __int64 v1109;
    __int64 v1110;
    __int64 v1111;
    __int64 v1112;
    __int64 v_w_rsp;
    if ((__int64)(a1) != (__int64)0) {
        v1006 = (__int64)((__int64)(a1));
        v1007 = (__int64)(*(__int64*)((char*)((__int64)(a2))));
        v1008 = (__int64)((__int64)(a3));
        v1009 = (__int64)((__int64)(a2));
        v1010 = (__int64)((__int64)(a0));
        if (v1007 != (__int64)0) {
            if ((__int64)(a3) != (__int64)0) {
                if ((unsigned char)*(unsigned char*)((char*)(v1007) + 26) == (unsigned char)25) {
                    v1011 = (__int64)((__int64)(a3));
                    v1012 = (__int64)(v1006);
                    v1017 = (int)Actor_GetMagicCastingSource((__int64)(v1012), (__int64)(v1011));
                    v1026 = (__int64)(*(__int64*)((char*)(v1009)));
                    v1027 = (__int64)(v1006);
                    v1028 = (unsigned int)(v1017);
                    v1029 = (__int64)(v1010);
                    ActorEquipManager_EquipSpell_2((__int64)(v1029), (__int64)(v1027), (__int64)(v1026), (int)((int)(v1028)));
                    goto L140e1d337;
                }
                if ((__int64)*(__int64*)((char*)(v1006) + 248) != (__int64)0) {
                    v1043 = (unsigned int)((unsigned int)0);
                    v1044 = (__int64)(v1006);
                    v1049 = (unsigned char)TESObjectREFR_WearingObject((__int64)(v1044), (__int64)(v1007), (int)((int)(v1043)));
                    v1058 = (__int64)(*(__int64*)((char*)(v1009)));
                    v1059 = (__int64)(v1006);
                    v1060 = (unsigned int)(v1049);
                    v1065 = (int)TESObjectREFR_GetInventoryObjectCount((__int64)(v1059), (__int64)(v1058));
                    if ((int)(v1065) > (int)0) {
                        if ((unsigned char)(v1060) != (unsigned char)0) {
                            if ((int)(v1065) <= (int)1) goto L140e1d332;
                        }
                        v1074 = (__int64)(v1009);
                        v1075 = (__int64)(v1006);
                        v1080 = (int)TESObjectREFR_GetInventoryItemStack((__int64)(v1075), (__int64)(v1074));
                        v1089 = (unsigned int)((unsigned int)0);
                        v1090 = (__int64)(v1009);
                        v1091 = (unsigned int)((v1080 == (unsigned int)(-1)) ? v1089 : v1080);
                        v1092 = (__int64)(v1006);
                        v1093 = (__int64)(v1010);
                        v1094 = (unsigned int)(v1091);
                        ActorEquipManager_EquipObject((__int64)(v1093), (__int64)(v1092), (__int64)(v1090), (int)((int)(v1094)), (int)((int)1), (__int64)(v1008), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)1), (unsigned char)((unsigned char)(v1089)), (unsigned char)((unsigned char)(v1089)));
                    }
                    L140e1d332:;
                }
            }
        }
        L140e1d337:;
        v1109 = (__int64)((__int64)&lframe);
        v1110 = (__int64)(*(__int64*)((char*)(v1109) + 24));
        v1111 = (__int64)(*(__int64*)((char*)(v1109) + 32));
        v1112 = (__int64)(*(__int64*)((char*)(v1109) + 40));
        v_w_rsp = (__int64)(v1109);
    }
    return;
}
}   // namespace f4m_140e1d250

// @f4 0x140e1d360
// <lambda_78001456f873dda7d294c370389cc6ab>::operator()   aiprocess.h:1380
namespace f4m_140e1d370 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_78001456_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140e1d370

// @f4 0x140e1d390
// <lambda_3de4ed3c7048f1ecedd54a3132213561>::operator()   aiprocess.h:1395
namespace f4m_140e1d3a0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_3de4ed3c_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140e1d3a0

// @f4 0x140e1d400
// <lambda_cc268e977fe3c109bf528894bcc5ef68>::operator()   actorequipmanager.cpp:239
namespace f4m_140e1d410 {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t BGSInventoryItem_IsEquipped(uint64_t, uint64_t);

uint64_t lambda_cc268e97_op_call(uint64_t *argument1,int64_t *argument2)

{
  char value1;
  
  if (*argument2 == *(int64_t *)*argument1) {
    value1 = (char)(BGSInventoryItem_IsEquipped((uint64_t)(argument2),(uint64_t)(0)));
    if (value1 != '\0') {
      (*reinterpret_cast<const StoredCallback1*>((**(int64_t **)argument1[1] + 0x390)))((uint64_t)(*(int64_t **)argument1[1]), (uint64_t)(*(uint64_t *)*argument1), (uint64_t)(*(uint8_t *)argument1[2]));
      return 0;
    }
  }
  return 1;
}
}   // namespace f4m_140e1d410

// @f4 0x140e1d470
// <lambda_bcb6ee2783e570e3a180d305ddc71454>::operator()   actorequipmanager.cpp:387
namespace f4m_140e1d480 {
struct FUN_140e1d480_A;
struct FUN_140e1d480_Item
{
    uint8_t unk00[0x10];
    void*   value; // 0x10
};
bool TESObjectREFR_CanUnequipObject(FUN_140e1d480_A* a, FUN_140e1d480_Item* item, void* value);

// Reasoned: predicate; whether the item (with its value at 0x10) matches.
int32_t lambda_bcb6ee27_op_call(FUN_140e1d480_A*** a, FUN_140e1d480_Item* item)
{
    return TESObjectREFR_CanUnequipObject(**a, item, item->value) != 0;
}
}   // namespace f4m_140e1d480

// @f4 0x140e1d4c0
// <lambda_3a54c598a4e4d8e75ce2b864c256bedd>::operator()   actorequipmanager.cpp:417
namespace f4m_140e1d4d0 {
// addr: 0x140e1d4d0
// src: public symbols PC_PDB_2019 0x140e1d4d0 (lambda operator() taking arEquippedItem)

struct TESForm_140e1d4d0
{
    uint8_t pad00[0x1a];
    uint8_t formType;  // 0x1a
};

struct BGSObjectInstance_140e1d4d0
{
    TESForm_140e1d4d0* object;  // 0x00
    void* instanceData;         // 0x08
};

struct EquippedItem_140e1d4d0
{
    BGSObjectInstance_140e1d4d0 item;  // 0x00
    const void* equipSlot;             // 0x10
};

struct Closure_140e1d4d0
{
    void* equipManager;   // 0x00
    void** actor;         // 0x08
    bool* queueUnequip;   // 0x10
};

enum ForEachResult_140e1d4d0
{
    kStop_140e1d4d0 = 0,
    kContinue_140e1d4d0 = 1
};

// ActorEquipManager::UnequipSpell
extern void ActorEquipManager_UnequipSpell(void* equipManager, void* actor, void* spell, const void* slot);
// ActorEquipManager::UnequipObject
extern bool ActorEquipManager_UnequipObject(void* equipManager, void* actor, const BGSObjectInstance_140e1d4d0& object, uint32_t number, const void* slot, uint32_t stackID, bool queueUnequip, bool forceUnequip, bool playSounds, bool applyNow, const void* slotBeingReplaced);

ForEachResult_140e1d4d0 lambda_3a54c598_op_call(const Closure_140e1d4d0* closure, const EquippedItem_140e1d4d0& arEquippedItem)
{
    bool queueUnequip = *closure->queueUnequip;
    void* actor = *closure->actor;
    void* equipManager = closure->equipManager;
    if (actor) {
        if (arEquippedItem.item.object->formType == 0x19) {
            ActorEquipManager_UnequipSpell(equipManager, actor, arEquippedItem.item.object, arEquippedItem.equipSlot);
        } else {
            ActorEquipManager_UnequipObject(equipManager, actor, arEquippedItem.item, 0xffffffff, arEquippedItem.equipSlot, 0xffffffff, queueUnequip, true, false, false, 0);
        }
    }
    return kContinue_140e1d4d0;
}
}   // namespace f4m_140e1d4d0

// @f4 0x140e1d570
// <lambda_33b29fccd4d8259b65014aaecc8038b8>::operator()   actorequipmanager.cpp:482
namespace f4m_140e1d580 {
// The object holding the pointer-to-pointer and the counter pointer.  src: reasoned name
struct Object
{
    void** field0;   // +0x00
    int*   field8;   // +0x08
};

// Tests the argument against the stored pointer.  src: reasoned name
extern "C" bool BGSInventoryItem_Stack_op_equals(void* arg2, void* p);

// Returns the negated result and counts failures.  src: reasoned name
int lambda_33b29fcc_op_call(Object* self, void* arg2)
{
    void* p = *self->field0;
    bool ok = BGSInventoryItem_Stack_op_equals(arg2, p);
    if (!ok)
        ++*self->field8;
    return !ok;
}
}   // namespace f4m_140e1d580

// @f4 0x140e1d5e0
// <lambda_919b325d2b6e754ba12dc737496a14e7>::operator()   actorequipmanager.cpp:539
namespace f4m_140e1d5f0 {
struct Object;
struct Type1_20;
struct Type2_28;
struct Type3_18;
struct Type4_8;

struct Object
{
	unsigned __int64 u0;
	Type4_8* p8;
	unsigned __int64 u10;
	Type3_18* p18;
	Type1_20* p20;
	Type2_28* p28;
};

struct Type1_20
{
	unsigned __int64 u0;
};

struct Type2_28
{
	unsigned char u0;
};

struct Type3_18
{
	unsigned int u0;
};

struct Type4_8
{
	unsigned __int64 u0;
};

unsigned __int64 BGSEquipSlot_GetBaseSlot(unsigned __int64);
void ActorEquipManager_UnequipObject(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned int, unsigned char, unsigned char, unsigned char, unsigned char, unsigned __int64);

unsigned int lambda_919b325d_op_call(Object* apThis)
{
	Type2_28* v0 = apThis->p28;
	unsigned __int64 r0 = BGSEquipSlot_GetBaseSlot(apThis->p20->u0);
	ActorEquipManager_UnequipObject(apThis->u0, apThis->p8->u0, apThis->u10, apThis->p18->u0, r0, 0xffffffff, (unsigned char)v0->u0, 0, 1, 0, 0);
	return 1;
}
}   // namespace f4m_140e1d5f0

// @f4 0x140e1d6c0
// ActorEquipManager::DoEquip<BGSObjectInstanceT<TESBoundObject>,ObjectEquipParams>   actorequipmanager.cpp:1040
namespace f4m_140e1d6d0 {
struct Arg3;
struct Arg2;
struct Type2_0;
struct Local10;
class Type4_8;

struct Arg3
{
	char pad00[0x8];
	unsigned __int64 u8;
	char pad10[0x8];
	unsigned char u18;
};

struct Arg2
{
	Type2_0* p0;
	Type4_8* p8;
};

struct Type2_0
{
	char pad00[0x1a];
	unsigned char u1a;
};

struct Local10
{
	char pad00[0x8];
};

class Type4_8
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

void Actor_QueueEquipObject(unsigned __int64, Type2_0*, Arg3*);
void Actor_EquipObject(unsigned __int64, Arg2*, Arg3*);
unsigned int Actor_GetMagicCastingSource(unsigned __int64, unsigned __int64);
void Actor_SetSelectedSpell(unsigned __int64, unsigned int, Type2_0*);
unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
void SendUIMessage_SendInventoryUpdateMessage(unsigned __int64, Type2_0*);

void ActorEquipManager_DoEquip(void*, unsigned __int64 auiArg1, Arg2* apArg2, Arg3* apArg3)
{
	Local10 kLocal10;
	if (auiArg1)
	{
	if (apArg3->u18)
	{
	Actor_QueueEquipObject(auiArg1, apArg2->p0, apArg3);
	}
	else
	{
	Actor_EquipObject(auiArg1, apArg2, apArg3);
	}
	if (apArg2->p0->u1a == 0x1a)
	{
	unsigned __int64 v0 = apArg3->u8;
	if (v0)
	{
	unsigned int r2 = Actor_GetMagicCastingSource(auiArg1, v0);
	Actor_SetSelectedSpell(auiArg1, (unsigned int)r2, apArg2->p0);
	}
	}
	Type2_0* v1 = apArg2->p0;
	unsigned __int64 r4 = TESObjectREFR_GetHandle(auiArg1, &kLocal10);
	SendUIMessage_SendInventoryUpdateMessage(r4, v1);
	}
	Type4_8* v2 = apArg2->p8;
	if (v2)
	{
	if (!_InterlockedDecrement(&v2->u8))
	{
	v2->V0(1);
	}
	}
}
}   // namespace f4m_140e1d6d0

// @f4 0x140e1d840
// ActorEquipManager::DoEquip<SpellItem *,MagicEquipParams>   actorequipmanager.cpp:1092
namespace f4m_140e1d850 {
uint64_t Actor_GetMagicCastingSource(uint64_t, uint64_t);
uint64_t Actor_SetSelectedSpell(uint64_t, uint32_t, uint64_t);
uint64_t UIUtils_PlayMenuSound(uint64_t);

extern uint64_t TESObjectREFR_pPlayerRefr;
extern unsigned char DAT_142d419f0[];

void ActorEquipManager_DoEquip_2(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg2 == 0)) {
        if (!(arg3 == 0)) {
            const uint64_t value261 = *reinterpret_cast<const uint64_t*>(arg4);
            if (!(value261 == 0)) {
                const uint64_t callResult371 = Actor_GetMagicCastingSource(arg2, value261);
                Actor_SetSelectedSpell(arg2, static_cast<uint32_t>(callResult371), arg3);
                const uint64_t value551 = TESObjectREFR_pPlayerRefr;
                if (!(arg2 != value551)) {
                    UIUtils_PlayMenuSound(reinterpret_cast<uintptr_t>(DAT_142d419f0));
                }
            }
        }
    }
}
}   // namespace f4m_140e1d850

// @f4 0x140e1d8a0
// ActorEquipManager::DoUnequip<SpellItem *,MagicEquipParams>   actorequipmanager.cpp:1108
namespace f4m_140e1d8b0 {
// src: reasoned name (from what it does and the "UIMagicUnselect" string). Unequips a magic item from an actor and,
// for the player outside the TLS-guarded case, plays the "UIMagicUnselect" sound.

struct Actor;
struct MagicItem;

extern Actor* TESObjectREFR_pPlayerRefr;                      // the player
extern __declspec(thread) void* DAT_146a8c8c8;

uint32_t Actor_GetMagicCastingSource(Actor* actor, MagicItem* item);
void Actor_SetSelectedSpell(Actor* actor, uint32_t slot, bool flag);
void UIUtils_PlayMenuSound(const char* soundName);

void UnequipMagicItemCallback(void* context, Actor* actor, void* unused, MagicItem** item)
{
    if (actor && *item) {
        Actor_SetSelectedSpell(actor, Actor_GetMagicCastingSource(actor, *item), false);
        if (!DAT_146a8c8c8 && actor == TESObjectREFR_pPlayerRefr)
            UIUtils_PlayMenuSound("UIMagicUnselect");
    }
}
}   // namespace f4m_140e1d8b0

// @f4 0x140e1d920
// <lambda_6bb8fceac2a92b5dd8a2f1c2693d2d03>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e1d930 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6bb8fcea_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1d930

// @f4 0x140e1d9a0
// <lambda_657411ee2952a623cabfe5d33a6f9db4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e1d9b0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_657411ee_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1d9b0

// @f4 0x140e1da20
// <lambda_84eab1422c3e7ab83d41bfdbde03544f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e1da30 {
struct Item;

// Manager singleton with an item registry at 0x200.
struct ItemManager
{
    uint8_t header[0x200];
    uint8_t registry[0x8];  // 0x200
};

extern ItemManager* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* registry, Item* item, uint32_t id);

// Visitor: registers each present item under the visitor's id; never stops the walk.
bool lambda_84eab142_op_call(const uint32_t* id, Item* const* itemSlot)
{
    Item* item = *itemSlot;
    if (item)
        BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0->registry, item, *id);
    return false;
}
}   // namespace f4m_140e1da30

// @f4 0x140e1daa0
// <lambda_3d32b4e45289eb6b60427977d15a97fa>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e1dab0 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3d32b4e4_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1dab0

// @f4 0x140e1db20
// <lambda_4ef7885c1bb326176aa5f9ad9185139c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140e1db30 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4ef7885c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e1db30

// @f4 0x140e1dbd0
// <lambda_0d679f4f6e0022991d93a8d8551d84bd>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e1dbe0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0d679f4f_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e1dbe0

// @f4 0x140e1dbf0
// <lambda_0d679f4f6e0022991d93a8d8551d84bd>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e1dc00 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_0d679f4f(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e1dc00

// @f4 0x140e1dc40
// <lambda_3fd66d136dae1370f19b90a11436b82e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e1dc50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3fd66d13_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e1dc50

// @f4 0x140e1dc90
// <lambda_3fd66d136dae1370f19b90a11436b82e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e1dca0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_3fd66d13(ManagedObject* const& object)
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
}   // namespace f4m_140e1dca0

// @f4 0x140e1dd30
// <lambda_90722ac76810ae5ff679a2093d6308cc>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e1dd40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_90722ac7_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e1dd40

// @f4 0x140e1dd80
// <lambda_90722ac76810ae5ff679a2093d6308cc>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e1dd90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_90722ac7(ManagedObject* const& object)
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
}   // namespace f4m_140e1dd90

// @f4 0x140e1dde0
// <lambda_b258a6455e54485d96db508cb94d6c1b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e1ddf0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_b258a645_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140e1ddf0

// @f4 0x140e1de00
// <lambda_b258a6455e54485d96db508cb94d6c1b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e1de10 {
extern void* DAT_1458d0800;
void BSResource_EntryDB_Force_2(void* apManager, void* apArg);

bool lambda_b258a645(void* apArg)
{
	BSResource_EntryDB_Force_2(DAT_1458d0800, apArg);
	return true;
}
}   // namespace f4m_140e1de10

// @f4 0x140e1de30
// <lambda_2c431e29cd12d39bb555e304af068c35>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140e1de40 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_2c431e29_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140e1de40

// @f4 0x140e1de50
// <lambda_2c431e29cd12d39bb555e304af068c35>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140e1de60 {
extern void* DAT_1458cf070;
void BSResource_EntryDB_Force_3(void* apManager, void* apArg);

bool lambda_2c431e29(void* apArg)
{
	BSResource_EntryDB_Force_3(DAT_1458cf070, apArg);
	return true;
}
}   // namespace f4m_140e1de60

// @f4 0x140e1dea0
// <lambda_b97f6098836ce97ea7df9b2d76c0bf8c>::operator()   aiprocess.h:1441
namespace f4m_140e1deb0 {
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
int lambda_b97f6098_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e1deb0

// @f4 0x140e1dee0
// <lambda_c0685737b110ab68a866b948659a68d1>::operator()   aiprocess.h:1453
namespace f4m_140e1def0 {
void BSTArray_Add_2(void* apArg1);

int lambda_c0685737_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140e1def0

// @f4 0x140e1df70
// <lambda_0dd7b51047f1f81285978c35c1eaf128>::operator()   actorequipmanager.cpp:713
namespace f4m_140e1df80 {
struct Owner;
bool Actor_IsCrippled(Owner* owner, void* package);
bool ActorUtils_InCanUseForCombatFurniture(Owner* owner);

struct PackageItem {
    uint8_t unk00[0x40];
    void* package;
};

struct PackageCheckFunctor {
    uint32_t lambda_0dd7b510_op_call(PackageItem* item);

    bool* result;
    Owner** owner;
};

// Records whether the item's package applies; stops on the first match.
uint32_t PackageCheckFunctor::lambda_0dd7b510_op_call(PackageItem* item) {
    void* package = item->package;
    *result = package && Actor_IsCrippled(*owner, package) && !ActorUtils_InCanUseForCombatFurniture(*owner);
    return *result == false;
}
}   // namespace f4m_140e1df80

// @f4 0x140e1dff0
// <lambda_7324d07ed516abe85f1f2f304995b972>::operator()   actorequipmanager.cpp:733
namespace f4m_140e1e000 {
struct ConditionTarget;

// Visitor result.
enum VisitResult
{
    kStop = 0,
    kContinue = 1
};

// Item visited by the functor; its parameter is at 0x10.
struct VisitedItem
{
    uint8_t pad00[0x10];
    void* parameter;  // 0x10
};

bool TESObjectREFR_CanUnequipObject(ConditionTarget* target, VisitedItem* item, void* parameter);

// Visitor that keeps checking items against a target while all checks pass.
struct AllItemsPassFunctor
{
    bool* allPass;
    ConditionTarget** target;  // 0x08

    VisitResult lambda_7324d07e_op_call(VisitedItem* item);
};

// Checks one item; keeps visiting while every item so far has passed.
VisitResult AllItemsPassFunctor::lambda_7324d07e_op_call(VisitedItem* item)
{
    *allPass = *allPass && TESObjectREFR_CanUnequipObject(*target, item, item->parameter);
    return *allPass ? kContinue : kStop;
}
}   // namespace f4m_140e1e000

// @f4 0x140e1e050
// <lambda_1b1d7206bf6ea905052104693262b5e9>::operator()   actorequipmanager.cpp:789
namespace f4m_140e1e060 {
extern void* pPlayer;
void PlayerCharacter_AddLastOneHandItem(void*);

int lambda_1b1d7206_op_call()
{
    PlayerCharacter_AddLastOneHandItem(pPlayer);
    return 1;
}
}   // namespace f4m_140e1e060

// @f4 0x140e1e070
// <lambda_1b1d7206bf6ea905052104693262b5e9>::<helper_func_cdecl>   actorequipmanager.cpp:789
namespace f4m_140e1e080 {
extern void* pPlayer;
void PlayerCharacter_AddLastOneHandItem(void*, void*);

int lambda_1b1d7206(void* apArg1)
{
    PlayerCharacter_AddLastOneHandItem(pPlayer, apArg1);
    return 1;
}
}   // namespace f4m_140e1e080

// @f4 0x140e1e0d0
// <lambda_49ed00ed86db59c26d0ea940226bf5e2>::operator()   tesobjectrefr.h:1042
namespace f4m_140e1e0e0 {
// addr: 0x140e1e0e0
// src: public symbols, PC_PDB_2019 0x140e1e0e0 (lambda call operator, param apContObj)

struct Holder_140e1e0e0 {
    uint8_t unk00[0x20];
    uint32_t count;
};

struct Target_140e1e0e0 {
    void* object;
    Holder_140e1e0e0* holder;
};

struct Source_140e1e0e0 {
    uint32_t value;
    void* pointer;
};

struct DispatchObject_140e1e0e0 {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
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
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72(void* apObject, bool abFlag);
};


bool HasIndexedStackActivity(const void* apItem, unsigned int aiIndex);

struct Captures_140e1e0e0 {
    void** ppObject;
    DispatchObject_140e1e0e0** ppDispatch;
    bool* pFlag;

    uint32_t operator()(Target_140e1e0e0* apItem) const
    {
        uint32_t uiResult = 1;
        if (apItem->object == *ppObject && HasIndexedStackActivity(apItem, 0))
        {
            (*ppDispatch)->Unk72(*ppObject, *pFlag);
            uiResult = 0;
        }
        return uiResult;
    }
};

struct Lambda_140e1e0e0 {
    Target_140e1e0e0* pTarget;
    Captures_140e1e0e0* pCaptures;

    uint32_t lambda_49ed00ed_op_call(Source_140e1e0e0* apContObj) const;
};



uint32_t Lambda_140e1e0e0::lambda_49ed00ed_op_call(Source_140e1e0e0* apContObj) const
{
    uint32_t uiResult = 1;
    if (apContObj)
    {
        Target_140e1e0e0* pItem = pTarget;
        uint32_t uiCount = apContObj->value;
        pItem->object = apContObj->pointer;
        if (pItem->holder)
            pItem->holder->count = uiCount < 1 ? 1 : uiCount;
        uiResult = (*pCaptures)(pTarget);
    }
    return uiResult;
}
}   // namespace f4m_140e1e0e0

// @f4 0x140e1e180
// <lambda_5a9970005eded8196be7e5d68cd0cb76>::operator()   actorequipmanager.cpp:713
namespace f4m_140e1e190 {
struct Owner;
bool Actor_IsCrippled(Owner* owner, void* package);
bool ActorUtils_InCanUseForCombatFurniture(Owner* owner);

struct PackageItem {
    uint8_t unk00[0x40];
    void* package;
};

struct PackageCheckFunctor {
    uint32_t lambda_5a997000_op_call(PackageItem* item);

    bool* result;
    Owner** owner;
};

// Records whether the item's package applies; stops on the first match.
uint32_t PackageCheckFunctor::lambda_5a997000_op_call(PackageItem* item) {
    void* package = item->package;
    *result = package && Actor_IsCrippled(*owner, package) && !ActorUtils_InCanUseForCombatFurniture(*owner);
    return *result == false;
}
}   // namespace f4m_140e1e190

// @f4 0x140e1e200
// <lambda_910ab8cbe1cf80706f6bba4e6b7923b2>::operator()   actorequipmanager.cpp:733
namespace f4m_140e1e210 {
struct Target_140e1e210
{
    void* data;
};

struct Event_140e1e210
{
    char pad00[0x10];
    void* key;          // 0x10
};

bool TESObjectREFR_CanUnequipObject(Target_140e1e210* target, Event_140e1e210* event, void* key);

// Lambda closure: captures an accumulated flag and the target by reference.
struct Closure_140e1e210
{
    bool* ok;
    Target_140e1e210** target;
    int lambda_910ab8cb_op_call(Event_140e1e210* event);
};
int Closure_140e1e210::lambda_910ab8cb_op_call(Event_140e1e210* event)
{
    *ok = *ok && TESObjectREFR_CanUnequipObject(*target, event, event->key);
    return *ok != 0;
}
}   // namespace f4m_140e1e210

// @f4 0x140e1e260
// <lambda_59e4fc320969feb8f7c30d874ea9ae02>::operator()   actorequipmanager.cpp:789
namespace f4m_140e1e270 {
extern void* pPlayer;
void PlayerCharacter_AddLastOneHandItem(void*);

int lambda_59e4fc32_op_call()
{
    PlayerCharacter_AddLastOneHandItem(pPlayer);
    return 1;
}
}   // namespace f4m_140e1e270

// @f4 0x140e1e280
// <lambda_59e4fc320969feb8f7c30d874ea9ae02>::<helper_func_cdecl>   actorequipmanager.cpp:789
namespace f4m_140e1e290 {
extern void* pPlayer;
void PlayerCharacter_AddLastOneHandItem(void*, void*);

int lambda_59e4fc32(void* apArg1)
{
    PlayerCharacter_AddLastOneHandItem(pPlayer, apArg1);
    return 1;
}
}   // namespace f4m_140e1e290

// @f4 0x140e1e2d0
// <lambda_66e60d3133ad7a8c503c4736ed50dd22>::operator()   tesobjectrefr.h:1062
namespace f4m_140e1e2e0 {
extern "C" bool BGSInventoryItem_IsEquipped(void*, int);
extern "C" int UnequipFormTypeFunctor_op_call(void*, void*);
int lambda_66e60d31_op_call(void** self, void* arg2) {
    if (BGSInventoryItem_IsEquipped(arg2, 0)) {
        return UnequipFormTypeFunctor_op_call(*self, arg2);
    }
    return 1;
}
}   // namespace f4m_140e1e2e0

// @f4 0x140e1e340
// <lambda_9d24211732527e464db3e890e91c6453>::operator()   aiprocess.h:1441
namespace f4m_140e1e350 {
struct Form_140e1e350
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e1e350
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140e1e350** form);

struct Functor_140e1e350
{
    const uint8_t* formType;
    Collector_140e1e350** collector;

    uint32_t operator()(Form_140e1e350** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_9d242117_op_call(Functor_140e1e350* self, Form_140e1e350** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e1e350

// @f4 0x140e1f170
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_0ca8c5cb3fa75f3dd94d9430b3863cf1> >   bstarray.h:712
namespace f4m_140e1f180 {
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
int BSTArray_ForEach_2(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f180

// @f4 0x140e1f1f0
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_1b1d7206bf6ea905052104693262b5e9> >   bstarray.h:700
namespace f4m_140e1f200 {
class EquippedItem { public: char data[0x28]; };

class PlayerCharacter
{
public:
    void AddLastOneHandItem(const EquippedItem& item);
};
extern PlayerCharacter* pPlayer;

struct ScrapArray
{
    void* heap;
    EquippedItem* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    EquippedItem* begin() { return size == 0 ? 0 : data; }
    EquippedItem* end() { return size == 0 ? 0 : data + size; }
};

struct ForEachFunctor {};

// src: PC_PDB_2019 0x140e1f200
int BSTArray_ForEach_3(ScrapArray* arr, const ForEachFunctor& functor)
{
    EquippedItem* it = arr->begin();
    EquippedItem* last = arr->end();
    for (; it != last; ++it)
        pPlayer->AddLastOneHandItem(*it);
    return 1;
}
}   // namespace f4m_140e1f200

// @f4 0x140e1f250
// BSTArray<EquippedItem,BSTArrayHeapAllocator>::ForEach<<lambda_3891cba9dd6f5fddc81cf9dc2196542c> >   bstarray.h:712
namespace f4m_140e1f260 {
// addr: 0x140e1f260
// src: reasoned from PC_PDB_2019 0x140e1f260

class TESForm_140e1f260;
class TBO_InstanceData_140e1f260;
class BGSEquipSlot_140e1f260;

enum ForEachResult_140e1f260 {
    kStop_140e1f260 = 0,
    kContinue_140e1f260 = 1
};

struct BGSObjectInstance_140e1f260 {
    bool operator==(const BGSObjectInstance_140e1f260& arRhs) const {
        return pObject == arRhs.pObject && pInstanceData == arRhs.pInstanceData;
    }

    TESForm_140e1f260* pObject;                   // +0x00
    TBO_InstanceData_140e1f260* pInstanceData;    // +0x08
};

struct EquippedItem_140e1f260 {
    BGSObjectInstance_140e1f260 item;             // +0x00
    const BGSEquipSlot_140e1f260* pEquipSlot;     // +0x10
    char rest[0x10];                              // +0x18
};

// Records the equip slot of the entry holding the wanted item. An entry also
// counts when the wanted item carries no instance data and the base object agrees.
struct SlotFinder_140e1f260 {
    ForEachResult_140e1f260 operator()(EquippedItem_140e1f260& arEntry) const {
        if (rWanted == arEntry.item)
            rpSlot = arEntry.pEquipSlot;
        else if (!rWanted.pInstanceData && arEntry.item.pObject == rWanted.pObject)
            rpSlot = arEntry.pEquipSlot;
        return kContinue_140e1f260;
    }

    const BGSObjectInstance_140e1f260& rWanted;   // +0x00
    const BGSEquipSlot_140e1f260*& rpSlot;        // +0x08
};

class BSTArray_140e1f260 {
public:
    // ForEach
    ForEachResult_140e1f260 BSTArray_ForEach_4(SlotFinder_140e1f260& arFunctor);

private:
    EquippedItem_140e1f260* pData;                // +0x00
    unsigned int uiCapacity;                      // +0x08
    unsigned int uiPad;                           // +0x0c
    unsigned int uiSize;                          // +0x10
};

ForEachResult_140e1f260 BSTArray_140e1f260::BSTArray_ForEach_4(SlotFinder_140e1f260& arFunctor)
{
    EquippedItem_140e1f260* pIter;
    EquippedItem_140e1f260* pEnd;
    if (uiSize == 0) pIter = 0; else pIter = pData;
    if (uiSize == 0) pEnd = 0; else pEnd = pData + uiSize;
    for (; pIter != pEnd; ++pIter)
        arFunctor(*pIter);
    return kContinue_140e1f260;
}
}   // namespace f4m_140e1f260

// @f4 0x140e1f2c0
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_3a54c598a4e4d8e75ce2b864c256bedd> >   bstarray.h:712
namespace f4m_140e1f2d0 {
struct BGSObjectInstance_140e1d4d0
{
    int unused;
};

struct Entry_140e1f2d0
{
    void* object;
    uint8_t pad8[0x8];
    void* slot;
    uint8_t pad18[0x8];
    uint64_t pad;
};

struct Functor_140e1f2d0
{
    void* actor;
    void** spell;
    bool* flag;
};

struct Array_140e1f2d0
{
    void* heap;
    Entry_140e1f2d0* data;
    uint32_t capacity;
    uint8_t pad14[0x4];
    uint32_t count;

    Entry_140e1f2d0* begin() const
    {
        return !count ? 0 : data;
    }

    Entry_140e1f2d0* end() const
    {
        if (!count)
            return 0;
        return data + count;
    }

    int BSTArray_ForEach(const Functor_140e1f2d0& functor) const;
};

extern "C" void ActorEquipManager_UnequipSpell(void* actor, void* spell, void* object, const void* slot);
extern "C" bool ActorEquipManager_UnequipObject(void* actor, void* spell, const BGSObjectInstance_140e1d4d0& item, uint32_t arg4, const void* slot, uint32_t arg6, bool flag, bool arg8, bool arg9, bool arg10, const void* arg11);

int Array_140e1f2d0::BSTArray_ForEach(const Functor_140e1f2d0& functor) const
{
    Entry_140e1f2d0* it = this->begin();
    Entry_140e1f2d0* end = this->end();
    for (; it != end; ++it)
    {
        bool* flagSlot = functor.flag;
        void* actor = functor.actor;
        bool flag = *flagSlot;
        void* spell = *functor.spell;
        if (spell != 0)
        {
            void* object = it->object;
            if (*(uint8_t*)((uint8_t*)object + 0x1a) == 0x19)
            {
                ActorEquipManager_UnequipSpell(actor, spell, object, it->slot);
            }
            else
            {
                void* slot = it->slot;
                ActorEquipManager_UnequipObject(actor, spell, *(BGSObjectInstance_140e1d4d0*)it, 0xffffffff, slot, 0xffffffff, flag, true, false, false, 0);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140e1f2d0

// @f4 0x140e1f390
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_55d3c39fcce8b8372569e6446631cb97> >   bstarray.h:712
namespace f4m_140e1f3a0 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_2(void* element, void* first, void* second);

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
int BSTArray_ForEach_5(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_2(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f3a0

// @f4 0x140e1f410
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_59e4fc320969feb8f7c30d874ea9ae02> >   bstarray.h:700
namespace f4m_140e1f420 {
struct Item
{
    uint8_t data[0x28];
};

struct ItemList
{
    uint64_t pad0;
    Item* items;                // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Item* begin() { return size == 0 ? 0 : items; }
    Item* end() { return size == 0 ? 0 : items + size; }
};

struct Manager;
extern Manager* pPlayer;

void PlayerCharacter_AddLastOneHandItem(Manager* mgr, Item* item);

int BSTArray_ForEach_6(ItemList* list)
{
    Item* it = list->begin();
    Item* last = list->end();
    for (; it != last; ++it)
        PlayerCharacter_AddLastOneHandItem(pPlayer, it);
    return 1;
}
}   // namespace f4m_140e1f420

// @f4 0x140e1f470
// BSTArray<BGSEquipSlot *,BSTArrayHeapAllocator>::ForEach<<lambda_6453dabd6d23b4a0667e9e5ac8b17d5e> >   bstarray.h:712
namespace f4m_140e1f480 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_3(void* element, void* first, void* second);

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
int BSTArray_ForEach_7(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_3(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f480

// @f4 0x140e1f4f0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_66e60d3133ad7a8c503c4736ed50dd22> >   bstarray.h:712
namespace f4m_140e1f500 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped(Element* element, int flags);
extern int UnequipFormTypeFunctor_op_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped(element, 0)) {
        return UnequipFormTypeFunctor_op_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_ForEach_8(ElementList* list, void** context) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, context);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140e1f500

// @f4 0x140e1f580
// BGSInventoryList::ForEach<<lambda_66e60d3133ad7a8c503c4736ed50dd22> >   bgsinventorylist.h:151
namespace f4m_140e1f590 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e1f590 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140e1f590* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140e1f590* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e1f590 {
    explicit ReadLockGuard140e1f590(ReadWriteLock140e1f590* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140e1f590() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140e1f590* lock;
};

struct Collection140e1f590 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e1f590 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_8(void* items, void* argument) throw();

// Run BSTArray_ForEach_8 on the items under the read lock.
void Collection140e1f590::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140e1f590 guard(&lock);
    BSTArray_ForEach_8(items, argument);
}
}   // namespace f4m_140e1f590

// @f4 0x140e1f5d0
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_7324d07ed516abe85f1f2f304995b972> >   bstarray.h:700
namespace f4m_140e1f5e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Object2
{
    Object3* m0;
    Object5* m8;
};

struct Object3
{
    unsigned char m0;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object5
{
    void* m0;
};

extern "C" unsigned char TESObjectREFR_CanUnequipObject(void*, void*, void*);

int BSTArray_ForEach_9(Object* apArg1, Object2* apArg2)
{
    void* value;
    if (apArg1->m18 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m8;
    }
    void* value3;
    if (apArg1->m18 == 0)
    {
        value3 = 0;
    }
    else
    {
        value3 = (uint8_t*)apArg1->m8 + (((unsigned __int64)(unsigned int)apArg1->m18) * 5) * 8;
    }
    int result = 1;
    if ((void*)value != (void*)value3)
    {
        Object4* cur = (Object4*)value;
        do
        {
            int value5;
            if (apArg2->m0->m0 != 0 && (TESObjectREFR_CanUnequipObject(apArg2->m8->m0, cur, cur->m10)) != 0)
            {
                value5 = 1;
            }
            else
            {
                value5 = 0;
            }
            apArg2->m0->m0 = (unsigned char)value5;
            result = (apArg2->m0->m0 != 0);
            if (result != 1)
            {
                break;
            }
            cur = (Object4*)((uint8_t*)cur + 0x28);
        } while (((void*)(cur)) != (void*)value3);
    }
    return result;
}
}   // namespace f4m_140e1f5e0

// @f4 0x140e1f680
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_910ab8cbe1cf80706f6bba4e6b7923b2> >   bstarray.h:700
namespace f4m_140e1f690 {
struct Element_140e1f690
{
    char pad00[0x10];
    void* value;                // 0x10
    char pad18[0x10];
};

bool TESObjectREFR_CanUnequipObject(void* context, Element_140e1f690* element, void* value);

struct AllVisitor_140e1f690
{
    bool* result;               // 0x00
    void** context;             // 0x08

    int operator()(Element_140e1f690& element)
    {
        *result = *result && TESObjectREFR_CanUnequipObject(*context, &element, element.value);
        return *result ? 1 : 0;
    }
};

struct ElementArray_140e1f690
{
    char pad00[0x8];
    Element_140e1f690* data;    // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;
    uint32_t size;              // 0x18

    Element_140e1f690* begin() { return size == 0 ? 0 : data; }
    Element_140e1f690* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_10(AllVisitor_140e1f690& visit);
};

// ForEach for the all-of visitor (the result flag stays true while TESObjectREFR_CanUnequipObject accepts every element):
// stops at the first visitor result other than 1 and returns it.
int ElementArray_140e1f690::BSTArray_ForEach_10(AllVisitor_140e1f690& visit)
{
    Element_140e1f690* it = begin();
    Element_140e1f690* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visit(*it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f690

// @f4 0x140e1f730
// BSTArray<EquippedItem,BSScrapArrayAllocator>::ForEach<<lambda_bcb6ee2783e570e3a180d305ddc71454> >   bstarray.h:700
namespace f4m_140e1f740 {
// src: PC_PDB_2019 0x140e1f740
struct TESObjectREFR;
struct EquippedItem { char instance[0x10]; const void* slot; char pad[0x10]; };
struct EquipArray { void* pad; EquippedItem* data; char pad2[8]; unsigned int size; };
struct Holder { TESObjectREFR* ref; };
struct Lambda { Holder* h; };
bool TESObjectREFR_CanUnequipObject(TESObjectREFR* self, const void* inst, const void* slot);
int BSTArray_ForEach_11(EquipArray* arr, const Lambda* f) {
    EquippedItem* it;
    EquippedItem* end;
    if (arr->size == 0) it = 0; else it = arr->data;
    if (arr->size == 0) end = 0; else end = arr->data + arr->size;
    int r = 1;
    for (; it != end; ++it) {
        r = TESObjectREFR_CanUnequipObject(f->h->ref, it, it->slot) ? 1 : 0;
        if (r != 1) break;
    }
    return r;
}
}   // namespace f4m_140e1f740

// @f4 0x140e1f7c0
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_cc268e977fe3c109bf528894bcc5ef68> >   bstarray.h:712
namespace f4m_140e1f7d0 {
bool HasIndexedStackActivity(const void* stack, uint32_t index);

struct Elem_140e1f7d0 {
    void* key;
    void* extra;
};

struct Target_140e1f7d0 {
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual void v5() {}
    virtual void v6() {}
    virtual void v7() {}
    virtual void v8() {}
    virtual void v9() {}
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
    virtual void v109() {}
    virtual void v110() {}
    virtual void v111() {}
    virtual void v112() {}
    virtual void v113() {}
    virtual void Notify(void* key, uint8_t flag);
};

struct Ctx_140e1f7d0 {
    void** match;
    Target_140e1f7d0** target;
    uint8_t* flag;
};

struct Array_140e1f7d0 {
    Elem_140e1f7d0* data;
    uint32_t pad;
    uint32_t pad2;
    uint32_t size;

    Elem_140e1f7d0* begin() { return size == 0 ? 0 : data; }
    Elem_140e1f7d0* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_12(Ctx_140e1f7d0* ctx);
};

int Array_140e1f7d0::BSTArray_ForEach_12(Ctx_140e1f7d0* ctx)
{
    Elem_140e1f7d0* it = begin();
    Elem_140e1f7d0* last = end();
    int result = 1;
    for (; it != last; ++it) {
        int r = 1;
        if (it->key == *ctx->match && HasIndexedStackActivity(it, 0)) {
            (*ctx->target)->Notify(*ctx->match, *ctx->flag);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e1f7d0

// @f4 0x140e1f880
// BGSInventoryList::ForEach<<lambda_cc268e977fe3c109bf528894bcc5ef68> >   bgsinventorylist.h:151
namespace f4m_140e1f890 {
void BSReadWriteLock_LockForRead(BSSpinLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSSpinLock* lock) throw();

struct AutoLock_140e1f890 {
    explicit AutoLock_140e1f890(BSSpinLock* lock) throw() : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~AutoLock_140e1f890() throw() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSSpinLock* lock;
};

struct Inner_140e1f890 {
    void BSTArray_ForEach_12(void* arg) throw();
};

struct Owner_140e1f890 {
    void BGSInventoryList_ForEach_2(void* arg);

    char pad00[0x58];
    Inner_140e1f890 inner;      // 0x58
    char pad59[0x78 - 0x58 - 1];
    BSSpinLock lock;            // 0x78
};

void Owner_140e1f890::BGSInventoryList_ForEach_2(void* arg)
{
    AutoLock_140e1f890 guard(&lock);
    inner.BSTArray_ForEach_12(arg);
}
}   // namespace f4m_140e1f890

// @f4 0x140e1f8d0
// BGSEquipSlot::ForEachBaseSlot<<lambda_2bab6d5deb328458e09b6603725f58b4>,<lambda_e19f0b350a6983bb76d89e880dbe37c3> >   bgsequipslot.h:126
namespace f4m_140e1f8e0 {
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
}   // namespace f4m_140e1f8e0

// @f4 0x140e1f9a0
// BGSEquipSlot::ForEachBaseSlot<<lambda_4e09f749bb4e7a80f1a36b76a146ef9a>,<lambda_0dd7b51047f1f81285978c35c1eaf128> >   bgsequipslot.h:126
namespace f4m_140e1f9b0 {
bool ActorUtils_InCanUseForCombatFurniture(__int64);
unsigned char Actor_IsCrippled(__int64, __int64);

struct BA_cee7 { struct E { char b[8]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int BGSEquipSlot_ForEachBaseSlot_3(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    ;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned int v1023;
    unsigned int v1032;
    unsigned int v1037;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;

    unsigned char v1049;
    __int64 v1058;

    unsigned char v1064;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1076;
    unsigned int v1078;
    unsigned int v1079;
    unsigned char t2;
    ;
    v1005 = (__int64)((__int64)(a2));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if ((int)*(int*)((char*)((__int64)(a0)) + 48) != (int)0) {
        v1008 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
        v1009 = (unsigned int)(v1008 >> (int)1);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t2 = (unsigned char)(v1010 & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 48));
            ;
            v1013 = (unsigned int)((int)1);
            ;
            v1014 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->begin()); v1012 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->end());
            ;
            ;
            ;
            ;
            ;
            ;
            if (v1014 != v1012) {
                L140e1fa10:;
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1017 = (__int64)(v1005);
                v1018 = (__int64)(v1006);
                v1023 = (int)BGSEquipSlot_ForEachBaseSlot_3((__int64)(v1016), (__int64)(v1018), (__int64)(v1017));
                v1013 = (unsigned int)(v1023);
                if (v1023 == (unsigned int)1) {
                    v1014 = (__int64)(v1014 + (__int64)8);
                    if (v1014 != v1012) goto L140e1fa10;
                }
            }
            v1032 = (unsigned int)(v1013);
            return (int)((int)(v1032));
        }
        v1037 = (unsigned int)((int)1);
        return (int)((int)(v1037));
    }
    v1041 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 64));
    v1042 = (unsigned int)((unsigned int)0);
    if (v1041 != (__int64)0) {
        v1043 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 8));

        v1049 = (unsigned char)Actor_IsCrippled((__int64)(((__int64)(*(__int64*)((char*)(v1043))))), (__int64)(v1041));
        if (v1049 != (unsigned char)0) {
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 8));

            v1064 = (unsigned char)ActorUtils_InCanUseForCombatFurniture((__int64)(((__int64)(*(__int64*)((char*)(v1058))))));
            std::atomic_signal_fence(std::memory_order_seq_cst); v1073 = (unsigned int)(v1042 + (unsigned int)1);
            if (v1064 == (unsigned char)0) goto L140e1fa8e;
        }
    }
    v1073 = (unsigned int)(v1042);
    L140e1fa8e:;
    v1074 = (__int64)(*(__int64*)((char*)(v1005)));
    *(unsigned char*)((char*)(v1074)) = (unsigned char)((unsigned char)(v1073));
    v1076 = (__int64)(*(__int64*)((char*)(v1005)));
    v1078 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1076)) == (unsigned char)(v1042));
    v1079 = (unsigned int)(v1078);
    return (int)((int)(v1079));
}
}   // namespace f4m_140e1f9b0

// @f4 0x140e1faa0
// BGSEquipSlot::ForEachBaseSlot<<lambda_b46c79910395c970786b60bfa0227773>,<lambda_5a9970005eded8196be7e5d68cd0cb76> >   bgsequipslot.h:126
namespace f4m_140e1fab0 {
bool ActorUtils_InCanUseForCombatFurniture(__int64);
unsigned char Actor_IsCrippled(__int64, __int64);

struct BA_cee7 { struct E { char b[8]; }; E* data; __int64 pad; unsigned int size; E* begin() { return size == 0 ? 0 : data; } E* end() { return size == 0 ? 0 : data + size; } }; int BGSEquipSlot_ForEachBaseSlot_2(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1013;
    __int64 v1014;
    ;
    __int64 v1016;
    __int64 v1017;
    __int64 v1018;
    unsigned int v1023;
    unsigned int v1032;
    unsigned int v1037;
    __int64 v1041;
    unsigned int v1042;
    __int64 v1043;

    unsigned char v1049;
    __int64 v1058;

    unsigned char v1064;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1076;
    unsigned int v1078;
    unsigned int v1079;
    unsigned char t2;
    ;
    v1005 = (__int64)((__int64)(a2));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)(a0));
    if ((int)*(int*)((char*)((__int64)(a0)) + 48) != (int)0) {
        v1008 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 56));
        v1009 = (unsigned int)(v1008 >> (int)1);
        v1010 = (unsigned char)(~(unsigned char)(v1009));
        t2 = (unsigned char)(v1010 & (unsigned char)1);
        if (t2 != (unsigned char)0) {
            v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 48));
            ;
            v1013 = (unsigned int)((int)1);
            ;
            v1014 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->begin()); v1012 = (__int64)(((BA_cee7*)((char*)((__int64)(a0)) + 32))->end());
            ;
            ;
            ;
            ;
            ;
            ;
            if (v1014 != v1012) {
                L140e1fa10:;
                v1016 = (__int64)(*(__int64*)((char*)(v1014)));
                v1017 = (__int64)(v1005);
                v1018 = (__int64)(v1006);
                v1023 = (int)BGSEquipSlot_ForEachBaseSlot_2((__int64)(v1016), (__int64)(v1018), (__int64)(v1017));
                v1013 = (unsigned int)(v1023);
                if (v1023 == (unsigned int)1) {
                    v1014 = (__int64)(v1014 + (__int64)8);
                    if (v1014 != v1012) goto L140e1fa10;
                }
            }
            v1032 = (unsigned int)(v1013);
            return (int)((int)(v1032));
        }
        v1037 = (unsigned int)((int)1);
        return (int)((int)(v1037));
    }
    v1041 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 64));
    v1042 = (unsigned int)((unsigned int)0);
    if (v1041 != (__int64)0) {
        v1043 = (__int64)(*(__int64*)((char*)((__int64)(a2)) + 8));

        v1049 = (unsigned char)Actor_IsCrippled((__int64)(((__int64)(*(__int64*)((char*)(v1043))))), (__int64)(v1041));
        if (v1049 != (unsigned char)0) {
            v1058 = (__int64)(*(__int64*)((char*)(v1005) + 8));

            v1064 = (unsigned char)ActorUtils_InCanUseForCombatFurniture((__int64)(((__int64)(*(__int64*)((char*)(v1058))))));
            std::atomic_signal_fence(std::memory_order_seq_cst); v1073 = (unsigned int)(v1042 + (unsigned int)1);
            if (v1064 == (unsigned char)0) goto L140e1fa8e;
        }
    }
    v1073 = (unsigned int)(v1042);
    L140e1fa8e:;
    v1074 = (__int64)(*(__int64*)((char*)(v1005)));
    *(unsigned char*)((char*)(v1074)) = (unsigned char)((unsigned char)(v1073));
    v1076 = (__int64)(*(__int64*)((char*)(v1005)));
    v1078 = (unsigned int)((unsigned char)*(unsigned char*)((char*)(v1076)) == (unsigned char)(v1042));
    v1079 = (unsigned int)(v1078);
    return (int)((int)(v1079));
}
}   // namespace f4m_140e1fab0

// @f4 0x140e1fba0
// TESContainer::ForEachContainerObject<<lambda_49ed00ed86db59c26d0ea940226bf5e2> >   tescontainer.h:183
namespace f4m_140e1fbb0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes; a stack's count at 0x20)
class BGSInventoryItem
{
public:
    struct Stack
    {
        char cData[0x20];
        unsigned int iCount;
    };

    bool BGSInventoryItem_IsEquipped(unsigned int auiStackID) const;   // BGSInventoryItem::IsEquipped

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (ContainerObject: the count, then the object)
struct ContainerObject
{
    unsigned int uiCount;
    TESBoundObject* pObject;
};

// src: PC_PDB_2019 (TESContainer, 24 bytes)
class TESContainer : public BaseFormComponent
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PC_PDB_2019 (Actor: SetEquipStateLocked in vtable slot 114)
class Actor
{
public:
    virtual ~Actor();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_13();   // slot 13 (+0x68)
    virtual void unresolved_vfunc_14();   // slot 14 (+0x70)
    virtual void unresolved_vfunc_15();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_16();   // slot 16 (+0x80)
    virtual void unresolved_vfunc_17();   // slot 17 (+0x88)
    virtual void unresolved_vfunc_18();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_19();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_20();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_21();   // slot 21 (+0xa8)
    virtual void unresolved_vfunc_22();   // slot 22 (+0xb0)
    virtual void unresolved_vfunc_23();   // slot 23 (+0xb8)
    virtual void unresolved_vfunc_24();   // slot 24 (+0xc0)
    virtual void unresolved_vfunc_25();   // slot 25 (+0xc8)
    virtual void unresolved_vfunc_26();   // slot 26 (+0xd0)
    virtual void unresolved_vfunc_27();   // slot 27 (+0xd8)
    virtual void unresolved_vfunc_28();   // slot 28 (+0xe0)
    virtual void unresolved_vfunc_29();   // slot 29 (+0xe8)
    virtual void unresolved_vfunc_30();   // slot 30 (+0xf0)
    virtual void unresolved_vfunc_31();   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32();   // slot 32 (+0x100)
    virtual void unresolved_vfunc_33();   // slot 33 (+0x108)
    virtual void unresolved_vfunc_34();   // slot 34 (+0x110)
    virtual void unresolved_vfunc_35();   // slot 35 (+0x118)
    virtual void unresolved_vfunc_36();   // slot 36 (+0x120)
    virtual void unresolved_vfunc_37();   // slot 37 (+0x128)
    virtual void unresolved_vfunc_38();   // slot 38 (+0x130)
    virtual void unresolved_vfunc_39();   // slot 39 (+0x138)
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140)
    virtual void unresolved_vfunc_41();   // slot 41 (+0x148)
    virtual void unresolved_vfunc_42();   // slot 42 (+0x150)
    virtual void unresolved_vfunc_43();   // slot 43 (+0x158)
    virtual void unresolved_vfunc_44();   // slot 44 (+0x160)
    virtual void unresolved_vfunc_45();   // slot 45 (+0x168)
    virtual void unresolved_vfunc_46();   // slot 46 (+0x170)
    virtual void unresolved_vfunc_47();   // slot 47 (+0x178)
    virtual void unresolved_vfunc_48();   // slot 48 (+0x180)
    virtual void unresolved_vfunc_49();   // slot 49 (+0x188)
    virtual void unresolved_vfunc_50();   // slot 50 (+0x190)
    virtual void unresolved_vfunc_51();   // slot 51 (+0x198)
    virtual void unresolved_vfunc_52();   // slot 52 (+0x1a0)
    virtual void unresolved_vfunc_53();   // slot 53 (+0x1a8)
    virtual void unresolved_vfunc_54();   // slot 54 (+0x1b0)
    virtual void unresolved_vfunc_55();   // slot 55 (+0x1b8)
    virtual void unresolved_vfunc_56();   // slot 56 (+0x1c0)
    virtual void unresolved_vfunc_57();   // slot 57 (+0x1c8)
    virtual void unresolved_vfunc_58();   // slot 58 (+0x1d0)
    virtual void unresolved_vfunc_59();   // slot 59 (+0x1d8)
    virtual void unresolved_vfunc_60();   // slot 60 (+0x1e0)
    virtual void unresolved_vfunc_61();   // slot 61 (+0x1e8)
    virtual void unresolved_vfunc_62();   // slot 62 (+0x1f0)
    virtual void unresolved_vfunc_63();   // slot 63 (+0x1f8)
    virtual void unresolved_vfunc_64();   // slot 64 (+0x200)
    virtual void unresolved_vfunc_65();   // slot 65 (+0x208)
    virtual void unresolved_vfunc_66();   // slot 66 (+0x210)
    virtual void unresolved_vfunc_67();   // slot 67 (+0x218)
    virtual void unresolved_vfunc_68();   // slot 68 (+0x220)
    virtual void unresolved_vfunc_69();   // slot 69 (+0x228)
    virtual void unresolved_vfunc_70();   // slot 70 (+0x230)
    virtual void unresolved_vfunc_71();   // slot 71 (+0x238)
    virtual void unresolved_vfunc_72();   // slot 72 (+0x240)
    virtual void unresolved_vfunc_73();   // slot 73 (+0x248)
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358)
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360)
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368)
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370)
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378)
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380)
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388)
    virtual void SetEquipStateLocked(TESBoundObject* apObject, bool abLocked);   // slot 114 (+0x390)
};

// The lambda in ActorEquipManager.cpp that locks or unlocks the equip state of the object when it is equipped.
struct LockEquipStateFunctor
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == rpObject && arItem.BGSInventoryItem_IsEquipped(0))
        {
            rpActor->SetEquipStateLocked(rpObject, rbLocked);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    TESBoundObject*& rpObject;
    Actor*& rpActor;
    bool& rbLocked;
};

// The container lambda: loads a base container entry into the scratch item and hands it to the functor.
class lambda_49ed00ed86db59c26d0ea940226bf5e2
{
public:
    BSContainer::ForEachResult operator()(const ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (apObject)
        {
            BGSInventoryItem& rItem = rScratchItem;
            const unsigned int uiCount = apObject->uiCount;
            rItem.pObject = apObject->pObject;
            if (rItem.pStackData)
                rItem.pStackData->iCount = uiCount < 1 ? 1 : uiCount;
            eResult = rFunctor(rScratchItem);
        }
        return eResult;
    }

    BGSInventoryItem& rScratchItem;
    const LockEquipStateFunctor& rFunctor;
};

// Hands every object of the container to the functor until it stops.
// src: PC_PDB_2019 0x140e1fbb0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        eResult = arFunc(pContainerObjectsA[i]);
        if (eResult != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<lambda_49ed00ed86db59c26d0ea940226bf5e2>(const lambda_49ed00ed86db59c26d0ea940226bf5e2& arFunc);
}   // namespace f4m_140e1fbb0

// @f4 0x140e1fc80
// BGSInventoryEquipSlots::ForEachEquipSlotIndex<<lambda_919b325d2b6e754ba12dc737496a14e7> >   bgsinventoryequipslots.h:80
namespace f4m_140e1fc90 {
struct Source_FUN_140e1fc90 {
    void* unk00;
};

struct Context_FUN_140e1fc90 {
    void* target;
    void** second;
    void* third;
    uint32_t* count;
    Source_FUN_140e1fc90** source;
    uint8_t* mode;
};

void* BGSEquipSlot_GetBaseSlot(Source_FUN_140e1fc90* source, uint32_t index);
void ActorEquipManager_UnequipObject(void* target, void* second, void* third, uint32_t count, void* item, int32_t slot, uint8_t mode, uint8_t flagA, uint8_t flagB, uint8_t flagC, void* extra);

int BGSInventoryEquipSlots_ForEachEquipSlotIndex(uint32_t* flags, Context_FUN_140e1fc90* ctx) {
    for (uint32_t i = 0; i < 3; ++i) {
        if (*flags & (1 << i)) {
            uint8_t* mode = ctx->mode;
            void* item = BGSEquipSlot_GetBaseSlot(*ctx->source, i);
            ActorEquipManager_UnequipObject(ctx->target, *ctx->second, ctx->third, *ctx->count, item, -1, *mode, 0, 1, 0, 0);
        }
    }
    return 1;
}
}   // namespace f4m_140e1fc90

// @f4 0x140e1fdd0
// TESObjectREFR::ForEachEquippedItem<UnequipFormTypeFunctor>   tesobjectrefr.h:1058
namespace f4m_140e1fde0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140e1fde0 {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock140e1fde0* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock140e1fde0* lock) throw();

struct ReadLockGuard140e1fde0 {
    EntryLock140e1fde0* lock;
    ReadLockGuard140e1fde0(EntryLock140e1fde0* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140e1fde0()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140e1fde0 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140e1fde0 {
    uint8_t unk00[0x58];
    Entry140e1fde0* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140e1fde0 lock;

    inline Entry140e1fde0* Begin() { return !count ? 0 : entries; }
    inline Entry140e1fde0* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140e1fde0 {
    uint8_t unk00[0xf8];
    EntryList140e1fde0* list;
};

struct EntryVisitor140e1fde0;

bool BGSInventoryItem_IsEquipped(Entry140e1fde0* entry, void* filter) throw();
uint32_t UnequipFormTypeFunctor_op_call(EntryVisitor140e1fde0* visitor, Entry140e1fde0* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140e1fde0(EntryOwner140e1fde0* owner, EntryVisitor140e1fde0* visitor)
{
    EntryList140e1fde0* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140e1fde0 guard(&list->lock);
    struct { Entry140e1fde0* p; } it;
    it.p = list->Begin();
    Entry140e1fde0* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped(it.p, 0)) {
            if (UnequipFormTypeFunctor_op_call(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140e1fde0

// @f4 0x140e1ff10
// BGSEquipSlot::ForEachRequiredBaseSlot<<lambda_0dd7b51047f1f81285978c35c1eaf128> >   bgsequipslot.h:79
namespace f4m_140e1ff20 {
// An empty tag object.
struct Tag140e1ff20 {
};
void BGSEquipSlot_ForEachBaseSlot_3(void* a, const Tag140e1ff20& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot(void* a, void* b)
{
    BGSEquipSlot_ForEachBaseSlot_3(a, Tag140e1ff20(), b);
}
}   // namespace f4m_140e1ff20

// @f4 0x140e1ff30
// BGSEquipSlot::ForEachRequiredBaseSlot<<lambda_5a9970005eded8196be7e5d68cd0cb76> >   bgsequipslot.h:79
namespace f4m_140e1ff40 {
// An empty tag object.
struct Tag140e1ff40 {
};
void BGSEquipSlot_ForEachBaseSlot_2(void* a, const Tag140e1ff40& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot_2(void* a, void* b)
{
    BGSEquipSlot_ForEachBaseSlot_2(a, Tag140e1ff40(), b);
}
}   // namespace f4m_140e1ff40

// @f4 0x140e1ff50
// BGSInventoryItem::ForEachStack<<lambda_33b29fccd4d8259b65014aaecc8038b8> >   bgsinventoryitem.h:265
namespace f4m_140e1ff60 {
struct SearchNode
{
    void* value;
    void* unknown08;
    SearchNode* next;
};

struct SearchData
{
    void** value;
    int* count;
};

struct SearchList
{
    void* unknown00;
    SearchNode* head;
};

extern bool BGSInventoryItem_Stack_op_equals(SearchNode* node, void* value);

int BGSInventoryItem_ForEachStack(SearchList* list, SearchData* search)
{
    SearchNode* node = list->head;
    int missing = 1;
    while (missing == 1 && node)
    {
        void* value = *search->value;
        bool found = BGSInventoryItem_Stack_op_equals(node, value);
        if (!found)
        {
            ++*search->count;
        }
        node = node->next;
        missing = !found;
    }
    return missing;
}
}   // namespace f4m_140e1ff60

// @f4 0x140e1ffc0
// ObjectEquipParams::GetInstanceData<BGSObjectInstanceT<TESBoundObject> >   actorequipmanager.h:71
namespace f4m_140e1ffd0 {
// src: PC_PDB_2019 0x140e1ffd0
struct TBO_InstanceData { virtual ~TBO_InstanceData(); volatile long refCount; };
struct BGSObjectInstanceT { void* field00; TBO_InstanceData* instance; };
struct ObjectEquipParams { const TBO_InstanceData* GetInstanceData(const BGSObjectInstanceT& aEquipItem); };
struct P { TBO_InstanceData* ptr; };
const TBO_InstanceData* ObjectEquipParams::GetInstanceData(const BGSObjectInstanceT& aEquipItem)
{
    P h = { aEquipItem.instance };
    if (h.ptr != nullptr && _InterlockedDecrement(&h.ptr->refCount) == 0) delete h.ptr;
    return h.ptr;
}
}   // namespace f4m_140e1ffd0

// @f4 0x140e1fff0
// BGSLoadGameBuffer::LoadFormID<BGSEquipSlot const >   bgsloadgamebuffer.h:123
namespace f4m_140e20000 {
// src: RTTI
class BGSEquipSlot : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSEquipSlot; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSEquipSlot** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSEquipSlot*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_140e20000

// @f4 0x140e206d0
// BGSObjectInstanceT<TESBoundObject>::BGSObjectInstanceT<TESBoundObject>
namespace f4m_140e206e0 {
void BGSObjectInstance_ctor_2(void* apThis);

void* BGSObjectInstanceT_ctor(void* apThis)
{
	BGSObjectInstance_ctor_2(apThis);
	return apThis;
}
}   // namespace f4m_140e206e0

// @f4 0x140e206f0
// BGSObjectInstanceT<TESBoundObject>::BGSObjectInstanceT<TESBoundObject>   bgsobjectinstance.h:63
namespace f4m_140e20700 {
void BGSObjectInstance_ctor(void* apThis);

void* BGSObjectInstanceT_ctor_2(void* apThis)
{
	BGSObjectInstance_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140e20700

// @f4 0x140e20a50
// BSTEventSource<ActorEquipManagerEvent::Event>::Notify   bstevent.h:207
namespace f4m_140e20a60 {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e20a60Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140e20a60Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140e20a60;
class Unknown140e20a60;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140e20a60 {
public:
    virtual ~UnknownSink140e20a60();
    virtual int ProcessEvent(const UnknownEvent140e20a60* event, Unknown140e20a60* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140e20a60 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140e20a60*> sinks;
    BSTArray<UnknownSink140e20a60*> pendingRegisters;
    BSTArray<UnknownSink140e20a60*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_Notify(const UnknownEvent140e20a60* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140e20a60::BSTEventSource_Notify(const UnknownEvent140e20a60* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140e20a60

// @f4 0x142aa73f0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142aa7400 {
struct RegistrySlot
{
    void* entry;
    uint64_t state;
};

extern RegistrySlot DAT_1438cd038[];
void destroy_HandleEntries();
void atexit_f(void (*cleanup)());

void init_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    RegistrySlot* slot = DAT_1438cd038;
    do
    {
        --remaining;
        slot->entry = 0;
        ++slot;
    } while (remaining >= 0);

    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142aa7400

// @f4 0x142aa7420
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142aa7430 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142aa7430

// @f4 0x142aa7430
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142aa7440 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142aa7440()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142aa7440

// @f4 0x142aa7480
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142aa7490 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142aa7490

// @f4 0x142aa7490
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142aa74a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142aa74a0

// @f4 0x142aa74a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142aa74b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142aa74b0

// @f4 0x142aa74b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTrait   bsresourcestreamer.h:162
namespace f4m_142aa74c0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142aa74c0

// @f4 0x142aa74c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa74d0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142aa74d0

// @f4 0x142aa74d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142aa74e0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142aa74e0

// @f4 0x142aa74e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142aa74f0 {
void destroy_MaxKeyValue_7();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_7()
{
    atexit_f(destroy_MaxKeyValue_7);
}
}   // namespace f4m_142aa74f0

// @f4 0x142aa74f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBT   bsresourcestreamer.h:162
namespace f4m_142aa7500 {
void destroy_MaxKeyValue_8();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_8()
{
    atexit_f(destroy_MaxKeyValue_8);
}
}   // namespace f4m_142aa7500

// @f4 0x142aa7500
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142aa7510 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142aa7510

// @f4 0x142aa7520
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142aa7530 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142aa7530

// @f4 0x142aa7540
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142aa7550 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142aa7550

// @f4 0x142aa7550
// `anonymous namespace'::`dynamic initializer for 'EquipLock''   actorequipmanager.cpp:55
namespace f4m_142aa7560 {
extern int DAT_145ac72cc;

void init_EquipLock()
{
    DAT_145ac72cc = 0;
}
}   // namespace f4m_142aa7560

// @f4 0x142aa7560
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aa7570 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aa7570

// @f4 0x142aa7580
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aa7590 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aa7590

// @f4 0x142aa75a0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aa75b0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aa75b0

// @f4 0x142aa75c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aa75d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aa75d0

// @f4 0x142aa75e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aa75f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aa75f0

// @f4 0x142aa7600
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aa7610 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ac72e4;
extern float DAT_145ac72e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ac72e4 = fBS2HkScaleSC_f;
	DAT_145ac72e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aa7610

// @f4 0x142aa7630
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aa7640 {
extern float fHk2BSScaleSC;
extern NiPoint3 vHk2BSScaleSC_f;

// Dynamic initializer: sets every component of the vector to the shared value.
void bhkConvert_init_vHk2BSScaleSC()
{
    float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f.x = value;
    vHk2BSScaleSC_f.y = value;
    vHk2BSScaleSC_f.z = value;
}
}   // namespace f4m_142aa7640

// @f4 0x142bdf010
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bdf020 {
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
void DestroyNiPtrArray_142bdf020() {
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
}   // namespace f4m_142bdf020

// @f4 0x142bdf070
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bdf080 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bdf080

// @f4 0x142bdf080
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bdf090 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bdf090

// @f4 0x142bdf090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bdf0a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bdf0a0

// @f4 0x142bdf0a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSShaderData *,BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::D
namespace f4m_142bdf0b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bdf0b0

// @f4 0x142bdf0b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bdf0c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bdf0c0

// @f4 0x142bdf0c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bdf0d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bdf0d0

// @f4 0x142bdf0d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bdf0e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bdf0e0

// @f4 0x142bdf0e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bdf0f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bdf0f0
