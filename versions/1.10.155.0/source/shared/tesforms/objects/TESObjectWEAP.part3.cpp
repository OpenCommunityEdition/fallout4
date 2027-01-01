#include "f4_common.h"
#include "BSTArray.h"
#include <math.h>
#include <new>

// @f4 0x140348360
// TESObjectWEAP::RangedData::operator==   tesobjectweap.cpp:2915
namespace f4m_140348370 {
struct Cls_140348370 {
    uint64_t unk00;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    float unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint8_t unk2c;
};

extern "C" bool TESObjectWEAP_RangedData_op_equals(const Cls_140348370* self, const Cls_140348370* other)
{
    if (self->unk08 == other->unk08 &&
        self->unk0c == other->unk0c &&
        self->unk10 == other->unk10 &&
        self->unk14 == other->unk14 &&
        self->unk18 == other->unk18 &&
        self->unk1c == other->unk1c &&
        self->unk20 == other->unk20 &&
        self->unk2c == other->unk2c &&
        self->unk00 == other->unk00 &&
        self->unk28 == other->unk28 &&
        self->unk24 == other->unk24)
    {
        return true;
    }
    return false;
}
}   // namespace f4m_140348370

// @f4 0x140348cc0
// TESObjectWEAP::InstanceData::operator==   tesobjectweap.cpp:975
namespace f4m_140348cd0 {
class ActorValueInfo;
class BGSAimModel;
class BGSBlockBashData;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSKeywordForm;
class BGSSoundDescriptorForm;
class BGSZoomData;
class SpellItem;
class TESAmmo;
class TESLevItem;
class EnchantmentItem;
class BGSMaterialSwap;
class TESForm;
struct BGSTypedFormValuePair { union SharedVal; };
template<class First, class Second> struct BSTTuple;
template<class T, class Allocator = BSTArrayHeapAllocator> class BSTArray;

struct TBO_InstanceData {
    virtual ~TBO_InstanceData();
    unsigned referenceCount;
};
class TESObjectWEAP {
public:
    struct RangedData {
        bool TESObjectWEAP_RangedData_op_equals(const RangedData& rhs) const;
    };
    struct InstanceData : TBO_InstanceData {
        BGSSoundDescriptorForm* attackSound;
        BGSSoundDescriptorForm* attackSound2D;
        BGSSoundDescriptorForm* attackLoop;
        BGSSoundDescriptorForm* attackFailSound;
        BGSSoundDescriptorForm* idleSound;
        BGSSoundDescriptorForm* equipSound;
        BGSSoundDescriptorForm* unEquipSound;
        BGSSoundDescriptorForm* fastEquipSound;
        BGSBlockBashData* blockBashData;
        BGSImpactDataSet* impactDataSet;
        TESLevItem* npcAddAmmoList;
        TESAmmo* ammo;
        BGSEquipSlot* equipSlot;
        SpellItem* effect;
        BGSKeywordForm* keywords;
        BGSAimModel* aimModel;
        BGSZoomData* zoomData;
        RangedData* rangedData;
        BSTArray<EnchantmentItem*>* enchantments;
        BSTArray<BGSMaterialSwap*>* materialSwaps;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* damageTypes;
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> >* actorValues;
        float attackSeconds;
        float reloadSpeed;
        float speed;
        float reach;
        float minRange;
        float maxRange;
        float attackDelaySec;
        float damageToWeaponMult;
        float outOfRangeDamageMult;
        float secondaryDamage;
        float criticalChargeBonus;
        float weight;
        float soundLevelMult;
        float attackActionPointCost;
        float fullPowerSeconds;
        float minPowerPerShot;
        float colorRemappingIndex;
        float criticalDamageMult;
        int32_t staggerValue;
        uint32_t value;
        uint32_t flags;
        int32_t soundLevel;
        int32_t hitBehavior;
        ActorValueInfo* skill;
        ActorValueInfo* resistance;
        uint16_t ammoCapacity;
        uint16_t attackDamage;
        uint16_t rank;
        int8_t accuracyBonus;
        uint8_t type;
        bool operator==(const InstanceData& rhs) const;
    };
};

// src: RTTI and modding community, TESObjectWEAP::InstanceData fields
bool TESObjectWEAP::InstanceData::operator==(const InstanceData& rhs) const {
    return attackSound == rhs.attackSound &&
           attackSound2D == rhs.attackSound2D &&
           attackLoop == rhs.attackLoop &&
           attackFailSound == rhs.attackFailSound &&
           idleSound == rhs.idleSound &&
           equipSound == rhs.equipSound &&
           unEquipSound == rhs.unEquipSound &&
           fastEquipSound == rhs.fastEquipSound &&
           blockBashData == rhs.blockBashData &&
           impactDataSet == rhs.impactDataSet &&
           npcAddAmmoList == rhs.npcAddAmmoList &&
           ammo == rhs.ammo &&
           equipSlot == rhs.equipSlot &&
           effect == rhs.effect &&
           keywords == rhs.keywords &&
           aimModel == rhs.aimModel &&
           zoomData == rhs.zoomData &&
           attackSeconds == rhs.attackSeconds &&
           reloadSpeed == rhs.reloadSpeed &&
           speed == rhs.speed &&
           reach == rhs.reach &&
           minRange == rhs.minRange &&
           maxRange == rhs.maxRange &&
           attackDelaySec == rhs.attackDelaySec &&
           damageToWeaponMult == rhs.damageToWeaponMult &&
           outOfRangeDamageMult == rhs.outOfRangeDamageMult &&
           secondaryDamage == rhs.secondaryDamage &&
           criticalChargeBonus == rhs.criticalChargeBonus &&
           weight == rhs.weight &&
           soundLevelMult == rhs.soundLevelMult &&
           accuracyBonus == rhs.accuracyBonus &&
           attackActionPointCost == rhs.attackActionPointCost &&
           fullPowerSeconds == rhs.fullPowerSeconds &&
           minPowerPerShot == rhs.minPowerPerShot &&
           value == rhs.value &&
           flags == rhs.flags &&
           soundLevel == rhs.soundLevel &&
           hitBehavior == rhs.hitBehavior &&
           skill == rhs.skill &&
           resistance == rhs.resistance &&
           ammoCapacity == rhs.ammoCapacity &&
           criticalDamageMult == rhs.criticalDamageMult &&
           attackDamage == rhs.attackDamage &&
           rank == rhs.rank &&
           type == rhs.type &&
           staggerValue == rhs.staggerValue &&
           colorRemappingIndex == rhs.colorRemappingIndex &&
           ((!rangedData && !rhs.rangedData) ||
            (rangedData && rhs.rangedData && rangedData->TESObjectWEAP_RangedData_op_equals(*rhs.rangedData)));
}
}   // namespace f4m_140348cd0

// @f4 0x140349140
// TESObjectWEAP::InstanceData::SetupBowData   tesobjectweap.cpp:1033
namespace f4m_140349150 {
// src: PC_PDB_2019 0x140349150
// Copy the bow ranged data into the instance, allocating a default block first
// when the source still holds all default values.

namespace TESObjectWEAP
{
    struct RangedData
    {
        void* pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
        float fSightedTransitionSeconds;
        unsigned int fRumblePeriod;
        unsigned int eRumblePattern;
        unsigned char cNumProjectiles;
    };

    struct InstanceData
    {
        unsigned char reserved[0x98];
        RangedData* pRangedData;
        void SetupBowData(const RangedData& arRangedData);
    };
}

struct CtxSaved { unsigned int value; };

class MemoryManager
{
    friend void TESObjectWEAP::InstanceData::SetupBowData(const TESObjectWEAP::RangedData&);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apiState);
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiFlags, bool abZero);
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern unsigned int _tls_index;
static __declspec(thread) unsigned char tlsLead[0x9c0];
extern __declspec(thread) unsigned int etMemContextS;



void TESObjectWEAP::InstanceData::SetupBowData(const RangedData& arRangedData)
{
    if (!pRangedData)
    {
        if (0.0f != arRangedData.fFireSeconds ||
            0.5f != arRangedData.fFiringRumbleLeftMotorStrength ||
            1.0f != arRangedData.fFiringRumbleRightMotorStrength ||
            0.33f != arRangedData.fFiringRumbleDuration ||
            0.0f != arRangedData.fReloadSeconds ||
            0.0f != arRangedData.fBoltChargeSeconds ||
            0.25f != arRangedData.fSightedTransitionSeconds ||
            1 != arRangedData.cNumProjectiles ||
            nullptr != arRangedData.pOverrideProjectile ||
            0 != arRangedData.eRumblePattern ||
            0 != arRangedData.fRumblePeriod)
        {
            CtxSaved savedCtx; savedCtx.value = etMemContextS; etMemContextS = 0x62;
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            RangedData* pNew = (RangedData*)DAT_1438cc980.Allocate(0x30, 0, false);
            if (pNew)
            {
                pNew->pOverrideProjectile = nullptr;
                pNew->fFireSeconds = 0.0f;
                pNew->fFiringRumbleLeftMotorStrength = 0.5f;
                pNew->fFiringRumbleRightMotorStrength = 1.0f;
                pNew->fFiringRumbleDuration = 0.33f;
                pNew->fReloadSeconds = 0.0f;
                pNew->fBoltChargeSeconds = 0.0f;
                pNew->fSightedTransitionSeconds = 0.25f;
                pNew->fRumblePeriod = 0;
                pNew->eRumblePattern = 0;
                pNew->cNumProjectiles = 1;
            }
            else
                pNew = 0;
            pRangedData = pNew;
            etMemContextS = savedCtx.value;
        }
    }
    if (pRangedData)
        *pRangedData = arRangedData;
}
}   // namespace f4m_140349150

// @f4 0x14034c900
// TESObjectWEAP::SetIronSightFOV   tesobjectweap.cpp:2082
namespace f4m_14034c910 {
extern int DAT_1438cce00;   // MemoryManager singleton init state
extern char DAT_1438cc980;  // MemoryManager singleton
// The default iron-sight field of view: no zoom data is made just to hold it.
extern const float BGSZoomData_fDefaultFOVMult;

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();

// src: PC_PDB_2019
class TESForm
{
public:
    void SetTemporary() throw();
};

// src: PC_PDB_2019
class BGSZoomData : public TESForm
{
public:
    BGSZoomData() throw();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void* block);

    char m_pad[0x20];
    float fFOVMult;                         // +0x20
    int iOverlay;                           // +0x24
    uint32_t uiImageSpaceModFormID;         // +0x28
    float fCameraOffset[3];                 // +0x2c
    void* pImageSpaceModifier;              // +0x38
};

// src: PC_PDB_2019
class TESObjectWEAP
{
public:
    void SetIronSightFOV(float afVal);

    char m_pad[0x228];
    BGSZoomData* pZoomData;  // +0x228 (WeaponData +0x90)
};

// src: PC_PDB_2019 0x14034c910
void TESObjectWEAP::SetIronSightFOV(float afVal)
{
    if (afVal != BGSZoomData_fDefaultFOVMult && !pZoomData)
    {
        MemoryContextScope scope(0x62);
        pZoomData = new BGSZoomData;
        pZoomData->SetTemporary();
    }
    if (pZoomData)
        pZoomData->fFOVMult = afVal;
}
}   // namespace f4m_14034c910

// @f4 0x14034c9f0
// TESObjectWEAP::CalcSightsAdjustedFOV   tesobjectweap.cpp:2936
namespace f4m_14034ca00 {
extern float BGSZoomData_fDefaultFOVMult;     // "unset" sentinel
extern float DEG_TO_RAD;
extern float DAT_142c4b1a0;
extern float DAT_142c49180;
extern float RAD_TO_DEG;

struct Reference_14034ca00
{
    char pad00[0x20];
    float scale;                // 0x20
};

struct Target_14034ca00
{
    char pad00[0x90];
    Reference_14034ca00* reference;      // 0x90
};

struct Camera_14034ca00
{
    char pad00[0x228];
    Reference_14034ca00* fallback;      // 0x228

    float TESObjectWEAP_CalcSightsAdjustedFOV(float value, Target_14034ca00* target);
};

float Camera_14034ca00::TESObjectWEAP_CalcSightsAdjustedFOV(float value, Target_14034ca00* target)
{
    float sentinel = BGSZoomData_fDefaultFOVMult;
    float scale = sentinel;
    Reference_14034ca00* reference = 0;
    if (target)
        reference = target->reference;
    if (!reference)
        reference = fallback;
    if (reference)
        scale = reference->scale;
    if (scale > 0.0f && value != sentinel)
        return atanf(tanf(DEG_TO_RAD * value * DAT_142c4b1a0) / scale) * DAT_142c49180 * RAD_TO_DEG;
    return value;
}
}   // namespace f4m_14034ca00

// @f4 0x140352b50
// WeaponUtils::GetAnimationTimes   tesobjectweap.cpp:338
namespace f4m_140352b60 {
enum WeaponFlagBit {
  unusedInCombat = 6,
  chargingAttack = 9,
  automatic = 15,
  notPlayable = 20,
  boltAction = 22
};
struct WeaponInstance {
  template <unsigned Bit> unsigned char bit() const {
    return static_cast<unsigned char>(flags >> Bit) & 1;
  }
  virtual void destroy();
  virtual void *animationData();
  char data[0x108];
  unsigned flags;
  char ammo[0x1c];
  unsigned short capacity;
};
struct Weapon {
  char form[0x2a8];
  unsigned flags;
  char ammunition[0x1c];
  unsigned short capacity;
  char timing[5];
  signed char kind;
  template <unsigned Bit> unsigned char bit() const {
    return static_cast<unsigned char>(flags >> Bit) & 1;
  }
  template <unsigned Bit>
  unsigned char test(const WeaponInstance *instance) const {
    return instance ? instance->bit<Bit>() : bit<Bit>();
  }
};
struct ActorBase;
struct Actor;
struct ActorMethods {
  void (*methods[170])();
  void (*setBase)(Actor *, ActorBase *);
};
struct Actor {
  ActorMethods *methods;
};
struct DataHandler;
struct FindWeaponActor {
  ActorBase **result;
  Weapon *weapon;
};
extern DataHandler *DAT_1458cf080;
extern ActorBase *TESForm_GetFormByNumericID(unsigned);
extern void TESDataHandler_ForEachFormOfType(DataHandler *, unsigned, FindWeaponActor &);
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager *, int *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, size_t, bool);
extern Actor *Actor_ctor(void *, unsigned);
extern void TESForm_SetTemporary(Actor *);
struct AnimationTag {
  const char *name;
};
extern const AnimationTag *BSFixedString_QEmptyString();
extern AnimationTag FixedStrings_strWeaponFire, FixedStrings_strReloadEnd;
extern float WeaponUtils_CalculateWeaponAnimationTime(ActorBase *, Actor *, Weapon *, void *, unsigned,
                           const char *, const AnimationTag *);
extern unsigned *TESObjectREFR_GetHandle(Actor *, unsigned *);
extern void BSPointerHandleManagerInterface_Destroy(unsigned *);
bool WeaponUtils_GetAnimationTimes(Weapon *weapon, WeaponInstance *instance, float &attack,
                   float &fire, float &reload, float &bolt) {
  attack = fire = reload = bolt = -1.0f;
  if (!(weapon->test<unusedInCombat>(0))) {
    ActorBase *base = 0;
    if (!(weapon->test<notPlayable>(instance)))
      base = TESForm_GetFormByNumericID(7);
    else {
      FindWeaponActor search = {&base, weapon};
      TESDataHandler_ForEachFormOfType(DAT_1458cf080, 45, search);
    }
    if (base) {
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
      void *memory = MemoryManager_Allocate(&DAT_1438cc980, 0x490, 16, true);
      Actor *actor = memory ? Actor_ctor(memory, 0) : 0;
      TESForm_SetTemporary(actor);
      actor->methods->setBase(actor, base);
      void *data = instance ? instance->animationData() : 0;
      unsigned action;
      if (unsigned(int(weapon->kind) + 1) <= 7)
        action = 37;
      else if (static_cast<unsigned char>(weapon->kind - 10) <= 1)
        action = 118;
      else
        action = weapon->test<automatic>(instance) ? 116 : 113;
      attack =
          WeaponUtils_CalculateWeaponAnimationTime(base, actor, weapon, data, action,
                        "finding length of attack animation", BSFixedString_QEmptyString());
      if (weapon->test<chargingAttack>(instance))
        action = 114;
      fire =
          (weapon->kind == 7 || weapon->kind == 9) ||
                  (static_cast<unsigned char>(weapon->kind - 10) <= 1)
              ? WeaponUtils_CalculateWeaponAnimationTime(base, actor, weapon, data, action,
                              "length of fire animation",
                              action == 114 ? BSFixedString_QEmptyString() : &FixedStrings_strWeaponFire)
              : -1.0f;
      reload = (weapon->kind == 7 || weapon->kind == 9) &&
                       (instance ? instance->capacity : weapon->capacity)
                   ? WeaponUtils_CalculateWeaponAnimationTime(base, actor, weapon, data, 108,
                                   "length of reload animation", &FixedStrings_strReloadEnd)
                   : -1.0f;
      bolt = (weapon->kind == 7 || weapon->kind == 9) &&
                     (weapon->test<boltAction>(instance))
                 ? WeaponUtils_CalculateWeaponAnimationTime(base, actor, weapon, data, 109,
                                 "length of bolt charge animation",
                                 BSFixedString_QEmptyString())
                 : -1.0f;
      unsigned handle;
      BSPointerHandleManagerInterface_Destroy(TESObjectREFR_GetHandle(actor, &handle));
    }
  }
  return attack > 0 || fire >= 0 || reload > 0 || bolt > 0;
}
}   // namespace f4m_140352b60

// @f4 0x140357140
// `anonymous namespace'::SetRangedData<<lambda_2a93d11d1aa1fe4b8eb2e0b1e599198b>,float>   tesobjectweap.cpp:2117
namespace f4m_140357150 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block at +0x1c.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357150
{
	explicit ContextSave_FUN_140357150(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_FUN_140357150
{
	Settings_FUN_140357150() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357150
{
	char pad00[0x98];
	Settings_FUN_140357150* settings;
};

struct Handler_FUN_140357150
{
	void SetRangedData_f(Target_FUN_140357150* a_target, float a_old, float a_new);
};

void Handler_FUN_140357150::SetRangedData_f(Target_FUN_140357150* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357150 save(0x62);
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Settings_FUN_140357150), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357150();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk1C = a_new;
}
}   // namespace f4m_140357150

// @f4 0x140357350
// `anonymous namespace'::SetRangedData<<lambda_4275b6a0a7ad050c7fbd38796e4faffd>,float>   tesobjectweap.cpp:2117
namespace f4m_140357360 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk10 field.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357360
{
	explicit ContextSave_FUN_140357360(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_FUN_140357360
{
	Settings_FUN_140357360() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357360
{
	char pad00[0x98];
	Settings_FUN_140357360* settings;
};

struct Handler_FUN_140357360
{
	void SetRangedData_2(Target_FUN_140357360* a_target, float a_old, float a_new);
};

void Handler_FUN_140357360::SetRangedData_2(Target_FUN_140357360* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357360 save(0x62);
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Settings_FUN_140357360), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357360();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk10 = a_new;
}
}   // namespace f4m_140357360

// @f4 0x140357460
// `anonymous namespace'::SetRangedData<<lambda_434967b20b780a602e2cd695308ccc0d>,float>   tesobjectweap.cpp:2117
namespace f4m_140357470 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk0C field.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357470
{
	explicit ContextSave_FUN_140357470(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_FUN_140357470
{
	Settings_FUN_140357470() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357470
{
	char pad00[0x98];
	Settings_FUN_140357470* settings;
};

struct Handler_FUN_140357470
{
	void SetRangedData_3(Target_FUN_140357470* a_target, float a_old, float a_new);
};

void Handler_FUN_140357470::SetRangedData_3(Target_FUN_140357470* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357470 save(0x62);
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Settings_FUN_140357470), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357470();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk0C = a_new;
}
}   // namespace f4m_140357470

// @f4 0x140357670
// `anonymous namespace'::SetRangedData<<lambda_8727fdf5a4dc718c26737d75b40a9ca8>,float>   tesobjectweap.cpp:2117
namespace f4m_140357680 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk20 field.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357680
{
	explicit ContextSave_FUN_140357680(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_FUN_140357680
{
	Settings_FUN_140357680() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	int unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357680
{
	char pad00[0x98];
	Settings_FUN_140357680* settings;
};

struct Handler_FUN_140357680
{
	void SetRangedData_4(Target_FUN_140357680* a_target, float a_old, float a_new);
};

void Handler_FUN_140357680::SetRangedData_4(Target_FUN_140357680* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357680 save(0x62);
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Settings_FUN_140357680), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357680();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk20 = a_new;
}
}   // namespace f4m_140357680

// @f4 0x140357980
// `anonymous namespace'::SetRangedData<<lambda_e6c73420463155b926f030f436fcfccb>,float>   tesobjectweap.cpp:2117
namespace f4m_140357990 {
// When the new value differs from the old one, makes sure the target owns its
// settings block at +0x98 (allocated on the game heap with the thread's memory
// context set to 0x62), then stores the new value into the block's unk18 field.
extern __declspec(thread) uint32_t etMemContextS;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, unsigned int size, unsigned int alignment, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct ContextSave_FUN_140357990
{
	explicit ContextSave_FUN_140357990(uint32_t a_context) : old(etMemContextS) { etMemContextS = a_context; }
	void Restore() { etMemContextS = old; }
	uint32_t old;
};

struct Settings_FUN_140357990
{
	Settings_FUN_140357990() :
		unk00(0), unk08(0), unk0C(0.5f), unk10(1.0f), unk14(0.33f), unk18(0.0f),
		unk1C(0.0f), unk20(0.25f), unk24(0), unk28(0), unk2C(true)
	{}

	void* unk00;
	int unk08;
	float unk0C;
	float unk10;
	float unk14;
	float unk18;
	float unk1C;
	float unk20;
	int unk24;
	int unk28;
	bool unk2C;
};

struct Target_FUN_140357990
{
	char pad00[0x98];
	Settings_FUN_140357990* settings;
};

struct Handler_FUN_140357990
{
	void SetRangedData_5(Target_FUN_140357990* a_target, float a_old, float a_new);
};

void Handler_FUN_140357990::SetRangedData_5(Target_FUN_140357990* a_target, float a_old, float a_new)
{
	if (a_new != a_old && !a_target->settings) {
		ContextSave_FUN_140357990 save(0x62);
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		void* memory = MemoryManager_Allocate(&DAT_1438cc980, sizeof(Settings_FUN_140357990), 0, false);
		a_target->settings = new (memory) Settings_FUN_140357990();
		save.Restore();
	}
	if (a_target->settings)
		a_target->settings->unk18 = a_new;
}
}   // namespace f4m_140357990

// @f4 0x140357a90
// `anonymous namespace'::SetRangedData<<lambda_e82e90640861685dda88658c90abc6f1>,float>   tesobjectweap.cpp:2117
namespace f4m_140357aa0 {
class HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) uint32_t etMemContextS;  // the thread's memory context

void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void* MemoryManager_Allocate(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

// Saved memory context, restored by hand.
struct SavedContext
{
    uint32_t value;
};

// 0x30-byte block a target creates on demand and keeps at +0x98.
struct ExtraData
{
    void* unk00;     // 00
    uint32_t unk08;  // 08
    float unk0C;     // 0C
    float unk10;     // 10
    float unk14;     // 14
    float unk18;     // 18
    uint32_t unk1C;  // 1C
    float unk20;     // 20
    float unk24;     // 24
    uint32_t unk28;  // 28
    bool unk2C;      // 2C

    void Init()
    {
        unk00 = 0;
        unk08 = 0;
        unk0C = 0.5f;
        unk10 = 1.0f;
        unk14 = 0.33f;
        unk18 = 0.0f;
        unk1C = 0;
        unk20 = 0.25f;
        unk24 = 0.0f;
        unk28 = 0;
        unk2C = true;
    }
};

struct Target
{
    ExtraData* GetExtra() const { return *reinterpret_cast<ExtraData* const*>(reinterpret_cast<const char*>(this) + 0x98); }
    void SetExtra(ExtraData* extra) { *reinterpret_cast<ExtraData**>(reinterpret_cast<char*>(this) + 0x98) = extra; }
};

struct Owner
{
    void SetRangedData_6(Target* target, float current, float value);
};

// Creates the target's block (in memory context 0x62) when the value changes and none exists yet, then stores the
// value in the block when there is one.
void Owner::SetRangedData_6(Target* target, float current, float value)
{
    if (value != current && !target->GetExtra()) {
        SavedContext saved = {etMemContextS};
        etMemContextS = 0x62;
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        ExtraData* mem = static_cast<ExtraData*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(ExtraData), 0, false));
        target->SetExtra(mem ? (mem->Init(), mem) : 0);
        etMemContextS = saved.value;
    }
    ExtraData* extra = target->GetExtra();
    if (extra) {
        extra->unk14 = value;
    }
}
}   // namespace f4m_140357aa0
