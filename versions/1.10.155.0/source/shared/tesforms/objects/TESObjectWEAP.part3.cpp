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
