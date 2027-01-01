#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "Setting.h"
#include <string.h>
#include "TESForm.h"
#include "NiPointer.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include <stddef.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include "BSSpinLock.h"
#include <cstring>
#include <atomic>
#include "MemoryManager.h"
#include <new>

// @f4 0x141053a60
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141053a70 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141053a70

// @f4 0x141053ab0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141053ac0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141053ac0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141053ac0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141053ac0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry141053ac0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry141053ac0** item)
{
    EntryManager141053ac0* manager = DAT_1458cd0a0;
    Entry141053ac0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141053ac0

// @f4 0x141053b00
// CombatMagicItemData::CombatMagicItemData   combatmagiccaster.cpp:354
namespace f4m_141053b10 {
class MagicItem {
public:
    const void* const* methods;
    int GetCastingType() const {
        typedef int (*Query)(const MagicItem*);
        return reinterpret_cast<Query>(const_cast<void*>(methods[105]))(this);
    }
    int GetDelivery() const {
        typedef int (*Query)(const MagicItem*);
        return reinterpret_cast<Query>(const_cast<void*>(methods[107]))(this);
    }
};
class Actor;
class EffectItem;
class CombatController;
class CombatMagicEffectData;
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
class MagicItemTraversalFunctor {
public:
    SETTING_VALUE result;
    MagicItemTraversalFunctor(){memset(&result,0,sizeof(result));}
    virtual bool Visit(EffectItem*)=0;
};
class CombatMagicItemData:public MagicItemTraversalFunctor {
public:
    const MagicItem* pMagic;
    CombatController* pCombatController;
    NiPointer<Actor> spAttacker,spTarget;
    EffectItem* pBestEffect;
    float fBestEffectScore;
    CombatMagicEffectData* pBestEffectData;
    float fTotalScore;
    bool bSelf,bConcentration;
    CombatMagicItemData(const MagicItem* magic,CombatController* controller);
    virtual bool Visit(EffectItem*);
};
// src: PC_PDB_2019 0x141053b10
CombatMagicItemData::CombatMagicItemData(const MagicItem* magic,CombatController* controller)
    :pMagic(magic),pCombatController(controller),pBestEffect(0),fBestEffectScore(-1.0f),pBestEffectData(0),fTotalScore(0) {
    bConcentration=pMagic->GetCastingType()==2;
    bSelf=pMagic->GetDelivery()==0;
}
}   // namespace f4m_141053b10

// @f4 0x141053d60
// CombatMagicItemData::operator()   combatmagiccaster.cpp:411
namespace f4m_141053d70 {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}
namespace EffectArchetypes {
enum ArchetypeID {};
bool IsFlagSet(ArchetypeID aeID, unsigned int aiFlag);
} // namespace EffectArchetypes
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, uint64_t auiData, unsigned int aInitialValue);
}
class ActorValueInfo : public TESForm {};

class EffectSetting : public TESForm {
public:
  struct EffectSettingData {
    char pad00[0x5c];
    float fSecondaryAVWeight;
    EffectArchetypes::ArchetypeID eArchetype;
    ActorValueInfo *pPrimaryAV;
    class BGSProjectile *pProjectileBase;
    class BGSExplosion *pExplosion;
    unsigned int eCastingType;
    unsigned int eDelivery;
    ActorValueInfo *pSecondaryAV;
  };
  char components[0x40];
  void *pFilterValidationFunction;
  void *pFilterValidationItem;
  EffectSettingData data;
  ActorValueInfo *GetPrimaryActorValue() const { return data.pPrimaryAV; }
};

struct EffectItemData {
  float fMagnitude;
  int iArea;
  int iDuration;
};

class EffectItem {
public:
  EffectItemData data;
  EffectSetting *pEffectSetting;
  bool IsHostile();
};

struct CombatMagicEffectData;
struct CombatMagicEffectKey {
  bool bHostile;
  bool bSelf;
  EffectArchetypes::ArchetypeID eArchetype;
  unsigned int uiActorValueID;
  CombatMagicEffectKey(bool abHostile, bool abSelf, EffectArchetypes::ArchetypeID aeArchetype,
                       unsigned int auiActorValueID)
      : bHostile(abHostile), bSelf(abSelf), eArchetype(aeArchetype), uiActorValueID(auiActorValueID) {}

  uint64_t GetKey() const {
    return (uint64_t(uiActorValueID) << 32) | (uint64_t(eArchetype & 0xffff) << 16) |
           (uint64_t(bHostile) << 1) | uint64_t(bSelf);
  }
};

struct EffectDataEntry {
  uint64_t key;
  CombatMagicEffectData *pData;
  EffectDataEntry *pNext;
};

class CombatMagicEffectDataManager {
public:
  char pad00[0x14];
  unsigned int uiCapacity;
  unsigned int uiFree, uiGood;
  EffectDataEntry *pSentinel;
  uint64_t allocator;
  EffectDataEntry *pEntries;
  bool GetAt(const uint64_t &aKey, CombatMagicEffectData *&apData) {
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, aKey, 0);
    EffectDataEntry *pFound = 0;
    if (pEntries) {
      EffectDataEntry *pEntry = pEntries + ((uiCapacity - 1) & uiHash);
      if (pEntry && pEntry->pNext) {
        do {
          if (pEntry->key == aKey) {
            pFound = pEntry;
            break;
          }
          pEntry = pEntry->pNext;
        } while (pEntry && pEntry != pSentinel);
      }
    }
    bool bFound = pFound != 0;
    if (bFound)
      apData = pFound->pData;
    return bFound;
  }
};
extern CombatMagicEffectDataManager *DAT_145ad8330;

class MagicItemTraversalFunctor {
public:
  virtual BSContainer::ForEachResult operator()(EffectItem *apEffect) = 0;
  char pad08[8];
};

class MagicItem;
class CombatController;
class Actor;
template <class T> class NiPointer {
public:
  T *m_pObject;
};

class CombatMagicItemData : public MagicItemTraversalFunctor {
public:
  const MagicItem *pMagic;
  CombatController *pCombatController;
  NiPointer<Actor> spAttacker;
  NiPointer<Actor> spTarget;
  EffectItem *pBestEffect;
  float fBestEffectScore;
  CombatMagicEffectData *pBestEffectData;
  float fTotalScore;
  bool bSelf;
  bool bConcentration;
  virtual BSContainer::ForEachResult operator()(EffectItem *apEffect);

protected:
  void AddEffect(EffectItem *apEffect, CombatMagicEffectData *apEffectData, float afWeight);
};

// src: PC_PDB_2019 0x141053d70
BSContainer::ForEachResult CombatMagicItemData::operator()(EffectItem *apEffect) {
  EffectSetting *pEffectSetting = apEffect->pEffectSetting;
  bool bValueModifier = EffectArchetypes::IsFlagSet(pEffectSetting->data.eArchetype, 2);
  ActorValueInfo *pPrimaryAV = bValueModifier ? pEffectSetting->GetPrimaryActorValue() : 0;
  CombatMagicEffectData *pEffectData;
  if (DAT_145ad8330->GetAt(CombatMagicEffectKey(apEffect->IsHostile(), bSelf, pEffectSetting->data.eArchetype,
                                                pPrimaryAV ? pPrimaryAV->iFormID : 0)
                               .GetKey(),
                           pEffectData))
    AddEffect(apEffect, pEffectData, 1.0f);
  if (bValueModifier && pEffectSetting->data.pSecondaryAV) {
    if (DAT_145ad8330->GetAt(CombatMagicEffectKey(apEffect->IsHostile(), bSelf,
                                                  pEffectSetting->data.eArchetype,
                                                  pEffectSetting->data.pSecondaryAV->iFormID)
                                 .GetKey(),
                             pEffectData))
      AddEffect(apEffect, pEffectData,
                pEffectSetting->data.pSecondaryAV ? pEffectSetting->data.fSecondaryAVWeight : 0.0f);
  }
  return BSContainer::kContinue;
}
}   // namespace f4m_141053d70

// @f4 0x141053f60
// CombatMagicItemData::CreateMagicItem   combatmagiccaster.cpp:466
namespace f4m_141053f70 {
class CombatInventoryItemMagic;
class CombatMagicItemData;
class EffectItem;
class TESForm;
namespace CombatInventoryItem {
enum TYPE {};
}
class CombatMagicItemData {
public:
    CombatInventoryItemMagic * CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const;
};
class EffectItem {
public:
    float GetMagnitude() const;
    int GetDuration() const;
};

// src: PC_PDB_2019 0x141053f70
CombatInventoryItemMagic * CombatMagicItemData::CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const
{
    uint8_t *self = (uint8_t *)this;
    uint32_t a1 = (uint32_t)aeType;
    uint8_t * a2 = (uint8_t *)apItem;
    int v1;
    uint8_t *v2;
    float v3;
    float v4;
    float v5;

    v2 = (uint8_t *)(*(uint64_t (**)(uint32_t, uint8_t *, float))(*(int64_t *)(self + 0x40) + 0x18))(a1,a2,afScore);
    if (self[0x4d] != (uint8_t)0x0) {
        v4 = 0.0f;
    }
    else {
        v1 = ((EffectItem *)(*(uint8_t **)(self + 0x30)))->GetDuration();
        v4 = (float)v1;
    }
    *(uint64_t *)(v2 + 0x38) = *(uint64_t *)(self + 0x30);
    v5 = 1.0f;
    if (v4 > 1.0f) {
        v5 = v4;
    }
    v3 = ((EffectItem *)(*(uint8_t **)(self + 0x30)))->GetMagnitude();
    *(float *)(v2 + 0x44) = v3 * v5;
    *(float *)(v2 + 0x40) = v4;
    return (CombatInventoryItemMagic *)(v2);
}
}   // namespace f4m_141053f70

// @f4 0x141054000
// CombatMagicItemData::CalculateCost   combatmagiccaster.cpp:377
namespace f4m_141054010 {
struct Weapon;
struct ContextGate;

struct HandleReference {
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long referenceState;
};

struct ObjectReference {
    void* dispatch;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formId;
    void* baseObject;
    HandleReference handleReference;
};

struct TargetSource {
    uint8_t sourceState[0x68];
    uint32_t targetHandle;
    uint8_t targetingState[0x10c];
    ObjectReference* target;
};

struct DamageScale {
    void* dispatch;
    float multiplier;
};

struct DamageSettings {
    void* dispatch;
    void* owner;
    DamageScale* scale;
};

struct AttackInfo {
    void* attacker;
    void* combatState;
    Weapon* weapon;
    TargetSource* targetSource;
    void* animation;
    void* attackData;
    ContextGate* activeAttack;
    void* effect;
    DamageSettings* settings;

    float CombatMagicItemData_CalculateCost();
};

extern uint32_t BSUntypedPointerHandle_hNull;
extern bool BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* handle, ObjectReference** target);
extern void* MagicUtilities_GetAssociatedResource(Weapon* weapon, int32_t slot);
extern float MagicItem_GetCost(Weapon* weapon, ObjectReference* target);
extern bool MagicUtilities_UsesResourceWhileCasting(Weapon* weapon, int32_t slot);

struct AttackTarget {
    ObjectReference* retained;
    ObjectReference* selected;
    ObjectReference* direct;
    uint32_t handle;

    void Resolve(const TargetSource& source) {
        uint32_t sourceHandle = source.targetHandle;
        ObjectReference* directTarget = source.target;
        const uint32_t& lookupHandle = directTarget ? BSUntypedPointerHandle_hNull : sourceHandle;
        direct = directTarget;
        handle = lookupHandle;
        retained = 0;
        if (handle) {
            BSPointerHandleManagerInterface_GetSmartPointer(&handle, &retained);
            selected = retained;
        } else {
            selected = direct;
        }
    }

    static void Release(ObjectReference* object) {
        if (object) {
            HandleReference* reference = &object->handleReference;
            const long remaining = _InterlockedExchangeAdd(&reference->referenceState, -1) - 1;
            if ((remaining & 0x3ff) == 0)
                reference->DeleteThis();
        }
    }
};

float AttackInfo::CombatMagicItemData_CalculateCost() {
    void* projectile = MagicUtilities_GetAssociatedResource(weapon, 0);
    if (!activeAttack || !projectile)
        return 0.0f;

    AttackTarget target;
    target.Resolve(*targetSource);
    ObjectReference* retained = target.retained;
    float damage = MagicItem_GetCost(weapon, target.selected);
    if (MagicUtilities_UsesResourceWhileCasting(weapon, 0))
        damage *= settings->scale->multiplier;
    target.Release(retained);
    return damage;
}
}   // namespace f4m_141054010

// @f4 0x141054130
// CombatMagicItemData::AddEffect   combatmagiccaster.cpp:438
namespace f4m_141054140 {
struct EffectItemData
{
    unsigned char pad00[0x10];
};

struct TESCondition
{
    unsigned char pad00[8];
};

struct MagicItem
{
    unsigned char pad00[0x70];
    unsigned int flags;
    unsigned char pad74[0x2c];
    float fA0;
    unsigned char padA4[0x24];
    float fC8;
};

struct EffectItem
{
    EffectItemData data;
    MagicItem* pEffectSetting;
    float fRawCost;
    unsigned int pad1C;
    TESCondition Conditions;
};

class CombatMagicItemData;

struct CombatMagicEffectData
{
    unsigned int eArchetype;
    unsigned int ActorValueID;
    bool bSelf;
    bool bHostile;
    unsigned char pad0A[2];
    float fScoreMult;
    void* pMinimumCastTime;
    void* CreateItem;
    float (*GetEffectMagnitude)();
    float (*GetEffectScore)(CombatMagicItemData*, EffectItem*, CombatMagicEffectData*, float);
};

class CombatMagicItemData
{
 public:
    unsigned char pad00[0x10];
    const MagicItem* pMagic;
    void* pCombatController;
    void* spAttacker;
    void* spTarget;
    EffectItem* pBestEffect;
    float fBestEffectScore;
    CombatMagicEffectData* pBestEffectData;
    float fTotalScore;
    bool bSelf;
    bool bConcentration;

    void AddEffect(EffectItem* apEffect, CombatMagicEffectData* apEffectData, float afWeight);
};

extern "C" float DAT_143721db8;
extern "C" const float DAT_142c48d60;
extern "C" const float DAT_142c4b1a0;
extern "C" int EffectItem_GetDuration(EffectItem* apEffect);

// src: PC_PDB_2019 0x141054140
void CombatMagicItemData::AddEffect(EffectItem* apEffect, CombatMagicEffectData* apEffectData, float afWeight)
{
    float score = apEffectData->GetEffectMagnitude() * afWeight;

    float weight;
    if (bConcentration)
    {
        weight = DAT_143721db8;
    }
    else
    {
        weight = (float)EffectItem_GetDuration(apEffect);
        weight = (weight > DAT_142c48d60) ? weight : DAT_142c48d60;
    }

    MagicItem* setting = apEffect->pEffectSetting;
    if ((setting->flags & 0x600) == 0)
    {
        float fC8 = setting->fC8;
        if (fC8 > 0.0f)
        {
            MagicItem* settingAgain = apEffect->pEffectSetting;
            float fA0 = 0.0f;
            if ((settingAgain->flags & 0x600) == 0)
                fA0 = settingAgain->fA0;
            weight += fA0 * fC8 * DAT_142c4b1a0;
        }
    }
    weight *= score;

    float effectScore = apEffectData->GetEffectScore(this, apEffect, apEffectData, weight);
    effectScore *= apEffectData->fScoreMult;

    bool better = effectScore > fBestEffectScore;
    fTotalScore += effectScore;
    if (better && apEffectData->CreateItem != nullptr)
    {
        fBestEffectScore = effectScore;
        pBestEffect = apEffect;
        pBestEffectData = apEffectData;
    }
}
}   // namespace f4m_141054140

// @f4 0x141054230
// CombatMagicEffectDataManager::CombatMagicEffectDataManager   combatmagiccaster.cpp:332
namespace f4m_141054240 {
// src: PC_PDB_2019 0x141054240 (function name)
// src: PDB 1.10.155 (class, struct, enumeration, enumerator, member, method and parameter names, and the layouts of the
// stand-in types; untouched ranges are gaps named by their offset)

class CombatMagicEffectDataManager;
struct CombatMagicEffectData;

// The static-buffer singleton instance pointer (pinstanceS, src: PDB 1.10.155; no shared-map name).
extern CombatMagicEffectDataManager* DAT_145ad8330;

// src: PDB 1.10.155 (struct template BSTSingletonSDMOpStaticBuffer)
template <class TManager>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct template BSTSDMTraits)
template <class TManager, class TSingletonOp>
struct BSTSDMTraits
{
};

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase)
template <class TTraits>
struct BSTSingletonSDMBase;

// src: PDB 1.10.155 (struct template BSTSingletonSDMBase specialization over BSTSDMTraits)
template <class TManager, class TSingletonOp>
struct BSTSingletonSDMBase<BSTSDMTraits<TManager, TSingletonOp> > : public BSTSDMTraits<TManager, TSingletonOp>, public TSingletonOp
{
};

// src: PDB 1.10.155 (class template BSTSingletonSDM; private copy of flag-only BSTSingletonSDM.h so the base constructor
// records the instance pointer where the game emits the store)
template <class TManager, template <class> class TSingletonOp>
class BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<TManager, TSingletonOp<TManager> > >
{
public:
    BSTSingletonSDM()
    {
        DAT_145ad8330 = static_cast<TManager*>(this);
    }
};

namespace BSCRC32
{
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiInitialValue);
}

// src: PDB 1.10.155 (struct template BSIntToType)
template <int TypeValue>
struct BSIntToType
{
};

namespace BSCRC32
{
    // src: PDB 1.10.155 (CRC size-dispatch helper)
    template <class TCrcData>
    unsigned int CRC(const TCrcData& arData, unsigned int auiInitialValue, BSIntToType<8>)
    {
        unsigned int uiCRC;
        GenerateCRC(uiCRC, *reinterpret_cast<const unsigned __int64*>(&arData), auiInitialValue);
        return uiCRC;
    }

    // src: PDB 1.10.155 (CRC helper)
    template <class TCrcData>
    unsigned int CRC(const TCrcData& arData, unsigned int auiInitialValue)
    {
        return CRC(arData, auiInitialValue, BSIntToType<sizeof(TCrcData)>());
    }
}

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: Key and Value)
template <class TScatterKey, class TScatterValue>
struct BSTScatterTableDefaultKVStorage
{
    TScatterKey Key;
    TScatterValue Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy: Hash)
template <class TScatterKey>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int Hash(const TScatterKey& arKey) const
    {
        return BSCRC32::CRC(arKey, 0);
    }
};

// src: PDB 1.10.155 (struct template BSTScatterTableEntry: protected storage base and pNext)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TScatterKey, TScatterValue>
{
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableHeapAllocator)
template <class TEntry>
struct BSTScatterTableHeapAllocator
{
};

// The terminator entry every scatter table points at before it has a table (src: PDB 1.10.155; no shared-map name).
extern BSTScatterTableEntry<unsigned __int64, CombatMagicEffectData*, BSTScatterTableDefaultKVStorage> DAT_1437b9b70;

// src: PDB 1.10.155 (struct template BSTScatterTableTraits; the typedef names are ours)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage, class THashPolicy, class TAllocator, unsigned int uiMinSize>
struct BSTScatterTableTraits
{
    typedef TScatterKey KeyType;
    typedef TScatterValue ValueType;
    typedef BSTScatterTableEntry<TScatterKey, TScatterValue, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: bases, members, NoOpPreviousValueFunctor, SetAt)
template <class TTraits>
class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
public:
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    struct NoOpPreviousValueFunctor
    {
    };

    // src: PC_PDB_2019 0x14105d010 (the instance for CombatMagicEffectData*)
    template <class TPreviousFunctor>
    bool SetAt(EntryType* apTable, unsigned int auiHashValue, const KeyType& arKey, const ValueType& arValue, TPreviousFunctor& arPreviousFunctor);

    BSTScatterTableKernel()
        : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(&DAT_1437b9b70)
    {
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType* pTerminator;
};

// src: PDB 1.10.155 (class template BSTScatterTableBase: bases, pTable, SetAtImpl, Rehash)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public BSTScatterTableHeapAllocator<typename TTraits::EntryType>
{
public:
    typedef BSTScatterTableKernel<TTraits> KernelType;
    typedef typename TTraits::KeyType KeyType;
    typedef typename TTraits::ValueType ValueType;
    typedef typename TTraits::EntryType EntryType;

    BSTScatterTableBase()
        : pTable(0)
    {
    }

protected:
    template <class TPreviousFunctor>
    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue, TPreviousFunctor& arPreviousValue)
    {
        unsigned int uiHash = this->Hash(aKey);
        bool bSuccess = KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue);
        while (!bSuccess)
        {
            Rehash();
            bSuccess = KernelType::SetAt(pTable, uiHash, aKey, aValue, arPreviousValue);
        }
        return bSuccess;
    }

    bool SetAtImpl(const KeyType& aKey, const ValueType& aValue)
    {
        typename KernelType::NoOpPreviousValueFunctor previousFunctor;
        return SetAtImpl(aKey, aValue, previousFunctor);
    }

public:
    EntryType* pTable;

private:
    // src: PC_PDB_2019 0x141083740 (the instance for CombatMagicEffectData*)
    void Rehash();
};

// src: PDB 1.10.155 (class template BSTScatterTable)
template <class TScatterKey, class TScatterValue, template <class, class> class TStorage, template <class> class THashPolicy, template <class> class TAllocator, unsigned int uiMinSize>
class BSTScatterTable : public BSTScatterTableBase<BSTScatterTableTraits<TScatterKey, TScatterValue, TStorage, THashPolicy<TScatterKey>, TAllocator<BSTScatterTableEntry<TScatterKey, TScatterValue, TStorage> >, uiMinSize> >
{
};

// src: PDB 1.10.155 (struct template BSTDefaultScatterTable)
template <class TScatterKey, class TScatterValue>
struct BSTDefaultScatterTable : public BSTScatterTable<TScatterKey, TScatterValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator, 8>
{
};

// src: PDB 1.10.155 (struct template BSTHashMapTraits; the typedef names are ours)
template <class TScatterKey, class TScatterValue, class TTable>
struct BSTHashMapTraits
{
    typedef TScatterKey KeyType;
    typedef TScatterValue ValueType;
    typedef TTable TableType;
};

// src: PDB 1.10.155 (class template BSTHashMapBase)
template <class TTraits>
class BSTHashMapBase : public TTraits, private TTraits::TableType
{
public:
    bool SetAt(const typename TTraits::KeyType& arKey, const typename TTraits::ValueType& arValue)
    {
        return TTraits::TableType::SetAtImpl(arKey, arValue);
    }
};

// src: PDB 1.10.155 (class template BSTHashMap)
template <class TScatterKey, class TScatterValue, template <class, class> class TTable = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<TScatterKey, TScatterValue, TTable<TScatterKey, TScatterValue> > >
{
};

// src: PDB 1.10.155 (class CombatInventoryItem and nested enum TYPE)
class CombatInventoryItem
{
public:
    enum TYPE
    {
    };
};

struct CombatInventoryItemMagic;
class TESForm;
class EffectItem;
class MagicItem;
class CombatController;
class Actor;
template <class TSettingData> struct SettingT;
class GameSettingCollection;

// src: PDB 1.10.155 (class MagicItemTraversalFunctor; size 0x10)
class MagicItemTraversalFunctor
{
public:
    uint8_t unknown000[0x10];
};

// src: PDB 1.10.155 (namespace EffectArchetypes, enum ArchetypeID and the enumerators used here)
namespace EffectArchetypes
{
    enum ArchetypeID : int
    {
        VALUE_MODIFIER = 0,
        ABSORB = 4,
        DUAL_VALUE_MODIFIER = 5,
        ACCUMULATING_MAGNITUDE = 32,
        PEAK_VALUE_MODIFIER = 34
    };
}

// src: PDB 1.10.155 (struct CombatMagicEffectData, all members; size 0x30)
struct CombatMagicEffectData
{
    EffectArchetypes::ArchetypeID eArchetype;     // 0x00
    unsigned int ActorValueID;                    // 0x04
    bool bSelf;                                   // 0x08
    bool bHostile;                                // 0x09
    float fScoreMult;                             // 0x0c
    SettingT<GameSettingCollection>* pMinimumCastTime;  // 0x10
    CombatInventoryItemMagic* (*CreateItem)(CombatInventoryItem::TYPE, TESForm*, float);  // 0x18
    float (*GetEffectMagnitude)(const class CombatMagicItemData*, EffectItem*, CombatMagicEffectData*);  // 0x20
    float (*GetEffectScore)(const class CombatMagicItemData*, EffectItem*, CombatMagicEffectData*, float);  // 0x28
};

// src: PDB 1.10.155 (class template NiPointer: m_pObject)
// src: PDB 1.10.155 (class CombatMagicItemData, base, all members, CalculateEffectKey; size 0x50)
class CombatMagicItemData : public MagicItemTraversalFunctor
{
public:
    static unsigned __int64 CalculateEffectKey(EffectArchetypes::ArchetypeID aeArchetype, unsigned int aActorValueID, bool abHostile, bool abSelf)
    {
        return (static_cast<unsigned __int64>(aActorValueID) << 32) |
               (static_cast<unsigned __int64>(aeArchetype & 0xffff) << 16) |  // the key's archetype field is sixteen bits wide
               (static_cast<unsigned __int64>(abHostile) << 1) |
               static_cast<unsigned __int64>(abSelf);
    }

    const MagicItem* pMagic;                        // 0x10
    CombatController* pCombatController;            // 0x18
    NiPointer<Actor> spAttacker;                    // 0x20
    NiPointer<Actor> spTarget;                      // 0x28
    EffectItem* pBestEffect;                        // 0x30
    float fBestEffectScore;                         // 0x38
    CombatMagicEffectData* pBestEffectData;         // 0x40
    float fTotalScore;                              // 0x48
    bool bSelf;                                     // 0x4c
    bool bConcentration;                            // 0x4d
};

// CombatMagicEffectDataArray (src: PDB 1.10.155; no shared-map name): the registered effect data table.
extern CombatMagicEffectData CombatMagicEffectDataArray_f[];
// File-static entry count of CombatMagicEffectDataArray (27 entries; no shared-map name): internal linkage lets the
// compiler prove the map-constructor stores cannot alias the count and schedule the loop-entry compare ahead of them.
static unsigned int uiCombatMagicEffectDataCount = 27;

// src: PDB 1.10.155 (class CombatMagicEffectDataManager, base, EffectDataMap, AddEffectData; size 0x38)
class CombatMagicEffectDataManager : public BSTSingletonSDM<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    CombatMagicEffectDataManager();
    // src: PC_PDB_2019 0x141076160 (defined in the class, as the original header defines it: the compiler inlines it at
    // the first call in the constructor and keeps the other four calls out of line)
    void AddEffectData(unsigned __int64 auiKey, CombatMagicEffectData* apEffectData)
    {
        EffectDataMap.SetAt(auiKey, apEffectData);
    }

    BSTHashMap<unsigned __int64, CombatMagicEffectData*> EffectDataMap;  // 0x08
};

// src: PC_PDB_2019 0x141054240
CombatMagicEffectDataManager::CombatMagicEffectDataManager()
{
    for (unsigned int uiIndex = 0; uiIndex < uiCombatMagicEffectDataCount; ++uiIndex)  // index of the registered entry being recorded
    {
        CombatMagicEffectData* pEffectData = &CombatMagicEffectDataArray_f[uiIndex];  // the entry being recorded, used at every registration below
        AddEffectData(CombatMagicItemData::CalculateEffectKey(pEffectData->eArchetype, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
        if (pEffectData->eArchetype == EffectArchetypes::VALUE_MODIFIER)
        {
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::DUAL_VALUE_MODIFIER, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::ACCUMULATING_MAGNITUDE, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::ABSORB, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
            AddEffectData(CombatMagicItemData::CalculateEffectKey(EffectArchetypes::PEAK_VALUE_MODIFIER, pEffectData->ActorValueID, pEffectData->bHostile, pEffectData->bSelf), pEffectData);
        }
    }
}
}   // namespace f4m_141054240

// @f4 0x141054420
// CombatMagicItemSkillChecker::CombatMagicItemSkillChecker   combatmagiccaster.cpp:481
namespace f4m_141054430 {
struct Actor;
struct MagicItem;

class SkillChecker {
public:
    SkillChecker(Actor* a) { memset(&unk08, 0, 8); actor = a; }
    virtual ~SkillChecker();

    void*  unk08; // 0x08
    Actor* actor; // 0x10
};

class CombatMagicItemSkillChecker : public SkillChecker {
public:
    CombatMagicItemSkillChecker(Actor* a, MagicItem* i);
    virtual ~CombatMagicItemSkillChecker();

    MagicItem* item;    // 0x18
    bool       enabled; // 0x20
};

CombatMagicItemSkillChecker::CombatMagicItemSkillChecker(Actor* a, MagicItem* i)
    : SkillChecker(a), item(i), enabled(true)
{
}
}   // namespace f4m_141054430

// @f4 0x141054450
// CombatMagicItemSkillChecker::operator()   combatmagiccaster.cpp:489
namespace f4m_141054460 {
// src: PC_PDB_2019 0x141054460

struct BSContainer {
    enum ForEachResult { kContinue = 0, kStop = 1 };
};

struct EffectSetting {
    char pad0[0x80];
    void* pField80;
    char pad1[0xb8 - 0x88];
    int skillLevel;  // 0xb8
};

struct EffectItem {
    char pad0[16];
    EffectSetting* pEffectSetting;  // 0x10
};

struct SkillValueSource {
    virtual void Slot0() {}
    virtual float GetValue(void* p) { return 0.0f; }
};

struct Actor {
    char pad0[0x58];
    SkillValueSource source;  // 0x58
};

struct MagicItemTraversalFunctor {
    virtual void Slot0();
    char pad0[8];
};

struct CombatMagicItemSkillChecker : MagicItemTraversalFunctor {
    Actor* pCaster;       // 0x10
    const void* pMagic;   // 0x18
    bool bValid;          // 0x20

    virtual BSContainer::ForEachResult operator()(EffectItem* apEffect);
};

BSContainer::ForEachResult CombatMagicItemSkillChecker::operator()(EffectItem* apEffect) {
    EffectSetting* setting = apEffect->pEffectSetting;
    void* f80 = setting->pField80;
    if (f80 != 0) {
        int level = setting->skillLevel;
        float value = pCaster->source.GetValue(f80);
        bValid = value >= (float)level;
    }
    return static_cast<BSContainer::ForEachResult>(bValid != false);
}
}   // namespace f4m_141054460

// @f4 0x1410544b0
// CombatMagicItemSkillChecker::CheckValid   combatmagiccaster.cpp:501
namespace f4m_1410544c0 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned char u20;
};

void MagicItem_Traverse(unsigned __int64, Object*);

unsigned int CombatMagicItemSkillChecker_CheckValid(Object* apThis)
{
	MagicItem_Traverse(apThis->u18, apThis);
	return apThis->u20;
}
}   // namespace f4m_1410544c0

// @f4 0x141054540
// CombatMagicCaster::~CombatMagicCaster   combatmagiccaster.cpp:120
namespace f4m_141054550 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_141054550(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_141054550

// @f4 0x141054580
// CombatMagicCaster::CheckStartCast   combatmagiccaster.cpp:521
namespace f4m_141054590 {
void CombatMagicCaster_CheckCost();

void CombatMagicCaster_CheckStartCast(void)
{
    CombatMagicCaster_CheckCost();
    return;
}
}   // namespace f4m_141054590

// @f4 0x141054590
// CombatMagicCaster::CheckStopCast   combatmagiccaster.cpp:121
namespace f4m_1410545a0 {
class CombatMagicCaster;

bool CombatMagicCaster_CheckStopCast(const CombatMagicCaster*)
{
    return false;
}
}   // namespace f4m_1410545a0

// @f4 0x1410545a0
// CombatMagicCaster::CalcCastMagicChance   combatmagiccaster.cpp:122
namespace f4m_1410545b0 {
extern "C" float DAT_142c48d60;

// src: reasoned — getter for a global float
float CombatMagicCaster_CalcCastMagicChance()
{
    return DAT_142c48d60;
}
}   // namespace f4m_1410545b0

// @f4 0x1410545b0
// CombatMagicCaster::CalcMagicHoldTime   combatmagiccaster.cpp:123
namespace f4m_1410545c0 {
extern "C" float DAT_142c4b198;

// src: reasoned — getter for a global float
float CombatMagicCaster_CalcMagicHoldTime()
{
    return DAT_142c4b198;
}
}   // namespace f4m_1410545c0

// @f4 0x1410545c0
// CombatMagicCaster::GetMagicTarget   combatmagiccaster.cpp:654
namespace f4m_1410545d0 {
struct Object;

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void CombatMagicCaster_GetMagicTarget(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 CombatMagicCaster_GetMagicTarget_2(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2)
{
	CombatMagicCaster_GetMagicTarget(auiArg1, auiArg2, apThis->u18);
	return auiArg1;
}
}   // namespace f4m_1410545d0

// @f4 0x1410545f0
// CombatMagicCaster::NotifyStartCast   combatmagiccaster.cpp:124
namespace f4m_141054600 {
class CombatMagicCaster;

// src: RTTI (slot 11 of CombatMagicCaster's vtable, shared with 14 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_NotifyStartCast(CombatMagicCaster* object)
{
}
}   // namespace f4m_141054600

// @f4 0x141054600
// CombatMagicCaster::NotifyStopCast   combatmagiccaster.cpp:125
namespace f4m_141054610 {
class CombatMagicCaster;

// src: RTTI (slot 12 of CombatMagicCaster's vtable, shared with 8 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_NotifyStopCast(CombatMagicCaster* object)
{
}
}   // namespace f4m_141054610

// @f4 0x141054610
// CombatMagicCaster::SetupAimController   combatmagiccaster.cpp:126
namespace f4m_141054620 {
class CombatMagicCaster;

// src: RTTI (slot 13 of CombatMagicCaster's vtable, shared with 15 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void CombatMagicCaster_SetupAimController(CombatMagicCaster* object)
{
}
}   // namespace f4m_141054620

// @f4 0x141054620
// CombatMagicCaster::SaveGame   combatmagiccaster.cpp:769
namespace f4m_141054630 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
};

void CombatObjectT_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);

void CombatMagicCaster_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u10);
}
}   // namespace f4m_141054630

// @f4 0x141054660
// CombatMagicCaster::LoadGame   combatmagiccaster.cpp:778
namespace f4m_141054670 {
uint64_t CombatObjectT_LoadGame();
uint64_t CombatObjectT_Load(uint64_t);
class DispatchInterface141054670_4b {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual uint64_t Invoke() = 0;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface141054670_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CombatMagicCaster_LoadGame(uint64_t arg1, uint64_t arg2)
{
    CombatObjectT_LoadGame();
    const uint64_t callResult241 = CombatObjectT_Load(arg2);
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (!(value291 == callResult241)) {
        if (!(callResult241 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult241)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult241;
        if (!(value291 == 0)) {
            const uint32_t atomicValue561 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value291)->value));
            if (!(atomicValue561 != 0)) {
                const uint64_t value621 = *reinterpret_cast<const uint64_t*>(value291);
                reinterpret_cast<DispatchInterface141054670_41*>(value291)->Invoke();
            }
        }
    }
    const uint64_t value681 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t callResult751 = reinterpret_cast<DispatchInterface141054670_4b*>(value681)->Invoke();
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = callResult751;
    return callResult751;
}
}   // namespace f4m_141054670

// @f4 0x141054970
// CombatMagicCaster::CheckAlreadyCast   combatmagiccaster.cpp:630
namespace f4m_141054980 {
class MagicItem
{
public:
    virtual ~MagicItem();
    virtual void vfn01() = 0; virtual void vfn02() = 0; virtual void vfn03() = 0; virtual void vfn04() = 0;
    virtual void vfn05() = 0; virtual void vfn06() = 0; virtual void vfn07() = 0; virtual void vfn08() = 0;
    virtual void vfn09() = 0; virtual void vfn0a() = 0; virtual void vfn0b() = 0; virtual void vfn0c() = 0;
    virtual void vfn0d() = 0; virtual void vfn0e() = 0; virtual void vfn0f() = 0; virtual void vfn10() = 0;
    virtual void vfn11() = 0; virtual void vfn12() = 0; virtual void vfn13() = 0; virtual void vfn14() = 0;
    virtual void vfn15() = 0; virtual void vfn16() = 0; virtual void vfn17() = 0; virtual void vfn18() = 0;
    virtual void vfn19() = 0; virtual void vfn1a() = 0; virtual void vfn1b() = 0; virtual void vfn1c() = 0;
    virtual void vfn1d() = 0; virtual void vfn1e() = 0; virtual void vfn1f() = 0; virtual void vfn20() = 0;
    virtual void vfn21() = 0; virtual void vfn22() = 0; virtual void vfn23() = 0; virtual void vfn24() = 0;
    virtual void vfn25() = 0; virtual void vfn26() = 0; virtual void vfn27() = 0; virtual void vfn28() = 0;
    virtual void vfn29() = 0; virtual void vfn2a() = 0; virtual void vfn2b() = 0; virtual void vfn2c() = 0;
    virtual void vfn2d() = 0; virtual void vfn2e() = 0; virtual void vfn2f() = 0; virtual void vfn30() = 0;
    virtual void vfn31() = 0; virtual void vfn32() = 0; virtual void vfn33() = 0; virtual void vfn34() = 0;
    virtual void vfn35() = 0; virtual void vfn36() = 0; virtual void vfn37() = 0; virtual void vfn38() = 0;
    virtual void vfn39() = 0; virtual void vfn3a() = 0; virtual void vfn3b() = 0; virtual void vfn3c() = 0;
    virtual void vfn3d() = 0; virtual void vfn3e() = 0; virtual void vfn3f() = 0; virtual void vfn40() = 0;
    virtual void vfn41() = 0; virtual void vfn42() = 0; virtual void vfn43() = 0; virtual void vfn44() = 0;
    virtual void vfn45() = 0; virtual void vfn46() = 0; virtual void vfn47() = 0; virtual void vfn48() = 0;
    virtual void vfn49() = 0; virtual void vfn4a() = 0; virtual void vfn4b() = 0; virtual void vfn4c() = 0;
    virtual void vfn4d() = 0; virtual void vfn4e() = 0; virtual void vfn4f() = 0; virtual void vfn50() = 0;
    virtual void vfn51() = 0; virtual void vfn52() = 0; virtual void vfn53() = 0; virtual void vfn54() = 0;
    virtual void vfn55() = 0; virtual void vfn56() = 0; virtual void vfn57() = 0; virtual void vfn58() = 0;
    virtual void vfn59() = 0; virtual void vfn5a() = 0; virtual void vfn5b() = 0; virtual void vfn5c() = 0;
    virtual void vfn5d() = 0; virtual void vfn5e() = 0; virtual void vfn5f() = 0; virtual void vfn60() = 0;
    virtual void vfn61() = 0; virtual void vfn62() = 0; virtual void vfn63() = 0; virtual void vfn64() = 0;
    virtual void vfn65() = 0; virtual void vfn66() = 0; virtual void vfn67() = 0; virtual void vfn68() = 0;
    virtual int GetCastingType() const = 0;
};

struct ActiveEffect
{
    void* vftable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    const MagicItem* pSpell;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct It { T* p; It(T* a) : p(a) {} bool operator!=(const It& o) const { return p != o.p; } void operator++() { ++p; } T& operator*() const { return *p; } };
    It begin() { return !size ? 0 : static_cast<T*>(data); }
    It end() { return !size ? 0 : static_cast<T*>(data) + size; }
};

struct ActiveEffectList
{
    BSTArray<ActiveEffect*> effects;
    uint8_t cIterating;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void vfn01() = 0;
    virtual void vfn02() = 0;
    virtual void vfn03() = 0;
    virtual void vfn04() = 0;
    virtual void vfn05() = 0;
    virtual void vfn06() = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;
};

class Actor : public TESObjectREFR, public MagicTarget
{
};

class CombatMagicCaster
{
protected:
    static bool CheckAlreadyCast(Actor* apTarget, MagicItem const* apMagic);
};

// src: PC_PDB_2019 0x141054980
bool CombatMagicCaster::CheckAlreadyCast(Actor* apTarget, MagicItem const* apMagic)
{
    bool bResult = false;
    if (apTarget && apMagic->GetCastingType() != 2)
    {
        ActiveEffectList* pList = apTarget->GetActiveEffectList();
        if (pList)
        {
            ++pList->cIterating;
            for (ActiveEffect* pEffect : pList->effects)
            {
                if (pEffect && pEffect->pSpell == apMagic)
                {
                    bResult = true;
                    break;
                }
                bResult = false;
            }
            --pList->cIterating;
        }
    }
    return bResult;
}
}   // namespace f4m_141054980

// @f4 0x141054a20
// CombatMagicCaster::GetMagicTarget   combatmagiccaster.cpp:645
namespace f4m_141054a30 {
extern unsigned int BSUntypedPointerHandle_hNull;

struct Actor;
struct CombatGroup;
struct CombatState;
struct CombatInventory;
struct CombatBlackboard;
struct CombatBehaviorController;
struct TESCombatStyle;
struct CombatAimController;
struct CombatViewController;
struct CombatArea;
struct CombatTargetSelector;
struct CombatObject;

template <class T>
struct CombatHandlePtrProxy {
  T* pObject;
  unsigned int hObject;

  CombatHandlePtrProxy() : pObject(0), hObject(0) {}

  CombatHandlePtrProxy(const CombatHandlePtrProxy& other)
      : pObject(other.pObject), hObject(other.hObject) {}

  CombatHandlePtrProxy(T* object, unsigned int handle)
      : pObject(object), hObject(0) {
    const unsigned int& chosen = object ? BSUntypedPointerHandle_hNull : handle;
    hObject = chosen;
  }
};

class MagicItem {
 public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual void Slot17();
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual void Slot21();
  virtual void Slot22();
  virtual void Slot23();
  virtual void Slot24();
  virtual void Slot25();
  virtual void Slot26();
  virtual void Slot27();
  virtual void Slot28();
  virtual void Slot29();
  virtual void Slot30();
  virtual void Slot31();
  virtual void Slot32();
  virtual void Slot33();
  virtual void Slot34();
  virtual void Slot35();
  virtual void Slot36();
  virtual void Slot37();
  virtual void Slot38();
  virtual void Slot39();
  virtual void Slot40();
  virtual void Slot41();
  virtual void Slot42();
  virtual void Slot43();
  virtual void Slot44();
  virtual void Slot45();
  virtual void Slot46();
  virtual void Slot47();
  virtual void Slot48();
  virtual void Slot49();
  virtual void Slot50();
  virtual void Slot51();
  virtual void Slot52();
  virtual void Slot53();
  virtual void Slot54();
  virtual void Slot55();
  virtual void Slot56();
  virtual void Slot57();
  virtual void Slot58();
  virtual void Slot59();
  virtual void Slot60();
  virtual void Slot61();
  virtual void Slot62();
  virtual void Slot63();
  virtual void Slot64();
  virtual void Slot65();
  virtual void Slot66();
  virtual void Slot67();
  virtual void Slot68();
  virtual void Slot69();
  virtual void Slot70();
  virtual void Slot71();
  virtual void Slot72();
  virtual void Slot73();
  virtual void Slot74();
  virtual void Slot75();
  virtual void Slot76();
  virtual void Slot77();
  virtual void Slot78();
  virtual void Slot79();
  virtual void Slot80();
  virtual void Slot81();
  virtual void Slot82();
  virtual void Slot83();
  virtual void Slot84();
  virtual void Slot85();
  virtual void Slot86();
  virtual void Slot87();
  virtual void Slot88();
  virtual void Slot89();
  virtual void Slot90();
  virtual void Slot91();
  virtual void Slot92();
  virtual void Slot93();
  virtual void Slot94();
  virtual void Slot95();
  virtual void Slot96();
  virtual void Slot97();
  virtual void Slot98();
  virtual void Slot99();
  virtual void Slot100();
  virtual void Slot101();
  virtual void Slot102();
  virtual void Slot103();
  virtual void Slot104();
  virtual void Slot105();
  virtual void Slot106();
  virtual int GetMagicTargetType();  // reasoned name; slot at 0x358
};

struct CombatArray {
  void* pEntries;
  unsigned long long uiCapacity;
  unsigned long long uiSize;
};

struct CombatController {
  char eventSource[64];
  CombatGroup* pCombatGroup;
  CombatState* pCombatState;
  CombatInventory* pCombatInventory;
  CombatBlackboard* pCombatBlackboard;
  CombatBehaviorController* pBehaviorController;
  unsigned int hAttacker;
  unsigned int hTarget;
  unsigned int hLastTarget;
  int eCurrentStance;
  int eDesiredStance;
  TESCombatStyle* pCurrentCombatStyle;
  char timer[8];
  float fLowMovementDelta;
  unsigned int pad98;
  CombatArray AimControllerArray;
  CombatAimController* pActiveAimController;
  CombatAimController* pCurrentAimController;
  CombatArray ViewControllerArray;
  CombatViewController* pActiveViewController;
  CombatArray CombatAreaArray;
  CombatArea* pActiveCombatArea;
  CombatArray TargetSelectorArray;
  CombatTargetSelector* spDefaultTargetSelector;
  CombatTargetSelector* pActiveTargetSelector;
  CombatArray CombatObjectArray;
  char behaviorTreeMap[48];
  unsigned int uiCacheCount;
  Actor* spCachedAttacker;
  Actor* spCachedTarget;
};

class CombatMagicCaster {
 public:
  static CombatHandlePtrProxy<Actor> GetMagicTarget(
      const CombatController* apCombatController, const MagicItem* apMagic);
};

// src: PC_PDB_2019 0x141054a30
CombatHandlePtrProxy<Actor> CombatMagicCaster::GetMagicTarget(
    const CombatController* apCombatController, const MagicItem* apMagic) {
  return const_cast<MagicItem*>(apMagic)->GetMagicTargetType() == 0
             ? CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker,
                                           apCombatController->hAttacker)
             : CombatHandlePtrProxy<Actor>(apCombatController->spCachedTarget,
                                           apCombatController->hTarget);
}
}   // namespace f4m_141054a30

// @f4 0x141054dd0
// CombatMagicCaster::CheckTargetValid   combatmagiccaster.cpp:662
namespace f4m_141054de0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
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
    virtual Object2* vf10(void*, void*);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};


void* BSPointerHandleManagerInterface_GetSmartPointer(Object3*, void*);
unsigned char CombatMagicCaster_CheckTargetValid(void*, void*, void*);

int CombatMagicCaster_CheckTargetValid_2(Object* apArg1, void* apArg2)
{
    unsigned char tmp[16];
    StackObj20 tmp2;
    Object2* result = (Object2*)(apArg1->vf10(tmp, apArg2));
    tmp2.m0 = 0;
    Object3* sub = (Object3*)&result->m8;
    Object4* value5;
    void* value6;
    if (sub->m0 != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(sub, &tmp2);
        value5 = (Object4*)tmp2.m0;
        value6 = tmp2.m0;
    }
    else
    {
        value5 = 0;
        value6 = result->m0;
    }
    void* value7 = apArg1->m10;
    tmp2.m8 = value6;
    unsigned char result3 = CombatMagicCaster_CheckTargetValid(apArg2, value6, value7);
    if (value5 != 0)
    {
        Object5* sub2 = (Object5*)&value5->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub2->vf1();
        }
    }
    return result3;
}
}   // namespace f4m_141054de0

// @f4 0x141054e70
// CombatMagicCaster::CheckAlreadyCast   combatmagiccaster.cpp:681
namespace f4m_141054e80 {
struct ObjectRefPointer
{
    TESObjectREFR* object;
};

void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t& handle, ObjectRefPointer& out);

struct CombatTargetRef
{
    TESObjectREFR* ref;
    uint32_t handle;
};

class Actor;

bool CombatMagicCaster_CheckAlreadyCast(TESObjectREFR* target, Actor* actor);

struct ResolvedTarget
{
    ObjectRefPointer holder;
    TESObjectREFR* ref;

    ResolvedTarget(const CombatTargetRef& target)
    {
        holder.object = 0;
        if (target.handle) {
            BSPointerHandleManagerInterface_GetSmartPointer(target.handle, holder);
            ref = holder.object;
        } else {
            ref = target.ref;
        }
    }
};

class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual CombatTargetRef GetTarget(void* context);

    uint32_t refCount;
    void* unk10;
    Actor* actor;

    bool CombatMagicCaster_CheckAlreadyCast_2(void* context);
};

// Resolves the current target (by handle when one is set) and tests it against the caster's actor.
bool CombatMagicCaster::CombatMagicCaster_CheckAlreadyCast_2(void* context)
{
    ResolvedTarget resolved(GetTarget(context));
    TESObjectREFR* held = resolved.holder.object;
    bool result = CombatMagicCaster_CheckAlreadyCast(resolved.ref, actor);
    if (held)
        held->DecRefCount();
    return result;
}
}   // namespace f4m_141054e80

// @f4 0x141054f00
// CombatMagicCasterOffensive::GetCategory   combatmagiccaster.cpp:128
namespace f4m_141054f10 {
class CombatMagicCasterOffensive;

int CombatMagicCasterOffensive_GetCategory(const CombatMagicCasterOffensive*)
{
    return 0;
}
}   // namespace f4m_141054f10

// @f4 0x141054f10
// CombatMagicCasterOffensive::CheckStartCast   combatmagiccaster.cpp:793
namespace f4m_141054f20 {
// Whether the caster should start casting: the time since the start at +0x28 has reached the wait at +0x2C, and the cost check passes.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float AITimer_fTimer;   // the current time

class CombatController;

// src: RTTI (CombatMagicCasterOffensive; base CombatMagicCaster); the timer fields are named by their offset
class CombatMagicCasterOffensive
{
public:
    virtual ~CombatMagicCasterOffensive();
    bool CombatMagicCasterOffensive_CheckStartCast(CombatController* controller);
    bool CombatMagicCaster_CheckCost(CombatController* controller);   // checks the cost

    unsigned char unknown008[0x20];
    float unknown028;   // 028
    float unknown02C;   // 02C
};

bool CombatMagicCasterOffensive::CombatMagicCasterOffensive_CheckStartCast(CombatController* controller)
{
    return AITimer_fTimer - unknown028 >= unknown02C && CombatMagicCaster_CheckCost(controller);
}
}   // namespace f4m_141054f20

// @f4 0x141054f50
// CombatMagicCasterOffensive::CheckStopCast   combatmagiccaster.cpp:801
namespace f4m_141054f60 {
// Whether the caster should stop casting: the time since the start at +0x20 has reached the duration at +0x24.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

extern float AITimer_fTimer;   // the current time

class CombatController;

// src: RTTI (CombatMagicCasterOffensive; base CombatMagicCaster); the timer fields are named by their offset
class CombatMagicCasterOffensive
{
public:
    virtual ~CombatMagicCasterOffensive();
    bool CombatMagicCasterOffensive_CheckStopCast(CombatController*);

    unsigned char unknown008[0x18];
    float unknown020;   // 020
    float unknown024;   // 024
};

bool CombatMagicCasterOffensive::CombatMagicCasterOffensive_CheckStopCast(CombatController*)
{
    return AITimer_fTimer - unknown020 >= unknown024;
}
}   // namespace f4m_141054f60

// @f4 0x141055170
// CombatMagicCasterOffensive::NotifyStartCast   combatmagiccaster.cpp:811
namespace f4m_141055180 {
struct Object2;

struct Object2Vtbl
{
    void* pad0[105];
    int (*vf105)(Object2*, void*);
};

struct Object2
{
    Object2Vtbl* vtbl;
};

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18;
    float m20;
    float m24;
};

struct Object3
{
    uint8_t pad0[0x68];
    int m68;
    uint8_t pad6c[0x10c];
    void* m178;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    int m8;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
};

extern int BSUntypedPointerHandle_hNull;
extern float AITimer_fTimer;
extern "C" void* BSPointerHandleManagerInterface_GetSmartPointer(void*, void*);
extern "C" float CombatAIFormulas_CalcCastOffensiveConcentrationMagicCastTime(void*, void*);

void CombatMagicCasterOffensive_NotifyStartCast(Object* apArg1, Object3* apArg2)
{
    int tmp;
    StackObj20 tmp2;
    Object2* obj = apArg1->m18;
    int result = obj->vtbl->vf105(obj, apArg2);
    if (result == 2)
    {
        void* value2 = apArg2->m178;
        tmp = apArg2->m68;
        tmp2.m10 = value2;
        int* sub = value2 != 0 ? &BSUntypedPointerHandle_hNull : &tmp;
        int value4 = *sub;
        tmp2.m0 = 0;
        tmp2.m18 = value4;
        void* value6;
        Object5* value8;
        if (value4 != 0)
        {
            BSPointerHandleManagerInterface_GetSmartPointer(&tmp2.m18, &tmp2);
            value8 = (Object5*)tmp2.m0;
            value6 = value8;
            tmp2.m8 = value8;
        }
        else
        {
            value6 = value2;
            value8 = 0;
            tmp2.m8 = value2;
        }
        float result3 = CombatAIFormulas_CalcCastOffensiveConcentrationMagicCastTime(value6, apArg1->m18);
        apArg1->m20 = AITimer_fTimer;
        apArg1->m24 = result3;
        if (value8 != 0)
        {
            Object6* sub2 = (Object6*)&value8->m20;
            long result4 = _InterlockedExchangeAdd((long*)&sub2->m8, -1);
            if (((result4 - 1) & 0x3ff) == 0)
            {
                sub2->vf1();
            }
        }
    }
}
}   // namespace f4m_141055180

// @f4 0x141055320
// CombatMagicCasterOffensive::SaveGame   combatmagiccaster.cpp:867
namespace f4m_141055330 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Member28_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Object k20;
	Member28_Object k28;
};

void CombatObjectT_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatMagicCasterOffensive_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u10);
	AITimer_SaveGame(&apThis->k20, auiArg1);
	AITimer_SaveGame(&apThis->k28, auiArg1);
}
}   // namespace f4m_141055330

// @f4 0x141055370
// CombatMagicCasterOffensive::LoadGame   combatmagiccaster.cpp:877
namespace f4m_141055380 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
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
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// Casts an offensive spell.  src: PC_PDB_2019 CombatMagicCasterOffensive
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer CastTimer;
    AITimer WaitTimer;
};

// Reads the magic item and both timers from a save game.  src: PC_PDB_2019 0x141055380
void CombatMagicCasterOffensive::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    CastTimer.LoadGame(apLoadGameBuffer);
    WaitTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141055380

// @f4 0x1410553f0
// CombatMagicCasterOffensive::GetObjectType   combatmagiccaster.cpp:129
namespace f4m_141055400 {
extern uint32_t DAT_145ad80b4, DAT_145ad80b0;
extern const char DAT_142d5d0a8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterOffensive; caches the registered type ID.
uint32_t CombatMagicCasterOffensive_GetObjectType() {
    if (!(DAT_145ad80b4 & 1)) {
        DAT_145ad80b4 |= 1;
        return DAT_145ad80b0 = CombatObjectBase_GenerateClassType(DAT_142d5d0a8);
    }
    return DAT_145ad80b0;
}
}   // namespace f4m_141055400

// @f4 0x141055450
// CombatMagicCasterWard::GetCategory   combatmagiccaster.cpp:130
namespace f4m_141055460 {
extern float DAT_143721d70; // the threshold

struct FUN_141055460_Data
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 3 when the data's value (0x10) is below the threshold, else 2.
struct FUN_141055460_Owner
{
    int32_t CombatMagicCasterWard_GetCategory() const;

    uint8_t             unk00[0x10];
    FUN_141055460_Data* data; // 0x10
};

int32_t FUN_141055460_Owner::CombatMagicCasterWard_GetCategory() const
{
    return (DAT_143721d70 > data->value) + 2;
}
}   // namespace f4m_141055460

// @f4 0x141055470
// CombatMagicCasterWard::CheckShouldEquip   combatmagiccaster.cpp:901
namespace f4m_141055480 {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
class ActorValueInfo;
class ActorValue {
public:
  ActorValueInfo *pABSORB_CHANCE, *pACTION_POINTS;
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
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
        _InterlockedIncrement(reinterpret_cast<long *>(&value->m_uiRefCount));
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xd0 - 0x30];
  NiPoint3 location;
};
class Actor : public TESObjectREFR {
public:
  float GetActorValuePercentage(const ActorValueInfo &) const;
  bool IsPointInAimCone(const NiPoint3 &, float) const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char targetState[0x20];
  bool bTargetDetected;
  bool CheckTargetEngaged() const;
};
class CombatController {
public:
  char state[0x48];
  CombatState *pCombatState;
  class CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  CombatState *GetState() const { return pCombatState; }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x38];
  float fDuration;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};

class CombatUtilities {
public:
  static bool IsInAttackRange(Actor *, TESObjectREFR *, float);
};
class CombatMagicCaster {
protected:
  static bool CheckAlreadyCast(Actor *, const MagicItem *);
  static bool CheckTargetValid(const CombatController *, Actor *,
                               const CombatInventoryItemMagic *);
};
class CombatMagicCasterWard : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *,
                               const CombatInventoryItemMagic *) throw();
};
extern float DAT_143721f80, DAT_143721fb0, DAT_143721cf8, DAT_143721d10,
    DEG_120_f;
// src: PC_PDB_2019 0x141055480
bool CombatMagicCasterWard::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool equip = false;
  ActorRef spattacker(apCombatController->Attacker());
  ActorValue &values = BSTSingletonImplicit<ActorValue>::QInstance();
  float minimum = DAT_143721f80;
  if (spattacker.actor->GetActorValuePercentage(*values.pACTION_POINTS) >
          minimum &&
      !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem()) &&
      CheckTargetValid(apCombatController, spattacker.actor, apMagicItem)) {
    ActorRef sptarget(apCombatController->Target());
    if (CombatUtilities::IsInAttackRange(sptarget.actor, spattacker.actor,
                                         DAT_143721fb0)) {
      if (apMagicItem->fDuration > DAT_143721cf8)
        equip = apCombatController->GetState()->bTargetDetected;
      else if (apMagicItem->fDuration > DAT_143721d10)
        equip = apCombatController->GetState()->CheckTargetEngaged();
      else
        equip = sptarget.actor->IsPointInAimCone(spattacker.actor->location,
                                                 DEG_120_f);
    }
  }
  return equip;
}
}   // namespace f4m_141055480

// @f4 0x141055690
// CombatMagicCasterWard::CheckStartCast   combatmagiccaster.cpp:932
namespace f4m_1410556a0 {
// src: reasoned layout from this function: the caster's spell data (a float at +0x40)
struct WardCasterData {
    uint8_t unk00[0x40];
    float unk40;   // 40
};

// src: reasoned layout from this function: the target's data (a flag at +0x20)
struct WardTargetData {
    uint8_t unk00[0x20];
    bool unk20;    // 20
};

// src: reasoned layout from this function: the combat context (the target's data at +0x48)
struct WardContext {
    uint8_t unk00[0x48];
    WardTargetData* target;   // 48
};

// src: RTTI (.?AVCombatMagicCasterWard@@, a CombatMagicCaster); fields from this function
struct CombatMagicCasterWardView {
    uint8_t unk00[0x10];
    WardCasterData* data;   // 10
};

extern float DAT_143721cf8;   // the upper threshold
extern float DAT_143721d10;   // the lower threshold
bool CombatMagicCaster_CheckCost(CombatMagicCasterWardView* caster, WardContext* context);                 // first base check
bool CombatMagicCaster_CheckAlreadyCast_2(CombatMagicCasterWardView* caster, WardContext* context);                 // the blocking check
bool CombatMagicCaster_CheckTargetValid_2(CombatMagicCasterWardView* caster, WardContext* context);                 // second base check
bool CombatState_CheckTargetEngaged(WardTargetData* target);                                                  // the target test
bool CombatMagicCasterWard_CheckForHostileTarget(CombatMagicCasterWardView* caster, WardContext* context, uint32_t flags);  // a further check
bool CombatMagicCasterWard_CheckForIncomingProjectile(CombatMagicCasterWardView* caster, WardContext* context);                 // the last check

// src: RTTI (slot 6 of CombatMagicCasterWard's vtable); the function's name is not known. After the three base
// checks, answers by the caster's +0x40 value: above the upper threshold the target's flag, above the lower one the
// target test, otherwise either of the two further checks.
bool CombatMagicCasterWard_CheckStartCast(CombatMagicCasterWardView* caster, WardContext* context)
{
    if (!CombatMagicCaster_CheckCost(caster, context) || CombatMagicCaster_CheckAlreadyCast_2(caster, context) || !CombatMagicCaster_CheckTargetValid_2(caster, context)) {
        return false;
    }
    float value = caster->data->unk40;
    if (value > DAT_143721cf8) {
        return context->target->unk20;
    }
    if (value > DAT_143721d10) {
        return CombatState_CheckTargetEngaged(context->target);
    }
    if (CombatMagicCasterWard_CheckForHostileTarget(caster, context, 0) || CombatMagicCasterWard_CheckForIncomingProjectile(caster, context)) {
        return true;
    }
    return false;
}
}   // namespace f4m_1410556a0

// @f4 0x1410558b0
// CombatMagicCasterWard::SaveGame   combatmagiccaster.cpp:1118
namespace f4m_1410558c0 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	char pad18[0x8];
	Member20_Object k20;
};

void CombatObjectT_SaveGame();
void CombatObjectT_Save(unsigned __int64, unsigned __int64);
void AITimer_SaveGame(void*, unsigned __int64);

void CombatMagicCasterWard_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatObjectT_SaveGame();
	CombatObjectT_Save(auiArg1, apThis->u10);
	AITimer_SaveGame(&apThis->k20, auiArg1);
}
}   // namespace f4m_1410558c0

// @f4 0x1410558f0
// CombatMagicCasterWard::LoadGame   combatmagiccaster.cpp:1127
namespace f4m_141055900 {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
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
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// A timer of the combat AI.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// Casts a ward.  src: PC_PDB_2019 CombatMagicCasterWard
class CombatMagicCasterWard : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer CooldownTimer;
};

// Reads the magic item and the cooldown timer from a save game.  src: PC_PDB_2019 0x141055900
void CombatMagicCasterWard::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    CooldownTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace f4m_141055900

// @f4 0x141055970
// CombatMagicCasterWard::GetObjectType   combatmagiccaster.cpp:131
namespace f4m_141055980 {
extern uint32_t DAT_145ad80bc, DAT_145ad80b8;
extern const char DAT_142d5d148[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterWard; caches the registered type ID.
uint32_t CombatMagicCasterWard_GetObjectType() {
    if (!(DAT_145ad80bc & 1)) {
        DAT_145ad80bc |= 1;
        return DAT_145ad80b8 = CombatObjectBase_GenerateClassType(DAT_142d5d148);
    }
    return DAT_145ad80b8;
}
}   // namespace f4m_141055980

// @f4 0x141055e20
// CombatMagicCasterRestore::CombatMagicCasterRestore   combatmagiccaster.cpp:1142
namespace f4m_141055e30 {
// addr: 0x141055e30
// src: public symbol PC_PDB_2019 0x141055e30
// CombatMagicCasterRestore::CombatMagicCasterRestore(CombatInventoryItemMagic*)

extern void* DAT_142c4cc38[];
extern void* DAT_142d5cfb8[];
extern void* DAT_142d5d168[];
extern volatile long NiRefObject_ms_uiObjects;

struct ActorValueInfo_141055e30;
struct EffectSetting_141055e30 { unsigned char pad[0xd8]; ActorValueInfo_141055e30* pPrimaryAV; };
struct EffectItem_141055e30 { unsigned char pad[0x10]; EffectSetting_141055e30* pSetting; };

struct Item_141055e30 {
    void** vftable;
    long m_uiRefCount;
    void* GetItem() throw() { return ((void* (*)(Item_141055e30*))vftable[0xb0 / 8])(this); }
};

struct MagicItem_141055e30 : Item_141055e30 {
    unsigned char pad2[0x38 - 0x10];
    EffectItem_141055e30* pEffect;
};

struct RefObj_141055e30 {
    void** vftable;
    long m_uiRefCount;
    __forceinline RefObj_141055e30() throw() : vftable(DAT_142c4cc38), m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
};

struct ItemPtr_141055e30 {
    Item_141055e30* m_pObject;
    __forceinline ItemPtr_141055e30(Item_141055e30* p) throw() : m_pObject(p) { if (m_pObject) _InterlockedIncrement(&m_pObject->m_uiRefCount); }
    __forceinline Item_141055e30* operator->() const throw() { return m_pObject; }
};

struct Caster_141055e30 : RefObj_141055e30 {
    ItemPtr_141055e30 pItem;
    void* pData;
    __forceinline Caster_141055e30(Item_141055e30* apItem) throw() : pItem((vftable = DAT_142d5cfb8, apItem)) {
        pData = pItem->GetItem();
    }
};

struct TimeStamp_141055e30 { float fTime; __forceinline TimeStamp_141055e30(float f) throw() : fTime(f) {} };

struct CasterRestore_141055e30 : Caster_141055e30 {
    TimeStamp_141055e30 fCastStartTimeStamp;
    float fTotalMagnitude;
    ActorValueInfo_141055e30* pActorValue;
    CasterRestore_141055e30(MagicItem_141055e30* apMagicItem) throw();
};

CasterRestore_141055e30::CasterRestore_141055e30(MagicItem_141055e30* apMagicItem) throw() : Caster_141055e30(apMagicItem), fCastStartTimeStamp((vftable = DAT_142d5d168, -FLT_MAX))
{
    fTotalMagnitude = 0.0f;
    pActorValue = apMagicItem->pEffect->pSetting->pPrimaryAV;
}
}   // namespace f4m_141055e30

// @f4 0x141055eb0
// CombatMagicCasterRestore::GetCategory   combatmagiccaster.cpp:132
namespace f4m_141055ec0 {
class CombatMagicCasterRestore;

unsigned int CombatMagicCasterRestore_GetCategory(const CombatMagicCasterRestore*)
{
    return 0x1u;
}
}   // namespace f4m_141055ec0

// @f4 0x141056090
// CombatMagicCasterRestore::CheckStartCast   combatmagiccaster.cpp:1172
namespace f4m_1410560a0 {
class HandleManager;
class ActorValueInfo;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: RTTI (EffectSetting: TESForm at 0; its own members are not used here)
class EffectSetting : public TESForm
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Holds the pointer only: the reference it stands for is dropped by the caller.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: the looked-up object at 00, the object it stands for at 08)
template <class T>
class CombatHandlePtrProxy
{
public:
    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the address of an object, also of a temporary)
template <class T>
inline const T* AddressOf(const T& arObject)
{
    return &arObject;
}

// src: reasoned name (the clock the combat timers are measured against)
extern float AITimer_fTimer;

// src: PC_PDB_2019 (AITimer; 8 bytes)
// src: reasoned name (the two times the timer keeps)
class AITimer
{
public:
    // src: reasoned name (the time since the start has reached the target time)
    bool IsExpired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }

    float fStartTime;           // 00
    float fTargetTime;          // 04
};

// src: PC_PDB_2019 (CombatBlackboardKey<AITimer>)
template <class T>
class CombatBlackboardKey
{
};

// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// src: PC_PDB_2019 0x1409baf30
template <>
AITimer CombatBlackboard::GetValue<AITimer>(const CombatBlackboardKey<AITimer>& arKey) const;

// src: reasoned name (the blackboard key of the timer that spaces out the casts)
extern CombatBlackboardKey<AITimer> MagicRestoreRestrictionTimerKey_f;

// src: PC_PDB_2019 (CombatController; its blackboard at 58)
class CombatController
{
public:
    uint64_t unk00;                         // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    void* pCombatGroup;                     // 40
    void* pCombatState;                     // 48
    void* pCombatInventory;                 // 50
    CombatBlackboard* pCombatBlackboard;    // 58
};

// src: PC_PDB_2019 (EffectItem)
// src: modding-community layout (magnitude, area and duration, then the effect setting at 10)
class EffectItem
{
public:
    float fMagnitude;                   // 00
    uint32_t uiArea;                    // 04
    uint32_t uiDuration;                // 08
    EffectSetting* pEffectSetting;      // 10
};

// src: PC_PDB_2019 (CombatInventoryItemMagic)
// src: reasoned layout (the effect of the spell at 38)
class CombatInventoryItemMagic
{
public:
    virtual ~CombatInventoryItemMagic();

    uint64_t unk08;                     // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    EffectItem* pEffect;                // 38
};

// src: PC_PDB_2019 (CombatMagicCaster: its CombatFormObject base, a counted object, is at 0)
// src: RTTI (the virtual functions: CheckStartCast in slot 6)
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();                                               // 00
    virtual void unk08();                                                       // 08
    virtual void unk10();                                                       // 10
    virtual void unk18();                                                       // 18
    virtual void unk20();                                                       // 20
    virtual void unk28();                                                       // 28
    virtual bool CheckStartCast(const CombatController* apCombatController);   // 30
    virtual void unk38();                                                       // 38
    virtual void unk40();                                                       // 40
    virtual void unk48();                                                       // 48
    // src: reasoned name (the actor the caster aims its spell at)
    virtual CombatHandlePtr<Actor> GetTarget(const CombatController* apCombatController) const;   // 50

protected:
    bool CheckCost(const CombatController* apCombatController) const;          // src: PC_PDB_2019 0x141054cc0
    bool CheckTargetValid(const CombatController* apCombatController) const;   // src: PC_PDB_2019 0x141054de0
    bool CheckAlreadyCast(const CombatController* apCombatController) const;   // src: PC_PDB_2019 0x141054e80

    long m_uiRefCount;                          // 08
    CombatInventoryItemMagic* pMagicItem;       // 10
    void* pMagic;                               // 18
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float fTime;                // 00
};

// src: PC_PDB_2019 (CombatMagicCasterRestore; 0x30 bytes)
class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);

    // src: PC_PDB_2019 0x1410563d0
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
        const EffectSetting& arEffectSetting, const ActorValueInfo* apActorValue, bool abCheckMagnitude);

    AITimeStamp fCastStartTimeStamp;        // 20
    float fTotalMagnitude;                  // 24
    const ActorValueInfo* pActorValue;      // 28
};

// src: PC_PDB_2019 0x1410560a0
bool CombatMagicCasterRestore::CheckStartCast(const CombatController* apCombatController)
{
    // Q14: one result local and one return; with an early return of the result and a separate return of false,
    // the release loads the virtual table into rdx instead of rax.
    bool bResult = false;
    // Cast only when the wait since the last cast is over, the cost can be paid, the spell is not already
    // working and the target is valid.
    if (apCombatController->pCombatBlackboard->GetValue<AITimer>(MagicRestoreRestrictionTimerKey_f).IsExpired() &&
        CheckCost(apCombatController) &&
        !CheckAlreadyCast(apCombatController) &&
        CheckTargetValid(apCombatController))
    {
        // Q14: the target is read through a pointer to the returned value; read from a named copy, the handle
        // and the cached pointer are addressed through the stack and the code is 5 bytes longer.
        const CombatHandlePtr<Actor>* pTargetPtr = AddressOf(GetTarget(apCombatController));
        // The target is looked up by its handle when it has one, else the cached pointer is used.
        // Q14: the looked-up pointer is also kept in a plain local that is released by hand; released through the
        // proxy's own pointer, that pointer is zeroed and reloaded through the stack.
        Actor* pLookedUp = 0;
        CombatHandlePtrProxy<Actor> sptarget;
        if (pTargetPtr->hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pTargetPtr->hObject,
                sptarget.spObject);
            pLookedUp = sptarget.spObject;
            sptarget.pObject = pLookedUp;
        } else {
            sptarget.pObject = pTargetPtr->pObject;
        }
        Actor* pTarget = sptarget.pObject;
        // Q14: the effect setting is read into a local before the call; passed as an argument expression, its
        // loads take other registers.
        const EffectSetting* pEffectSetting = pMagicItem->pEffect->pEffectSetting;
        // See whether the target needs the restore.
        bResult = CheckRestoreTarget(apCombatController, pTarget, *pEffectSetting, pActorValue, false);
        // Drop the reference the lookup added.
        if (pLookedUp)
            pLookedUp->DecRefCount();
    }
    return bResult;
}
}   // namespace f4m_1410560a0

// @f4 0x1410562d0
// CombatMagicCasterRestore::NotifyStartCast   combatmagiccaster.cpp:1212
namespace f4m_1410562e0 {
extern float AITimer_fTimer;

struct Actor_1410562e0
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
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
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual void V57();
    virtual void V58();
    virtual void V59();
    virtual void V60();
    virtual void V61();
    virtual void V62();
    virtual void V63();
    virtual void V64();
    virtual void V65();
    virtual void V66();
    virtual void V67();
    virtual void V68();
    virtual void V69();
    virtual void V70();
    virtual void V71();
    virtual void V72();
    virtual void V73();
    virtual void V74();
    virtual void V75();
    virtual void V76();
    virtual void V77();
    virtual void V78();
    virtual void V79();
    virtual void V80();
    virtual void V81();
    virtual void V82();
    virtual void V83();
    virtual void V84();
    virtual void V85();
    virtual void V86();
    virtual void V87();
    virtual void V88();
    virtual void V89();
    virtual void V90();
    virtual void V91();
    virtual void V92();
    virtual void V93();
    virtual void V94();
    virtual void V95();
    virtual void V96();
    virtual void V97();
    virtual void V98();
    virtual void V99();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual int GetState();
};

struct Config_1410562e0
{
    char pad[0x44];
    float delay;            // 0x44
};

struct CombatMagicCasterRestore_1410562e0
{
    virtual void Pad0();
    char pad08[8];
    Config_1410562e0* config;       // 0x10
    Actor_1410562e0* actor;         // 0x18
    uint32_t timer;                 // 0x20
    float elapsed;                  // 0x24

    void CombatMagicCasterRestore_NotifyStartCast(void* context);
};

void CombatMagicCasterRestore_CheckTotalMagnitude(CombatMagicCasterRestore_1410562e0* self, void* context, float value);

void CombatMagicCasterRestore_1410562e0::CombatMagicCasterRestore_NotifyStartCast(void* context)
{
    union { float f; uint32_t u; } start;
    start.f = AITimer_fTimer;
    timer = start.u;
    if (actor->GetState() != 2)
    {
        elapsed = config->delay + elapsed;
        CombatMagicCasterRestore_CheckTotalMagnitude(this, context, 0.0f);
    }
}
}   // namespace f4m_1410562e0

// @f4 0x141056510
// CombatMagicCasterRestore::Unequip   combatmagiccaster.cpp:1298
namespace f4m_141056520 {
extern "C" float CombatAIFormulas_CalcRestoreRestrictTime(void* self);
extern "C" void CombatBlackboard_Set(void* self, void* a, void* b);
extern "C" float AITimer_fTimer;
extern "C" char MagicRestoreRestrictionTimerKey_f;

struct Cls_141056520 {
    uint8_t unk00[0x58];
    void* field58;
};

struct Cls_141056520_arg {
    uint8_t unk00[0x38];
    void* field38;
};

extern "C" void CombatMagicCasterRestore_Unequip(Cls_141056520* self, Cls_141056520_arg* arg)
{
    void* rax = arg->field38;
    void* rdx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rax) + 0x10);
    void* rcx = *reinterpret_cast<void**>(static_cast<uint8_t*>(rdx) + 0xd8);
    float xmm0 = CombatAIFormulas_CalcRestoreRestrictTime(rcx);
    float buf[2];
    buf[0] = AITimer_fTimer;
    buf[1] = xmm0;
    CombatBlackboard_Set(self->field58, &MagicRestoreRestrictionTimerKey_f, buf);
}
}   // namespace f4m_141056520

// @f4 0x141056570
// CombatMagicCasterRestore::SaveGame   combatmagiccaster.cpp:1307
namespace f4m_141056580 {
// src: reasoned layout from these functions: the save buffer (data at +8, capacity at +0x10, size at +0x14)
struct CasterRestoreSaveBuffer {
    void* vtable;
    char* data;         // 08
    uint32_t capacity;  // 10
    uint32_t size;      // 14
};

void BGSSaveGameBuffer_ExpandBuffer(CasterRestoreSaveBuffer* buffer, uint32_t size);  // grows the buffer to at least the size

// src: reasoned name: appends one value to the buffer, growing it first when needed
template <class T>
inline void CasterRestoreWrite(CasterRestoreSaveBuffer* buffer, T value)
{
    uint32_t size = buffer->size + sizeof(T);
    if (size > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    *reinterpret_cast<T*>(buffer->data + buffer->size) = value;
    buffer->size = size;
}

void CombatObjectT_Save(CasterRestoreSaveBuffer* buffer, void* object);       // writes a combat object reference
void AITimeStamp_SaveGame(void* value, CasterRestoreSaveBuffer* buffer);         // saves the member at +0x20
void BGSSaveGameBuffer_SaveFormID(CasterRestoreSaveBuffer* buffer, void* form, int unk);  // writes a form reference

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); fields from this function
struct CombatMagicCasterRestoreSaveView {
    void* vtable;
    void* unk08;
    void* unk10;         // 10
    void* unk18;
    uint32_t unk20;      // 20
    float unk24;         // 24
    void* unk28;         // 28
};

void CombatObjectT_SaveGame(CombatMagicCasterRestoreSaveView* caster, CasterRestoreSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatMagicCasterRestore's vtable); the function's name is not known. Saves the base object,
// the object at +0x10, the member at +0x20, the float at +0x24 and the form at +0x28.
void CombatMagicCasterRestore_SaveGame(CombatMagicCasterRestoreSaveView* caster, CasterRestoreSaveBuffer* buffer)
{
    CombatObjectT_SaveGame(caster, buffer);
    CombatObjectT_Save(buffer, caster->unk10);
    AITimeStamp_SaveGame(&caster->unk20, buffer);
    CasterRestoreWrite(buffer, caster->unk24);
    BGSSaveGameBuffer_SaveFormID(buffer, caster->unk28, 0);
}
}   // namespace f4m_141056580

// @f4 0x141056600
// CombatMagicCasterRestore::LoadGame   combatmagiccaster.cpp:1318
namespace f4m_141056610 {
class CasterRestoreLoadBuffer;

class ActorValueInfo : public TESForm {
};

// src: modding community (NiRefObject: vtable, then the reference count at +8; slot 1 deletes the object)
class CasterRestoreCaster {
public:
    virtual void v00();
    virtual void DeleteThis();
    virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06();
    virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void* v22();   // slot 22: the value stored at +0x18
    volatile long refCount;  // 08
};

// src: modding community (NiPointer: holds one reference)
struct CasterRestorePointer {
    CasterRestoreCaster* object;
    CasterRestorePointer& operator=(CasterRestoreCaster* other) throw()
    {
        CasterRestoreCaster* old = object;
        if (old != other) {
            if (other) {
                _InterlockedIncrement(&other->refCount);
            }
            object = other;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }
};

CasterRestoreCaster* CombatObjectT_Load(CasterRestoreLoadBuffer* buffer);                                     // reads a caster
void BGSLoadGameBuffer_LoadFormID(CasterRestoreLoadBuffer* buffer, uint32_t* formID);                                   // reads a form ID
void BGSLoadGameBuffer_LoadDataEndian(CasterRestoreLoadBuffer* buffer, void* data, uint32_t size, uint32_t elementSize);    // reads raw bytes
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                                                                 // TESForm::GetFormByID (modding-community name)

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); fields from this function
struct CasterRestoreLoadView {
    uint8_t unk00[0x10];
    CasterRestorePointer unk10;   // 10
    void* unk18;                  // 18
    uint8_t unk20[4];             // 20
    uint32_t unk24;               // 24
    ActorValueInfo* unk28;        // 28
};

void CombatObjectT_LoadGame(CasterRestoreLoadView* caster, CasterRestoreLoadBuffer* buffer);  // the base class's load
void AITimeStamp_LoadGame(void* value, CasterRestoreLoadBuffer* buffer);                    // loads the member at +0x20

// src: RTTI (slot 4 of CombatMagicCasterRestore's vtable); the function's name is not known. Loads the base, the
// caster at +0x10 (and the value its slot 22 gives, at +0x18), the member at +0x20, the field at +0x24 and the
// actor value at +0x28 (read as a form ID).
void CombatMagicCasterRestore_LoadGame(CasterRestoreLoadView* restore, CasterRestoreLoadBuffer* buffer)
{
    CombatObjectT_LoadGame(restore, buffer);
    restore->unk10 = CombatObjectT_Load(buffer);
    restore->unk18 = restore->unk10.object->v22();
    AITimeStamp_LoadGame(restore->unk20, buffer);
    BGSLoadGameBuffer_LoadDataEndian(buffer, &restore->unk24, 4, 4);
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(buffer, &formID);
    restore->unk28 = dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(formID));
}
}   // namespace f4m_141056610

// @f4 0x1410566d0
// CombatMagicCasterRestore::GetObjectType   combatmagiccaster.cpp:133
namespace f4m_1410566e0 {
extern uint32_t DAT_145ad80c4, DAT_145ad80c0;
extern const char DAT_142d5d1d8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterRestore; caches the registered type ID.
uint32_t CombatMagicCasterRestore_GetObjectType() {
    if (!(DAT_145ad80c4 & 1)) {
        DAT_145ad80c4 |= 1;
        return DAT_145ad80c0 = CombatObjectBase_GenerateClassType(DAT_142d5d1d8);
    }
    return DAT_145ad80c0;
}
}   // namespace f4m_1410566e0

// @f4 0x141056930
// CombatMagicCasterSummon::GetCategory   combatmagiccaster.cpp:134
namespace f4m_141056940 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterSummon_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141056940

// @f4 0x141056c00
// CombatMagicCasterSummon::NotifyStopCast   combatmagiccaster.cpp:1393
namespace f4m_141056c10 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Local10
{
	float f0;
	float f4;
};

extern float AITimer_fTimer;
extern char MagicSummonRestrictionTimerKey_f[];
void CombatBlackboard_Set(unsigned __int64, void*, void*);

void CombatMagicCasterSummon_NotifyStopCast(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned __int64 v0 = apArg1->u58;
	float v1 = AITimer_fTimer;
	kLocal10.f0 = v1;
	kLocal10.f4 = 30.0f;
	CombatBlackboard_Set(v0, MagicSummonRestrictionTimerKey_f, &kLocal10);
}
}   // namespace f4m_141056c10

// @f4 0x141056c40
// CombatMagicCasterSummon::GetObjectType   combatmagiccaster.cpp:135
namespace f4m_141056c50 {
extern uint32_t DAT_145ad80cc, DAT_145ad80c8;
extern const char DAT_142d5d278[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterSummon; caches the registered type ID.
uint32_t CombatMagicCasterSummon_GetObjectType() {
    if (!(DAT_145ad80cc & 1)) {
        DAT_145ad80cc |= 1;
        return DAT_145ad80c8 = CombatObjectBase_GenerateClassType(DAT_142d5d278);
    }
    return DAT_145ad80c8;
}
}   // namespace f4m_141056c50

// @f4 0x141056ca0
// CombatMagicCasterStagger::GetCategory   combatmagiccaster.cpp:136
namespace f4m_141056cb0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterStagger_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141056cb0

// @f4 0x141056cc0
// CombatMagicCasterStagger::CheckShouldEquip   combatmagiccaster.cpp:1418
namespace f4m_141056cd0 {
struct TimeRange {
    float start;
    float duration;
};

struct TimerKey;
extern TimerKey MagicStaggerRestrictionTimerKey_f;
extern float AITimer_fTimer;

struct TimerList {
    TimeRange* CombatBlackboard_GetValue(TimeRange* out, const TimerKey& key);
};

struct Timed {
    bool CombatController_IsFleeing();
    bool CombatMagicCasterStagger_CheckShouldEquip(void* unused);

    uint8_t unk00[0x58];
    TimerList* timers;
};

// Returns whether the timer has expired.
bool Timed::CombatMagicCasterStagger_CheckShouldEquip(void* unused) {
    if (!CombatController_IsFleeing()) {
        TimeRange range;
        const TimeRange* current = timers->CombatBlackboard_GetValue(&range, MagicStaggerRestrictionTimerKey_f);
        if (AITimer_fTimer - current->start >= current->duration) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141056cd0

// @f4 0x141056d10
// CombatMagicCasterStagger::CheckStartCast   combatmagiccaster.cpp:1427
namespace f4m_141056d20 {
class CombatBlackboard;
class CombatController;
class MagicItem;

class AITimer {
public:
    float fStartTime;
    float fTimer;

    bool IsFinished() const;
};

extern float AITimer_fTimer;

inline bool AITimer::IsFinished() const {
    return (AITimer_fTimer - fStartTime) >= fTimer;
}

template <class T>
class CombatBlackboardKey {
public:
    uint32_t uiKey;
};

extern CombatBlackboardKey<AITimer> MagicStaggerRestrictionTimerKey_f;

class CombatBlackboard {
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

class CombatEventSource {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

class CombatController : public CombatEventSource {
public:
    void* pCombatGroup;
    void* pCombatState;
    void* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
};

struct StaggerTargetFilter {
};

extern bool CombatMagicCaster_CheckTargetValid_3(const CombatController* apCombatController,
                          const MagicItem* apMagicItem,
                          const StaggerTargetFilter& arFilter);

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();

protected:
    bool CheckCost(const CombatController* apCombatController) const;
    bool CheckAlreadyCast(const CombatController* apCombatController) const;

    uint64_t unk08;
    MagicItem* pMagicItem;
    uint64_t unk18;
};

class CombatMagicCasterStagger : public CombatMagicCaster {
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141056d20
bool CombatMagicCasterStagger::CheckStartCast(const CombatController* apCombatController) {
    bool bResult = false;
    if (apCombatController->pCombatBlackboard->GetValue(MagicStaggerRestrictionTimerKey_f).IsFinished() &&
        CheckCost(apCombatController) &&
        !CheckAlreadyCast(apCombatController)) {
        if (CombatMagicCaster_CheckTargetValid_3(apCombatController, pMagicItem, StaggerTargetFilter())) {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141056d20

// @f4 0x141056dc0
// CombatMagicCasterStagger::CheckStopCast   combatmagiccaster.cpp:1448
namespace f4m_141056dd0 {
// The engine's type-cast helper: the address of a type-id field is resolved to
// an intrusive reference-counted object, which is written through out.
// src: RTTI (call site and type-id layout)
extern void BSPointerHandleManagerInterface_GetSmartPointer(const uint32_t* typeId, struct CountedObject** out);

// The counted part of an engine object.  Its second virtual slot releases the
// object when the low ten bits of the count reach zero.  src: RTTI (vtable)
struct RefCounted
{
    virtual void slot00() {}
    virtual void release() {}
    volatile long refCount; // +0x08
};

// An engine object with the counted header embedded at +0x20.  src: RTTI
struct CountedObject
{
    uint64_t unk00, unk08, unk10, unk18;
    RefCounted header; // +0x20
    uint8_t pad[0x104];
    uint32_t flags;
};

// The descriptor returned by the caster lookup.  src: reasoned name
struct CasterLookup
{
    CountedObject* object; // +0x00
    uint32_t typeId;       // +0x08
};

// The lookup output the virtual call fills.  src: reasoned name
struct LookupOutput
{
    uint64_t value;
};

// Locals grouped for the lookup.  src: reasoned name
struct CallLocals
{
    CountedObject* counted; // +0x00
    CountedObject* target;  // +0x08
    LookupOutput output;    // +0x10
};

// The virtual table of the caster.  src: RTTI
struct CasterVTable
{
    void (*vf00)(void*);
    void (*vf01)(void*);
    void (*vf02)(void*);
    void (*vf03)(void*);
    void (*vf04)(void*);
    void (*vf05)(void*);
    void (*vf06)(void*);
    void (*vf07)(void*);
    void (*vf08)(void*);
    void (*vf09)(void*);
    CasterLookup* (*getLookup)(void* self, LookupOutput* out, void* arg); // +0x50
};

// A magic caster whose first word is its virtual table.  src: reasoned name
struct MagicCaster
{
    CasterVTable* vtable;
};

// CombatMagicCasterStagger, virtual function slot 7.  src: RTTI + owner
bool CombatMagicCasterStagger_IsStaggered(MagicCaster* self, void* arg)
{
    CallLocals locals;
    bool result = false;
    CasterLookup* lookup = self->vtable->getLookup(self, &locals.output, arg);

    locals.counted = nullptr;
    uint32_t typeId = lookup->typeId;
    if (typeId != 0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer(&lookup->typeId, &locals.counted);
        locals.target = locals.counted;
    }
    else
    {
        locals.target = lookup->object;
    }

    if (locals.target == nullptr || ((uint8_t)(locals.target->flags >> 9) & 1))
        result = true;

    if (locals.counted != nullptr)
    {
        RefCounted* header = &locals.counted->header;
        long remaining = _InterlockedDecrement(&header->refCount);
        if ((remaining & 0x3ff) == 0)
            header->release();
    }
    return result;
}
}   // namespace f4m_141056dd0

// @f4 0x141056e50
// CombatMagicCasterStagger::NotifyStopCast   combatmagiccaster.cpp:1461
namespace f4m_141056e60 {
float BSRandom_Float(float minimum, float maximum);
void CombatBlackboard_Set(void* graph, const void* variable, const float* values);

extern float DAT_143722088;
extern float DAT_1437220a0;
extern float AITimer_fTimer;
extern char MagicStaggerRestrictionTimerKey_f;

struct CombatActorState {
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
    void* graph;
};

// The stagger reaction of a combat magic caster.  src: RTTI
class CombatMagicCasterStagger {
public:
    void CombatMagicCasterStagger_NotifyStopCast(CombatActorState* state);
};

// Picks a random stagger strength and sends it with the fixed direction to the actor's graph.
void CombatMagicCasterStagger::CombatMagicCasterStagger_NotifyStopCast(CombatActorState* state) {
    float strength = BSRandom_Float(DAT_143722088, DAT_1437220a0);
    float values[2] = { AITimer_fTimer, strength };
    CombatBlackboard_Set(state->graph, &MagicStaggerRestrictionTimerKey_f, values);
}
}   // namespace f4m_141056e60

// @f4 0x141056eb0
// CombatMagicCasterStagger::GetObjectType   combatmagiccaster.cpp:137
namespace f4m_141056ec0 {
extern uint32_t DAT_145ad80d4, DAT_145ad80d0;
extern const char DAT_142d5d308[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterStagger; caches the registered type ID.
uint32_t CombatMagicCasterStagger_GetObjectType() {
    if (!(DAT_145ad80d4 & 1)) {
        DAT_145ad80d4 |= 1;
        return DAT_145ad80d0 = CombatObjectBase_GenerateClassType(DAT_142d5d308);
    }
    return DAT_145ad80d0;
}
}   // namespace f4m_141056ec0

// @f4 0x141056ef0
// CombatMagicCasterDisarm::GetCategory   combatmagiccaster.cpp:138
namespace f4m_141056f00 {
class CombatMagicCasterDisarm;

unsigned int CombatMagicCasterDisarm_GetCategory(const CombatMagicCasterDisarm*)
{
    return 0x4u;
}
}   // namespace f4m_141056f00

// @f4 0x141056f00
// CombatMagicCasterDisarm::CheckShouldEquip   combatmagiccaster.cpp:1478
namespace f4m_141056f10 {
class HandleManager;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() throw() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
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
    if (ptr != value) {
      T *old = ptr;
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  bool CanBeDisarmed() const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  // @f4-second-body 0x140023870
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() {
    return AITimer_fTimer - fStartTime >= fTargetTime;
  }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T>
  T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicDisarmRestrictionTimerKey_f;

struct CombatInventory {
  char inventoryState[0x1c4];
  float fEffectiveDistanceMin;
};
extern float CombatUtilities_CalculateItemAttackRange(Actor *, TESObjectREFR *) throw();
extern float DAT_1437220b8;
class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  CombatBlackboard *pBlackboard; // 58
  char state2[0x8];
  unsigned hAttacker, hTarget; // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget; // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  MagicItem *GetMagicItem() const throw() {
    return methods->GetMagicItem(this);
  }
};

class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool
  CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
  static bool
  CheckShouldEquip(const CombatController *apCombatController,
                   const CombatInventoryItemMagic *apMagicItem) throw();
};

// src: PC_PDB_2019 0x141056f10
bool CombatMagicCasterDisarm::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing() &&
      apCombatController->pBlackboard->GetValue(MagicDisarmRestrictionTimerKey_f).IsExpired()) {
    ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                             ? apCombatController->Attacker()
                             : apCombatController->Target();
    ActorRef sptarget(target);
    if (sptarget.actor && sptarget.actor->CanBeDisarmed()) {
      ActorRef spattacker(apCombatController->Attacker());
      if (CheckCost(apCombatController, apMagicItem) &&
          CheckTargetValid(apCombatController, sptarget.actor, apMagicItem)) {
        float range = CombatUtilities_CalculateItemAttackRange(sptarget.actor, spattacker.actor);
        if (range + DAT_1437220b8 >
            apCombatController->pCombatInventory->fEffectiveDistanceMin)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace f4m_141056f10

// @f4 0x1410573c0
// CombatMagicCasterDisarm::NotifyStopCast   combatmagiccaster.cpp:1536
namespace f4m_1410573d0 {
extern float AITimer_fTimer;
extern float DAT_1437220d0;
extern char MagicDisarmRestrictionTimerKey_f;

struct DisarmSource { char pad[0x58]; void* caster; };

// Applies a disarm effect to the caster held by the source object.
void CombatBlackboard_Set(void* caster, const char* keyword, float* values);

void CombatMagicCasterDisarm_NotifyStopCast(void* /*self*/, DisarmSource* source)
{
    float values[2] = { AITimer_fTimer, DAT_1437220d0 };
    CombatBlackboard_Set(source->caster, &MagicDisarmRestrictionTimerKey_f, values);
}
}   // namespace f4m_1410573d0

// @f4 0x141057400
// CombatMagicCasterDisarm::GetObjectType   combatmagiccaster.cpp:139
namespace f4m_141057410 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;

// Returns the type id of the combat disarm behaviour, looked up by name on first use.
uint32_t CombatMagicCasterDisarm_GetObjectType()
{
    if (!(DAT_145ad80dc & 1)) {
        DAT_145ad80dc |= 1;
        DAT_145ad80d8 = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
    }
    return DAT_145ad80d8;
}
}   // namespace f4m_141057410

// @f4 0x141057460
// CombatMagicCasterCloak::GetCategory   combatmagiccaster.cpp:140
namespace f4m_141057470 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterCloak_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057470

// @f4 0x141057900
// CombatMagicCasterCloak::CheckStopCast   combatmagiccaster.cpp:1622
namespace f4m_141057910 {
extern float DAT_143722118;
extern float DAT_14372d328;

struct EffectItem
{
    float GetMagnitude() const;
};

struct MagicItemObject
{
    char pad[0x38];
    EffectItem* pEffect;
};

struct CombatInventory
{
    char pad[0x1c4];
    float fEffectiveDistanceMin;
};

struct CombatController
{
    char pad[0x50];
    CombatInventory* pCombatInventory;
};

struct MagicItemHandle
{
    MagicItemObject* m_pObject;
    MagicItemObject* operator->() const { return m_pObject; }
};

struct CombatMagicCasterCloak
{
    virtual bool CheckStopCast(CombatController const* apCombatController);
    char pad[8];
    MagicItemHandle spMagicItem;
};

// src: PC_PDB_2019 0x141057910
bool CombatMagicCasterCloak::CheckStopCast(CombatController const* apCombatController)
{
    float factor = DAT_14372d328;
    bool bResult = false;
    EffectItem* pEffect = spMagicItem->pEffect;
    float magnitude = pEffect->GetMagnitude();
    float scaled = magnitude * factor;
    float sum = DAT_143722118 + scaled;
    if (!(sum >= apCombatController->pCombatInventory->fEffectiveDistanceMin))
        bResult = true;
    return bResult;
}
}   // namespace f4m_141057910

// @f4 0x141057970
// CombatMagicCasterCloak::GetObjectType   combatmagiccaster.cpp:141
namespace f4m_141057980 {
extern uint32_t DAT_145ad80e4, DAT_145ad80e0;
extern const char DAT_142d5d438[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterCloak; caches the registered type ID.
uint32_t CombatMagicCasterCloak_GetObjectType() {
    if (!(DAT_145ad80e4 & 1)) {
        DAT_145ad80e4 |= 1;
        return DAT_145ad80e0 = CombatObjectBase_GenerateClassType(DAT_142d5d438);
    }
    return DAT_145ad80e0;
}
}   // namespace f4m_141057980

// @f4 0x1410579b0
// CombatMagicCasterLight::GetCategory   combatmagiccaster.cpp:142
namespace f4m_1410579c0 {
class CombatMagicCasterLight;

unsigned int CombatMagicCasterLight_GetCategory(const CombatMagicCasterLight*)
{
    return 0x4u;
}
}   // namespace f4m_1410579c0

// @f4 0x1410579c0
// CombatMagicCasterLight::CheckShouldEquip   combatmagiccaster.cpp:1645
namespace f4m_1410579d0 {
// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PC_PDB_2019 0x1410579d0

class Actor;
class MagicItem;
class CombatController;
class CombatInventoryItemMagic;

extern unsigned char BSUntypedPointerHandle_hNull[];  // the invalid handle value

// src: PDB 1.10.155
template <unsigned int INDEX_BITS = 21, unsigned int FLAG_BITS = 3>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
    {
        iBits = *reinterpret_cast<const unsigned int *>(BSUntypedPointerHandle_hNull);
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle &a_rhs) : iBits(a_rhs.iBits) {}

    unsigned int iBits;  // 0x00
};

// src: PDB 1.10.155
class HandleManager
{
};

// src: PDB 1.10.155
template <class T, class Handle = BSUntypedPointerHandle<21, 3> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle &a_rhs) : Handle(a_rhs) {}
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer &a_rhs) : m_pObject(a_rhs.m_pObject) {}

    T *m_pObject;  // 0x00
};

class CombatHandlePtr;

// src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 3> > &a_handle,
                                NiPointer<T> &a_spObject);
};

// src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // 0x08

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155
class Actor
{
public:
    unsigned char pad00[0x20];          // 0x00
    BSHandleRefObject handleRefObject;  // 0x20
};

// src: PDB 1.10.155
struct MagicItemVtbl
{
    unsigned char pad00[0x358];                      // 0x00
    int(__fastcall *GetDelivery)(const MagicItem *);  // 0x358
};

// src: PDB 1.10.155
class MagicItem
{
public:
    MagicItemVtbl *vtable;  // 0x00
};

// src: reasoned
struct InventoryItemMagicVtbl
{
    unsigned char pad00[0xb0];                                              // 0x00
    MagicItem *(__fastcall *GetMagic)(const CombatInventoryItemMagic *);    // 0xb0
};

// src: PDB 1.10.155
class CombatInventoryItemMagic
{
public:
    InventoryItemMagicVtbl *vtable;  // 0x00
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad00[0x68];           // 0x00
    BSUntypedPointerHandle<> hAttacker;  // 0x68
    BSUntypedPointerHandle<> hTarget;    // 0x6c
    unsigned char pad70[0x108];          // 0x70
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;     // 0x180

    bool IsSearching() const;
    bool IsFleeing() const;
};

// src: PDB 1.10.155
class CombatMagicCaster
{
public:
    static bool CheckCost(const CombatController *apCombatController,
                          const CombatInventoryItemMagic *apMagicItem);
    static bool CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem);
    static bool CheckTargetValid(const CombatController *apCombatController, Actor *apActor,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// A handle together with the cached pointer it stands for.
// src: reasoned
class CombatHandleSource
{
public:
    CombatHandleSource(Actor *apObject, BSPointerHandle<Actor> a_handle)
        : pObject(apObject),
          hHandle(apObject != nullptr
                      ? *reinterpret_cast<const BSPointerHandle<Actor> *>(BSUntypedPointerHandle_hNull)
                      : a_handle)
    {
    }

    Actor *pObject;                  // 0x00
    BSPointerHandle<Actor> hHandle;  // 0x08
};

// A handle that has been turned into a smart pointer.
// src: reasoned
class CombatHandlePtr
{
public:
    NiPointer<Actor> spObject;  // 0x00
    Actor *pObject;             // 0x08
};

// src: PDB 1.10.155
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<Actor> &a_handle, NiPointer<Actor> &a_spObject) throw();
bool CombatMagicCaster_CheckCost_2(const CombatController *apController, const CombatInventoryItemMagic *apItem) throw();
bool CombatMagicCaster_CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem) throw();
bool CombatMagicCaster_CheckTargetValid(const CombatController *apController, Actor *apActor, const CombatInventoryItemMagic *apItem) throw();

bool Actor_CalculateDarkEnoughForTorch(Actor *apActor) throw();

class CombatMagicCasterLight
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};


// src: PC_PDB_2019 0x1410579d0
bool CombatMagicCasterLight::CheckShouldEquip(const CombatController *apCombatController,
                                             const CombatInventoryItemMagic *apMagicItem)
{
    bool bShouldEquip = false;
    if (apCombatController->IsSearching() && !apCombatController->IsFleeing())
    {
        CombatHandleSource source(apCombatController->spCachedAttacker.m_pObject,
                                  apCombatController->hAttacker);
        Actor *pResolved = nullptr;
        Actor *pActor = source.pObject;
        CombatHandlePtr sptarget;
        sptarget.spObject.m_pObject = nullptr;

        if (source.hHandle.iBits != 0)
        {
            BSPointerHandleManagerInterface_GetSmartPointer(source.hHandle, sptarget.spObject);
            pResolved = sptarget.spObject.m_pObject;
            pActor = sptarget.spObject.m_pObject ? pResolved : nullptr;
            sptarget.pObject = pActor;
        }
        else
        {
            sptarget.pObject = pActor;
        }

        if (CombatMagicCaster_CheckCost_2(apCombatController, apMagicItem))
        {
            MagicItem *pMagic = apMagicItem->vtable->GetMagic(apMagicItem);
            if (!CombatMagicCaster_CheckAlreadyCast(pActor, pMagic))
            {
                if (Actor_CalculateDarkEnoughForTorch(pActor))
                    bShouldEquip = true;
            }
        }

        if (pResolved != nullptr)
            pResolved->handleRefObject.DecRefHandle();
    }
    return bShouldEquip;
}
}   // namespace f4m_1410579d0

// @f4 0x141057ae0
// CombatMagicCasterLight::CheckStartCast   combatmagiccaster.cpp:1667
namespace f4m_141057af0 {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject_141057af0
{
	bool CombatMagicCaster_CheckCost(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_2(void* a_target);

	bool CombatMagicCasterLight_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost passes for the target and CombatMagicCaster_CheckAlreadyCast_2 fails for the target.
bool CheckedObject_141057af0::CombatMagicCasterLight_CheckStartCast(void* a_target)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost(a_target)) {
		if (!CombatMagicCaster_CheckAlreadyCast_2(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace f4m_141057af0

// @f4 0x141057b50
// CombatMagicCasterLight::CheckStopCast   combatmagiccaster.cpp:1680
namespace f4m_141057b60 {
uint8_t CombatController_IsSearching(void*);

bool CombatMagicCasterLight_CheckStopCast(void*, void* object)
{
    return CombatController_IsSearching(object) == 0;
}
}   // namespace f4m_141057b60

// @f4 0x141057b70
// CombatMagicCasterLight::GetObjectType   combatmagiccaster.cpp:143
namespace f4m_141057b80 {
extern uint32_t DAT_145ad80ec, DAT_145ad80e8;
extern const char DAT_142d5d4c8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterLight; caches the registered type ID.
uint32_t CombatMagicCasterLight_GetObjectType() {
    if (!(DAT_145ad80ec & 1)) {
        DAT_145ad80ec |= 1;
        return DAT_145ad80e8 = CombatObjectBase_GenerateClassType(DAT_142d5d4c8);
    }
    return DAT_145ad80e8;
}
}   // namespace f4m_141057b80

// @f4 0x141057bd0
// CombatMagicCasterInvisibility::GetCategory   combatmagiccaster.cpp:144
namespace f4m_141057be0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterInvisibility_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057be0

// @f4 0x141057d20
// CombatMagicCasterInvisibility::CheckStartCast   combatmagiccaster.cpp:1733
namespace f4m_141057d30 {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject_141057d30
{
	bool CombatMagicCaster_CheckCost(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_2(void* a_target);

	bool CombatMagicCasterInvisibility_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost passes for the target and CombatMagicCaster_CheckAlreadyCast_2 fails for the target.
bool CheckedObject_141057d30::CombatMagicCasterInvisibility_CheckStartCast(void* a_target)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost(a_target)) {
		if (!CombatMagicCaster_CheckAlreadyCast_2(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace f4m_141057d30

// @f4 0x141057d90
// CombatMagicCasterInvisibility::GetObjectType   combatmagiccaster.cpp:145
namespace f4m_141057da0 {
extern uint32_t DAT_145ad80f4, DAT_145ad80f0;
extern const char DAT_142d5d558[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterInvisibility; caches the registered type ID.
uint32_t CombatMagicCasterInvisibility_GetObjectType() {
    if (!(DAT_145ad80f4 & 1)) {
        DAT_145ad80f4 |= 1;
        return DAT_145ad80f0 = CombatObjectBase_GenerateClassType(DAT_142d5d558);
    }
    return DAT_145ad80f0;
}
}   // namespace f4m_141057da0

// @f4 0x141057df0
// CombatMagicCasterChameleon::GetCategory   combatmagiccaster.cpp:146
namespace f4m_141057e00 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterChameleon_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057e00

// @f4 0x141057f00
// CombatMagicCasterChameleon::CheckStartCast   combatmagiccaster.cpp:1774
namespace f4m_141057f10 {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject_141057f10
{
	bool CombatMagicCaster_CheckCost(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_2(void* a_target);

	bool CombatMagicCasterChameleon_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost passes for the target and CombatMagicCaster_CheckAlreadyCast_2 fails for the target.
bool CheckedObject_141057f10::CombatMagicCasterChameleon_CheckStartCast(void* a_target)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost(a_target)) {
		if (!CombatMagicCaster_CheckAlreadyCast_2(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace f4m_141057f10

// @f4 0x141057f70
// CombatMagicCasterChameleon::GetObjectType   combatmagiccaster.cpp:147
namespace f4m_141057f80 {
extern uint32_t DAT_145ad80fc, DAT_145ad80f8;
extern const char DAT_142d5d5f8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterChameleon; caches the registered type ID.
uint32_t CombatMagicCasterChameleon_GetObjectType() {
    if (!(DAT_145ad80fc & 1)) {
        DAT_145ad80fc |= 1;
        return DAT_145ad80f8 = CombatObjectBase_GenerateClassType(DAT_142d5d5f8);
    }
    return DAT_145ad80f8;
}
}   // namespace f4m_141057f80

// @f4 0x141057fd0
// CombatMagicCasterBoundItem::GetCategory   combatmagiccaster.cpp:148
namespace f4m_141057fe0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterBoundItem_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141057fe0

// @f4 0x141057ff0
// CombatMagicCasterBoundItem::CheckShouldEquip   combatmagiccaster.cpp:1800
namespace f4m_141058000 {
class CombatController;
class CombatGroup;
class CombatState;
class CombatInventory;
class CombatBlackboard;
class CombatBehaviorController;
class CombatInventoryItemMagic;
class CombatAimController;
class CombatViewController;
class CombatArea;
class CombatTargetSelector;
class CombatObject;
class TESCombatStyle;
class MagicItem;
class TESAmmo;
class HandleManager;

// src: modding community, handle-managed reference counting on world references
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    long refCount;

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: modding community for the form type and weapon ammunition
class TESForm {
public:
    enum FormType : uint8_t {
        Weapon = 0x2b
    };

    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: RTTI and modding community, the handle reference-counting base
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

// src: PC_PDB_2019 0x140023870
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(nullptr) {}

    void Release()
    {
        if (ptr)
            ptr->DecRefCount();
    }

    T* ptr;
};

// src: PC_PDB_2019 0x140023870
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() : handle() {}
    BSPointerHandle(const BSPointerHandle& other) : handle(other.handle) {}

    Handle handle;

    bool HasValue() const { return handle.value != 0; }
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_hNull;
extern const float DAT_143728d90;
extern const float DAT_143722190;

// src: PC_PDB_2019 0x140898120 and 0x1408aab30
struct CombatTargetPtrProxy {
    CombatTargetPtrProxy(Actor* cached, const BSPointerHandle<Actor>& targetHandle)
        : cachedActor(cached), handle(targetHandle)
    {}

    Actor* cachedActor;
    BSPointerHandle<Actor> handle;
};

struct CombatTargetPtr {
    explicit CombatTargetPtr(const CombatTargetPtrProxy& actorHandle)
    {
        if (actorHandle.handle.HasValue()) {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(actorHandle.handle, ownedActor);
            actor = ownedActor.ptr;
        } else {
            actor = actorHandle.cachedActor;
        }
    }

    Actor* get() const { return actor; }

    NiPointer<Actor> ownedActor;
    Actor* actor;
};

// src: PC_PDB_2019 0x141058000
class CombatController {
public:
    bool IsFleeing() const;
    bool IsTargetReachable(float range) const;

    CombatTargetPtrProxy GetAttackerHandle() const
    {
        const BSPointerHandle<Actor> attackerHandle = hAttacker;
        Actor* cachedAttacker = spCachedAttacker.ptr;
        const BSPointerHandle<Actor>& handle = cachedAttacker ? BSUntypedPointerHandle_hNull : attackerHandle;
        return CombatTargetPtrProxy(cachedAttacker, handle);
    }

    std::aligned_storage<0x40, 8>::type combatEventSource;
    CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    int eCurrentStance;
    int eDesiredStance;
    TESCombatStyle* pCurrentCombatStyle;
    std::aligned_storage<8, 4>::type UpdateTimer;
    float fLowMovementDelta;
    std::aligned_storage<24, 8>::type AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    std::aligned_storage<24, 8>::type ViewControllerArray;
    CombatViewController* pActiveViewController;
    std::aligned_storage<24, 8>::type CombatAreaArray;
    CombatArea* pActiveCombatArea;
    std::aligned_storage<24, 8>::type TargetSelectorArray;
    CombatTargetSelector* spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    std::aligned_storage<24, 8>::type CombatObjectArray;
    std::aligned_storage<48, 8>::type BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

class TESObjectWEAP : public TESForm {
public:
    std::aligned_storage<0x1e0, 8>::type weaponComponents;
    TESAmmo* ammo;
};

// src: PC_PDB_2019 0x1402f7b50 and reasoned reference counting
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data = nullptr);

    void Release()
    {
        TBO_InstanceData* data = instanceData;
        if (data && _InterlockedDecrement(&data->refCount) == 0)
            delete data;
    }

    TESForm* object;
    TBO_InstanceData* instanceData;
};

// src: reasoned name for the form associated with the bound-item effect
class EffectSetting {
public:
    std::aligned_storage<0x78, 8>::type effectProperties;
    TESForm* associatedForm;
};

class EffectItem {
public:
    float magnitude;
    uint32_t area;
    uint32_t duration;
    float rawCost;
    EffectSetting* effectSetting;
};

// src: PC_PDB_2019 0x141058000 and reasoned name for the virtual magic accessor
class CombatInventoryItem {
public:
    enum CATEGORY {
        Weapon
    };

    virtual ~CombatInventoryItem();

    // The remaining base-class virtual slots have yet to be identified.
    virtual void UnidentifiedSlot01();
    virtual void UnidentifiedSlot02();
    virtual void UnidentifiedSlot03();
    virtual void UnidentifiedSlot04();
    virtual void UnidentifiedSlot05();
    virtual void UnidentifiedSlot06();
    virtual void UnidentifiedSlot07();
    virtual void UnidentifiedSlot08();
    virtual void UnidentifiedSlot09();
    virtual void UnidentifiedSlot10();
    virtual void UnidentifiedSlot11();
    virtual void UnidentifiedSlot12();
    virtual void UnidentifiedSlot13();
    virtual void UnidentifiedSlot14();
    virtual void UnidentifiedSlot15();
    virtual void UnidentifiedSlot16();
    virtual void UnidentifiedSlot17();
    virtual void UnidentifiedSlot18();
    virtual void UnidentifiedSlot19();
    virtual void UnidentifiedSlot20();

    std::aligned_storage<0x30, 8>::type inventoryItemState;
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual void UnidentifiedMagicSlot();
    virtual const MagicItem* GetMagicItem() const;

    EffectItem* pEffect;
};

// src: PC_PDB_2019 0x14103f730, with a reasoned name for the range threshold
class CombatInventory {
public:
    float GetMaximumScore(CombatInventoryItem::CATEGORY category) const;
    float CalculateItemScore(const BGSObjectInstance& instance, TESForm* ammo) const;

    std::aligned_storage<0x1c4, 4>::type inventoryState;
    float fMinimumWeaponRange;
};

class CombatUtilities {
public:
    static float CalculateItemMaxRange(Actor* actor, const BGSObjectInstance& instance, TESForm* ammo);
};

class CombatMagicCaster {
protected:
    static bool CheckCost(const CombatController* controller, const CombatInventoryItemMagic* item);
    static bool CheckAlreadyCast(Actor* actor, const MagicItem* magic);
    static bool CheckTargetValid(const CombatController* controller, Actor* actor, const CombatInventoryItemMagic* item);
};

class CombatMagicCasterBoundItem : public CombatMagicCaster {
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141058000
bool CombatMagicCasterBoundItem::CheckShouldEquip(
    const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem)
{
    bool shouldEquip = false;
    if (!apCombatController->IsFleeing() && CheckCost(apCombatController, apMagicItem)) {
        CombatTargetPtr spattacker(apCombatController->GetAttackerHandle());
        Actor* attacker = spattacker.get();
        if (!CheckAlreadyCast(attacker, apMagicItem->GetMagicItem())
            && CheckTargetValid(apCombatController, attacker, apMagicItem)) {
            TESForm* form = apMagicItem->pEffect->effectSetting->associatedForm;
            if (form) {
                const CombatInventory* inventory = apCombatController->pCombatInventory;
                TESForm* ammo = nullptr;
                if (form->formType == TESForm::Weapon)
                    ammo = reinterpret_cast<TESForm*>(static_cast<TESObjectWEAP*>(form)->ammo);

                float score;
                {
                    BGSObjectInstance instance(form);
                    score = apCombatController->pCombatInventory->CalculateItemScore(instance, ammo);
                    if (instance.instanceData) {
                        instance.Release();
                        attacker = spattacker.get();
                    }
                }
                if (score - DAT_143728d90 > apCombatController->pCombatInventory->GetMaximumScore(CombatInventoryItem::Weapon)) {
                    float range;
                    {
                        BGSObjectInstance instance(form);
                        range = CombatUtilities::CalculateItemMaxRange(attacker, instance, ammo);
                        instance.Release();
                    }
                    if (DAT_143722190 + range > inventory->fMinimumWeaponRange
                        && apCombatController->IsTargetReachable(range))
                        shouldEquip = true;
                }
            }
        }
        spattacker.ownedActor.Release();
    }
    return shouldEquip;
}
}   // namespace f4m_141058000

// @f4 0x141058330
// CombatMagicCasterBoundItem::GetObjectType   combatmagiccaster.cpp:149
namespace f4m_141058340 {
extern uint32_t DAT_145ad8104, DAT_145ad8100;
extern const char DAT_142d5d698[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterBoundItem; caches the registered type ID.
uint32_t CombatMagicCasterBoundItem_GetObjectType() {
    if (!(DAT_145ad8104 & 1)) {
        DAT_145ad8104 |= 1;
        return DAT_145ad8100 = CombatObjectBase_GenerateClassType(DAT_142d5d698);
    }
    return DAT_145ad8100;
}
}   // namespace f4m_141058340

// @f4 0x141058390
// CombatMagicCasterArmor::GetCategory   combatmagiccaster.cpp:150
namespace f4m_1410583a0 {
extern float DAT_143721d58;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterArmor_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143721d58 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_1410583a0

// @f4 0x1410583b0
// CombatMagicCasterArmor::CheckShouldEquip   combatmagiccaster.cpp:1867
namespace f4m_1410583c0 {
class TESObjectCELL;

class BSFixedString;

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
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ObjectManager;

class CombatInventory {
public:
  char itemAndRangeState[0x1c4];
  float fEffectiveDistanceMin;
};
class CombatController {
public:
  char state[0x50];
  CombatInventory *pCombatInventory;
  char state2[0x10];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};
class MagicItem;
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemData[0x38];
  float fDuration;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};
class CombatUtilities {
public:
  static float CalculatePhysicalAttackRange(Actor *apAttacker,
                                            TESObjectREFR *apTarget) throw();
};
extern float CombatUtilities_CalculatePhysicalAttackRange(Actor *apAttacker, TESObjectREFR *apTarget) throw();
extern float DAT_143721d58, DAT_1437221c0;
class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget, const MagicItem *apMagic) throw();
};
class CombatMagicCasterArmor : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *apCombatController,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};
// src: PC_PDB_2019 0x1410583c0
bool CombatMagicCasterArmor::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing()) {
    ActorRef spattacker(apCombatController->Attacker());
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(spattacker.actor, apMagicItem->GetMagicItem())) {
      ActorRef sptarget(apCombatController->Target());
      float fRange = CombatUtilities_CalculatePhysicalAttackRange(sptarget.actor, spattacker.actor);
      if (fRange > 0.0f) {
        if (!(DAT_143721d58 > apMagicItem->fDuration))
          result = true;
        else if (fRange + DAT_1437221c0 >
                 apCombatController->pCombatInventory->fEffectiveDistanceMin)
          result = true;
      }
    }
  }
  return result;
}
}   // namespace f4m_1410583c0

// @f4 0x1410585c0
// CombatMagicCasterArmor::CheckStartCast   combatmagiccaster.cpp:1897
namespace f4m_1410585d0 {
// The object these tests run on (nothing of its layout is read here).
struct CheckedObject_1410585d0
{
	bool CombatMagicCaster_CheckCost(void* a_target);
	bool CombatMagicCaster_CheckAlreadyCast_2(void* a_target);

	bool CombatMagicCasterArmor_CheckStartCast(void* a_target);
};

// True when CombatMagicCaster_CheckCost passes for the target and CombatMagicCaster_CheckAlreadyCast_2 fails for the target.
bool CheckedObject_1410585d0::CombatMagicCasterArmor_CheckStartCast(void* a_target)
{
	bool result = false;
	if (CombatMagicCaster_CheckCost(a_target)) {
		if (!CombatMagicCaster_CheckAlreadyCast_2(a_target)) {
			result = true;
		}
	}
	return result;
}
}   // namespace f4m_1410585d0

// @f4 0x1410587c0
// CombatMagicCasterArmor::GetObjectType   combatmagiccaster.cpp:151
namespace f4m_1410587d0 {
extern uint32_t DAT_145ad810c, DAT_145ad8108;
extern const char DAT_142d5d738[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterArmor; caches the registered type ID.
uint32_t CombatMagicCasterArmor_GetObjectType() {
    if (!(DAT_145ad810c & 1)) {
        DAT_145ad810c |= 1;
        return DAT_145ad8108 = CombatObjectBase_GenerateClassType(DAT_142d5d738);
    }
    return DAT_145ad8108;
}
}   // namespace f4m_1410587d0

// @f4 0x141058860
// CombatMagicCasterTargetEffect::CheckShouldEquip   combatmagiccaster.cpp:1941
namespace f4m_141058870 {
// CombatMagicCasterTargetEffect::CheckShouldEquip  // src: PC_PDB_2019 0x141058870

class Actor;
class MagicItem;
class CombatController;
class CombatInventoryItemMagic;

extern unsigned char BSUntypedPointerHandle_hNull[];  // the invalid handle value

// src: PDB 1.10.155
template <unsigned int INDEX_BITS = 21, unsigned int FLAG_BITS = 3>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle()
    {
        iBits = *reinterpret_cast<const unsigned int *>(BSUntypedPointerHandle_hNull);
    }

    BSUntypedPointerHandle(const BSUntypedPointerHandle &a_rhs) : iBits(a_rhs.iBits) {}

    unsigned int iBits;  // 0x00
};

// src: PDB 1.10.155
class HandleManager
{
};

// src: PDB 1.10.155
template <class T, class Handle = BSUntypedPointerHandle<21, 3> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const Handle &a_rhs) : Handle(a_rhs) {}
};

// src: PDB 1.10.155
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer &a_rhs) : m_pObject(a_rhs.m_pObject) {}

    T *m_pObject;  // 0x00
};

class CombatHandlePtr;

// src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 3> > &a_handle,
                                NiPointer<T> &a_spObject);
};

// src: PDB 1.10.155
class BSHandleRefObject
{
public:
    virtual void slot0();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;  // 0x08

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: PDB 1.10.155
class Actor
{
public:
    unsigned char pad00[0x20];          // 0x00
    BSHandleRefObject handleRefObject;  // 0x20
};

// src: PDB 1.10.155
struct MagicItemVtbl
{
    unsigned char pad00[0x358];                      // 0x00
    int(__fastcall *GetDelivery)(const MagicItem *);  // 0x358
};

// src: PDB 1.10.155
class MagicItem
{
public:
    MagicItemVtbl *vtable;  // 0x00
};

// src: reasoned
struct InventoryItemMagicVtbl
{
    unsigned char pad00[0xb0];                                              // 0x00
    MagicItem *(__fastcall *GetMagic)(const CombatInventoryItemMagic *);    // 0xb0
};

// src: PDB 1.10.155
class CombatInventoryItemMagic
{
public:
    InventoryItemMagicVtbl *vtable;  // 0x00
};

// src: PDB 1.10.155
class CombatController
{
public:
    unsigned char pad00[0x68];           // 0x00
    BSUntypedPointerHandle<> hAttacker;  // 0x68
    BSUntypedPointerHandle<> hTarget;    // 0x6c
    unsigned char pad70[0x108];          // 0x70
    NiPointer<Actor> spCachedAttacker;   // 0x178
    NiPointer<Actor> spCachedTarget;     // 0x180

    bool IsFleeing() const;
};

// src: PDB 1.10.155
class CombatMagicCaster
{
public:
    static bool CheckCost(const CombatController *apCombatController,
                          const CombatInventoryItemMagic *apMagicItem);
    static bool CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem);
    static bool CheckTargetValid(const CombatController *apCombatController, Actor *apActor,
                                 const CombatInventoryItemMagic *apMagicItem);
};

// A handle together with the cached pointer it stands for.
// src: reasoned
class CombatHandleSource
{
public:
    CombatHandleSource(Actor *apObject, BSPointerHandle<Actor> a_handle)
        : pObject(apObject),
          hHandle(apObject != nullptr
                      ? *reinterpret_cast<const BSPointerHandle<Actor> *>(BSUntypedPointerHandle_hNull)
                      : a_handle)
    {
    }

    Actor *pObject;                  // 0x00
    BSPointerHandle<Actor> hHandle;  // 0x08
};

// A handle that has been turned into a smart pointer.
// src: reasoned
class CombatHandlePtr
{
public:
    NiPointer<Actor> spObject;  // 0x00
    Actor *pObject;             // 0x08
};

// src: PDB 1.10.155
class CombatMagicCasterTargetEffect : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController *apCombatController,
                                 const CombatInventoryItemMagic *apMagicItem);
};

bool BSPointerHandleManagerInterface_GetSmartPointer(const BSPointerHandle<Actor> &a_handle, NiPointer<Actor> &a_spObject) throw();
bool CombatMagicCaster_CheckCost_2(const CombatController *apController, const CombatInventoryItemMagic *apItem) throw();
bool CombatMagicCaster_CheckAlreadyCast(Actor *apActor, const MagicItem *apMagicItem) throw();
bool CombatMagicCaster_CheckTargetValid(const CombatController *apController, Actor *apActor, const CombatInventoryItemMagic *apItem) throw();

// src: PC_PDB_2019 0x141058870
bool CombatMagicCasterTargetEffect::CheckShouldEquip(const CombatController *apCombatController,
                                                     const CombatInventoryItemMagic *apMagicItem)
{
    bool bShouldEquip = false;

    if (!apCombatController->IsFleeing())
    {
        MagicItem *pMagic = apMagicItem->vtable->GetMagic(apMagicItem);
        CombatHandleSource source =
            pMagic->vtable->GetDelivery(pMagic) == 0
                ? CombatHandleSource(apCombatController->spCachedAttacker.m_pObject,
                                     apCombatController->hAttacker)
                : CombatHandleSource(apCombatController->spCachedTarget.m_pObject,
                                     apCombatController->hTarget);

        Actor *pResolved = nullptr;
        CombatHandlePtr sptarget;
        sptarget.spObject.m_pObject = nullptr;
        Actor *pActor = source.pObject;

        if (source.hHandle.iBits != 0)
        {
            BSPointerHandleManagerInterface_GetSmartPointer(source.hHandle,
                                                                                  sptarget.spObject);
            pResolved = sptarget.spObject.m_pObject;
            pActor = sptarget.spObject.m_pObject ? pResolved : nullptr;
            sptarget.pObject = pActor;
        }
        else
        {
            sptarget.pObject = pActor;
        }

        if (CombatMagicCaster_CheckCost_2(apCombatController, apMagicItem))
        {
            MagicItem *pCastedMagic = apMagicItem->vtable->GetMagic(apMagicItem);
            if (!CombatMagicCaster_CheckAlreadyCast(pActor, pCastedMagic))
            {
                if (CombatMagicCaster_CheckTargetValid(apCombatController, pActor, apMagicItem))
                    bShouldEquip = true;
            }
        }

        if (pResolved != nullptr)
            pResolved->handleRefObject.DecRefHandle();
    }

    return bShouldEquip;
}
}   // namespace f4m_141058870

// @f4 0x1410589f0
// CombatMagicCasterTargetEffect::CheckStartCast   combatmagiccaster.cpp:1962
namespace f4m_141058a00 {
class CombatMagicCasterTargetEffect
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual bool CombatMagicCasterTargetEffect_CheckStartCast(void* target);       // slot 6

    bool CombatMagicCaster_CheckCost(void* target);
    bool CombatMagicCaster_CheckAlreadyCast_2(void* target);
    bool CombatMagicCaster_CheckTargetValid_2(void* target);
};

bool CombatMagicCasterTargetEffect::CombatMagicCasterTargetEffect_CheckStartCast(void* target)
{
    bool result = false;
    if (CombatMagicCaster_CheckCost(target) && !CombatMagicCaster_CheckAlreadyCast_2(target))
    {
        if (CombatMagicCaster_CheckTargetValid_2(target))
            result = true;
    }
    return result;
}
}   // namespace f4m_141058a00

// @f4 0x141058a70
// CombatMagicCasterTargetEffect::GetObjectType   combatmagiccaster.cpp:153
namespace f4m_141058a80 {
extern uint32_t DAT_145ad8114, DAT_145ad8110;
extern const char DAT_142d5d7c8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterTargetEffect; caches the registered type ID.
uint32_t CombatMagicCasterTargetEffect_GetObjectType() {
    if (!(DAT_145ad8114 & 1)) {
        DAT_145ad8114 |= 1;
        return DAT_145ad8110 = CombatObjectBase_GenerateClassType(DAT_142d5d7c8);
    }
    return DAT_145ad8110;
}
}   // namespace f4m_141058a80

// @f4 0x141058af0
// CombatMagicCasterReanimate::CombatMagicCasterReanimate   combatmagiccaster.cpp:1989
namespace f4m_141058b00 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    Object3* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    int m28; // +0x28
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object3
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
    virtual void* vf22(Object2*);
};


extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142d5cfb8[];
extern unsigned char DAT_142d5d7f8[];

void* CombatMagicCasterReanimate_ctor(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = 0;
    apArg1->m0 = DAT_142c4cc38;
    _InterlockedIncrement((long*)&NiRefObject_ms_uiObjects);
    apArg1->m0 = DAT_142d5cfb8;
    (&apArg1->m10)[0] = (Object3*)apArg2;
    if (apArg2 != 0)
    {
        _InterlockedIncrement((long*)&apArg2->m8);
    }
    apArg1->m18 = apArg1->m10->vf22(apArg2);
    apArg1->m0 = DAT_142d5d7f8;
    (&apArg1->m20)[0] = 0;
    apArg1->m28 = 0;
    return apArg1;
}
}   // namespace f4m_141058b00

// @f4 0x141058b70
// CombatMagicCasterReanimate::~CombatMagicCasterReanimate   combatmagiccaster.cpp:1994
namespace f4m_141058b80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    uint8_t pad18[0x8];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_142d5cfb8[];
extern unsigned char DAT_142d5d7f8[];
void CombatObjectBase_dtor(void*);

void CombatMagicCasterReanimate_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d5d7f8;
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value->vf1();
        }
    }
    Object3* value3 = apArg1->m10;
    apArg1->m0 = DAT_142d5cfb8;
    if (value3 != 0)
    {
        long count1 = _InterlockedDecrement((long*)&value3->m8);
        if (count1 == 0)
        {
            value3->vf1();
        }
    }
    CombatObjectBase_dtor(apArg1);
}
}   // namespace f4m_141058b80

// @f4 0x141058c30
// CombatMagicCasterReanimate::GetCategory   combatmagiccaster.cpp:155
namespace f4m_141058c40 {
extern float DAT_143721d58;

class EffectSetting {
public:
    char precedingFields[0xD0];
    uint32_t archetype;
};

struct EffectItem {
    float magnitude;
    unsigned int area;
    unsigned int duration;
    EffectSetting* baseEffect;
};

class CombatInventoryItem {
public:
    enum CATEGORY { LongRangeMagic = 4, ShortRangeMagic = 5 };
};

class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    char precedingFields[0x38];
    EffectItem* effect;
    float range;

    float GetReanimateRange() const {
        const uint32_t unlimitedRangeArchetype = 0x2f;
        return effect->baseEffect->archetype == unlimitedRangeArchetype ? FLT_MAX : range;
    }
};

class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster();

protected:
    uint32_t refCount;
    CombatInventoryItemMagic* item;
};

class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

// src: PC_PDB_2019 0x141058c40
CombatInventoryItem::CATEGORY CombatMagicCasterReanimate::GetCategory() const {
    return item->GetReanimateRange() >= DAT_143721d58 ? CombatInventoryItem::LongRangeMagic
                                                   : CombatInventoryItem::ShortRangeMagic;
}
}   // namespace f4m_141058c40

// @f4 0x141058c80
// CombatMagicCasterReanimate::GetMagicTarget   combatmagiccaster.cpp:154
namespace f4m_141058c90 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x28];
	unsigned int u28;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
};



Arg1* CombatMagicCasterReanimate_GetMagicTarget(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->u28;
	apArg1->u0 = 0;
	apArg1->u8 = v0;
	return apArg1;
}
}   // namespace f4m_141058c90

// @f4 0x141058de0
// CombatMagicCasterReanimate::CheckStartCast   combatmagiccaster.cpp:2035
namespace f4m_141058df0 {
class TESObjectCELL;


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
  void Set(T *const &value) throw() {
    if (ptr != value) {
      T *old = ptr;
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:

};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(ActorHandle h) throw() {
    ActorManager::GetSmartPointer(h, held);
    actor = held.ptr;
  }
  void Assign(const ActorRef& rhs) throw() {
    held.Set(rhs.held.ptr);
    actor = rhs.actor;
  }
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() { return AITimer_fTimer - fStartTime >= fTargetTime; }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicReanimateRestrictionTimerKey_f;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }

};

class CombatInventoryItemMagic;
class MagicItem;
class CombatProjectileAimController {
public:
  char aimState[0x24];
  ActorHandle hTarget;
  void SetTarget(ActorHandle h) { hTarget = h; }
};
class CombatMagicCaster {
protected:
  virtual ~CombatMagicCaster();
  char casterState[8];
  CombatInventoryItemMagic* pMagicItem;
  MagicItem* pMagic;
  bool CheckCost(const CombatController*) const throw();
  static bool CheckAlreadyCast(Actor*, const MagicItem*) throw();
};
class CombatMagicCasterReanimate : public CombatMagicCaster {
protected:
  static ActorHandle FindTarget(const CombatController*, const CombatInventoryItemMagic*) throw();
  static bool IsTargetValid(const CombatController*, const CombatInventoryItemMagic*, Actor*) throw();
  CombatProjectileAimController* spAimController;
  ActorHandle hTarget;
public:
  virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141058df0
bool CombatMagicCasterReanimate::CheckStartCast(const CombatController* apCombatController) {
  bool result = false;
  ActorRef spattacker(apCombatController->Attacker());
  if (apCombatController->pBlackboard->GetValue(MagicReanimateRestrictionTimerKey_f).IsExpired() &&
      CheckCost(apCombatController) && !CheckAlreadyCast(spattacker.actor, pMagic)) {
    ActorRef sptarget(hTarget);
    if (!IsTargetValid(apCombatController, pMagicItem, sptarget.actor)) {
      hTarget = FindTarget(apCombatController, pMagicItem);
      sptarget.Assign(ActorRef(hTarget));
      if (spAimController) spAimController->SetTarget(hTarget);
    }
    if (sptarget.actor) result = true;
  }
  return result;
}
}   // namespace f4m_141058df0

// @f4 0x141059000
// CombatMagicCasterReanimate::NotifyStopCast   combatmagiccaster.cpp:2063
namespace f4m_141059010 {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Local10
{
	float f0;
	float f4;
};

extern float AITimer_fTimer;
extern char MagicReanimateRestrictionTimerKey_f[];
void CombatBlackboard_Set(unsigned __int64, void*, void*);

void CombatMagicCasterReanimate_NotifyStopCast(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	unsigned __int64 v0 = apArg1->u58;
	float v1 = AITimer_fTimer;
	kLocal10.f0 = v1;
	kLocal10.f4 = 30.0f;
	CombatBlackboard_Set(v0, MagicReanimateRestrictionTimerKey_f, &kLocal10);
}
}   // namespace f4m_141059010

// @f4 0x141059040
// CombatMagicCasterReanimate::SetupAimController   combatmagiccaster.cpp:2071
namespace f4m_141059050 {
// src: reasoned layout. The combat target the caster reanimates (reference counted, DeleteThis is vtable slot 1).
class CombatReanimateTarget {
public:
    virtual ~CombatReanimateTarget();
    virtual void DeleteThis();

    volatile long refCount;  // 08
    void* source;            // 10
    void* unk18;
    uint32_t unk20;
    uint32_t value;          // 24
    void* unk28;
    uint32_t unk30;
    uint32_t flags;          // 34
};

// src: modding community (BSTSmartPointer assignment from a live object: take the new reference, then drop the old)
inline void AssignTarget(CombatReanimateTarget*& slot, CombatReanimateTarget& target)
{
    CombatReanimateTarget* old = slot;
    if (old != &target) {
        _InterlockedIncrement(&target.refCount);
        slot = &target;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
}

// src: RTTI (.?AVCombatMagicCasterReanimate@@); fields from this function
class CombatMagicCasterReanimate {
public:
    virtual ~CombatMagicCasterReanimate();

    void* unk08;
    void* source;                    // 10
    void* unk18;
    CombatReanimateTarget* target;   // 20
    uint32_t value;                  // 28
};

uint32_t* CombatMagicCasterReanimate_FindTarget(uint32_t* result, void* targetSource, void* casterSource);  // works out the value

// src: RTTI (slot 13 of CombatMagicCasterReanimate's vtable) and a reasoned name. Takes the new target, works out the
// value from both sources and hands it to the target, marking it.
void SetTarget(CombatMagicCasterReanimate* caster, CombatReanimateTarget& target)
{
    uint32_t value;
    caster->value = *CombatMagicCasterReanimate_FindTarget(&value, target.source, caster->source);
    AssignTarget(caster->target, target);
    caster->target->value = caster->value;
    caster->target->flags |= 0x200;
}
}   // namespace f4m_141059050

// @f4 0x1410590b0
// CombatMagicCasterReanimate::SaveGame   combatmagiccaster.cpp:2084
namespace f4m_1410590c0 {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class ReanimateHandleRefObject {
public:
    virtual ~ReanimateHandleRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct ReanimateedReference {
    uint8_t unk00[0x20];
    ReanimateHandleRefObject handleRef;  // 20
};

// src: modding community (an NiPointer to a reference; released by hand below)
struct ReanimateedReferencePointer {
    ReanimateedReference* object;
};

// src: modding community (ObjectRefHandle: a 32-bit handle to a reference)
struct ReanimateRefHandle {
    uint32_t value;

    ReanimateRefHandle(const ReanimateRefHandle& other) : value(other.value) {}
};

class ReanimateSaveBuffer;
bool BSPointerHandleManagerInterface_GetSmartPointer_2(const ReanimateRefHandle& handle, ReanimateedReferencePointer& reference) throw();  // looks the handle up
void BGSSaveGameBuffer_SaveFormID(ReanimateSaveBuffer* buffer, ReanimateedReference* reference, int unk) throw();      // writes a reference
void CombatObjectT_Save(ReanimateSaveBuffer* buffer, void* object);  // writes a combat object reference
void CombatObjectT_Save_2(ReanimateSaveBuffer* buffer, void* object);  // writes a second combat object reference
// src: RTTI (.?AVCombatMagicCasterReanimate@@, a CombatMagicCaster); fields from this function
struct ReanimateSaveView {
    void* vtable;
    void* unk08;
    void* unk10;                // 10
    void* unk18;
    void* unk20;                // 20
    ReanimateRefHandle corpse;  // 28
};

void CombatObjectT_SaveGame(ReanimateSaveView* caster, ReanimateSaveBuffer* buffer);  // CombatObject's save

// src: RTTI (slot 3 of CombatMagicCasterReanimate's vtable); the function's name is not known. Saves the base object,
// the objects at +0x10 and +0x20, then the reference held by the handle at +0x28.
void CombatMagicCasterReanimate_SaveGame(ReanimateSaveView* object, ReanimateSaveBuffer* buffer)
{
    CombatObjectT_SaveGame(object, buffer);
    CombatObjectT_Save(buffer, object->unk10);
    CombatObjectT_Save_2(buffer, object->unk20);
    ReanimateedReferencePointer target;
    target.object = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_2(ReanimateRefHandle(object->corpse), target);
    ReanimateedReference* reference = target.object;
    BGSSaveGameBuffer_SaveFormID(buffer, reference, 0);
    // the NiPointer's release
    if (reference) {
        ReanimateHandleRefObject* ref = &reference->handleRef;
        if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
            ref->DeleteThis();
        }
    }
}
}   // namespace f4m_1410590c0

// @f4 0x141059140
// CombatMagicCasterReanimate::LoadGame   combatmagiccaster.cpp:2094
namespace f4m_141059150 {
// An untyped handle to a reference.  src: PC_PDB_2019 BSUntypedPointerHandle
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

// A typed handle to a reference.  src: PC_PDB_2019 BSPointerHandle
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;

// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& arHandle);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveFormBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public NiRefObject {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);

    // The base LoadGame, which reads nothing.
    void CombatObjectT_LoadGame(LoadBuffer* apLoadGameBuffer);
};

// A combat object tied to forms.  src: PC_PDB_2019 CombatFormObject
class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer> {
};

class MagicItem;

// An inventory item of the combat AI.  src: PC_PDB_2019 (CombatInventoryItem)
class CombatInventoryItem : public CombatFormObject {
public:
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
};

// A spell, staff or potion as a combat inventory item.  src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic : public CombatInventoryItem {
public:
    virtual MagicItem* Unk_16() const;
};

// Casts the magic of an inventory item.  src: PC_PDB_2019 CombatMagicCaster
class CombatMagicCaster : public CombatFormObject {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
    {
        CombatObjectT_LoadGame(apLoadGameBuffer);
        spMagicItem = static_cast<CombatInventoryItemMagic*>(CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>::Load(apLoadGameBuffer));
        pMagic = spMagicItem->Unk_16();
    }

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

// A combat object saved by id.  src: PC_PDB_2019 CombatObject
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
};

// src: PC_PDB_2019 (CombatAimController)
class CombatAimController : public CombatObject {
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatAimController {
};

// Casts a spell that brings a dead actor back.  src: PC_PDB_2019 CombatMagicCasterReanimate
class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;
};

// Reads the magic item, the aim controller and the target from a save game.  src: PC_PDB_2019 0x141059150
void CombatMagicCasterReanimate::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatMagicCaster::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    apLoadGameBuffer->LoadFormID(hTarget);
}
}   // namespace f4m_141059150

// @f4 0x1410591f0
// CombatMagicCasterReanimate::GetObjectType   combatmagiccaster.cpp:156
namespace f4m_141059200 {
extern uint32_t DAT_145ad811c, DAT_145ad8118;
extern const char DAT_142d5d868[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterReanimate; caches the registered type ID.
uint32_t CombatMagicCasterReanimate_GetObjectType() {
    if (!(DAT_145ad811c & 1)) {
        DAT_145ad811c |= 1;
        return DAT_145ad8118 = CombatObjectBase_GenerateClassType(DAT_142d5d868);
    }
    return DAT_145ad8118;
}
}   // namespace f4m_141059200

// @f4 0x141059590
// CombatMagicCasterReanimate::IsTargetValid   combatmagiccaster.cpp:2161
namespace f4m_1410595a0 {
class Actor
{
public:
	bool IsDisabled() const { return ((formFlags >> 11) & 1) != 0; }
	bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }

	uint8_t  unk000[0x10];
	uint32_t formFlags;   // 010
	uint8_t  unk014[0x11C];
	uint32_t stateFlags;  // 130
};

class ActorHandler
{
public:
	bool CombatMagicCaster_CheckTargetValid(Actor* a_actor, void* a_context);
	bool CombatMagicCasterReanimate_IsTargetValid(void* a_context, Actor* a_actor);
};

bool ActorHandler::CombatMagicCasterReanimate_IsTargetValid(void* a_context, Actor* a_actor)
{
	bool result = false;
	if (a_actor && (a_actor->stateFlags & 0x1E0000) == 0x40000 && !a_actor->IsDisabled() && !a_actor->IsDeleted()) {
		if (CombatMagicCaster_CheckTargetValid(a_actor, a_context))
			result = true;
	}
	return result;
}
}   // namespace f4m_1410595a0

// @f4 0x141059620
// CombatMagicCasterParalyze::GetCategory   combatmagiccaster.cpp:157
namespace f4m_141059630 {
extern float DAT_143722298;

struct Object
{
    uint8_t pad0[0x10];
    void* field;
};

struct NestedObject
{
    uint8_t pad0[0x40];
    float field;
};

int CombatMagicCasterParalyze_GetCategory(Object* apObject)
{
    NestedObject* pNestedObject = static_cast<NestedObject*>(apObject->field);
    if (DAT_143722298 > pNestedObject->field)
    {
        return 5;
    }
    return 4;
}
}   // namespace f4m_141059630

// @f4 0x1410598c0
// CombatMagicCasterParalyze::CheckStartCast   combatmagiccaster.cpp:2224
namespace f4m_1410598d0 {
extern "C" bool CombatMagicCaster_CheckCost(void* self, void* other);
extern "C" bool CombatMagicCaster_CheckAlreadyCast_2(void* self, void* other);

// Accepts the pair when the first check passes and the second one rejects.
// src: reasoned name
bool Pair_Compare(void* self, void* other)
{
    bool result = false;
    if (CombatMagicCaster_CheckCost(self, other)) {
        if (!CombatMagicCaster_CheckAlreadyCast_2(self, other))
            result = true;
    }
    return result;
}
}   // namespace f4m_1410598d0

// @f4 0x141059930
// CombatMagicCasterParalyze::NotifyStopCast   combatmagiccaster.cpp:2236
namespace f4m_141059940 {
struct Ctx_141059940 { char pad[0x58]; void* target; };
struct Pair_141059940 { float a; float b; };
extern float AITimer_fTimer;
extern float DAT_143722280;
extern char MagicParalyzeRestrictionTimerKey_f;
void CombatBlackboard_Set(void* target, void* key, Pair_141059940* p);

void CombatMagicCasterParalyze_NotifyStopCast(void* self, Ctx_141059940* ctx)
{
    Pair_141059940 p;
    p.a = AITimer_fTimer;
    p.b = DAT_143722280;
    CombatBlackboard_Set(ctx->target, &MagicParalyzeRestrictionTimerKey_f, &p);
}
}   // namespace f4m_141059940

// @f4 0x141059970
// CombatMagicCasterParalyze::GetObjectType   combatmagiccaster.cpp:158
namespace f4m_141059980 {
extern uint32_t DAT_145ad8124, DAT_145ad8120;
extern const char DAT_142d5d908[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterParalyze; caches the registered type ID.
uint32_t CombatMagicCasterParalyze_GetObjectType() {
    if (!(DAT_145ad8124 & 1)) {
        DAT_145ad8124 |= 1;
        return DAT_145ad8120 = CombatObjectBase_GenerateClassType(DAT_142d5d908);
    }
    return DAT_145ad8120;
}
}   // namespace f4m_141059980

// @f4 0x141059a00
// CombatMagicCasterScript::CheckShouldEquip   combatmagiccaster.cpp:2262
namespace f4m_141059a10 {
class TESObjectCELL;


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
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

extern float AITimer_fTimer;
class AITimer {
public:
  float fStartTime, fTargetTime;
  bool IsExpired() const throw() { return AITimer_fTimer - fStartTime >= fTargetTime; }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimer> MagicScriptRestrictionTimerKey_f;

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandle(hTarget));
  }
  bool IsFleeing() const throw();
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};

class CombatMagicCaster {
protected:
  static bool CheckCost(const CombatController *apCombatController,
                        const CombatInventoryItemMagic *apMagicItem) throw();
  static bool CheckAlreadyCast(Actor *apTarget, const MagicItem *apMagic) throw();
  static bool CheckTargetValid(const CombatController *apCombatController, Actor *apTarget,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};
class CombatMagicCasterScript : public CombatMagicCaster {
public:
  static bool CheckShouldEquip(const CombatController *apCombatController,
                               const CombatInventoryItemMagic *apMagicItem) throw();
};

// src: PC_PDB_2019 0x141059a10
bool CombatMagicCasterScript::CheckShouldEquip(
    const CombatController *apCombatController,
    const CombatInventoryItemMagic *apMagicItem) throw() {
  bool result = false;
  if (!apCombatController->IsFleeing() &&
      apCombatController->pBlackboard->GetValue(MagicScriptRestrictionTimerKey_f).IsExpired()) {
    ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                             ? apCombatController->Attacker()
                             : apCombatController->Target();
    ActorRef sptarget(target);
    if (CheckCost(apCombatController, apMagicItem) &&
        !CheckAlreadyCast(sptarget.actor, apMagicItem->GetMagicItem()) &&
        CheckTargetValid(apCombatController, sptarget.actor, apMagicItem))
      result = true;
  }
  return result;
}
}   // namespace f4m_141059a10

// @f4 0x141059bb0
// CombatMagicCasterScript::CheckStartCast   combatmagiccaster.cpp:2283
namespace f4m_141059bc0 {
// The two cast stages of the script.  src: reasoned name
extern "C" bool CombatMagicCaster_CheckCost(void* pThis, void* pArg);
extern "C" bool CombatMagicCaster_CheckAlreadyCast_2(void* pThis, void* pArg);

bool CombatMagicCasterScript_CheckStartCast(void* pThis, void* pArg)
{
    bool bResult = false;
    if (CombatMagicCaster_CheckCost(pThis, pArg))
    {
        if (!CombatMagicCaster_CheckAlreadyCast_2(pThis, pArg))
            bResult = true;
    }
    return bResult;
}
}   // namespace f4m_141059bc0

// @f4 0x141059c20
// CombatMagicCasterScript::NotifyStopCast   combatmagiccaster.cpp:2295
namespace f4m_141059c30 {
// The AI clock (seconds).
extern float AITimer_fTimer;

// A timer started at the current AI time that runs for a duration.
class AITimer
{
public:
    AITimer() {}
    explicit AITimer(float afDuration) : fStartTime(AITimer_fTimer), fDuration(afDuration) {}

    float fStartTime;   // 0x00
    float fDuration;    // 0x04
};

template <class T>
class CombatBlackboardKey
{
public:
    unsigned int uiHash;
};

// The combat blackboard key this timer is stored under (its name is not known).
extern CombatBlackboardKey<AITimer> MagicScriptRestrictionTimerKey_f;

class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

class CombatController
{
public:
    char cPad00[0x58];
    CombatBlackboard* pBlackboard;   // 0x58
};

// The chain to the timer's duration (offsets read from this function; type names are placeholders).
struct SpellData
{
    char cPad000[0x168];
    float fCooldown;                 // 0x168
};

struct MagicItem
{
    char cPad00[0x10];
    SpellData* pData;                // 0x10
};

struct CombatInventoryItemMagic
{
    char cPad00[0x38];
    MagicItem* pMagicItem;           // 0x38
};

class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();
    virtual void NotifyStopCast(const CombatController* apCombatController);

    void* pUnknown08;
    CombatInventoryItemMagic* pInventoryItem;   // 0x10
};

class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    virtual void NotifyStopCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141059c30
// Starts the spell's cooldown timer on the combat blackboard once the script spell stops being cast.
void CombatMagicCasterScript::NotifyStopCast(const CombatController* apCombatController)
{
    const float fCooldown = pInventoryItem->pMagicItem->pData->fCooldown;
    apCombatController->pBlackboard->Set(MagicScriptRestrictionTimerKey_f, AITimer(fCooldown));
}
}   // namespace f4m_141059c30

// @f4 0x141059c70
// CombatMagicCasterScript::GetObjectType   combatmagiccaster.cpp:160
namespace f4m_141059c80 {
extern uint32_t DAT_145ad812c, DAT_145ad8128;
extern const char DAT_142d5d9a8[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatMagicCasterScript; caches the registered type ID.
uint32_t CombatMagicCasterScript_GetObjectType() {
    if (!(DAT_145ad812c & 1)) {
        DAT_145ad812c |= 1;
        return DAT_145ad8128 = CombatObjectBase_GenerateClassType(DAT_142d5d9a8);
    }
    return DAT_145ad8128;
}
}   // namespace f4m_141059c80

// @f4 0x141059cf0
// <lambda_ee6f281952960b733a9d395d57d61077>::operator()   aiprocess.h:1380
namespace f4m_141059d00 {
void BSTArray_Add(void* target);

int32_t lambda_ee6f2819_op_call(void** owner)
{
    BSTArray_Add(*owner);
    return true;
}
}   // namespace f4m_141059d00

// @f4 0x141059d20
// <lambda_2bae8ffb904c9baa7ad19fce68cda999>::operator()   aiprocess.h:1395
namespace f4m_141059d30 {
void BSTArray_Add_2(void* target);

int32_t lambda_2bae8ffb_op_call(void** owner)
{
    BSTArray_Add_2(*owner);
    return true;
}
}   // namespace f4m_141059d30

// @f4 0x141059d40
// GetEffectMagnitudeStandard   combatmagiccaster.cpp:211
namespace f4m_141059d50 {
// Same code as 0x1401d0fe0 (matched). Original name unknown.

extern void EffectItem_GetMagnitude(void* value);

void GetEffectMagnitudeStandard_f(void*, void* value)
{
    EffectItem_GetMagnitude(value);
}
}   // namespace f4m_141059d50

// @f4 0x141059d50
// GetEffectMagnitudeCost   combatmagiccaster.cpp:221
namespace f4m_141059d60 {
struct Record_141059d60
{
    unsigned char unknown[0x18];
    float value;
};

float GetEffectMagnitudeCost_f(void*, const Record_141059d60* self)
{
    return self->value;
}
}   // namespace f4m_141059d60

// @f4 0x141059d60
// GetEffectScoreStandard   combatmagiccaster.cpp:232
namespace f4m_141059d70 {
uint64_t EffectItem_IsHostile(uint64_t);
uint64_t EffectSetting_GetResistanceVariable(uint64_t);
class DispatchInterface141059d70_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual float Invoke(uint64_t, uint64_t, uint32_t) = 0;
};

float GetEffectScoreStandard_f(uint64_t arg1, uint64_t arg2, uint64_t arg3, float arg4)
{
    const uint64_t callResult271 = EffectItem_IsHostile(arg2);
    if (!(static_cast<uint8_t>(callResult271) == 0)) {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
        if (!(value361 == 0)) {
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg2 + 0x10);
            const uint64_t callResult471 = EffectSetting_GetResistanceVariable(value431);
            if (!(callResult471 == 0)) {
                const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
                const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>((value571 + 0x110));
                const float callResult811 = reinterpret_cast<DispatchInterface141059d70_51*>((value571 + 0x110))->Invoke(value611, arg2, 0);
                return (callResult811 * arg4);
            } else {
                return arg4;
            }
        } else {
            return arg4;
        }
    } else {
        return arg4;
    }
}
}   // namespace f4m_141059d70

// @f4 0x141059df0
// GetEffectScoreDamageStaminaMagicka   combatmagiccaster.cpp:255
namespace f4m_141059e00 {
struct Identified_141059e00
{
    uint32_t unk00; 
    uint32_t unk04; 
    uint32_t unk08; 
    uint32_t unk0c; 
    uint32_t unk10; 
    uint32_t id;    
};

struct Target_141059e00;

struct Context_141059e00
{
    uint64_t unk00;          
    uint64_t unk08;          
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t unk20;          
    Target_141059e00* unk28; 
};

struct Request_141059e00
{
    uint32_t unk00; 
    uint32_t id;    
};

struct Player_141059e00
{
    uint64_t unk00;                  
    Identified_141059e00* unk08;     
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
    uint64_t unka0;                  
    uint64_t unka8;                  
    uint64_t unkb0;                  
    uint64_t unkb8;                  
    uint64_t unkc0;                  
    uint64_t unkc8;                  
    uint64_t unkd0;                  
    uint64_t unkd8;                  
    uint64_t unke0;                  
    uint64_t unke8;                  
    uint64_t unkf0;                  
    uint64_t unkf8;                  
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
    uint64_t unk210;                 
    uint64_t unk218;                 
    uint64_t unk220;                 
    uint64_t unk228;                 
    uint64_t unk230;                 
    uint64_t unk238;                 
    Identified_141059e00* unk240;    
};

extern "C" float GetEffectScoreStandard_f(Context_141059e00* context, void* arg2, Request_141059e00* request);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" float Actor_GetActorValuePercentage(Target_141059e00* target, void* form);
extern "C" Player_141059e00* BSTSingletonImplicit_QInstance();
extern "C" bool CombatUtilities_IsActorUsingMelee(Target_141059e00* target);

extern "C" float DAT_142c66a44;

float GetEffectScoreDamageStaminaMagicka_f(Context_141059e00* context, void* arg2, Request_141059e00* request)
{
    float value = GetEffectScoreStandard_f(context, arg2, request);
    if (value > 0.0f)
    {
        uint32_t id = request->id;
        void* form = id ? TESForm_GetFormByNumericID(id) : 0;

        Target_141059e00* target = context->unk28;
        if (target)
        {
            if (!form || Actor_GetActorValuePercentage(target, form) > DAT_142c66a44)
            {
                if (BSTSingletonImplicit_QInstance()->unk08->id != request->id &&
                    BSTSingletonImplicit_QInstance()->unk240->id != request->id)
                    return value;

                if (CombatUtilities_IsActorUsingMelee(context->unk28))
                    return value;
            }
        }
        return 0.0f;
    }
    return value;
}
}   // namespace f4m_141059e00

// @f4 0x141059ea0
// GetEffectScoreScript   combatmagiccaster.cpp:287
namespace f4m_141059eb0 {
struct Data_141059eb0 { unsigned char unknown[0x164]; float value; };
struct Record_141059eb0 { unsigned char unknown[0x10]; Data_141059eb0* data; };

float GetEffectScoreScript_f(void*, const Record_141059eb0* self)
{
    return self->data->value;
}
}   // namespace f4m_141059eb0

// @f4 0x141059fa0
// CheckForHostileCasterFunctor::operator()   combatmagiccaster.cpp:999
namespace f4m_141059fb0 {
struct Target_141059fb0
{
    char pad08[0xb0 - 0x8];
    int32_t count;          // 0xb0

    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void slot03();
    virtual void slot04();
    virtual void slot05();
    virtual void slot06();
    virtual void slot07();
    virtual void slot08();
    virtual void slot09();
    virtual void slot0A();
    virtual void slot0B();
    virtual void slot0C();
    virtual void slot0D();
    virtual void slot0E();
    virtual void slot0F();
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
    virtual void slot1A();
    virtual void slot1B();
    virtual void slot1C();
    virtual void slot1D();
    virtual void slot1E();
    virtual void slot1F();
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
    virtual void slot2A();
    virtual void slot2B();
    virtual void slot2C();
    virtual void slot2D();
    virtual void slot2E();
    virtual void slot2F();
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
    virtual void slot3A();
    virtual void slot3B();
    virtual void slot3C();
    virtual void slot3D();
    virtual void slot3E();
    virtual void slot3F();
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
    virtual void slot4A();
    virtual void slot4B();
    virtual void slot4C();
    virtual void slot4D();
    virtual void slot4E();
    virtual void slot4F();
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
    virtual void slot5A();
    virtual void slot5B();
    virtual void slot5C();
    virtual void slot5D();
    virtual void slot5E();
    virtual void slot5F();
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
    virtual void slot6A();
    virtual int slot6B();
};

struct Inner_141059fb0
{
    char pad00[0xe0];
    void* data;             // 0xe0
};

struct Source_141059fb0
{
    char pad00[0x28];
    Target_141059fb0* target;   // 0x28
    uint32_t type;              // 0x30
};

Inner_141059fb0* MagicItem_GetAVEffect(Target_141059fb0* target);
float CombatUtilities_GetProjectileMaximumRange(void* data, float arg);

struct Query_141059fb0
{
    float threshold;        // 0x00
    bool allowType2;        // 0x04
    bool found;             // 0x05

    bool CheckForHostileCasterFunctor_op_call(Source_141059fb0* source);
};

bool Query_141059fb0::CheckForHostileCasterFunctor_op_call(Source_141059fb0* source)
{
    if (source)
    {
        uint32_t type = source->type;
        if (type - 3 <= 1 || (allowType2 && type == 2))
        {
            Target_141059fb0* target = source->target;
            if (target && target->count > 0 && target->slot6B() == 2)
            {
                Inner_141059fb0* inner = MagicItem_GetAVEffect(target);
                if (inner && inner->data)
                {
                    float value = CombatUtilities_GetProjectileMaximumRange(inner->data, 0.0f);
                    if (value * value > threshold)
                        found = true;
                }
            }
        }
    }
    return !found;
}
}   // namespace f4m_141059fb0

// @f4 0x14105a090
// <lambda_f3c0c4924825e2e34b614bd89615dabb>::operator()   combatmagiccaster.cpp:1436
namespace f4m_14105a0a0 {
extern uint32_t BGSEquipIndex_INVALID;
extern float DAT_143722070;

extern "C" uint8_t Actor_IsAttacking(void* actor, uint32_t index);
extern "C" uint8_t Actor_GetBlocking(void* actor);
extern "C" uint8_t Actor_IsCasting(void* actor, void* magic);
extern "C" float CombatUtilities_GetAttackerTargetExtents(void* a, void* b);
extern "C" float CombatUtilities_CalculateDistanceSquared(void* a, void* b);

bool lambda_f3c0c492_op_call(void* a1, void* a2, void* a3)
{
    void* attacker = a3;
    void* target = a2;
    float radius;
    float measured;
    float distance;

    if (Actor_IsAttacking(attacker, BGSEquipIndex_INVALID) == 0)
    {
        if (Actor_GetBlocking(attacker) == 0)
        {
            if (Actor_IsCasting(attacker, 0) == 0)
            {
                radius = DAT_143722070;
                measured = CombatUtilities_GetAttackerTargetExtents(target, attacker);
                (&distance)[0] = CombatUtilities_CalculateDistanceSquared(target, attacker);
                float sum = measured + radius;
                if (distance >= sum * sum)
                    return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_14105a0a0

// @f4 0x14105a170
// <lambda_1c7fffcdd118ebca9f388d552da8dd42>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14105a180 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_1c7fffcd_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14105a180

// @f4 0x14105a1f0
// <lambda_7217366cca8db381cca68e6caf8cb1ce>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14105a200 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_7217366c_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14105a200

// @f4 0x14105a270
// <lambda_4879b27b0ad433a7db78321b022cd0a6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14105a280 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4879b27b_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_14105a280

// @f4 0x14105a300
// <lambda_0af181648806e15c4cb520a7c5d66957>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14105a310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0af18164_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14105a310

// @f4 0x14105a350
// <lambda_0af181648806e15c4cb520a7c5d66957>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14105a360 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0af18164(ManagedObject* const& object)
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
}   // namespace f4m_14105a360

// @f4 0x14105a3d0
// <lambda_7c24571aa78207867c383a48f2899f1a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14105a3e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7c24571a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14105a3e0

// @f4 0x14105a3f0
// <lambda_7c24571aa78207867c383a48f2899f1a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14105a400 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_7c24571a(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_14105a400

// @f4 0x14105a440
// <lambda_27fd55100b337299597e366695e1cd24>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14105a450 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry14105a450 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager14105a450 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager14105a450* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry14105a450* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_27fd5510_op_call(void* context, Entry14105a450** item)
{
    EntryManager14105a450* manager = DAT_1458cd0a0;
    Entry14105a450* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_14105a450

// @f4 0x14105a490
// <lambda_27fd55100b337299597e366695e1cd24>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14105a4a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_27fd5510(ManagedObject* const& object)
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
}   // namespace f4m_14105a4a0

// @f4 0x14105a510
// <lambda_4500b518cc5d53601a60a845eeff722b>::operator()   aiprocess.h:1441
namespace f4m_14105a520 {
// src: modding community (TESForm_14105a520, formType at 0x1A)
struct TESForm_14105a520
{
    uint64_t vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

void BSTArray_Add(void* array, TESForm_14105a520* const& form);

struct FormTypeFilter_14105a520
{
    const uint8_t* formType;
    void** array;
};

uint32_t lambda_4500b518_op_call(const FormTypeFilter_14105a520* filter, TESForm_14105a520* const& form)
{
    if (form->formType == *filter->formType)
    {
        BSTArray_Add(*filter->array, form);
    }
    return 1;
}
}   // namespace f4m_14105a520

// @f4 0x14105a550
// <lambda_4ef867e296bf9423ef61d13c1b0bfbeb>::operator()   aiprocess.h:1453
namespace f4m_14105a560 {
void BSTArray_Add_2(void* apArg1);

int lambda_4ef867e2_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14105a560

// @f4 0x14105a690
// <lambda_0451599c82138ed399eb9183c94ee69d>::operator()   aiprocess.h:1441
namespace f4m_14105a6a0 {
struct Form_14105a6a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_14105a6a0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_14105a6a0** form);

struct Functor_14105a6a0
{
    const uint8_t* formType;
    Collector_14105a6a0** collector;

    uint32_t operator()(Form_14105a6a0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_0451599c_op_call(Functor_14105a6a0* self, Form_14105a6a0** form)
{
    return (*self)(form);
}
}   // namespace f4m_14105a6a0

// @f4 0x14105a7f0
// <lambda_046db60ea36cc45748cbc251cb19c566>::operator()   combatmagiccaster.cpp:750
namespace f4m_14105a800 {
struct Actor;
struct Position;
struct CombatGroup;
struct CombatController;
struct CandidateFilter;

struct SearchOrigin
{
    const Position* position;
    Actor* actor;
};

struct ActorHandle
{
    uint32_t value;
};

float CombatUtilities_CalculateDistanceSquared_2(Actor*, const Position*);
bool CombatMagicCaster_CheckTargetValid(CombatGroup*, Actor*, CombatController*);
bool lambda_f3c0c492_op_call(CandidateFilter*, Actor*, Actor*);
ActorHandle* Actor_GetActorHandle(Actor*, ActorHandle*);

struct NearbyActorVisitor
{
    SearchOrigin* origin;
    const Position* center;
    const float* radius;
    CombatGroup** group;
    CombatController** controller;
    CandidateFilter* filter;
    ActorHandle* result;

    bool lambda_046db60e_op_call(Actor* candidate);
};

bool NearbyActorVisitor::lambda_046db60e_op_call(Actor* candidate)
{
    if (candidate != origin->actor)
    {
        const float distanceSquared = CombatUtilities_CalculateDistanceSquared_2(candidate, center);
        const float searchRadius = *radius;
        if (!(distanceSquared >= searchRadius * searchRadius) &&
            CombatMagicCaster_CheckTargetValid(*group, candidate, *controller))
        {
            Actor* source = origin->actor;
            if (lambda_f3c0c492_op_call(filter, source, candidate))
            {
                ActorHandle handle;
                *result = *Actor_GetActorHandle(candidate, &handle);
            }
        }
    }
    return result->value == 0;
}
}   // namespace f4m_14105a800

// @f4 0x14105ab60
// CreateMagicItem<CombatMagicCasterArmor>   combatmagiccaster.cpp:173
namespace f4m_14105ab70 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d62da8;
extern char DAT_142d62e68;
extern char DAT_142d62f28;
extern char DAT_142d62fe8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_f(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62da8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62e68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62f28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62fe8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105ab70

// @f4 0x14105ad10
// CreateMagicItem<CombatMagicCasterBoundItem>   combatmagiccaster.cpp:173
namespace f4m_14105ad20 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d62aa8;
extern char DAT_142d62b68;
extern char DAT_142d62c28;
extern char DAT_142d62ce8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_2(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62aa8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62b68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62c28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62ce8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105ad20

// @f4 0x14105aec0
// CreateMagicItem<CombatMagicCasterChameleon>   combatmagiccaster.cpp:173
namespace f4m_14105aed0 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d627a8;
extern char DAT_142d62868;
extern char DAT_142d62928;
extern char DAT_142d629e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_3(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d627a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62868;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62928;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d629e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105aed0

// @f4 0x14105b070
// CreateMagicItem<CombatMagicCasterCloak>   combatmagiccaster.cpp:173
namespace f4m_14105b080 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d61ea8;
extern char DAT_142d61f68;
extern char DAT_142d62028;
extern char DAT_142d620e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_4(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61ea8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61f68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62028;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d620e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b080

// @f4 0x14105b220
// CreateMagicItem<CombatMagicCasterDisarm>   combatmagiccaster.cpp:173
namespace f4m_14105b230 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d61ba8;
extern char DAT_142d61c68;
extern char DAT_142d61d28;
extern char DAT_142d61de8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_5(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61ba8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61c68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61d28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61de8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b230

// @f4 0x14105b3d0
// CreateMagicItem<CombatMagicCasterInvisibility>   combatmagiccaster.cpp:173
namespace f4m_14105b3e0 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d624a8;
extern char DAT_142d62568;
extern char DAT_142d62628;
extern char DAT_142d626e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_6(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d624a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62568;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62628;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d626e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b3e0

// @f4 0x14105b580
// CreateMagicItem<CombatMagicCasterLight>   combatmagiccaster.cpp:173
namespace f4m_14105b590 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d621a8;
extern char DAT_142d62268;
extern char DAT_142d62328;
extern char DAT_142d623e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_7(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d621a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62268;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d62328;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d623e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b590

// @f4 0x14105b730
// CreateMagicItem<CombatMagicCasterOffensive>   combatmagiccaster.cpp:173
namespace f4m_14105b740 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d60ca8;
extern char DAT_142d60d68;
extern char DAT_142d60e28;
extern char DAT_142d60ee8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_8(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d60ca8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d60d68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d60e28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d60ee8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105b740

// @f4 0x14105b8e0
// CreateMagicItem<CombatMagicCasterParalyze>   combatmagiccaster.cpp:173
namespace f4m_14105b8f0 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d636a8;
extern char DAT_142d63768;
extern char DAT_142d63828;
extern char DAT_142d638e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_9(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d636a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63768;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63828;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d638e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105b8f0

// @f4 0x14105ba90
// CreateMagicItem<CombatMagicCasterReanimate>   combatmagiccaster.cpp:173
namespace f4m_14105baa0 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d633a8;
extern char DAT_142d63468;
extern char DAT_142d63528;
extern char DAT_142d635e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_10(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d633a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63468;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63528;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d635e8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105baa0

// @f4 0x14105bc40
// CreateMagicItem<CombatMagicCasterRestore>   combatmagiccaster.cpp:173
namespace f4m_14105bc50 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d612a8;
extern char DAT_142d61368;
extern char DAT_142d61428;
extern char DAT_142d614e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_11(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d612a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61368;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61428;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d614e8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105bc50

// @f4 0x14105bdf0
// CreateMagicItem<CombatMagicCasterScript>   combatmagiccaster.cpp:173
namespace f4m_14105be00 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d639a8;
extern char DAT_142d63a68;
extern char DAT_142d63b28;
extern char DAT_142d63be8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_12(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d639a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63a68;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63b28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63be8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105be00

// @f4 0x14105bfa0
// CreateMagicItem<CombatMagicCasterStagger>   combatmagiccaster.cpp:173
namespace f4m_14105bfb0 {

struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d618a8;
extern char DAT_142d61968;
extern char DAT_142d61a28;
extern char DAT_142d61ae8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_13(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d618a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61968;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61a28;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61ae8;
            result = object;
        }
        break;
    }
    }
    return result;
}

}   // namespace f4m_14105bfb0

// @f4 0x14105c150
// CreateMagicItem<CombatMagicCasterSummon>   combatmagiccaster.cpp:173
namespace f4m_14105c160 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d615a8;
extern char DAT_142d61668;
extern char DAT_142d61728;
extern char DAT_142d617e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_14(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d615a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61668;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61728;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d617e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105c160

// @f4 0x14105c300
// CreateMagicItem<CombatMagicCasterTargetEffect>   combatmagiccaster.cpp:173
namespace f4m_14105c310 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d630a8;
extern char DAT_142d63168;
extern char DAT_142d63228;
extern char DAT_142d632e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_15(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d630a8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63168;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d63228;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d632e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105c310

// @f4 0x14105c4b0
// CreateMagicItem<CombatMagicCasterWard>   combatmagiccaster.cpp:173
namespace f4m_14105c4c0 {
struct GenericObject {
    void* vtable;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern char DAT_142d60fa8;
extern char DAT_142d61068;
extern char DAT_142d61128;
extern char DAT_142d611e8;

void* MemoryManager_Allocate(void* heap, size_t size, size_t alignment, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void CombatInventoryItemMagic_ctor(void* object, void* argument, float value);

// Creates an object of the kind selected by a small integer code.
GenericObject* CreateMagicItem_16(int kind, void* argument, float value)
{
    GenericObject* result = 0;
    switch (kind) {
    case 4: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d60fa8;
            result = object;
        }
        break;
    }
    case 6: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61068;
            result = object;
        }
        break;
    }
    case 7: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d61128;
            result = object;
        }
        break;
    }
    case 8: {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        GenericObject* object = (GenericObject*)MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
        if (object) {
            CombatInventoryItemMagic_ctor(object, argument, value);
            object->vtable = &DAT_142d611e8;
            result = object;
        }
        break;
    }
    }
    return result;
}
}   // namespace f4m_14105c4c0

// @f4 0x14105cad0
// MagicTarget::ForEachActiveEffect<`anonymous namespace'::MagicCastOnTarget>   magictarget.h:258
namespace f4m_14105cae0 {
// addr: 0x14105cae0
// src: public symbol name, PC_PDB_2019 0x14105cae0
// MagicTarget::ForEachActiveEffect with the functor that looks for an effect cast by a given spell

struct ActiveEffect_14105cae0
{
    char pad00[0x48];
    void* pSpell;                                               // 0x48
};

struct ActiveEffectList_14105cae0
{
    ActiveEffect_14105cae0** data;                              // 0x00
    char pad08[8];
    unsigned int size;                                          // 0x10
    char pad14[4];
    char cLock;                                                 // 0x18

    struct iterator_14105cae0
    {
        ActiveEffect_14105cae0** p;
        iterator_14105cae0(ActiveEffect_14105cae0** a) : p(a) {}
        bool operator!=(const iterator_14105cae0& o) const { return p != o.p; }
        void operator++() { ++p; }
        ActiveEffect_14105cae0*& operator*() const { return *p; }
    };

    iterator_14105cae0 begin() { return iterator_14105cae0(size == 0 ? 0 : data); }
    iterator_14105cae0 end() { return iterator_14105cae0(size == 0 ? 0 : data + size); }
};

struct MagicCastOnTarget_14105cae0
{
    void* pSpell;                                               // 0x00
    bool bFound;                                                // 0x08

    bool operator()(ActiveEffect_14105cae0* apEffect)
    {
        bFound = apEffect && apEffect->pSpell == pSpell;
        return bFound;
    }
};

class MagicTarget_14105cae0
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual ActiveEffectList_14105cae0* GetActiveEffectList();  // 0x38

    void MagicTarget_ForEachActiveEffect(MagicCastOnTarget_14105cae0& arFunc);
};

void MagicTarget_14105cae0::MagicTarget_ForEachActiveEffect(MagicCastOnTarget_14105cae0& arFunc)
{
    ActiveEffectList_14105cae0* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->cLock;
        for (ActiveEffectList_14105cae0::iterator_14105cae0 it = pList->begin(), e = pList->end(); it != e; ++it)
        {
            if (arFunc(*it))
            {
                break;
            }
        }
        --pList->cLock;
    }
}
}   // namespace f4m_14105cae0

// @f4 0x14105cb50
// Actor::ForEachAttackState<<lambda_86de57627c1fa4febe882e2cd6a95bc4> >   actor.h:3130
namespace f4m_14105cb60 {
// src: PC_PDB_2019 0x14105cb60

class TESForm;
class BGSLocation;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

enum ATTACK_STATE_ENUM {
    ATTACK_STATE_NONE = 0,
};

// An object together with its (reference-counted) instance data.
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance() {
        TBO_InstanceData* pData = pInstanceData;
        if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0) {
            delete pData;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

// Passed as the functor's third argument for the empty instance (uninitialized data, set at run time).
extern unsigned int BGSEquipIndex_DEFAULT;

// The caller's functor: stops on the melee attack states 8-11 and 15-16, continues on any other.
struct MeleeAttackStateFunctor {
    BSContainer::ForEachResult operator()(ATTACK_STATE_ENUM aeState, const BGSObjectInstance& arInstance, unsigned int auiValue) const {
        if (static_cast<unsigned int>(aeState - 15) <= 1 || static_cast<unsigned int>(aeState - 8) <= 3) {
            return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// Per equipped item: refers to the found flag and the caller's functor.
struct AttackStateItemVisitor {
    bool& rbfoundMeleeAttackState;
    const MeleeAttackStateFunctor& rFunctor;
};

// Passed to the process's equipped-item walk; refers to the per-item visitor.
struct EquippedItemVisitor {
    AttackStateItemVisitor& rVisitor;
};

class AIProcess;

// AIProcess::ForEachEquippedItem for EquippedItemVisitor.
BSContainer::ForEachResult AIProcess_ForEachEquippedItem(AIProcess* apProcess, unsigned char aucUnknown, const EquippedItemVisitor& arVisitor);

class MagicTarget {
public:
    virtual ~MagicTarget();

    void* pUnknown08;
    void* pUnknown10;
};

class ActorState {
public:
    virtual ~ActorState();

    unsigned int moveMode : 14;
    unsigned int flyState : 3;
    unsigned int lifeState : 4;
    unsigned int knockState : 4;
    unsigned int meleeAttackState : 3;
    unsigned int uiUnknownFlags1 : 4;
    unsigned int uiFlags2;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
    BSContainer::ForEachResult Actor_ForEachAttackState(const MeleeAttackStateFunctor& arFunctor) const;

    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    void* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    void* pUnknown1A0;
    void* pUnknown1A8;
    void* pUnknown1B0;
    void* pUnknown1B8;
    void* pUnknown1C0;
    void* pUnknown1C8;
    void* pUnknown1D0;
    void* pUnknown1D8;
    void* pUnknown1E0;
    void* pUnknown1E8;
    void* pUnknown1F0;
    void* pUnknown1F8;
    void* pUnknown200;
    void* pUnknown208;
    void* pUnknown210;
    void* pUnknown218;
    void* pUnknown220;
    void* pUnknown228;
    void* pUnknown230;
    void* pUnknown238;
    void* pUnknown240;
    void* pUnknown248;
    void* pUnknown250;
    void* pUnknown258;
    void* pUnknown260;
    void* pUnknown268;
    void* pUnknown270;
    void* pUnknown278;
    void* pUnknown280;
    void* pUnknown288;
    void* pUnknown290;
    void* pUnknown298;
    void* pUnknown2A0;
    void* pUnknown2A8;
    void* pUnknown2B0;
    void* pUnknown2B8;
    void* pUnknown2C0;
    void* pUnknown2C8;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

// Actor::ForEachAttackState<lambda>: walks the current process's equipped items with a visitor that refers to the
// functor; if the walk continued to the end, found no melee attack state and the actor has a melee attack state,
// calls the functor once more with that state and an empty object instance.
BSContainer::ForEachResult Actor::Actor_ForEachAttackState(const MeleeAttackStateFunctor& arFunctor) const {
    bool bfoundMeleeAttackState = false;
    AttackStateItemVisitor kItemVisitor = {bfoundMeleeAttackState, arFunctor};
    EquippedItemVisitor kVisitor = {kItemVisitor};
    BSContainer::ForEachResult eResult = AIProcess_ForEachEquippedItem(pCurrentProcess, 0x2B, kVisitor);
    if (eResult == BSContainer::kContinue && !bfoundMeleeAttackState && meleeAttackState != ATTACK_STATE_NONE) {
        BGSObjectInstance kUnarmed(nullptr, nullptr);
        eResult = arFunctor(static_cast<ATTACK_STATE_ENUM>(meleeAttackState), kUnarmed, BGSEquipIndex_DEFAULT);
    }
    return eResult;
}
}   // namespace f4m_14105cb60

// @f4 0x14105cd00
// AIProcess::ForEachEquippedWeapon<<lambda_07fe3788d2f50262f2755d9cb8f957d4> >   aiprocess.h:1452
namespace f4m_14105cd10 {
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem(process, 0x2b, &slot);
}
}   // namespace f4m_14105cd10

// @f4 0x14105cd20
// ProcessLists::ForEachLoadedActor<<lambda_046db60ea36cc45748cbc251cb19c566> >   processlists.h:445
namespace f4m_14105cd30 {
uint64_t lambda_046db60e_op_call(uint64_t, uint64_t);
uint64_t BSTArray_ForEach(uint64_t, uint64_t);

extern uint64_t pPlayer;

uint64_t ProcessLists_ForEachLoadedActor(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = pPlayer;
    const uint64_t callResult1 = lambda_046db60e_op_call(arg2, value1);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = BSTArray_ForEach(arg1 + 0x40, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_14105cd30

// @f4 0x14105cd70
// ProcessLists::ForEachLoadedActor<<lambda_3e44366572dffbf29d7070b448c653d1> >   processlists.h:445
namespace f4m_14105cd80 {
uint64_t lambda_3e443665_op_call(uint64_t, uint64_t);
uint64_t BSTArray_ForEach_2(uint64_t, uint64_t);

extern uint64_t pPlayer;

uint64_t ProcessLists_ForEachLoadedActor_2(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t value1 = pPlayer;
    const uint64_t callResult1 = lambda_3e443665_op_call(arg2, value1);
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = BSTArray_ForEach_2(arg1 + 0x40, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace f4m_14105cd80

// @f4 0x14105cdc0
// Actor::ForEachMagicCaster<CheckForHostileCasterFunctor>   actor.h:2283
namespace f4m_14105cdd0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    uint8_t pad0[0x3c8];
    unsigned char m3c8; // +0x3c8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x28];
    Object5* m28; // +0x28
    int m30; // +0x30
};

struct Object4
{
    float m0; // +0x0
    unsigned char m4; // +0x4
    unsigned char m5; // +0x5
};

struct Object5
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
    virtual int vf107();
    uint8_t pad8[0xa8];
    int mb0; // +0xb0
};

struct Object6
{
    uint8_t pad0[0xe0];
    void* me0; // +0xe0
};

Object6* MagicItem_GetAVEffect(void*);
float CombatUtilities_GetProjectileMaximumRange(void*, float);

void Actor_ForEachMagicCaster(Object* apArg1, Object4* apArg2)
{
    unsigned char cur;
    int cur2;
    Object2* cur3;
    void* value9;
    void* value8;
    void* value4;
    int result;
    Object6* result2;
    float result3;
    cur = 1;
    cur2 = 0;
    cur3 = (Object2*)&apArg1->m3c8;
    do
    {
        if (cur == 0)
        {
            return;
        }
        value9 = cur3->m0;
        if (cur3->m0 != 0)
        {
            if (((unsigned int)(cur3->m0->m30 - 3)) > 1)
            {
                if (!(apArg2->m4 != 0 && cur3->m0->m30 == 2))
                {
                    goto L_99;
                }
            }
            value8 = cur3->m0->m28;
            if (cur3->m0->m28 != 0 && cur3->m0->m28->mb0 > 0)
            {
                value4 = cur3->m0->m28;
                result = cur3->m0->m28->vf107();
                if (result == 2)
                {
                    result2 = (Object6*)MagicItem_GetAVEffect(value4);
                    if (result2 != 0 && result2->me0 != 0)
                    {
                        result3 = CombatUtilities_GetProjectileMaximumRange(result2->me0, 0.0f);
                        if ((result3 * result3) > apArg2->m0)
                        {
                            apArg2->m5 = 1;
                        }
                    }
                }
                value8 = value4;
            }
            value9 = value8;
        }
        L_99: ;
        cur = (apArg2->m5 == 0);
        cur2 = cur2 + 1;
        cur3 = (Object2*)((uint8_t*)cur3 + 0x8);
    } while (((unsigned int)(cur2)) < 4);
}
}   // namespace f4m_14105cdd0

// @f4 0x14105cfc0
// CombatObjectT<CombatFormObject,CombatObjectSaveLoadManager,BGSSaveFormBuffer,BGSLoadFormBuffer>::Load<CombatInventoryItemMagic>   combatobject.h:47
namespace f4m_14105cfd0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

RefCounted* CombatObjectT_Load(void* apThis);

void CombatObjectT_Load_2(void* apThis, RefCounted** apOut)
{
	RefCounted* pNew = CombatObjectT_Load(apThis);
	RefCounted* pOld = *apOut;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apOut = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->DeleteThis();
	}
}
}   // namespace f4m_14105cfd0

// @f4 0x14105d000
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned __int64,CombatMagicEffectData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:438
namespace f4m_14105d010 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14105d010

// @f4 0x14105d170
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,CombatMagicEffectData *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1058
namespace f4m_14105d180 {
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
}   // namespace f4m_14105d180

// @f4 0x14105d200
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterArmor>::AutoRegisterCombatMagicCaster<CombatMagicCasterArmor>
namespace f4m_14105d210 {
struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5fea8;
extern char DAT_142d5fec8;
extern char DAT_142d5fee8;
extern char DAT_142d5ff08;
extern char DAT_142d5ff28;
extern void AutoRegisterCombatObject_ctor(Object* object);
extern void AutoRegisterCombatObject_ctor_2(void* part);
extern void AutoRegisterCombatObject_ctor_3(void* part);
extern void AutoRegisterCombatObject_ctor_4(void* part);
extern void AutoRegisterCombatObject_ctor_5(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor(Object* object) {
    AutoRegisterCombatObject_ctor(object);
    AutoRegisterCombatObject_ctor_2(&object->field_08);
    AutoRegisterCombatObject_ctor_3(&object->field_10);
    AutoRegisterCombatObject_ctor_4(&object->field_18);
    AutoRegisterCombatObject_ctor_5(&object->field_20);
    object->vtable = &DAT_142d5fea8;
    object->field_08 = &DAT_142d5fec8;
    object->field_10 = &DAT_142d5fee8;
    object->field_18 = &DAT_142d5ff08;
    object->field_20 = &DAT_142d5ff28;
    return object;
}
}   // namespace f4m_14105d210

// @f4 0x14105d2a0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterBoundItem>::AutoRegisterCombatMagicCaster<CombatMagicCasterBoundItem>
namespace f4m_14105d2b0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5fb88;
extern char DAT_142d5fba8;
extern char DAT_142d5fbc8;
extern char DAT_142d5fbe8;
extern char DAT_142d5fc08;
extern void AutoRegisterCombatObject_ctor_6(Object* object);
extern void AutoRegisterCombatObject_ctor_7(void* part);
extern void AutoRegisterCombatObject_ctor_8(void* part);
extern void AutoRegisterCombatObject_ctor_9(void* part);
extern void AutoRegisterCombatObject_ctor_10(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_2(Object* object) {
    AutoRegisterCombatObject_ctor_6(object);
    AutoRegisterCombatObject_ctor_7(&object->field_08);
    AutoRegisterCombatObject_ctor_8(&object->field_10);
    AutoRegisterCombatObject_ctor_9(&object->field_18);
    AutoRegisterCombatObject_ctor_10(&object->field_20);
    object->vtable = &DAT_142d5fb88;
    object->field_08 = &DAT_142d5fba8;
    object->field_10 = &DAT_142d5fbc8;
    object->field_18 = &DAT_142d5fbe8;
    object->field_20 = &DAT_142d5fc08;
    return object;
}
}   // namespace f4m_14105d2b0

// @f4 0x14105d340
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterChameleon>::AutoRegisterCombatMagicCaster<CombatMagicCasterChameleon>
namespace f4m_14105d350 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5f868;
extern char DAT_142d5f888;
extern char DAT_142d5f8a8;
extern char DAT_142d5f8c8;
extern char DAT_142d5f8e8;
extern void AutoRegisterCombatObject_ctor_11(Object* object);
extern void AutoRegisterCombatObject_ctor_12(void* part);
extern void AutoRegisterCombatObject_ctor_13(void* part);
extern void AutoRegisterCombatObject_ctor_14(void* part);
extern void AutoRegisterCombatObject_ctor_15(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_3(Object* object) {
    AutoRegisterCombatObject_ctor_11(object);
    AutoRegisterCombatObject_ctor_12(&object->field_08);
    AutoRegisterCombatObject_ctor_13(&object->field_10);
    AutoRegisterCombatObject_ctor_14(&object->field_18);
    AutoRegisterCombatObject_ctor_15(&object->field_20);
    object->vtable = &DAT_142d5f868;
    object->field_08 = &DAT_142d5f888;
    object->field_10 = &DAT_142d5f8a8;
    object->field_18 = &DAT_142d5f8c8;
    object->field_20 = &DAT_142d5f8e8;
    return object;
}
}   // namespace f4m_14105d350

// @f4 0x14105d3e0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterCloak>::AutoRegisterCombatMagicCaster<CombatMagicCasterCloak>
namespace f4m_14105d3f0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5ef08;
extern char DAT_142d5ef28;
extern char DAT_142d5ef48;
extern char DAT_142d5ef68;
extern char DAT_142d5ef88;
extern void AutoRegisterCombatObject_ctor_16(Object* object);
extern void AutoRegisterCombatObject_ctor_17(void* part);
extern void AutoRegisterCombatObject_ctor_18(void* part);
extern void AutoRegisterCombatObject_ctor_19(void* part);
extern void AutoRegisterCombatObject_ctor_20(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_4(Object* object) {
    AutoRegisterCombatObject_ctor_16(object);
    AutoRegisterCombatObject_ctor_17(&object->field_08);
    AutoRegisterCombatObject_ctor_18(&object->field_10);
    AutoRegisterCombatObject_ctor_19(&object->field_18);
    AutoRegisterCombatObject_ctor_20(&object->field_20);
    object->vtable = &DAT_142d5ef08;
    object->field_08 = &DAT_142d5ef28;
    object->field_10 = &DAT_142d5ef48;
    object->field_18 = &DAT_142d5ef68;
    object->field_20 = &DAT_142d5ef88;
    return object;
}
}   // namespace f4m_14105d3f0

// @f4 0x14105d480
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterDisarm>::AutoRegisterCombatMagicCaster<CombatMagicCasterDisarm>
namespace f4m_14105d490 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5ebe8;
extern char DAT_142d5ec08;
extern char DAT_142d5ec28;
extern char DAT_142d5ec48;
extern char DAT_142d5ec68;
extern void AutoRegisterCombatObject_ctor_21(Object* object);
extern void AutoRegisterCombatObject_ctor_22(void* part);
extern void AutoRegisterCombatObject_ctor_23(void* part);
extern void AutoRegisterCombatObject_ctor_24(void* part);
extern void AutoRegisterCombatObject_ctor_25(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_5(Object* object) {
    AutoRegisterCombatObject_ctor_21(object);
    AutoRegisterCombatObject_ctor_22(&object->field_08);
    AutoRegisterCombatObject_ctor_23(&object->field_10);
    AutoRegisterCombatObject_ctor_24(&object->field_18);
    AutoRegisterCombatObject_ctor_25(&object->field_20);
    object->vtable = &DAT_142d5ebe8;
    object->field_08 = &DAT_142d5ec08;
    object->field_10 = &DAT_142d5ec28;
    object->field_18 = &DAT_142d5ec48;
    object->field_20 = &DAT_142d5ec68;
    return object;
}
}   // namespace f4m_14105d490

// @f4 0x14105d520
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterInvisibility>::AutoRegisterCombatMagicCaster<CombatMagicCasterInvisibility>
namespace f4m_14105d530 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5f548;
extern char DAT_142d5f568;
extern char DAT_142d5f588;
extern char DAT_142d5f5a8;
extern char DAT_142d5f5c8;
extern void AutoRegisterCombatObject_ctor_26(Object* object);
extern void AutoRegisterCombatObject_ctor_27(void* part);
extern void AutoRegisterCombatObject_ctor_28(void* part);
extern void AutoRegisterCombatObject_ctor_29(void* part);
extern void AutoRegisterCombatObject_ctor_30(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_6(Object* object) {
    AutoRegisterCombatObject_ctor_26(object);
    AutoRegisterCombatObject_ctor_27(&object->field_08);
    AutoRegisterCombatObject_ctor_28(&object->field_10);
    AutoRegisterCombatObject_ctor_29(&object->field_18);
    AutoRegisterCombatObject_ctor_30(&object->field_20);
    object->vtable = &DAT_142d5f548;
    object->field_08 = &DAT_142d5f568;
    object->field_10 = &DAT_142d5f588;
    object->field_18 = &DAT_142d5f5a8;
    object->field_20 = &DAT_142d5f5c8;
    return object;
}
}   // namespace f4m_14105d530

// @f4 0x14105d5c0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterLight>::AutoRegisterCombatMagicCaster<CombatMagicCasterLight>
namespace f4m_14105d5d0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5f228;
extern char DAT_142d5f248;
extern char DAT_142d5f268;
extern char DAT_142d5f288;
extern char DAT_142d5f2a8;
extern void AutoRegisterCombatObject_ctor_31(Object* object);
extern void AutoRegisterCombatObject_ctor_32(void* part);
extern void AutoRegisterCombatObject_ctor_33(void* part);
extern void AutoRegisterCombatObject_ctor_34(void* part);
extern void AutoRegisterCombatObject_ctor_35(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_7(Object* object) {
    AutoRegisterCombatObject_ctor_31(object);
    AutoRegisterCombatObject_ctor_32(&object->field_08);
    AutoRegisterCombatObject_ctor_33(&object->field_10);
    AutoRegisterCombatObject_ctor_34(&object->field_18);
    AutoRegisterCombatObject_ctor_35(&object->field_20);
    object->vtable = &DAT_142d5f228;
    object->field_08 = &DAT_142d5f248;
    object->field_10 = &DAT_142d5f268;
    object->field_18 = &DAT_142d5f288;
    object->field_20 = &DAT_142d5f2a8;
    return object;
}
}   // namespace f4m_14105d5d0

// @f4 0x14105d660
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterOffensive>::AutoRegisterCombatMagicCaster<CombatMagicCasterOffensive>
namespace f4m_14105d670 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5dc48;
extern char DAT_142d5dc68;
extern char DAT_142d5dc88;
extern char DAT_142d5dca8;
extern char DAT_142d5dcc8;
extern void AutoRegisterCombatObject_ctor_36(Object* object);
extern void AutoRegisterCombatObject_ctor_37(void* part);
extern void AutoRegisterCombatObject_ctor_38(void* part);
extern void AutoRegisterCombatObject_ctor_39(void* part);
extern void AutoRegisterCombatObject_ctor_40(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_8(Object* object) {
    AutoRegisterCombatObject_ctor_36(object);
    AutoRegisterCombatObject_ctor_37(&object->field_08);
    AutoRegisterCombatObject_ctor_38(&object->field_10);
    AutoRegisterCombatObject_ctor_39(&object->field_18);
    AutoRegisterCombatObject_ctor_40(&object->field_20);
    object->vtable = &DAT_142d5dc48;
    object->field_08 = &DAT_142d5dc68;
    object->field_10 = &DAT_142d5dc88;
    object->field_18 = &DAT_142d5dca8;
    object->field_20 = &DAT_142d5dcc8;
    return object;
}
}   // namespace f4m_14105d670

// @f4 0x14105d700
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterParalyze>::AutoRegisterCombatMagicCaster<CombatMagicCasterParalyze>
namespace f4m_14105d710 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d60808;
extern char DAT_142d60828;
extern char DAT_142d60848;
extern char DAT_142d60868;
extern char DAT_142d60888;
extern void AutoRegisterCombatObject_ctor_41(Object* object);
extern void AutoRegisterCombatObject_ctor_42(void* part);
extern void AutoRegisterCombatObject_ctor_43(void* part);
extern void AutoRegisterCombatObject_ctor_44(void* part);
extern void AutoRegisterCombatObject_ctor_45(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_9(Object* object) {
    AutoRegisterCombatObject_ctor_41(object);
    AutoRegisterCombatObject_ctor_42(&object->field_08);
    AutoRegisterCombatObject_ctor_43(&object->field_10);
    AutoRegisterCombatObject_ctor_44(&object->field_18);
    AutoRegisterCombatObject_ctor_45(&object->field_20);
    object->vtable = &DAT_142d60808;
    object->field_08 = &DAT_142d60828;
    object->field_10 = &DAT_142d60848;
    object->field_18 = &DAT_142d60868;
    object->field_20 = &DAT_142d60888;
    return object;
}
}   // namespace f4m_14105d710

// @f4 0x14105d7a0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterReanimate>::AutoRegisterCombatMagicCaster<CombatMagicCasterReanimate>
namespace f4m_14105d7b0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d604e8;
extern char DAT_142d60508;
extern char DAT_142d60528;
extern char DAT_142d60548;
extern char DAT_142d60568;
extern void AutoRegisterCombatObject_ctor_46(Object* object);
extern void AutoRegisterCombatObject_ctor_47(void* part);
extern void AutoRegisterCombatObject_ctor_48(void* part);
extern void AutoRegisterCombatObject_ctor_49(void* part);
extern void AutoRegisterCombatObject_ctor_50(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_10(Object* object) {
    AutoRegisterCombatObject_ctor_46(object);
    AutoRegisterCombatObject_ctor_47(&object->field_08);
    AutoRegisterCombatObject_ctor_48(&object->field_10);
    AutoRegisterCombatObject_ctor_49(&object->field_18);
    AutoRegisterCombatObject_ctor_50(&object->field_20);
    object->vtable = &DAT_142d604e8;
    object->field_08 = &DAT_142d60508;
    object->field_10 = &DAT_142d60528;
    object->field_18 = &DAT_142d60548;
    object->field_20 = &DAT_142d60568;
    return object;
}
}   // namespace f4m_14105d7b0

// @f4 0x14105d840
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterRestore>::AutoRegisterCombatMagicCaster<CombatMagicCasterRestore>
namespace f4m_14105d850 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5e288;
extern char DAT_142d5e2a8;
extern char DAT_142d5e2c8;
extern char DAT_142d5e2e8;
extern char DAT_142d5e308;
extern void AutoRegisterCombatObject_ctor_51(Object* object);
extern void AutoRegisterCombatObject_ctor_52(void* part);
extern void AutoRegisterCombatObject_ctor_53(void* part);
extern void AutoRegisterCombatObject_ctor_54(void* part);
extern void AutoRegisterCombatObject_ctor_55(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_11(Object* object) {
    AutoRegisterCombatObject_ctor_51(object);
    AutoRegisterCombatObject_ctor_52(&object->field_08);
    AutoRegisterCombatObject_ctor_53(&object->field_10);
    AutoRegisterCombatObject_ctor_54(&object->field_18);
    AutoRegisterCombatObject_ctor_55(&object->field_20);
    object->vtable = &DAT_142d5e288;
    object->field_08 = &DAT_142d5e2a8;
    object->field_10 = &DAT_142d5e2c8;
    object->field_18 = &DAT_142d5e2e8;
    object->field_20 = &DAT_142d5e308;
    return object;
}
}   // namespace f4m_14105d850

// @f4 0x14105d8e0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterScript>::AutoRegisterCombatMagicCaster<CombatMagicCasterScript>
namespace f4m_14105d8f0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d60b28;
extern char DAT_142d60b48;
extern char DAT_142d60b68;
extern char DAT_142d60b88;
extern char DAT_142d60ba8;
extern void AutoRegisterCombatObject_ctor_56(Object* object);
extern void AutoRegisterCombatObject_ctor_57(void* part);
extern void AutoRegisterCombatObject_ctor_58(void* part);
extern void AutoRegisterCombatObject_ctor_59(void* part);
extern void AutoRegisterCombatObject_ctor_60(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_12(Object* object) {
    AutoRegisterCombatObject_ctor_56(object);
    AutoRegisterCombatObject_ctor_57(&object->field_08);
    AutoRegisterCombatObject_ctor_58(&object->field_10);
    AutoRegisterCombatObject_ctor_59(&object->field_18);
    AutoRegisterCombatObject_ctor_60(&object->field_20);
    object->vtable = &DAT_142d60b28;
    object->field_08 = &DAT_142d60b48;
    object->field_10 = &DAT_142d60b68;
    object->field_18 = &DAT_142d60b88;
    object->field_20 = &DAT_142d60ba8;
    return object;
}
}   // namespace f4m_14105d8f0

// @f4 0x14105d980
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterStagger>::AutoRegisterCombatMagicCaster<CombatMagicCasterStagger>
namespace f4m_14105d990 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5e8c8;
extern char DAT_142d5e8e8;
extern char DAT_142d5e908;
extern char DAT_142d5e928;
extern char DAT_142d5e948;
extern void AutoRegisterCombatObject_ctor_61(Object* object);
extern void AutoRegisterCombatObject_ctor_62(void* part);
extern void AutoRegisterCombatObject_ctor_63(void* part);
extern void AutoRegisterCombatObject_ctor_64(void* part);
extern void AutoRegisterCombatObject_ctor_65(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_13(Object* object) {
    AutoRegisterCombatObject_ctor_61(object);
    AutoRegisterCombatObject_ctor_62(&object->field_08);
    AutoRegisterCombatObject_ctor_63(&object->field_10);
    AutoRegisterCombatObject_ctor_64(&object->field_18);
    AutoRegisterCombatObject_ctor_65(&object->field_20);
    object->vtable = &DAT_142d5e8c8;
    object->field_08 = &DAT_142d5e8e8;
    object->field_10 = &DAT_142d5e908;
    object->field_18 = &DAT_142d5e928;
    object->field_20 = &DAT_142d5e948;
    return object;
}
}   // namespace f4m_14105d990

// @f4 0x14105da20
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterSummon>::AutoRegisterCombatMagicCaster<CombatMagicCasterSummon>
namespace f4m_14105da30 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5e5a8;
extern char DAT_142d5e5c8;
extern char DAT_142d5e5e8;
extern char DAT_142d5e608;
extern char DAT_142d5e628;
extern void AutoRegisterCombatObject_ctor_66(Object* object);
extern void AutoRegisterCombatObject_ctor_67(void* part);
extern void AutoRegisterCombatObject_ctor_68(void* part);
extern void AutoRegisterCombatObject_ctor_69(void* part);
extern void AutoRegisterCombatObject_ctor_70(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_14(Object* object) {
    AutoRegisterCombatObject_ctor_66(object);
    AutoRegisterCombatObject_ctor_67(&object->field_08);
    AutoRegisterCombatObject_ctor_68(&object->field_10);
    AutoRegisterCombatObject_ctor_69(&object->field_18);
    AutoRegisterCombatObject_ctor_70(&object->field_20);
    object->vtable = &DAT_142d5e5a8;
    object->field_08 = &DAT_142d5e5c8;
    object->field_10 = &DAT_142d5e5e8;
    object->field_18 = &DAT_142d5e608;
    object->field_20 = &DAT_142d5e628;
    return object;
}
}   // namespace f4m_14105da30

// @f4 0x14105dac0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterTargetEffect>::AutoRegisterCombatMagicCaster<CombatMagicCasterTargetEffect>
namespace f4m_14105dad0 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d601c8;
extern char DAT_142d601e8;
extern char DAT_142d60208;
extern char DAT_142d60228;
extern char DAT_142d60248;
extern void AutoRegisterCombatObject_ctor_71(Object* object);
extern void AutoRegisterCombatObject_ctor_72(void* part);
extern void AutoRegisterCombatObject_ctor_73(void* part);
extern void AutoRegisterCombatObject_ctor_74(void* part);
extern void AutoRegisterCombatObject_ctor_75(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_15(Object* object) {
    AutoRegisterCombatObject_ctor_71(object);
    AutoRegisterCombatObject_ctor_72(&object->field_08);
    AutoRegisterCombatObject_ctor_73(&object->field_10);
    AutoRegisterCombatObject_ctor_74(&object->field_18);
    AutoRegisterCombatObject_ctor_75(&object->field_20);
    object->vtable = &DAT_142d601c8;
    object->field_08 = &DAT_142d601e8;
    object->field_10 = &DAT_142d60208;
    object->field_18 = &DAT_142d60228;
    object->field_20 = &DAT_142d60248;
    return object;
}
}   // namespace f4m_14105dad0

// @f4 0x14105db60
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterWard>::AutoRegisterCombatMagicCaster<CombatMagicCasterWard>
namespace f4m_14105db70 {

struct Object {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

extern char DAT_142d5df68;
extern char DAT_142d5df88;
extern char DAT_142d5dfa8;
extern char DAT_142d5dfc8;
extern char DAT_142d5dfe8;
extern void AutoRegisterCombatObject_ctor_76(Object* object);
extern void AutoRegisterCombatObject_ctor_77(void* part);
extern void AutoRegisterCombatObject_ctor_78(void* part);
extern void AutoRegisterCombatObject_ctor_79(void* part);
extern void AutoRegisterCombatObject_ctor_80(void* part);

// Constructs an object made of five sub-objects and installs their vtables.
Object* AutoRegisterCombatMagicCaster_ctor_16(Object* object) {
    AutoRegisterCombatObject_ctor_76(object);
    AutoRegisterCombatObject_ctor_77(&object->field_08);
    AutoRegisterCombatObject_ctor_78(&object->field_10);
    AutoRegisterCombatObject_ctor_79(&object->field_18);
    AutoRegisterCombatObject_ctor_80(&object->field_20);
    object->vtable = &DAT_142d5df68;
    object->field_08 = &DAT_142d5df88;
    object->field_10 = &DAT_142d5dfa8;
    object->field_18 = &DAT_142d5dfc8;
    object->field_20 = &DAT_142d5dfe8;
    return object;
}
}   // namespace f4m_14105db70

// @f4 0x14106c440
// CombatMagicCasterArmor::~CombatMagicCasterArmor
namespace f4m_14106c450 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c450(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c450

// @f4 0x14106c480
// CombatMagicCasterBoundItem::~CombatMagicCasterBoundItem
namespace f4m_14106c490 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c490(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c490

// @f4 0x14106c4c0
// CombatMagicCasterChameleon::~CombatMagicCasterChameleon
namespace f4m_14106c4d0 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c4d0(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c4d0

// @f4 0x14106c500
// CombatMagicCasterCloak::~CombatMagicCasterCloak
namespace f4m_14106c510 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c510(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c510

// @f4 0x14106c540
// CombatMagicCasterDisarm::~CombatMagicCasterDisarm
namespace f4m_14106c550 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c550(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c550

// @f4 0x14106c580
// CombatMagicCasterInvisibility::~CombatMagicCasterInvisibility
namespace f4m_14106c590 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c590(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c590

// @f4 0x14106c5c0
// CombatMagicCasterLight::~CombatMagicCasterLight
namespace f4m_14106c5d0 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c5d0(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c5d0

// @f4 0x14106c600
// CombatMagicCasterOffensive::~CombatMagicCasterOffensive
namespace f4m_14106c610 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c610(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c610

// @f4 0x14106c640
// CombatMagicCasterParalyze::~CombatMagicCasterParalyze
namespace f4m_14106c650 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c650(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c650

// @f4 0x14106c680
// CombatMagicCasterRestore::~CombatMagicCasterRestore
namespace f4m_14106c690 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c690(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c690

// @f4 0x14106c6c0
// CombatMagicCasterScript::~CombatMagicCasterScript
namespace f4m_14106c6d0 {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

class CombatMagicCaster
{
public:
    const void* const* vtable;  // 00
    uint32_t refCount;          // 08
    uint32_t unk0C;             // 0C
    NiRefObject* held;          // 10

    void CombatMagicCasterScript_dtor();
};

extern const void* DAT_142d5cfb8[];

void CombatObjectBase_dtor(CombatMagicCaster* object);

// Destroys the caster: releases the held reference, then runs the NiRefObject base teardown.
void CombatMagicCaster::CombatMagicCasterScript_dtor()
{
    vtable = DAT_142d5cfb8;
    NiRefObject* object = held;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis();
    CombatObjectBase_dtor(this);
}
}   // namespace f4m_14106c6d0

// @f4 0x14106c700
// CombatMagicCasterStagger::~CombatMagicCasterStagger
namespace f4m_14106c710 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c710(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c710

// @f4 0x14106c740
// CombatMagicCasterSummon::~CombatMagicCasterSummon
namespace f4m_14106c750 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c750(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c750

// @f4 0x14106c780
// CombatMagicCasterTargetEffect::~CombatMagicCasterTargetEffect
namespace f4m_14106c790 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c790(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c790

// @f4 0x14106c7c0
// CombatMagicCasterWard::~CombatMagicCasterWard
namespace f4m_14106c7d0 {
// reference-counted object a CombatMagicCaster holds (count after the vtable; vtable slot 1 deletes it)
class CombatMagicCasterRefObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    volatile long refCount;
};

// CombatMagicCaster: only the vtable and the held reference are touched here.  src: RTTI
struct CombatMagicCaster {
    const void* const* vtable;
    void* unk08;
    CombatMagicCasterRefObject* refObject;
};

// vtable of CombatMagicCaster (src: RTTI)
extern const void* const DAT_142d5cfb8[];
// base-class destructor
void CombatObjectBase_dtor(CombatMagicCaster* caster);

// src: RTTI: destructor of CombatMagicCaster (releases the held reference, then the base destructor)
void DestroyCombatMagicCaster_14106c7d0(CombatMagicCaster* caster)
{
    caster->vtable = DAT_142d5cfb8;
    CombatMagicCasterRefObject* object = caster->refObject;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    CombatObjectBase_dtor(caster);
}
}   // namespace f4m_14106c7d0

// @f4 0x14106c800
// CombatHandlePtr<Actor>::operator=
namespace f4m_14106c810 {
class Sub_14106c810 {
public:
    virtual void FUN_slot0();
    virtual void FUN_Destroy();
    volatile long ref;
};

struct Target_14106c810 {
    char pad[0x20];
    Sub_14106c810 sub;
};

struct Holder_14106c810 {
    Target_14106c810* p;
    void* q;
};

Holder_14106c810* CombatHandlePtr_op_assign(Holder_14106c810* self, Holder_14106c810* other)
{
    Target_14106c810* n = other->p;
    Target_14106c810* old = self->p;
    if (old != n) {
        if (n) _InterlockedIncrement(&n->sub.ref);
        self->p = n;
        if (old) {
            Sub_14106c810* s = &old->sub;
            if (((_InterlockedExchangeAdd(&s->ref, -1) - 1) & 0x3ff) == 0) s->FUN_Destroy();
        }
    }
    self->q = other->q;
    return self;
}
}   // namespace f4m_14106c810

// @f4 0x14106cc10
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterArmor>::`scalar deleting destructor'
namespace f4m_14106cc20 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cc20

// @f4 0x14106cc70
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterBoundItem>::`scalar deleting destructor'
namespace f4m_14106cc80 {
// Deleting destructor of the bound-item combat magic caster auto-registration creator.
// Restores the base creator vtable on every subobject, then releases the instance
// through the memory manager when the destructor flags ask for it.
// src: PDB 1.10.155

extern void* DAT_142d096b8[];          // IBSTCreator<CombatObjectBase>::vftable  src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];  // memory manager initialization buffer
extern unsigned DAT_1438cce00;         // memory manager initialization fence

void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);  // MemoryManager::Deallocate  src: PDB 1.10.155
void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                   // MemoryManager::UpdateInitState  src: PDB 1.10.155

// AutoRegisterCombatMagicCaster<CombatMagicCasterBoundItem>  src: PDB 1.10.155
struct CombatMagicCasterBoundItemCreator
{
    void** baseVftable0;  // +0x00
    void** baseVftable1;  // +0x08
    void** baseVftable2;  // +0x10
    void** baseVftable3;  // +0x18
    void** baseVftable4;  // +0x20
};

void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_2(CombatMagicCasterBoundItemCreator* self, int flags)
{
    void** baseVftable = DAT_142d096b8;
    self->baseVftable4 = baseVftable;
    self->baseVftable3 = baseVftable;
    self->baseVftable2 = baseVftable;
    self->baseVftable1 = baseVftable;
    self->baseVftable0 = baseVftable;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14106cc80

// @f4 0x14106ccd0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterChameleon>::`scalar deleting destructor'
namespace f4m_14106cce0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_3(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cce0

// @f4 0x14106cd30
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterCloak>::`scalar deleting destructor'
namespace f4m_14106cd40 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_4(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cd40

// @f4 0x14106cd90
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterDisarm>::`scalar deleting destructor'
namespace f4m_14106cda0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_5(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cda0

// @f4 0x14106cdf0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterInvisibility>::`scalar deleting destructor'
namespace f4m_14106ce00 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct CombatMagicCasterObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_6(CombatMagicCasterObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106ce00

// @f4 0x14106ce50
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterLight>::`scalar deleting destructor'
namespace f4m_14106ce60 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_7(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106ce60

// @f4 0x14106ceb0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterOffensive>::`scalar deleting destructor'
namespace f4m_14106cec0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_8(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cec0

// @f4 0x14106cf10
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterParalyze>::`scalar deleting destructor'
namespace f4m_14106cf20 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

class CombatObjectBase;

template <class Product>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}
};

struct CombatCreatorRegistration
{
    IBSTCreator<CombatObjectBase> first;
    IBSTCreator<CombatObjectBase> second;
    IBSTCreator<CombatObjectBase> third;
    IBSTCreator<CombatObjectBase> fourth;
    IBSTCreator<CombatObjectBase> fifth;

    ~CombatCreatorRegistration() {}

    CombatCreatorRegistration* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_9(uint32_t flags);
};

CombatCreatorRegistration* CombatCreatorRegistration::AutoRegisterCombatMagicCaster_scalar_deleting_destructor_9(uint32_t flags)
{
    this->CombatCreatorRegistration::~CombatCreatorRegistration();

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14106cf20

// @f4 0x14106cf70
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterReanimate>::`scalar deleting destructor'
namespace f4m_14106cf80 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_10(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cf80

// @f4 0x14106cfd0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterRestore>::`scalar deleting destructor'
namespace f4m_14106cfe0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_11(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106cfe0

// @f4 0x14106d030
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterScript>::`scalar deleting destructor'
namespace f4m_14106d040 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_12(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106d040

// @f4 0x14106d090
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterStagger>::`scalar deleting destructor'
namespace f4m_14106d0a0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_13(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106d0a0

// @f4 0x14106d0f0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterSummon>::`scalar deleting destructor'
namespace f4m_14106d100 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_14(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106d100

// @f4 0x14106d150
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterTargetEffect>::`scalar deleting destructor'
namespace f4m_14106d160 {
// src: RTTI -- IBSTCreator<CombatObjectBase> vftable is the vtable installed into the created object.
class CombatObjectBase {};
template <class T> class IBSTCreator {
public:
    virtual void Create();
};

extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, int c);

// src: RTTI -- ?$AutoRegisterCombatMagicCaster@VCombatMagicCasterTargetEffect@@@?A0x359f1483, virtual slot 0.
extern "C" void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_15(char* self, int reg)
{
    IBSTCreator<CombatObjectBase> tmp;
    void* vt = *(void**)&tmp;
    *(void**)(self + 0x20) = vt;
    *(void**)(self + 0x18) = vt;
    *(void**)(self + 0x10) = vt;
    *(void**)(self + 8) = vt;
    *(void**)self = vt;
    if (reg & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_14106d160

// @f4 0x14106d1b0
// `anonymous namespace'::AutoRegisterCombatMagicCaster<CombatMagicCasterWard>::`scalar deleting destructor'
namespace f4m_14106d1c0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// The leading slots of the object, each of which holds the vtable pointer.
struct MultiSlotObject {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
};

// Stores the vtable pointer into every slot, then frees the object when the low flag bit is set.
void* AutoRegisterCombatMagicCaster_scalar_deleting_destructor_16(MultiSlotObject* object, uint32_t flags)
{
    object->field_20 = &DAT_142d096b8;
    object->field_18 = &DAT_142d096b8;
    object->field_10 = &DAT_142d096b8;
    object->field_08 = &DAT_142d096b8;
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_14106d1c0

// @f4 0x1410757e0
// CombatMagicCaster::`scalar deleting destructor'
namespace f4m_1410757f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (slot 0 of CombatMagicCaster's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCaster* object, unsigned int flags)
{
    object->CombatMagicCaster::~CombatMagicCaster();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410757f0

// @f4 0x141075860
// CombatMagicCasterArmor::`scalar deleting destructor'
namespace f4m_141075870 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterArmor@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterArmor : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterArmor() {}
};

// src: RTTI (slot 0 of CombatMagicCasterArmor's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterArmor* object, unsigned int flags)
{
    object->CombatMagicCasterArmor::~CombatMagicCasterArmor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075870

// @f4 0x1410758e0
// CombatMagicCasterBoundItem::`scalar deleting destructor'
namespace f4m_1410758f0 {
extern "C" long _InterlockedDecrement(long volatile* value);

extern "C" void CombatObjectBase_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, void* c);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980[];

// src: RTTI. A reference-counted effect handle whose second virtual slot frees it.
class EffectHandle {
public:
    virtual void slot00();
    virtual void release();
    volatile long refCount; // +8
};

// src: RTTI (CombatMagicCaster vftable written by this function).
struct CombatMagicCaster {
    CombatMagicCaster() {}
    virtual void slot00();
    char pad08[8];
    EffectHandle* effect; // +0x10
};

void* CombatMagicCasterBoundItem_scalar_deleting_destructor(CombatMagicCaster* self, int flags) {
    self->CombatMagicCaster::CombatMagicCaster();

    EffectHandle* effect = self->effect;
    if (effect && _InterlockedDecrement(&effect->refCount) == 0)
        effect->release();

    CombatObjectBase_dtor(self);

    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1410758f0

// @f4 0x141075960
// CombatMagicCasterChameleon::`scalar deleting destructor'
namespace f4m_141075970 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterChameleon@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterChameleon : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterChameleon() {}
};

// src: RTTI (slot 0 of CombatMagicCasterChameleon's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterChameleon* object, unsigned int flags)
{
    object->CombatMagicCasterChameleon::~CombatMagicCasterChameleon();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075970

// @f4 0x1410759e0
// CombatMagicCasterCloak::`scalar deleting destructor'
namespace f4m_1410759f0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterCloak@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterCloak : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterCloak() {}
};

// src: RTTI (slot 0 of CombatMagicCasterCloak's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterCloak* object, unsigned int flags)
{
    object->CombatMagicCasterCloak::~CombatMagicCasterCloak();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410759f0

// @f4 0x141075a60
// CombatMagicCasterDisarm::`scalar deleting destructor'
namespace f4m_141075a70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterDisarm@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterDisarm() {}
};

// src: RTTI (slot 0 of CombatMagicCasterDisarm's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterDisarm* object, unsigned int flags)
{
    object->CombatMagicCasterDisarm::~CombatMagicCasterDisarm();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075a70

// @f4 0x141075ae0
// CombatMagicCasterInvisibility::`scalar deleting destructor'
namespace f4m_141075af0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterInvisibility@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterInvisibility : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterInvisibility() {}
};

// src: RTTI (slot 0 of CombatMagicCasterInvisibility's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterInvisibility* object, unsigned int flags)
{
    object->CombatMagicCasterInvisibility::~CombatMagicCasterInvisibility();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075af0

// @f4 0x141075b60
// CombatMagicCasterLight::`scalar deleting destructor'
namespace f4m_141075b70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterLight@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterLight : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterLight() {}
};

// src: RTTI (slot 0 of CombatMagicCasterLight's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterLight* object, unsigned int flags)
{
    object->CombatMagicCasterLight::~CombatMagicCasterLight();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075b70

// @f4 0x141075be0
// CombatMagicCasterOffensive::`scalar deleting destructor'
namespace f4m_141075bf0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterOffensive@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterOffensive() {}
};

// src: RTTI (slot 0 of CombatMagicCasterOffensive's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterOffensive* object, unsigned int flags)
{
    object->CombatMagicCasterOffensive::~CombatMagicCasterOffensive();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075bf0

// @f4 0x141075c60
// CombatMagicCasterParalyze::`scalar deleting destructor'
namespace f4m_141075c70 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterParalyze@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterParalyze : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterParalyze() {}
};

// src: RTTI (slot 0 of CombatMagicCasterParalyze's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterParalyze* object, unsigned int flags)
{
    object->CombatMagicCasterParalyze::~CombatMagicCasterParalyze();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075c70

// @f4 0x141075ce0
// CombatMagicCasterReanimate::`scalar deleting destructor'
namespace f4m_141075cf0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object3* m10; // +0x10
    uint8_t pad18[0x8];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d5cfb8[];
extern unsigned char DAT_142d5d7f8[];
extern unsigned char DAT_1438cc980[];
void* CombatObjectBase_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* CombatMagicCasterReanimate_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d5d7f8;
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    Object3* value3 = apArg1->m10;
    apArg1->m0 = DAT_142d5cfb8;
    if (value3 != 0)
    {
        if (_InterlockedDecrement((long*)&value3->m8) == 0)
        {
            value3->vf1();
        }
    }
    CombatObjectBase_dtor(apArg1);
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
}   // namespace f4m_141075cf0

// @f4 0x141075d90
// CombatMagicCasterRestore::`scalar deleting destructor'
namespace f4m_141075da0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterRestore@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterRestore : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterRestore() {}
};

// src: RTTI (slot 0 of CombatMagicCasterRestore's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterRestore* object, unsigned int flags)
{
    object->CombatMagicCasterRestore::~CombatMagicCasterRestore();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075da0

// @f4 0x141075e10
// CombatMagicCasterScript::`scalar deleting destructor'
namespace f4m_141075e20 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void CombatObjectBase_dtor(void* object) throw();   // NiRefObject destructor body

class __declspec(novtable) NiRefObject
{
public:
    virtual ~NiRefObject() { CombatObjectBase_dtor(this); }
    virtual void DeleteThis() throw();

    long m_uiRefCount;  // 08
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object && _InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }

    T* m_pObject;
};

// src: RTTI (CombatObject, CombatMagicCaster, CombatMagicCasterScript).
class __declspec(novtable) CombatObject : public NiRefObject
{
public:
    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, false);
    }
};

class CombatMagicCaster : public CombatObject
{
public:
    virtual ~CombatMagicCaster() throw() {}

    NiPointer<NiRefObject> magicItem;  // 10
};

class CombatMagicCasterScript : public CombatMagicCaster
{
public:
    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI. CombatMagicCasterScript, virtual slot 0 (scalar deleting destructor).
void* CombatMagicCasterScript::ScalarDeletingDestructor(unsigned int flags)
{
    this->CombatMagicCasterScript::~CombatMagicCasterScript();
    if (flags & 1)
        CombatObject::operator delete(this);
    return this;
}
}   // namespace f4m_141075e20

// @f4 0x141075e90
// CombatMagicCasterStagger::`scalar deleting destructor'
namespace f4m_141075ea0 {
struct MemoryManager;
struct CombatMagicCaster;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
extern const void* const DAT_142d5cfb8[];
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void CombatObjectBase_dtor(CombatMagicCaster* caster);

struct CastState
{
    virtual void Reset();
    virtual void DeleteThis();
    long references;
};

struct CombatMagicCaster
{
    const void* dispatch;
    uint64_t casterState;
    CastState* cast;

    CombatMagicCaster* CombatMagicCasterStagger_scalar_deleting_destructor(uint32_t deletionFlags);
};

CombatMagicCaster* CombatMagicCaster::CombatMagicCasterStagger_scalar_deleting_destructor(uint32_t deletionFlags)
{
    dispatch = DAT_142d5cfb8;
    CastState* state = cast;
    if (state && !_InterlockedDecrement(&state->references))
        state->DeleteThis();

    CombatObjectBase_dtor(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141075ea0

// @f4 0x141075f10
// CombatMagicCasterSummon::`scalar deleting destructor'
namespace f4m_141075f20 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterSummon@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterSummon : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterSummon() {}
};

// src: RTTI (slot 0 of CombatMagicCasterSummon's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterSummon* object, unsigned int flags)
{
    object->CombatMagicCasterSummon::~CombatMagicCasterSummon();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075f20

// @f4 0x141075f90
// CombatMagicCasterTargetEffect::`scalar deleting destructor'
namespace f4m_141075fa0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatFormObject;

void CombatObjectBase_dtor(CombatFormObject* object);  // CombatFormObject's destructor

// src: modding community (NiRefObject-style reference count at +8; DeleteThis is vtable slot 1)
class CombatMagicCasterMember {
public:
    virtual ~CombatMagicCasterMember();
    virtual void DeleteThis();

    // src: modding community (NiRefObject::DecRefCount, inlined)
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;  // 08
};

// src: RTTI (.?AVCombatMagicCaster@@, a CombatFormObject); its destructor releases the reference at +0x10, then runs the base
// destructor (called by placeholder, the base is not modelled)
class CombatMagicCaster {
public:
    virtual ~CombatMagicCaster()
    {
        if (member10) {
            member10->DecRefCount();
        }
        CombatObjectBase_dtor(reinterpret_cast<CombatFormObject*>(this));
    }

    void* unk08;
    CombatMagicCasterMember* member10;  // 10
};

// src: RTTI (.?AVCombatMagicCasterTargetEffect@@, a CombatMagicCaster); its own destructor is empty
class CombatMagicCasterTargetEffect : public CombatMagicCaster {
public:
    virtual ~CombatMagicCasterTargetEffect() {}
};

// src: RTTI (slot 0 of CombatMagicCasterTargetEffect's vtable: its scalar deleting destructor, written out). Runs the destructor chain (the
// CombatMagicCaster part releases its reference and runs the base destructor) and returns the memory to the engine heap when
// bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicCasterTargetEffect* object, unsigned int flags)
{
    object->CombatMagicCasterTargetEffect::~CombatMagicCasterTargetEffect();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141075fa0

// @f4 0x141076010
// CombatMagicCasterWard::`scalar deleting destructor'
namespace f4m_141076020 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

// Reference-counted engine object (NiRefObject layout): slot 1 deletes the object.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;  // 0x08
};

// Base of the combat AI objects.
class CombatObject
{
public:
    virtual void Slot00();

    uint64_t unk08;
};

void CombatObjectBase_dtor(CombatObject* object);

// Casts one magic item in combat.  src: RTTI
class CombatMagicCaster : public CombatObject
{
public:
    // Releases the held magic item reference, then runs the CombatObject teardown (CombatObjectBase_dtor).
    virtual ~CombatMagicCaster()
    {
        NiRefObject* object = item;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis();
        CombatObjectBase_dtor(this);
    }

    NiRefObject* item;  // 0x10
};

// Casts a ward in combat.  src: RTTI
class CombatMagicCasterWard : public CombatMagicCaster
{
public:
    CombatMagicCasterWard* CombatMagicCasterWard_scalar_deleting_destructor(uint32_t flags);
};

// Deleting destructor.
CombatMagicCasterWard* CombatMagicCasterWard::CombatMagicCasterWard_scalar_deleting_destructor(uint32_t flags)
{
    this->CombatMagicCasterWard::~CombatMagicCasterWard();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_141076020

// @f4 0x141076090
// CombatMagicItemData::`scalar deleting destructor'
namespace f4m_1410760a0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatMagicItemData;

void CombatMagicItemData_dtor(CombatMagicItemData* object);  // CombatMagicItemData's destructor

// src: RTTI (slot 0 of CombatMagicItemData's vtable, .?AVCombatMagicItemData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatMagicItemData* object, unsigned int flags)
{
    CombatMagicItemData_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1410760a0

// @f4 0x1410760f0
// CombatMagicItemSkillChecker::`scalar deleting destructor'
namespace f4m_141076100 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVMagicItemTraversalFunctor@@)
class MagicItemTraversalFunctor {
public:
    virtual ~MagicItemTraversalFunctor() {}
};

// src: RTTI (.?AVCombatMagicItemSkillChecker@@)
class CombatMagicItemSkillChecker : public MagicItemTraversalFunctor {
public:
    virtual ~CombatMagicItemSkillChecker() {}

    void* ScalarDeletingDestructor(unsigned int flags);
};

// src: RTTI (slot 0 of CombatMagicItemSkillChecker's vtable: its scalar deleting destructor, written out). Runs the destructor chain,
// which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* CombatMagicItemSkillChecker::ScalarDeletingDestructor(unsigned int flags)
{
    this->CombatMagicItemSkillChecker::~CombatMagicItemSkillChecker();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(this, false);
    }
    return this;
}
}   // namespace f4m_141076100

// @f4 0x141076150
// CombatMagicEffectDataManager::AddEffectData   combatmagiccaster.h:78
namespace f4m_141076160 {
struct CombatMagicEffectData;
struct Entry_141076160;

struct NoOpPreviousValueFunctor_141076160
{
};

struct Table_141076160
{
    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t free;                  // 0x08
    uint32_t pad0c;
    Entry_141076160* sentinel;      // 0x10
    uint64_t pad18;
    Entry_141076160* entries;       // 0x20
};

void BSCRC32_GenerateCRC(uint32_t* crc, uint64_t value, uint32_t seed) throw();
bool BSTScatterTableKernel_SetAt(Table_141076160* table, Entry_141076160* entries, uint32_t hash, const uint64_t* key,
                   CombatMagicEffectData* const* value, NoOpPreviousValueFunctor_141076160* functor) throw();
void BSTScatterTableBase_Rehash(Table_141076160* table) throw();

static inline uint32_t HashKey(uint64_t key)
{
    uint32_t h;
    BSCRC32_GenerateCRC(&h, key, 0);
    return h;
}

class CombatMagicEffectDataManager
{
public:
    void AddEffectData(uint64_t auiKey, CombatMagicEffectData* apEffectData);

    char pad00[0x10];
    Table_141076160 EffectDataMap;  // 0x10
};

// src: PC_PDB_2019 0x141076160
void CombatMagicEffectDataManager::AddEffectData(uint64_t auiKey, CombatMagicEffectData* apEffectData)
{
    Table_141076160* table = &EffectDataMap;
    uint32_t hash = HashKey(auiKey);
    NoOpPreviousValueFunctor_141076160 functor;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, hash, &auiKey, &apEffectData, &functor))
        BSTScatterTableBase_Rehash(table);
}
}   // namespace f4m_141076160

// @f4 0x1410765d0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterStagger>::CheckShouldEquip   combatinventoryitem.h:446
namespace f4m_1410765e0 {
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterStagger>::CheckShouldEquip  // src: PDB 1.10.155
// Returns whether this stagger item should be equipped for the given controller.

struct CombatInventoryItemMagicT; // src: PDB 1.10.155
struct CombatBlackboard;          // src: PDB 1.10.155

struct CombatController // src: PDB 1.10.155
{
    unsigned char pad00[0x58];
    CombatBlackboard* pCombatBlackboard; // src: PDB 1.10.155
};

struct AITimer // src: PDB 1.10.155
{
    float fStartTime;  // src: PDB 1.10.155
    float fTargetTime; // src: PDB 1.10.155
};

extern unsigned char MagicStaggerRestrictionTimerKey_f[]; // MagicStaggerRestrictionTimerKey  // src: PDB 1.10.155
extern float AITimer_fTimer;           // AITimer::fTimer  // src: PDB 1.10.155

extern bool CombatInventoryItemMagic_CheckShouldEquip(CombatInventoryItemMagicT* apItem, CombatController* apController);
extern bool CombatController_IsFleeing(CombatController* apController);
extern AITimer* CombatBlackboard_GetValue(CombatBlackboard* apBlackboard, AITimer* apTimer, const unsigned char* apKey);

bool CombatInventoryItemMagicT_CheckShouldEquip_13(CombatInventoryItemMagicT* apItem, CombatController* apController)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(apItem, apController) && !CombatController_IsFleeing(apController))
    {
        AITimer timerScratch;
        AITimer* pTimer = CombatBlackboard_GetValue(apController->pCombatBlackboard, &timerScratch, MagicStaggerRestrictionTimerKey_f);
        if (AITimer_fTimer - pTimer->fStartTime >= pTimer->fTargetTime)
            return true;
    }
    return false;
}
}   // namespace f4m_1410765e0

// @f4 0x141076ac0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterStagger>::CheckShouldEquip   combatinventoryitem.h:446
namespace f4m_141076ad0 {
// CombatInventoryItemMagicT_CheckShouldEquip_29: a check on an actor: true when CombatInventoryItemMagic_CheckShouldEquip accepts it, CombatController_IsFleeing does not, and the timer
// CombatBlackboard_GetValue finds for it (under the key in MagicStaggerRestrictionTimerKey_f) has run its length by the time in AITimer_fTimer. The
// check, the actor, its timer holder and the timer are private stand-ins in own words.

struct TimerSpan
{
    float start;
    float length;
};

struct TimerKey;
struct TimerHolder;

extern float AITimer_fTimer;        // the current time
extern TimerKey MagicStaggerRestrictionTimerKey_f;     // the timer's key

struct CheckedActor
{
    uint8_t unknown000[0x58];
    TimerHolder* timers;
};

bool CombatController_IsFleeing(CheckedActor* actor);
const TimerSpan* CombatBlackboard_GetValue(TimerHolder* holder, TimerSpan* scratch, const TimerKey* key);

struct ActorCheck
{
    bool CombatInventoryItemMagicT_CheckShouldEquip_29(CheckedActor* actor);
    bool CombatInventoryItemMagic_CheckShouldEquip(CheckedActor* actor);
};

bool ActorCheck::CombatInventoryItemMagicT_CheckShouldEquip_29(CheckedActor* actor)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(actor) && !CombatController_IsFleeing(actor))
    {
        TimerSpan scratch;
        const TimerSpan* timer = CombatBlackboard_GetValue(actor->timers, &scratch, &MagicStaggerRestrictionTimerKey_f);
        if (AITimer_fTimer - timer->start >= timer->length)
            return true;
    }
    return false;
}
}   // namespace f4m_141076ad0

// @f4 0x141076fb0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterStagger>::CheckShouldEquip   combatinventoryitem.h:446
namespace f4m_141076fc0 {
struct Condition;
struct FixedString;
struct TimerMap;

struct UpdateTimer
{
    float lastUpdate;
    float interval;
};

struct UpdateContext
{
    unsigned char contextState[0x58];
    TimerMap* timers;
};

extern FixedString MagicStaggerRestrictionTimerKey_f;
extern float AITimer_fTimer;

bool CombatInventoryItemMagic_CheckShouldEquip(Condition* condition, UpdateContext* context);
bool CombatController_IsFleeing(UpdateContext* context);
UpdateTimer* CombatBlackboard_GetValue(TimerMap* timers, UpdateTimer* result, const FixedString* key);

inline bool TimerElapsed(TimerMap* timers)
{
    UpdateTimer result;
    const UpdateTimer* timer = CombatBlackboard_GetValue(timers, &result, &MagicStaggerRestrictionTimerKey_f);
    return AITimer_fTimer - timer->lastUpdate >= timer->interval;
}

bool CombatInventoryItemMagicT_CheckShouldEquip_45(Condition* condition, UpdateContext* context)
{
    return CombatInventoryItemMagic_CheckShouldEquip(condition, context) && !CombatController_IsFleeing(context) && TimerElapsed(context->timers);
}
}   // namespace f4m_141076fc0

// @f4 0x1410774a0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterStagger>::CheckShouldEquip   combatinventoryitem.h:446
namespace f4m_1410774b0 {
// CombatInventoryItemMagicT_CheckShouldEquip_61: a check on an actor: true when CombatInventoryItemMagic_CheckShouldEquip accepts it, CombatController_IsFleeing does not, and the timer
// CombatBlackboard_GetValue finds for it (under the key in MagicStaggerRestrictionTimerKey_f) has run its length by the time in AITimer_fTimer. The
// check, the actor, its timer holder and the timer are private stand-ins in own words.

struct TimerSpan
{
    float start;
    float length;
};

struct TimerKey;
struct TimerHolder;

extern float AITimer_fTimer;        // the current time
extern TimerKey MagicStaggerRestrictionTimerKey_f;     // the timer's key

struct CheckedActor
{
    uint8_t unknown000[0x58];
    TimerHolder* timers;
};

bool CombatController_IsFleeing(CheckedActor* actor);
const TimerSpan* CombatBlackboard_GetValue(TimerHolder* holder, TimerSpan* scratch, const TimerKey* key);

struct ActorCheck
{
    bool CombatInventoryItemMagicT_CheckShouldEquip_61(CheckedActor* actor);
    bool CombatInventoryItemMagic_CheckShouldEquip(CheckedActor* actor);
};

bool ActorCheck::CombatInventoryItemMagicT_CheckShouldEquip_61(CheckedActor* actor)
{
    if (CombatInventoryItemMagic_CheckShouldEquip(actor) && !CombatController_IsFleeing(actor))
    {
        TimerSpan scratch;
        const TimerSpan* timer = CombatBlackboard_GetValue(actor->timers, &scratch, &MagicStaggerRestrictionTimerKey_f);
        if (AITimer_fTimer - timer->start >= timer->length)
            return true;
    }
    return false;
}
}   // namespace f4m_1410774b0

// @f4 0x14107ba40
// BSTDerivedCreator<CombatMagicCasterReanimate,CombatObjectBase>::Create   bstcreatefactory.h:110
namespace f4m_14107ba50 {
// src: RTTI. BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>, virtual slot 1: creates a new
// reanimate caster (MemoryManager-allocated NiRefObject, counted in the live-object total, fields cleared).

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
extern volatile long NiRefObject_ms_uiObjects;     // NiRefObject live object count
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

// src: RTTI (NiRefObject)
class NiRefObject
{
public:
    NiRefObject() : m_uiRefCount(0) { _InterlockedIncrement(&NiRefObject_ms_uiObjects); }
    virtual ~NiRefObject();

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return DAT_1438cc980.Allocate(size, 0, false);
    }
    static void operator delete(void* block);

    uint32_t m_uiRefCount;   // 08
};

// src: RTTI (CombatObjectBase)
class __declspec(novtable) CombatObjectBase : public NiRefObject
{
public:
};

// src: RTTI (CombatMagicCaster)
class __declspec(novtable) CombatMagicCaster : public CombatObjectBase
{
public:
    CombatMagicCaster() : unk10(0) {}

    void* unk10;    // 10
    void* unk18;    // 18
};

// src: RTTI (CombatMagicCasterReanimate)
class CombatMagicCasterReanimate : public CombatMagicCaster
{
public:
    CombatMagicCasterReanimate() {}
    virtual ~CombatMagicCasterReanimate();

    struct Ptr { Ptr() : p(0) {} void* p; } unk20;          // 20
    struct Count { Count() : n(0) {} uint32_t n; } unk28;   // 28
};

class CombatObjectCreator
{
public:
    virtual ~CombatObjectCreator();
    virtual CombatObjectBase* CreateObject() = 0;
};

// src: RTTI (BSTDerivedCreator<Derived, Base>)
template <class Derived, class Base>
class BSTDerivedCreator : public CombatObjectCreator
{
public:
    virtual Base* CreateObject();
};

template <class Derived, class Base>
Base* BSTDerivedCreator<Derived, Base>::CreateObject()
{
    return new Derived;
}

template class BSTDerivedCreator<CombatMagicCasterReanimate, CombatObjectBase>;
}   // namespace f4m_14107ba50

// @f4 0x14107f400
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterArmor>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f410 {
struct Object
{
    uint8_t unknown000[0x40];
    float unknown040;
};

extern float DAT_143721d58;

int CombatInventoryItemMagicT_GetCategory(Object* object)
{
    return 4 + (DAT_143721d58 > object->unknown040);
}
}   // namespace f4m_14107f410

// @f4 0x14107f420
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterBoundItem>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f430 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_2(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f430

// @f4 0x14107f440
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterChameleon>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f450 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_3(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f450

// @f4 0x14107f460
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterCloak>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f470 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_4(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f470

// @f4 0x14107f490
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterInvisibility>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f4a0 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_6(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f4a0

// @f4 0x14107f4d0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterParalyze>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f4e0 {
extern "C" float DAT_143722298;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_9(TargetStruct* self)
{
    float val = DAT_143722298;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f4e0

// @f4 0x14107f4f0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterReanimate>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f500 {
class CombatInventoryItem {
public:
    enum CATEGORY : int;
};

struct EffectItemData {
    float magnitude;
    int area;
    int duration;
};

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

class EffectItem {
public:
    EffectItemData data;
    EffectSetting* effectSetting;
};

class CombatInventoryItemMagic {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    unsigned char precedingEffect[0x38 - sizeof(void*)];
    EffectItem* pEffect;
    float fDuration;
};

class CombatMagicCasterReanimate;
template <class Item, class Caster> class CombatInventoryItemMagicT;
template <> class CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate> : public CombatInventoryItemMagic {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

extern "C" const float DAT_142c48d68;
extern "C" const float DAT_143721d58;

// src: PC_PDB_2019 0x14107f500
CombatInventoryItem::CATEGORY CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterReanimate>::GetCategory() const
{
    const float score = pEffect->effectSetting->data.archetype == 0x2f ? DAT_142c48d68 : fDuration;
    return static_cast<CombatInventoryItem::CATEGORY>(4 + !(score >= DAT_143721d58));
}
}   // namespace f4m_14107f500

// @f4 0x14107f560
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterStagger>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f570 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_11(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f570

// @f4 0x14107f580
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterSummon>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f590 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_12(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f590

// @f4 0x14107f5d0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterWard>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f5e0 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d70;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemMagic@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold DAT_143721d70 is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_13(CombatMagicItemView* item)
{
    return 2 + (DAT_143721d70 > item->value);
}
}   // namespace f4m_14107f5e0

// @f4 0x14107f5f0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterArmor>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f600 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_14(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f600

// @f4 0x14107f610
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterBoundItem>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f620 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_15(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f620

// @f4 0x14107f630
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterChameleon>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f640 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_16(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f640

// @f4 0x14107f650
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterCloak>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f660 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_17(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f660

// @f4 0x14107f680
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterInvisibility>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f690 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_19(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f690

// @f4 0x14107f6c0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterParalyze>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f6d0 {
extern "C" float DAT_143722298;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_22(TargetStruct* self)
{
    float val = DAT_143722298;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f6d0

// @f4 0x14107f6e0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterReanimate>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f6f0 {
class CombatInventoryItem {
public:
    enum CATEGORY : int;
};

struct EffectItemData {
    float magnitude;
    int area;
    int duration;
};

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

class EffectItem {
public:
    EffectItemData data;
    EffectSetting* effectSetting;
};

class CombatInventoryItemPotion {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    unsigned char precedingEffect[0x38 - sizeof(void*)];
    EffectItem* pEffect;
    float fDuration;
};

class CombatMagicCasterReanimate;
template <class Item, class Caster> class CombatInventoryItemMagicT;
template <> class CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate> : public CombatInventoryItemPotion {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

extern "C" const float DAT_142c48d68;
extern "C" const float DAT_143721d58;

// src: PC_PDB_2019 0x14107f6f0
CombatInventoryItem::CATEGORY CombatInventoryItemMagicT<CombatInventoryItemPotion, CombatMagicCasterReanimate>::GetCategory() const
{
    const float score = pEffect->effectSetting->data.archetype == 0x2f ? DAT_142c48d68 : fDuration;
    return static_cast<CombatInventoryItem::CATEGORY>(4 + !(score >= DAT_143721d58));
}
}   // namespace f4m_14107f6f0

// @f4 0x14107f750
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterStagger>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f760 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_24(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f760

// @f4 0x14107f770
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterSummon>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f780 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_25(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f780

// @f4 0x14107f7c0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterWard>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f7d0 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d70;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemPotion@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold DAT_143721d70 is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_26(CombatMagicItemView* item)
{
    return 2 + (DAT_143721d70 > item->value);
}
}   // namespace f4m_14107f7d0

// @f4 0x14107f7e0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterArmor>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f7f0 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_27(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f7f0

// @f4 0x14107f800
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterBoundItem>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f810 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_28(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f810

// @f4 0x14107f820
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterChameleon>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f830 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_29(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f830

// @f4 0x14107f840
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterCloak>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f850 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_30(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f850

// @f4 0x14107f870
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterInvisibility>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f880 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_32(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f880

// @f4 0x14107f8b0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterParalyze>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f8c0 {
extern "C" float DAT_143722298;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_35(TargetStruct* self)
{
    float val = DAT_143722298;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f8c0

// @f4 0x14107f8d0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterReanimate>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f8e0 {
class CombatInventoryItem {
public:
    enum CATEGORY : int;
};

struct EffectItemData {
    float magnitude;
    int area;
    int duration;
};

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

class EffectItem {
public:
    EffectItemData data;
    EffectSetting* effectSetting;
};

class CombatInventoryItemScroll {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    unsigned char precedingEffect[0x38 - sizeof(void*)];
    EffectItem* pEffect;
    float fDuration;
};

class CombatMagicCasterReanimate;
template <class Item, class Caster> class CombatInventoryItemMagicT;
template <> class CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate> : public CombatInventoryItemScroll {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

extern "C" const float DAT_142c48d68;
extern "C" const float DAT_143721d58;

// src: PC_PDB_2019 0x14107f8e0
CombatInventoryItem::CATEGORY CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterReanimate>::GetCategory() const
{
    const float score = pEffect->effectSetting->data.archetype == 0x2f ? DAT_142c48d68 : fDuration;
    return static_cast<CombatInventoryItem::CATEGORY>(4 + !(score >= DAT_143721d58));
}
}   // namespace f4m_14107f8e0

// @f4 0x14107f940
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterStagger>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f950 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_37(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107f950

// @f4 0x14107f960
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterSummon>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f970 {
struct Sample;

extern float DAT_143721d58;

uint32_t CombatInventoryItemMagicT_GetCategory_38(const Sample* sample)
{
    const size_t valueOffset = 0x40;
    const float value = *reinterpret_cast<const float*>(
        reinterpret_cast<const unsigned char*>(sample) + valueOffset);
    return 4 + (DAT_143721d58 > value);
}
}   // namespace f4m_14107f970

// @f4 0x14107f9b0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterWard>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f9c0 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d70;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemScroll@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold DAT_143721d70 is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_39(CombatMagicItemView* item)
{
    return 2 + (DAT_143721d70 > item->value);
}
}   // namespace f4m_14107f9c0

// @f4 0x14107f9d0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterArmor>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107f9e0 {
// CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterArmor> virtual function slot 20: returns 5
// when the item's value at +40 is below the threshold setting, else 4.  The class is a stand-in for that
// specialisation.  src: RTTI (owner class)

extern const float DAT_143721d58;  // threshold (a game setting's value)

class StaffArmorItem
{
public:
	uint32_t CombatInventoryItemMagicT_GetCategory_40();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	float value;     // 40
};

uint32_t StaffArmorItem::CombatInventoryItemMagicT_GetCategory_40()
{
	return (DAT_143721d58 > value) + 4;
}
}   // namespace f4m_14107f9e0

// @f4 0x14107f9f0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterBoundItem>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fa00 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_41(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107fa00

// @f4 0x14107fa10
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterChameleon>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fa20 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_42(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107fa20

// @f4 0x14107fa30
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterCloak>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fa40 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_43(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107fa40

// @f4 0x14107fa60
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterInvisibility>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fa70 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_45(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107fa70

// @f4 0x14107faa0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterParalyze>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fab0 {
extern "C" float DAT_143722298;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_48(TargetStruct* self)
{
    float val = DAT_143722298;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107fab0

// @f4 0x14107fac0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterReanimate>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fad0 {
class CombatInventoryItem {
public:
    enum CATEGORY : int;
};

struct EffectItemData {
    float magnitude;
    int area;
    int duration;
};

class EffectSetting {
public:
    unsigned char precedingData[0x70];
    struct EffectSettingData {
        unsigned char precedingArchetype[0x60];
        int archetype;
    } data;
};

class EffectItem {
public:
    EffectItemData data;
    EffectSetting* effectSetting;
};

class CombatInventoryItemStaff {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    unsigned char precedingEffect[0x38 - sizeof(void*)];
    EffectItem* pEffect;
    float fDuration;
};

class CombatMagicCasterReanimate;
template <class Item, class Caster> class CombatInventoryItemMagicT;
template <> class CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate> : public CombatInventoryItemStaff {
protected:
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
};

extern "C" const float DAT_142c48d68;
extern "C" const float DAT_143721d58;

// src: PC_PDB_2019 0x14107fad0
CombatInventoryItem::CATEGORY CombatInventoryItemMagicT<CombatInventoryItemStaff, CombatMagicCasterReanimate>::GetCategory() const
{
    const float score = pEffect->effectSetting->data.archetype == 0x2f ? DAT_142c48d68 : fDuration;
    return static_cast<CombatInventoryItem::CATEGORY>(4 + !(score >= DAT_143721d58));
}
}   // namespace f4m_14107fad0

// @f4 0x14107fb30
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterStagger>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fb40 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_50(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107fb40

// @f4 0x14107fb50
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterSummon>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fb60 {
extern "C" float DAT_143721d58;

struct TargetStruct
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    float unk40;
};

extern "C" int32_t CombatInventoryItemMagicT_GetCategory_51(TargetStruct* self)
{
    float val = DAT_143721d58;
    bool is_greater = (val > self->unk40);

    return is_greater ? 5 : 4;
}
}   // namespace f4m_14107fb60

// @f4 0x14107fba0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterWard>::GetCategory   combatinventoryitem.h:453
namespace f4m_14107fbb0 {
// src: reasoned layout from this function: the inventory item (a float at +0x40)
struct CombatMagicItemView {
    uint8_t unk00[0x38];
    void* unk38;        // 38 (the item's magic data)
    float value;        // 40
};

extern float DAT_143721d70;   // the threshold

// src: RTTI (slot 20 of .?AV?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterWard@@@@'s vtable); the function's name is not known. It returns 2, or 3 when the threshold DAT_143721d70 is above the item's +0x40 value.
uint32_t CombatInventoryItemMagicT_GetCategory_52(CombatMagicItemView* item)
{
    return 2 + (DAT_143721d70 > item->value);
}
}   // namespace f4m_14107fbb0

// @f4 0x14107fc00
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterArmor>::GetClassType   combatinventoryitem.h:451
namespace f4m_14107fc10 {
extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8108;
extern uint32_t DAT_145ad810c;
extern uint32_t DAT_145ad8290;
extern uint32_t DAT_145ad8294;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType()
{
    if ((DAT_145ad8294 & 1) == 0) {
        DAT_145ad8294 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad810c & 1) == 0) {
            DAT_145ad810c |= 1;
            DAT_145ad8108 = CombatObjectBase_GenerateClassType("CombatMagicCasterArmor");
        }
        uint32_t value2 = DAT_145ad8108;
        DAT_145ad8290 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8290;
}
}   // namespace f4m_14107fc10

// @f4 0x14107fcc0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterBoundItem>::GetClassType   combatinventoryitem.h:451
namespace f4m_14107fcd0 {
extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8100;
extern uint32_t DAT_145ad8104;
extern uint32_t DAT_145ad8270;
extern uint32_t DAT_145ad8274;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_2()
{
    if ((DAT_145ad8274 & 1) == 0) {
        DAT_145ad8274 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad8104 & 1) == 0) {
            DAT_145ad8104 |= 1;
            DAT_145ad8100 = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
        }
        uint32_t value2 = DAT_145ad8100;
        DAT_145ad8270 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8270;
}
}   // namespace f4m_14107fcd0

// @f4 0x14107fd80
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterChameleon>::GetClassType   combatinventoryitem.h:451
namespace f4m_14107fd90 {
extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80f8;
extern uint32_t DAT_145ad80fc;
extern uint32_t DAT_145ad8250;
extern uint32_t DAT_145ad8254;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_3()
{
    if ((DAT_145ad8254 & 1) == 0) {
        DAT_145ad8254 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80fc & 1) == 0) {
            DAT_145ad80fc |= 1;
            DAT_145ad80f8 = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
        }
        uint32_t value2 = DAT_145ad80f8;
        DAT_145ad8250 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8250;
}
}   // namespace f4m_14107fd90

// @f4 0x14107fe40
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterCloak>::GetClassType   combatinventoryitem.h:451
namespace f4m_14107fe50 {
extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80e0;
extern uint32_t DAT_145ad80e4;
extern uint32_t DAT_145ad81f0;
extern uint32_t DAT_145ad81f4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_4()
{
    if ((DAT_145ad81f4 & 1) == 0) {
        DAT_145ad81f4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80e4 & 1) == 0) {
            DAT_145ad80e4 |= 1;
            DAT_145ad80e0 = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
        }
        uint32_t value2 = DAT_145ad80e0;
        DAT_145ad81f0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81f0;
}
}   // namespace f4m_14107fe50

// @f4 0x14107ff00
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterDisarm>::GetClassType   combatinventoryitem.h:451
namespace f4m_14107ff10 {
extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;
extern uint32_t DAT_145ad81d0;
extern uint32_t DAT_145ad81d4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_5()
{
    if ((DAT_145ad81d4 & 1) == 0) {
        DAT_145ad81d4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80dc & 1) == 0) {
            DAT_145ad80dc |= 1;
            DAT_145ad80d8 = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
        }
        uint32_t value2 = DAT_145ad80d8;
        DAT_145ad81d0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81d0;
}
}   // namespace f4m_14107ff10

// @f4 0x14107ffc0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterInvisibility>::GetClassType   combatinventoryitem.h:451
namespace f4m_14107ffd0 {
extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80f0;
extern uint32_t DAT_145ad80f4;
extern uint32_t DAT_145ad8230;
extern uint32_t DAT_145ad8234;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_6()
{
    if ((DAT_145ad8234 & 1) == 0) {
        DAT_145ad8234 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80f4 & 1) == 0) {
            DAT_145ad80f4 |= 1;
            DAT_145ad80f0 = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
        }
        uint32_t value2 = DAT_145ad80f0;
        DAT_145ad8230 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8230;
}
}   // namespace f4m_14107ffd0

// @f4 0x141080080
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterLight>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080090 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80e8;
extern uint32_t DAT_145ad80ec;
extern uint32_t DAT_145ad8210;
extern uint32_t DAT_145ad8214;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_7()
{
    if ((DAT_145ad8214 & 1) == 0) {
        DAT_145ad8214 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80ec & 1) == 0) {
            DAT_145ad80ec |= 1;
            DAT_145ad80e8 = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
        }
        uint32_t value2 = DAT_145ad80e8;
        DAT_145ad8210 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8210;
}
}   // namespace f4m_141080090

// @f4 0x141080140
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterOffensive>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080150 {
// CombatObjectBase::GenerateClassType  // src: PDB 1.10.155
extern unsigned int CombatObjectBase_GenerateClassType(const char* className);

// Class-type id and init guard of CombatInventoryItemMagic::GetClassType.  // src: PDB 1.10.155
extern unsigned int DAT_145ad8090;
extern unsigned int DAT_145ad8094;

// Class-type id and init guard of CombatMagicCasterOffensive::GetClassType.  // src: PDB 1.10.155
extern unsigned int DAT_145ad80b0;
extern unsigned int DAT_145ad80b4;

// Class-type id and init guard of this instantiation.  // src: PDB 1.10.155
extern unsigned int DAT_145ad8130;
extern unsigned int DAT_145ad8134;

class CombatInventoryItemMagic;
class CombatMagicCasterOffensive;

template <class Inventory, class Caster>
class CombatInventoryItemMagicT
{
public:
    static unsigned int GetClassType();
};

// Combines the class-type ids of the inventory item and the caster classes with
// this instantiation's own id, initializing each once.  // src: PDB 1.10.155
template <>
unsigned int CombatInventoryItemMagicT<CombatInventoryItemMagic, CombatMagicCasterOffensive>::GetClassType()
{
    unsigned int inventoryClassType;
    unsigned int casterClassType;
    unsigned int classType;

    if ((DAT_145ad8134 & 1) == 0)
    {
        DAT_145ad8134 |= 1;

        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = inventoryClassType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        } else {
            inventoryClassType = DAT_145ad8090;
        }

        if ((DAT_145ad80b4 & 1) == 0) {
            DAT_145ad80b4 |= 1;
            DAT_145ad80b0 = casterClassType = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
        } else {
            casterClassType = DAT_145ad80b0;
        }

        classType = inventoryClassType ^ casterClassType ^ CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        DAT_145ad8130 = classType;
        return classType;
    }

    return DAT_145ad8130;
}
}   // namespace f4m_141080150

// @f4 0x141080200
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterParalyze>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080210 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8120;
extern uint32_t DAT_145ad8124;
extern uint32_t DAT_145ad82f0;
extern uint32_t DAT_145ad82f4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_9()
{
    if ((DAT_145ad82f4 & 1) == 0) {
        DAT_145ad82f4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad8124 & 1) == 0) {
            DAT_145ad8124 |= 1;
            DAT_145ad8120 = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
        }
        uint32_t value2 = DAT_145ad8120;
        DAT_145ad82f0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82f0;
}
}   // namespace f4m_141080210

// @f4 0x1410802c0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterReanimate>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410802d0 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8118;
extern uint32_t DAT_145ad811c;
extern uint32_t DAT_145ad82d0;
extern uint32_t DAT_145ad82d4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_10()
{
    if ((DAT_145ad82d4 & 1) == 0) {
        DAT_145ad82d4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad811c & 1) == 0) {
            DAT_145ad811c |= 1;
            DAT_145ad8118 = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
        }
        uint32_t value2 = DAT_145ad8118;
        DAT_145ad82d0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82d0;
}
}   // namespace f4m_1410802d0

// @f4 0x141080380
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterRestore>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080390 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80c0;
extern uint32_t DAT_145ad80c4;
extern uint32_t DAT_145ad8170;
extern uint32_t DAT_145ad8174;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_11()
{
    if ((DAT_145ad8174 & 1) == 0) {
        DAT_145ad8174 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80c4 & 1) == 0) {
            DAT_145ad80c4 |= 1;
            DAT_145ad80c0 = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
        }
        uint32_t value2 = DAT_145ad80c0;
        DAT_145ad8170 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8170;
}
}   // namespace f4m_141080390

// @f4 0x141080440
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterScript>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080450 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8128;
extern uint32_t DAT_145ad812c;
extern uint32_t DAT_145ad8310;
extern uint32_t DAT_145ad8314;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_12()
{
    if ((DAT_145ad8314 & 1) == 0) {
        DAT_145ad8314 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad812c & 1) == 0) {
            DAT_145ad812c |= 1;
            DAT_145ad8128 = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
        }
        uint32_t value2 = DAT_145ad8128;
        DAT_145ad8310 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8310;
}
}   // namespace f4m_141080450

// @f4 0x141080500
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterStagger>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080510 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80d0;
extern uint32_t DAT_145ad80d4;
extern uint32_t DAT_145ad81b0;
extern uint32_t DAT_145ad81b4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_13()
{
    if ((DAT_145ad81b4 & 1) == 0) {
        DAT_145ad81b4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80d4 & 1) == 0) {
            DAT_145ad80d4 |= 1;
            DAT_145ad80d0 = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
        }
        uint32_t value2 = DAT_145ad80d0;
        DAT_145ad81b0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81b0;
}
}   // namespace f4m_141080510

// @f4 0x1410805c0
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterSummon>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410805d0 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80c8;
extern uint32_t DAT_145ad80cc;
extern uint32_t DAT_145ad8190;
extern uint32_t DAT_145ad8194;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_14()
{
    if ((DAT_145ad8194 & 1) == 0) {
        DAT_145ad8194 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80cc & 1) == 0) {
            DAT_145ad80cc |= 1;
            DAT_145ad80c8 = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
        }
        uint32_t value2 = DAT_145ad80c8;
        DAT_145ad8190 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8190;
}
}   // namespace f4m_1410805d0

// @f4 0x141080680
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterTargetEffect>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080690 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad8110;
extern uint32_t DAT_145ad8114;
extern uint32_t DAT_145ad82b0;
extern uint32_t DAT_145ad82b4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_15()
{
    if ((DAT_145ad82b4 & 1) == 0) {
        DAT_145ad82b4 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad8114 & 1) == 0) {
            DAT_145ad8114 |= 1;
            DAT_145ad8110 = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
        }
        uint32_t value2 = DAT_145ad8110;
        DAT_145ad82b0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82b0;
}
}   // namespace f4m_141080690

// @f4 0x141080740
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterWard>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080750 {

extern uint32_t DAT_145ad8090;
extern uint32_t DAT_145ad8094;
extern uint32_t DAT_145ad80b8;
extern uint32_t DAT_145ad80bc;
extern uint32_t DAT_145ad8150;
extern uint32_t DAT_145ad8154;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_16()
{
    if ((DAT_145ad8154 & 1) == 0) {
        DAT_145ad8154 |= 1;
        if ((DAT_145ad8094 & 1) == 0) {
            DAT_145ad8094 |= 1;
            DAT_145ad8090 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagic");
        }
        uint32_t value = DAT_145ad8090;
        if ((DAT_145ad80bc & 1) == 0) {
            DAT_145ad80bc |= 1;
            DAT_145ad80b8 = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
        }
        uint32_t value2 = DAT_145ad80b8;
        DAT_145ad8150 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8150;
}
}   // namespace f4m_141080750

// @f4 0x141080800
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterArmor>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080810 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8108;
extern uint32_t DAT_145ad810c;
extern uint32_t DAT_145ad82a0;
extern uint32_t DAT_145ad82a4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_17()
{
    if ((DAT_145ad82a4 & 1) == 0) {
        DAT_145ad82a4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad810c & 1) == 0) {
            DAT_145ad810c |= 1;
            DAT_145ad8108 = CombatObjectBase_GenerateClassType("CombatMagicCasterArmor");
        }
        uint32_t value2 = DAT_145ad8108;
        DAT_145ad82a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82a0;
}
}   // namespace f4m_141080810

// @f4 0x1410808c0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterBoundItem>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410808d0 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8100;
extern uint32_t DAT_145ad8104;
extern uint32_t DAT_145ad8280;
extern uint32_t DAT_145ad8284;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_18()
{
    if ((DAT_145ad8284 & 1) == 0) {
        DAT_145ad8284 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad8104 & 1) == 0) {
            DAT_145ad8104 |= 1;
            DAT_145ad8100 = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
        }
        uint32_t value2 = DAT_145ad8100;
        DAT_145ad8280 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8280;
}
}   // namespace f4m_1410808d0

// @f4 0x141080980
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterChameleon>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080990 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80f8;
extern uint32_t DAT_145ad80fc;
extern uint32_t DAT_145ad8260;
extern uint32_t DAT_145ad8264;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_19()
{
    if ((DAT_145ad8264 & 1) == 0) {
        DAT_145ad8264 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80fc & 1) == 0) {
            DAT_145ad80fc |= 1;
            DAT_145ad80f8 = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
        }
        uint32_t value2 = DAT_145ad80f8;
        DAT_145ad8260 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8260;
}
}   // namespace f4m_141080990

// @f4 0x141080a40
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterCloak>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080a50 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80e0;
extern uint32_t DAT_145ad80e4;
extern uint32_t DAT_145ad8200;
extern uint32_t DAT_145ad8204;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_20()
{
    if ((DAT_145ad8204 & 1) == 0) {
        DAT_145ad8204 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80e4 & 1) == 0) {
            DAT_145ad80e4 |= 1;
            DAT_145ad80e0 = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
        }
        uint32_t value2 = DAT_145ad80e0;
        DAT_145ad8200 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8200;
}
}   // namespace f4m_141080a50

// @f4 0x141080b00
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterDisarm>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080b10 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;
extern uint32_t DAT_145ad81e0;
extern uint32_t DAT_145ad81e4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_21()
{
    if ((DAT_145ad81e4 & 1) == 0) {
        DAT_145ad81e4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80dc & 1) == 0) {
            DAT_145ad80dc |= 1;
            DAT_145ad80d8 = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
        }
        uint32_t value2 = DAT_145ad80d8;
        DAT_145ad81e0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81e0;
}
}   // namespace f4m_141080b10

// @f4 0x141080bc0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterInvisibility>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080bd0 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80f0;
extern uint32_t DAT_145ad80f4;
extern uint32_t DAT_145ad8240;
extern uint32_t DAT_145ad8244;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_22()
{
    if ((DAT_145ad8244 & 1) == 0) {
        DAT_145ad8244 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80f4 & 1) == 0) {
            DAT_145ad80f4 |= 1;
            DAT_145ad80f0 = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
        }
        uint32_t value2 = DAT_145ad80f0;
        DAT_145ad8240 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8240;
}
}   // namespace f4m_141080bd0

// @f4 0x141080c80
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterLight>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080c90 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80e8;
extern uint32_t DAT_145ad80ec;
extern uint32_t DAT_145ad8220;
extern uint32_t DAT_145ad8224;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_23()
{
    if ((DAT_145ad8224 & 1) == 0) {
        DAT_145ad8224 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80ec & 1) == 0) {
            DAT_145ad80ec |= 1;
            DAT_145ad80e8 = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
        }
        uint32_t value2 = DAT_145ad80e8;
        DAT_145ad8220 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8220;
}
}   // namespace f4m_141080c90

// @f4 0x141080d40
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterOffensive>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080d50 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80b0;
extern uint32_t DAT_145ad80b4;
extern uint32_t DAT_145ad8140;
extern uint32_t DAT_145ad8144;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_24()
{
    if ((DAT_145ad8144 & 1) == 0) {
        DAT_145ad8144 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80b4 & 1) == 0) {
            DAT_145ad80b4 |= 1;
            DAT_145ad80b0 = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
        }
        uint32_t value2 = DAT_145ad80b0;
        DAT_145ad8140 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8140;
}
}   // namespace f4m_141080d50

// @f4 0x141080e00
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterParalyze>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080e10 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8120;
extern uint32_t DAT_145ad8124;
extern uint32_t DAT_145ad8300;
extern uint32_t DAT_145ad8304;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_25()
{
    if ((DAT_145ad8304 & 1) == 0) {
        DAT_145ad8304 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad8124 & 1) == 0) {
            DAT_145ad8124 |= 1;
            DAT_145ad8120 = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
        }
        uint32_t value2 = DAT_145ad8120;
        DAT_145ad8300 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8300;
}
}   // namespace f4m_141080e10

// @f4 0x141080ec0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterReanimate>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080ed0 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8118;
extern uint32_t DAT_145ad811c;
extern uint32_t DAT_145ad82e0;
extern uint32_t DAT_145ad82e4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_26()
{
    if ((DAT_145ad82e4 & 1) == 0) {
        DAT_145ad82e4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad811c & 1) == 0) {
            DAT_145ad811c |= 1;
            DAT_145ad8118 = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
        }
        uint32_t value2 = DAT_145ad8118;
        DAT_145ad82e0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82e0;
}
}   // namespace f4m_141080ed0

// @f4 0x141080f80
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterRestore>::GetClassType   combatinventoryitem.h:451
namespace f4m_141080f90 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80c0;
extern uint32_t DAT_145ad80c4;
extern uint32_t DAT_145ad8180;
extern uint32_t DAT_145ad8184;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_27()
{
    if ((DAT_145ad8184 & 1) == 0) {
        DAT_145ad8184 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80c4 & 1) == 0) {
            DAT_145ad80c4 |= 1;
            DAT_145ad80c0 = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
        }
        uint32_t value2 = DAT_145ad80c0;
        DAT_145ad8180 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8180;
}
}   // namespace f4m_141080f90

// @f4 0x141081040
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterScript>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081050 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad8128;
extern uint32_t DAT_145ad812c;
extern uint32_t DAT_145ad8320;
extern uint32_t DAT_145ad8324;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_28()
{
    if ((DAT_145ad8324 & 1) == 0) {
        DAT_145ad8324 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad812c & 1) == 0) {
            DAT_145ad812c |= 1;
            DAT_145ad8128 = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
        }
        uint32_t value2 = DAT_145ad8128;
        DAT_145ad8320 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8320;
}
}   // namespace f4m_141081050

// @f4 0x141081100
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterStagger>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081110 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80d0;
extern uint32_t DAT_145ad80d4;
extern uint32_t DAT_145ad81c0;
extern uint32_t DAT_145ad81c4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_29()
{
    if ((DAT_145ad81c4 & 1) == 0) {
        DAT_145ad81c4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80d4 & 1) == 0) {
            DAT_145ad80d4 |= 1;
            DAT_145ad80d0 = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
        }
        uint32_t value2 = DAT_145ad80d0;
        DAT_145ad81c0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81c0;
}
}   // namespace f4m_141081110

// @f4 0x1410811c0
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterSummon>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410811d0 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80c8;
extern uint32_t DAT_145ad80cc;
extern uint32_t DAT_145ad81a0;
extern uint32_t DAT_145ad81a4;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_30()
{
    if ((DAT_145ad81a4 & 1) == 0) {
        DAT_145ad81a4 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80cc & 1) == 0) {
            DAT_145ad80cc |= 1;
            DAT_145ad80c8 = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
        }
        uint32_t value2 = DAT_145ad80c8;
        DAT_145ad81a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81a0;
}
}   // namespace f4m_1410811d0

// @f4 0x141081280
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterTargetEffect>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081290 {
extern uint32_t DAT_145ad82c4;
extern uint32_t DAT_145ad82c0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad8114;
extern uint32_t DAT_145ad8110;

extern uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_31()
{
    uint32_t fl = DAT_145ad82c4;
    if ((fl & 1) == 0) {
        fl |= 1;
        DAT_145ad82c4 = fl;
        uint32_t h2;
        uint32_t f2 = DAT_145ad80a4;
        if ((f2 & 1) == 0) {
            f2 |= 1;
            DAT_145ad80a4 = f2;
            h2 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
            DAT_145ad80a0 = h2;
        } else {
            h2 = DAT_145ad80a0;
        }
        uint32_t h3;
        uint32_t f3 = DAT_145ad8114;
        if ((f3 & 1) == 0) {
            f3 |= 1;
            DAT_145ad8114 = f3;
            h3 = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
            DAT_145ad8110 = h3;
        } else {
            h3 = DAT_145ad8110;
        }
        uint32_t r = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        r ^= h3;
        r ^= h2;
        DAT_145ad82c0 = r;
        return r;
    }
    return DAT_145ad82c0;
}
}   // namespace f4m_141081290

// @f4 0x141081340
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterWard>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081350 {

extern uint32_t DAT_145ad80a0;
extern uint32_t DAT_145ad80a4;
extern uint32_t DAT_145ad80b8;
extern uint32_t DAT_145ad80bc;
extern uint32_t DAT_145ad8160;
extern uint32_t DAT_145ad8164;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_32()
{
    if ((DAT_145ad8164 & 1) == 0) {
        DAT_145ad8164 |= 1;
        if ((DAT_145ad80a4 & 1) == 0) {
            DAT_145ad80a4 |= 1;
            DAT_145ad80a0 = CombatObjectBase_GenerateClassType("CombatInventoryItemPotion");
        }
        uint32_t value = DAT_145ad80a0;
        if ((DAT_145ad80bc & 1) == 0) {
            DAT_145ad80bc |= 1;
            DAT_145ad80b8 = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
        }
        uint32_t value2 = DAT_145ad80b8;
        DAT_145ad8160 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8160;
}
}   // namespace f4m_141081350

// @f4 0x141081400
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterArmor>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081410 {
extern uint32_t DAT_145ad82ac, DAT_145ad82a8;
extern uint32_t DAT_145ad80ac, DAT_145ad80a8;
extern uint32_t DAT_145ad810c, DAT_145ad8108;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t TypeId(const char* name, uint32_t& guard, uint32_t& cachedId)
{
    if (!(guard & 1))
    {
        guard |= 1;
        const uint32_t id = CombatObjectBase_GenerateClassType(name);
        cachedId = id;
        return id;
    }
    return cachedId;
}

uint32_t CombatInventoryItemMagicT_GetClassType_33()
{
    if (!(DAT_145ad82ac & 1))
    {
        DAT_145ad82ac |= 1;
        const uint32_t scroll = TypeId("CombatInventoryItemScroll", DAT_145ad80ac, DAT_145ad80a8);
        const uint32_t armor = TypeId("CombatMagicCasterArmor", DAT_145ad810c, DAT_145ad8108);
        const uint32_t magic = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        const uint32_t id = (magic ^ armor) ^ scroll;
        DAT_145ad82a8 = id;
        return id;
    }
    return DAT_145ad82a8;
}
}   // namespace f4m_141081410

// @f4 0x1410814c0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterBoundItem>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410814d0 {
extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8100;
extern uint32_t DAT_145ad8104;
extern uint32_t DAT_145ad8288;
extern uint32_t DAT_145ad828c;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

inline uint32_t ScrollClassID()
{
    if (!(DAT_145ad80ac & 1))
    {
        DAT_145ad80ac |= 1;
        return DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

inline uint32_t BoundItemClassID()
{
    if (!(DAT_145ad8104 & 1))
    {
        DAT_145ad8104 |= 1;
        return DAT_145ad8100 = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
    }
    return DAT_145ad8100;
}

uint32_t CombatInventoryItemMagicT_GetClassType_34()
{
    if (!(DAT_145ad828c & 1))
    {
        DAT_145ad828c |= 1;
        const uint32_t scroll = ScrollClassID();
        const uint32_t boundItem = BoundItemClassID();
        const uint32_t magicItem = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        return DAT_145ad8288 = (magicItem ^ boundItem) ^ scroll;
    }
    return DAT_145ad8288;
}
}   // namespace f4m_1410814d0

// @f4 0x141081580
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterChameleon>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081590 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80f8;
extern uint32_t DAT_145ad80fc;
extern uint32_t DAT_145ad8268;
extern uint32_t DAT_145ad826c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_35()
{
    if ((DAT_145ad826c & 1) == 0) {
        DAT_145ad826c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80fc & 1) == 0) {
            DAT_145ad80fc |= 1;
            DAT_145ad80f8 = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
        }
        uint32_t value2 = DAT_145ad80f8;
        DAT_145ad8268 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8268;
}
}   // namespace f4m_141081590

// @f4 0x141081640
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterCloak>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081650 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80e0;
extern uint32_t DAT_145ad80e4;
extern uint32_t DAT_145ad8208;
extern uint32_t DAT_145ad820c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_36()
{
    if ((DAT_145ad820c & 1) == 0) {
        DAT_145ad820c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80e4 & 1) == 0) {
            DAT_145ad80e4 |= 1;
            DAT_145ad80e0 = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
        }
        uint32_t value2 = DAT_145ad80e0;
        DAT_145ad8208 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8208;
}
}   // namespace f4m_141081650

// @f4 0x141081700
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterDisarm>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081710 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;
extern uint32_t DAT_145ad81e8;
extern uint32_t DAT_145ad81ec;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_37()
{
    if ((DAT_145ad81ec & 1) == 0) {
        DAT_145ad81ec |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80dc & 1) == 0) {
            DAT_145ad80dc |= 1;
            DAT_145ad80d8 = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
        }
        uint32_t value2 = DAT_145ad80d8;
        DAT_145ad81e8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81e8;
}
}   // namespace f4m_141081710

// @f4 0x1410817c0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterInvisibility>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410817d0 {
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

extern uint32_t DAT_145ad80ac;  // guard bit of the scroll type id
extern uint32_t DAT_145ad80a8;  // scroll type id
extern uint32_t DAT_145ad80f4;  // guard bit of the invisibility type id
extern uint32_t DAT_145ad80f0;  // invisibility type id
extern uint32_t DAT_145ad824c;  // guard bit of the combined type id
extern uint32_t DAT_145ad8248;  // combined type id

// Type id of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(DAT_145ad80ac & 1)) {
        DAT_145ad80ac |= 1;
        DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

// Type id of CombatMagicCasterInvisibility, computed on first use.
inline uint32_t InvisibilityTypeID()
{
    if (!(DAT_145ad80f4 & 1)) {
        DAT_145ad80f4 |= 1;
        DAT_145ad80f0 = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
    }
    return DAT_145ad80f0;
}

// Type id of CombatInventoryItemMagicT<Scroll, Invisibility>: its own name's id combined with both parameters' ids.
uint32_t CombatInventoryItemMagicT_GetClassType_38()
{
    if (!(DAT_145ad824c & 1)) {
        DAT_145ad824c |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t invisibility = InvisibilityTypeID();
        DAT_145ad8248 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ invisibility ^ scroll;
    }
    return DAT_145ad8248;
}
}   // namespace f4m_1410817d0

// @f4 0x141081880
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterLight>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081890 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80e8;
extern uint32_t DAT_145ad80ec;
extern uint32_t DAT_145ad8228;
extern uint32_t DAT_145ad822c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_39()
{
    if ((DAT_145ad822c & 1) == 0) {
        DAT_145ad822c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80ec & 1) == 0) {
            DAT_145ad80ec |= 1;
            DAT_145ad80e8 = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
        }
        uint32_t value2 = DAT_145ad80e8;
        DAT_145ad8228 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8228;
}
}   // namespace f4m_141081890

// @f4 0x141081940
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterOffensive>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081950 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80b0;
extern uint32_t DAT_145ad80b4;
extern uint32_t DAT_145ad8148;
extern uint32_t DAT_145ad814c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_40()
{
    if ((DAT_145ad814c & 1) == 0) {
        DAT_145ad814c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80b4 & 1) == 0) {
            DAT_145ad80b4 |= 1;
            DAT_145ad80b0 = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
        }
        uint32_t value2 = DAT_145ad80b0;
        DAT_145ad8148 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8148;
}
}   // namespace f4m_141081950

// @f4 0x141081a00
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterParalyze>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081a10 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8120;
extern uint32_t DAT_145ad8124;
extern uint32_t DAT_145ad8308;
extern uint32_t DAT_145ad830c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_41()
{
    if ((DAT_145ad830c & 1) == 0) {
        DAT_145ad830c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad8124 & 1) == 0) {
            DAT_145ad8124 |= 1;
            DAT_145ad8120 = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
        }
        uint32_t value2 = DAT_145ad8120;
        DAT_145ad8308 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8308;
}
}   // namespace f4m_141081a10

// @f4 0x141081ac0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterReanimate>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081ad0 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8118;
extern uint32_t DAT_145ad811c;
extern uint32_t DAT_145ad82e8;
extern uint32_t DAT_145ad82ec;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_42()
{
    if ((DAT_145ad82ec & 1) == 0) {
        DAT_145ad82ec |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad811c & 1) == 0) {
            DAT_145ad811c |= 1;
            DAT_145ad8118 = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
        }
        uint32_t value2 = DAT_145ad8118;
        DAT_145ad82e8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82e8;
}
}   // namespace f4m_141081ad0

// @f4 0x141081b80
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterRestore>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081b90 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80c4;
extern uint32_t DAT_145ad80c0;
extern uint32_t DAT_145ad818c;
extern uint32_t DAT_145ad8188;

// Type ID of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(DAT_145ad80ac & 1))
    {
        DAT_145ad80ac |= 1;
        DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

// Type ID of CombatMagicCasterRestore, computed on first use.
inline uint32_t RestoreTypeID()
{
    if (!(DAT_145ad80c4 & 1))
    {
        DAT_145ad80c4 |= 1;
        DAT_145ad80c0 = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
    }
    return DAT_145ad80c0;
}

// Type ID of the scroll's magic item type: its own name hash combined with its two component types.
uint32_t CombatInventoryItemMagicT_GetClassType_43()
{
    if (!(DAT_145ad818c & 1))
    {
        DAT_145ad818c |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t restore = RestoreTypeID();
        DAT_145ad8188 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ restore ^ scroll;
    }
    return DAT_145ad8188;
}
}   // namespace f4m_141081b90

// @f4 0x141081c40
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterScript>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081c50 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8128;
extern uint32_t DAT_145ad812c;
extern uint32_t DAT_145ad8328;
extern uint32_t DAT_145ad832c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_44()
{
    if ((DAT_145ad832c & 1) == 0) {
        DAT_145ad832c |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad812c & 1) == 0) {
            DAT_145ad812c |= 1;
            DAT_145ad8128 = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
        }
        uint32_t value2 = DAT_145ad8128;
        DAT_145ad8328 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8328;
}
}   // namespace f4m_141081c50

// @f4 0x141081d00
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterStagger>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081d10 {
uint32_t CombatObjectBase_GenerateClassType(const char* name);

extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80d4;
extern uint32_t DAT_145ad80d0;
extern uint32_t DAT_145ad81cc;
extern uint32_t DAT_145ad81c8;

// Type ID of CombatInventoryItemScroll, computed on first use.
inline uint32_t ScrollTypeID()
{
    if (!(DAT_145ad80ac & 1))
    {
        DAT_145ad80ac |= 1;
        DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

// Type ID of CombatMagicCasterStagger, computed on first use.
inline uint32_t StaggerTypeID()
{
    if (!(DAT_145ad80d4 & 1))
    {
        DAT_145ad80d4 |= 1;
        DAT_145ad80d0 = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
    }
    return DAT_145ad80d0;
}

// Type ID of the scroll's magic item type: its own name hash combined with its two component types.
uint32_t CombatInventoryItemMagicT_GetClassType_45()
{
    if (!(DAT_145ad81cc & 1))
    {
        DAT_145ad81cc |= 1;
        uint32_t scroll = ScrollTypeID();
        uint32_t stagger = StaggerTypeID();
        DAT_145ad81c8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ stagger ^ scroll;
    }
    return DAT_145ad81c8;
}
}   // namespace f4m_141081d10

// @f4 0x141081dc0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterSummon>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081dd0 {

extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad80c8;
extern uint32_t DAT_145ad80cc;
extern uint32_t DAT_145ad81a8;
extern uint32_t DAT_145ad81ac;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_46()
{
    if ((DAT_145ad81ac & 1) == 0) {
        DAT_145ad81ac |= 1;
        if ((DAT_145ad80ac & 1) == 0) {
            DAT_145ad80ac |= 1;
            DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
        }
        uint32_t value = DAT_145ad80a8;
        if ((DAT_145ad80cc & 1) == 0) {
            DAT_145ad80cc |= 1;
            DAT_145ad80c8 = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
        }
        uint32_t value2 = DAT_145ad80c8;
        DAT_145ad81a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81a8;
}
}   // namespace f4m_141081dd0

// @f4 0x141081e80
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterTargetEffect>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081e90 {
extern uint32_t DAT_145ad82c8;
extern uint32_t DAT_145ad82cc;
extern uint32_t DAT_145ad80a8;
extern uint32_t DAT_145ad80ac;
extern uint32_t DAT_145ad8110;
extern uint32_t DAT_145ad8114;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

inline uint32_t GetScrollType()
{
    if (!(DAT_145ad80ac & 1))
    {
        DAT_145ad80ac |= 1;
        return DAT_145ad80a8 = CombatObjectBase_GenerateClassType("CombatInventoryItemScroll");
    }
    return DAT_145ad80a8;
}

inline uint32_t GetTargetEffectType()
{
    if (!(DAT_145ad8114 & 1))
    {
        DAT_145ad8114 |= 1;
        return DAT_145ad8110 = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
    }
    return DAT_145ad8110;
}

uint32_t CombatInventoryItemMagicT_GetClassType_47()
{
    if (!(DAT_145ad82cc & 1))
    {
        DAT_145ad82cc |= 1;
        const uint32_t scrollType = GetScrollType();
        const uint32_t targetEffectType = GetTargetEffectType();
        const uint32_t magicItemType = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT");
        return DAT_145ad82c8 = magicItemType ^ targetEffectType ^ scrollType;
    }
    return DAT_145ad82c8;
}
}   // namespace f4m_141081e90

// @f4 0x141081f40
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterWard>::GetClassType   combatinventoryitem.h:451
namespace f4m_141081f50 {
extern unsigned int CombatObjectBase_GenerateClassType(const char* aClassName);  // CombatObjectBase::GenerateClassType  // src: PDB 1.10.155

extern const char DAT_142d5cf60[];  // "CombatInventoryItemScroll"
extern const char DAT_142d5d148[];  // "CombatMagicCasterWard"
extern const char DAT_142d63ca0[];  // "CombatInventoryItemMagicT"
extern unsigned DAT_145ad80a8;
extern unsigned DAT_145ad80ac;
extern unsigned DAT_145ad80b8;
extern unsigned DAT_145ad80bc;
extern unsigned DAT_145ad8168;
extern unsigned DAT_145ad816c;

// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterWard>::GetClassType  // src: PDB 1.10.155
unsigned int CombatInventoryItemMagicT_GetClassType_48()
{
    if ((DAT_145ad816c & 1u) == 0)
    {
        DAT_145ad816c |= 1u;

        unsigned int itemType;
        if ((DAT_145ad80ac & 1u) == 0)
        {
            DAT_145ad80ac |= 1u;
            itemType = CombatObjectBase_GenerateClassType(DAT_142d5cf60);
            DAT_145ad80a8 = itemType;
        }
        else
        {
            itemType = DAT_145ad80a8;
        }

        unsigned int casterType;
        if ((DAT_145ad80bc & 1u) == 0)
        {
            DAT_145ad80bc |= 1u;
            casterType = CombatObjectBase_GenerateClassType(DAT_142d5d148);
            DAT_145ad80b8 = casterType;
        }
        else
        {
            casterType = DAT_145ad80b8;
        }

        unsigned int result = CombatObjectBase_GenerateClassType(DAT_142d63ca0) ^ casterType ^ itemType;
        DAT_145ad8168 = result;
        return result;
    }
    return DAT_145ad8168;
}
}   // namespace f4m_141081f50

// @f4 0x141082000
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterArmor>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082010 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8108;
extern uint32_t DAT_145ad810c;
extern uint32_t DAT_145ad8298;
extern uint32_t DAT_145ad829c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_49()
{
    if ((DAT_145ad829c & 1) == 0) {
        DAT_145ad829c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad810c & 1) == 0) {
            DAT_145ad810c |= 1;
            DAT_145ad8108 = CombatObjectBase_GenerateClassType("CombatMagicCasterArmor");
        }
        uint32_t value2 = DAT_145ad8108;
        DAT_145ad8298 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8298;
}
}   // namespace f4m_141082010

// @f4 0x1410820c0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterBoundItem>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410820d0 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8100;
extern uint32_t DAT_145ad8104;
extern uint32_t DAT_145ad8278;
extern uint32_t DAT_145ad827c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_50()
{
    if ((DAT_145ad827c & 1) == 0) {
        DAT_145ad827c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad8104 & 1) == 0) {
            DAT_145ad8104 |= 1;
            DAT_145ad8100 = CombatObjectBase_GenerateClassType("CombatMagicCasterBoundItem");
        }
        uint32_t value2 = DAT_145ad8100;
        DAT_145ad8278 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8278;
}
}   // namespace f4m_1410820d0

// @f4 0x141082180
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterChameleon>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082190 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80f8;
extern uint32_t DAT_145ad80fc;
extern uint32_t DAT_145ad8258;
extern uint32_t DAT_145ad825c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_51()
{
    if ((DAT_145ad825c & 1) == 0) {
        DAT_145ad825c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80fc & 1) == 0) {
            DAT_145ad80fc |= 1;
            DAT_145ad80f8 = CombatObjectBase_GenerateClassType("CombatMagicCasterChameleon");
        }
        uint32_t value2 = DAT_145ad80f8;
        DAT_145ad8258 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8258;
}
}   // namespace f4m_141082190

// @f4 0x141082240
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterCloak>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082250 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80e0;
extern uint32_t DAT_145ad80e4;
extern uint32_t DAT_145ad81f8;
extern uint32_t DAT_145ad81fc;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_52()
{
    if ((DAT_145ad81fc & 1) == 0) {
        DAT_145ad81fc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80e4 & 1) == 0) {
            DAT_145ad80e4 |= 1;
            DAT_145ad80e0 = CombatObjectBase_GenerateClassType("CombatMagicCasterCloak");
        }
        uint32_t value2 = DAT_145ad80e0;
        DAT_145ad81f8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81f8;
}
}   // namespace f4m_141082250

// @f4 0x141082300
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterDisarm>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082310 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80d8;
extern uint32_t DAT_145ad80dc;
extern uint32_t DAT_145ad81d8;
extern uint32_t DAT_145ad81dc;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_53()
{
    if ((DAT_145ad81dc & 1) == 0) {
        DAT_145ad81dc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80dc & 1) == 0) {
            DAT_145ad80dc |= 1;
            DAT_145ad80d8 = CombatObjectBase_GenerateClassType("CombatMagicCasterDisarm");
        }
        uint32_t value2 = DAT_145ad80d8;
        DAT_145ad81d8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81d8;
}
}   // namespace f4m_141082310

// @f4 0x1410823c0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterInvisibility>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410823d0 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80f0;
extern uint32_t DAT_145ad80f4;
extern uint32_t DAT_145ad8238;
extern uint32_t DAT_145ad823c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_54()
{
    if ((DAT_145ad823c & 1) == 0) {
        DAT_145ad823c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80f4 & 1) == 0) {
            DAT_145ad80f4 |= 1;
            DAT_145ad80f0 = CombatObjectBase_GenerateClassType("CombatMagicCasterInvisibility");
        }
        uint32_t value2 = DAT_145ad80f0;
        DAT_145ad8238 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8238;
}
}   // namespace f4m_1410823d0

// @f4 0x141082480
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterLight>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082490 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80e8;
extern uint32_t DAT_145ad80ec;
extern uint32_t DAT_145ad8218;
extern uint32_t DAT_145ad821c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_55()
{
    if ((DAT_145ad821c & 1) == 0) {
        DAT_145ad821c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80ec & 1) == 0) {
            DAT_145ad80ec |= 1;
            DAT_145ad80e8 = CombatObjectBase_GenerateClassType("CombatMagicCasterLight");
        }
        uint32_t value2 = DAT_145ad80e8;
        DAT_145ad8218 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8218;
}
}   // namespace f4m_141082490

// @f4 0x141082540
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterOffensive>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082550 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80b0;
extern uint32_t DAT_145ad80b4;
extern uint32_t DAT_145ad8138;
extern uint32_t DAT_145ad813c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_56()
{
    if ((DAT_145ad813c & 1) == 0) {
        DAT_145ad813c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80b4 & 1) == 0) {
            DAT_145ad80b4 |= 1;
            DAT_145ad80b0 = CombatObjectBase_GenerateClassType("CombatMagicCasterOffensive");
        }
        uint32_t value2 = DAT_145ad80b0;
        DAT_145ad8138 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8138;
}
}   // namespace f4m_141082550

// @f4 0x141082600
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterParalyze>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082610 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8120;
extern uint32_t DAT_145ad8124;
extern uint32_t DAT_145ad82f8;
extern uint32_t DAT_145ad82fc;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_57()
{
    if ((DAT_145ad82fc & 1) == 0) {
        DAT_145ad82fc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad8124 & 1) == 0) {
            DAT_145ad8124 |= 1;
            DAT_145ad8120 = CombatObjectBase_GenerateClassType("CombatMagicCasterParalyze");
        }
        uint32_t value2 = DAT_145ad8120;
        DAT_145ad82f8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82f8;
}
}   // namespace f4m_141082610

// @f4 0x1410826c0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterReanimate>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410826d0 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8118;
extern uint32_t DAT_145ad811c;
extern uint32_t DAT_145ad82d8;
extern uint32_t DAT_145ad82dc;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_58()
{
    if ((DAT_145ad82dc & 1) == 0) {
        DAT_145ad82dc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad811c & 1) == 0) {
            DAT_145ad811c |= 1;
            DAT_145ad8118 = CombatObjectBase_GenerateClassType("CombatMagicCasterReanimate");
        }
        uint32_t value2 = DAT_145ad8118;
        DAT_145ad82d8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82d8;
}
}   // namespace f4m_1410826d0

// @f4 0x141082780
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterRestore>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082790 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80c0;
extern uint32_t DAT_145ad80c4;
extern uint32_t DAT_145ad8178;
extern uint32_t DAT_145ad817c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_59()
{
    if ((DAT_145ad817c & 1) == 0) {
        DAT_145ad817c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80c4 & 1) == 0) {
            DAT_145ad80c4 |= 1;
            DAT_145ad80c0 = CombatObjectBase_GenerateClassType("CombatMagicCasterRestore");
        }
        uint32_t value2 = DAT_145ad80c0;
        DAT_145ad8178 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8178;
}
}   // namespace f4m_141082790

// @f4 0x141082840
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterScript>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082850 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8128;
extern uint32_t DAT_145ad812c;
extern uint32_t DAT_145ad8318;
extern uint32_t DAT_145ad831c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_60()
{
    if ((DAT_145ad831c & 1) == 0) {
        DAT_145ad831c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad812c & 1) == 0) {
            DAT_145ad812c |= 1;
            DAT_145ad8128 = CombatObjectBase_GenerateClassType("CombatMagicCasterScript");
        }
        uint32_t value2 = DAT_145ad8128;
        DAT_145ad8318 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8318;
}
}   // namespace f4m_141082850

// @f4 0x141082900
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterStagger>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082910 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80d0;
extern uint32_t DAT_145ad80d4;
extern uint32_t DAT_145ad81b8;
extern uint32_t DAT_145ad81bc;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_61()
{
    if ((DAT_145ad81bc & 1) == 0) {
        DAT_145ad81bc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80d4 & 1) == 0) {
            DAT_145ad80d4 |= 1;
            DAT_145ad80d0 = CombatObjectBase_GenerateClassType("CombatMagicCasterStagger");
        }
        uint32_t value2 = DAT_145ad80d0;
        DAT_145ad81b8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad81b8;
}
}   // namespace f4m_141082910

// @f4 0x1410829c0
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterSummon>::GetClassType   combatinventoryitem.h:451
namespace f4m_1410829d0 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80c8;
extern uint32_t DAT_145ad80cc;
extern uint32_t DAT_145ad8198;
extern uint32_t DAT_145ad819c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_62()
{
    if ((DAT_145ad819c & 1) == 0) {
        DAT_145ad819c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80cc & 1) == 0) {
            DAT_145ad80cc |= 1;
            DAT_145ad80c8 = CombatObjectBase_GenerateClassType("CombatMagicCasterSummon");
        }
        uint32_t value2 = DAT_145ad80c8;
        DAT_145ad8198 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8198;
}
}   // namespace f4m_1410829d0

// @f4 0x141082a80
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterTargetEffect>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082a90 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad8110;
extern uint32_t DAT_145ad8114;
extern uint32_t DAT_145ad82b8;
extern uint32_t DAT_145ad82bc;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_63()
{
    if ((DAT_145ad82bc & 1) == 0) {
        DAT_145ad82bc |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad8114 & 1) == 0) {
            DAT_145ad8114 |= 1;
            DAT_145ad8110 = CombatObjectBase_GenerateClassType("CombatMagicCasterTargetEffect");
        }
        uint32_t value2 = DAT_145ad8110;
        DAT_145ad82b8 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad82b8;
}
}   // namespace f4m_141082a90

// @f4 0x141082b40
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterWard>::GetClassType   combatinventoryitem.h:451
namespace f4m_141082b50 {
extern uint32_t DAT_145ad8098;
extern uint32_t DAT_145ad809c;
extern uint32_t DAT_145ad80b8;
extern uint32_t DAT_145ad80bc;
extern uint32_t DAT_145ad8158;
extern uint32_t DAT_145ad815c;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatInventoryItemMagicT_GetClassType_64()
{
    if ((DAT_145ad815c & 1) == 0) {
        DAT_145ad815c |= 1;
        if ((DAT_145ad809c & 1) == 0) {
            DAT_145ad809c |= 1;
            DAT_145ad8098 = CombatObjectBase_GenerateClassType("CombatInventoryItemStaff");
        }
        uint32_t value = DAT_145ad8098;
        if ((DAT_145ad80bc & 1) == 0) {
            DAT_145ad80bc |= 1;
            DAT_145ad80b8 = CombatObjectBase_GenerateClassType("CombatMagicCasterWard");
        }
        uint32_t value2 = DAT_145ad80b8;
        DAT_145ad8158 = CombatObjectBase_GenerateClassType("CombatInventoryItemMagicT") ^ value2 ^ value;
    }
    return DAT_145ad8158;
}
}   // namespace f4m_141082b50

// @f4 0x141083100
// CombatMagicEffectDataManager::GetEffectData   combatmagiccaster.h:79
namespace f4m_141083110 {
struct Member141083110 {
    uint64_t value;
};
struct Owner141083110 {
    uint8_t pad00[0x10];
    Member141083110 member;   // 0x10
};
void BSTScatterTableBase_GetAtImpl(Member141083110* member, void* const* item);

void CombatMagicEffectDataManager_GetEffectData(Owner141083110* owner, void* item)
{
    BSTScatterTableBase_GetAtImpl(&owner->member, &item);
}
}   // namespace f4m_141083110

// @f4 0x141083600
// CombatState::QAnticipatedThreatArray   combatstate.h:132
namespace f4m_141083610 {
// CombatState_QAnticipatedThreatArray: returns address of the sub-object at offset 0x80.
// src: reasoned â€” field-address return via a named trailing member.
struct Self141083610 {
    void* f00; void* f08; void* f10; void* f18; void* f20; void* f28; void* f30; void* f38;
    void* f40; void* f48; void* f50; void* f58; void* f60; void* f68; void* f70; void* f78;
    char value80;
};
void* CombatState_QAnticipatedThreatArray(Self141083610* self) { return &self->value80; }
}   // namespace f4m_141083610

// @f4 0x141083610
// CombatAimController::QCombatController   combataimcontroller.h:125
namespace f4m_141083620 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* CombatAimController_QCombatController(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_141083620

// @f4 0x141083620
// CombatInventoryItemMagic::QCost   combatinventoryitem.h:371
namespace f4m_141083630 {
struct Self141083630 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040;
    float value;
};

// src: reasoned - float accessor at offset 0x48
float CombatInventoryItemMagic_QCost(Self141083630* self)
{
    return self->value;
}
}   // namespace f4m_141083630

// @f4 0x141083630
// CombatInventoryItemMagic::QDuration   combatinventoryitem.h:367
namespace f4m_141083640 {
struct Obj {
    char m_pad[0x40];
    float m_value;
};

float CombatInventoryItemMagic_QDuration(Obj* self) { return self->m_value; }
}   // namespace f4m_141083640

// @f4 0x141083640
// CombatInventoryItemMagic::QEffect   combatinventoryitem.h:365
namespace f4m_141083650 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* CombatInventoryItemMagic_QEffect(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_141083650

// @f4 0x141083650
// CheckForHostileCasterFunctor::QHostileCaster   combatmagiccaster.cpp:988
namespace f4m_141083660 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
    uint8_t unk05;
};

unsigned int CheckForHostileCasterFunctor_QHostileCaster(UnkObject* self) {
    return self->unk05;
}
}   // namespace f4m_141083660

// @f4 0x1410836b0
// CombatMagicItemData::QMagic   combatmagiccaster.h:50
namespace f4m_1410836c0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* CombatMagicItemData_QMagic(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1410836c0

// @f4 0x1410836c0
// CombatInventoryItemMagic::QMagnitude   combatinventoryitem.h:369
namespace f4m_1410836d0 {
struct Obj {
    char m_pad[0x44];
    float m_value;
};

float CombatInventoryItemMagic_QMagnitude(Obj* self) { return self->m_value; }
}   // namespace f4m_1410836d0

// @f4 0x1410836d0
// CombatMagicItemData::QTarget   combatmagiccaster.h:49
namespace f4m_1410836e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* CombatMagicItemData_QTarget(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1410836e0

// @f4 0x1410836e0
// CombatState::QTargetDetected   combatstate.h:99
namespace f4m_1410836f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

unsigned int CombatState_QTargetDetected(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1410836f0

// @f4 0x141083700
// CombatThreat::QThreatRef   combatthreatmap.h:62
namespace f4m_141083710 {
struct Self141083710 {
    void* f00;
    void* f08;
    int f10;
    int value;
};

// src: reasoned - copies the field at 0x14 through an out pointer
int* CombatThreat_QThreatRef(Self141083710* self, int* out)
{
    *out = self->value;
    return out;
}
}   // namespace f4m_141083710

// @f4 0x141083b50
// CombatInventoryItemMagicT<CombatInventoryItemMagic,CombatMagicCasterRestore>::Unequip   combatinventoryitem.h:448
namespace f4m_141083b60 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey_f;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey_f to
// the event's target.
void CombatInventoryItemMagicT_Unequip_11(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->inner->source);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set(event->target, &MagicRestoreRestrictionTimerKey_f, &pair);
}
}   // namespace f4m_141083b60

// @f4 0x141083c90
// CombatInventoryItemMagicT<CombatInventoryItemPotion,CombatMagicCasterRestore>::Unequip   combatinventoryitem.h:448
namespace f4m_141083ca0 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey_f;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey_f to
// the event's target.
void CombatInventoryItemMagicT_Unequip_27(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->inner->source);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set(event->target, &MagicRestoreRestrictionTimerKey_f, &pair);
}
}   // namespace f4m_141083ca0

// @f4 0x141083dd0
// CombatInventoryItemMagicT<CombatInventoryItemScroll,CombatMagicCasterRestore>::Unequip   combatinventoryitem.h:448
namespace f4m_141083de0 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey_f;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey_f to
// the event's target.
void CombatInventoryItemMagicT_Unequip_43(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->inner->source);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set(event->target, &MagicRestoreRestrictionTimerKey_f, &pair);
}
}   // namespace f4m_141083de0

// @f4 0x141083f10
// CombatInventoryItemMagicT<CombatInventoryItemStaff,CombatMagicCasterRestore>::Unequip   combatinventoryitem.h:448
namespace f4m_141083f20 {
// src: reasoned layout from this function: the pair passed on (the fixed first value, then the computed one)
struct ComputedFloatPair {
    float first;    // 00
    float second;   // 04
};

// src: reasoned layout from this function: the inner object (the value source at +0xD8)
struct ComputedFloatInner {
    uint8_t unk00[0xd8];
    void* source;   // D8
};

// src: reasoned layout from this function: the middle object (the inner one at +0x10)
struct ComputedFloatMiddle {
    uint8_t unk00[0x10];
    ComputedFloatInner* inner;   // 10
};

// src: reasoned layout from this function: the owner (the middle object at +0x38)
struct ComputedFloatOwner {
    uint8_t unk00[0x38];
    ComputedFloatMiddle* middle;   // 38
};

// src: reasoned layout from this function: the second argument (the target at +0x58)
struct ComputedFloatEvent {
    uint8_t unk00[0x58];
    void* target;   // 58
};

float CombatAIFormulas_CalcRestoreRestrictTime(void* source);                                                // the computed value
void CombatBlackboard_Set(void* target, const void* key, ComputedFloatPair* pair);       // takes the keyed pair
extern float AITimer_fTimer;   // the fixed first value
extern uint8_t MagicRestoreRestrictionTimerKey_f;   // the key

// src: the function's name is not known. Passes {AITimer_fTimer, CombatAIFormulas_CalcRestoreRestrictTime(the owner's source)} under the key MagicRestoreRestrictionTimerKey_f to
// the event's target.
void CombatInventoryItemMagicT_Unequip_59(ComputedFloatOwner* owner, ComputedFloatEvent* event)
{
    float value = CombatAIFormulas_CalcRestoreRestrictTime(owner->middle->inner->source);
    ComputedFloatPair pair = { AITimer_fTimer, value };
    CombatBlackboard_Set(event->target, &MagicRestoreRestrictionTimerKey_f, &pair);
}
}   // namespace f4m_141083f20

// @f4 0x142ab9490
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142ab94a0 {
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
}   // namespace f4m_142ab94a0

// @f4 0x142ab94c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142ab94d0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142ab94d0

// @f4 0x142ab94d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab94e0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab94e0

// @f4 0x142ab94e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab94f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab94f0

// @f4 0x142ab94f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab9500 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab9500

// @f4 0x142ab9500
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab9510 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab9510

// @f4 0x142ab9510
// BSAttachTechniques::`dynamic initializer for 'AttachTechniqueM''   bsattachtechniques.h:86
namespace f4m_142ab9520 {
void atexit_f(void (*)());
void BSAttachTechniques_destroy_AttachTechniqueM();

void BSAttachTechniques_init_AttachTechniqueM()
{
    atexit_f(BSAttachTechniques_destroy_AttachTechniqueM);
}
}   // namespace f4m_142ab9520

// @f4 0x142ab9520
// `dynamic initializer for 'CombatMagicEffectDataArray''   combatmagiccaster.cpp:297
namespace f4m_142ab9530 {
struct Setting;
struct ActorValueInfo {
    void* dispatch;
    void* sourceFiles;
    unsigned flags;
    unsigned formId;
};
extern ActorValueInfo** BSTSingletonImplicit_QInstance();

struct CombatMagicRule {
    unsigned kind;
    unsigned formId;
    bool inverted;
    bool enabled;
    float scale;
    Setting* minimumCastTime;
    void (*evaluate)();
    void (*begin)();
    void (*end)();
};
extern CombatMagicRule CombatMagicEffectDataArray_f[];
extern Setting fCombatMagicOffensiveMinCastTime_f;  // fCombatMagicOffensiveMinCastTime
extern void GetEffectMagnitudeStandard_f();
extern void GetEffectScoreStandard_f();
extern void CreateMagicItem_8();
extern void GetEffectScoreDamageStaminaMagicka_f();
extern Setting fCombatMagicDefaultMinCastTime_f;  // fCombatMagicDefaultMinCastTime
extern void CreateMagicItem_13();
extern Setting fCombatMagicTargetEffectMinCastTime_f;  // fCombatMagicTargetEffectMinCastTime
extern void CreateMagicItem_5();
extern void CreateMagicItem_15();
extern void GetEffectMagnitudeCost_f();
extern void CreateMagicItem_12();
extern void GetEffectScoreScript_f();
extern Setting fCombatMagicParalyzeMinCastTime_f;  // fCombatMagicParalyzeMinCastTime
extern void CreateMagicItem_9();
extern void CreateMagicItem_11();
extern Setting fCombatMagicWardMinCastTime_f;  // fCombatMagicWardMinCastTime
extern void CreateMagicItem_16();
extern Setting fCombatMagicSummonMinCastTime_f;  // fCombatMagicSummonMinCastTime
extern void CreateMagicItem_14();
extern Setting fCombatMagicCloakMinCastTime_f;  // fCombatMagicCloakMinCastTime
extern void CreateMagicItem_4();
extern Setting fCombatMagicLightMinCastTime_f;  // fCombatMagicLightMinCastTime
extern void CreateMagicItem_7();
extern Setting fCombatMagicInvisibilityMinCastTime_f;  // fCombatMagicInvisibilityMinCastTime
extern void CreateMagicItem_6();
extern Setting fCombatMagicChameleonMinCastTime_f;  // fCombatMagicChameleonMinCastTime
extern void CreateMagicItem_3();
extern void CreateMagicItem_2();
extern Setting fCombatMagicReanimateMinCastTime_f;  // fCombatMagicReanimateMinCastTime
extern Setting fCombatMagicArmorMinCastTime_f;  // fCombatMagicArmorMinCastTime
extern void CreateMagicItem_f();
extern void CreateMagicItem_10();

void init_CombatMagicEffectDataArray() {
    CombatMagicEffectDataArray_f[0].formId = BSTSingletonImplicit_QInstance()[27]->formId;
    CombatMagicEffectDataArray_f[0].inverted = false;
    CombatMagicEffectDataArray_f[0].enabled = true;
    CombatMagicEffectDataArray_f[0].scale = 1.0f;
    CombatMagicEffectDataArray_f[0].minimumCastTime = &fCombatMagicOffensiveMinCastTime_f;
    CombatMagicEffectDataArray_f[0].evaluate = CreateMagicItem_8;
    CombatMagicEffectDataArray_f[0].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[0].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[1].kind = 0;
    CombatMagicEffectDataArray_f[1].formId = BSTSingletonImplicit_QInstance()[1]->formId;
    CombatMagicEffectDataArray_f[1].inverted = false;
    CombatMagicEffectDataArray_f[1].enabled = true;
    CombatMagicEffectDataArray_f[1].scale = 0.5f;
    CombatMagicEffectDataArray_f[1].minimumCastTime = &fCombatMagicOffensiveMinCastTime_f;
    CombatMagicEffectDataArray_f[1].evaluate = 0;
    CombatMagicEffectDataArray_f[1].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[1].end = GetEffectScoreDamageStaminaMagicka_f;

    CombatMagicEffectDataArray_f[2].kind = 0;
    CombatMagicEffectDataArray_f[2].formId = BSTSingletonImplicit_QInstance()[72]->formId;
    CombatMagicEffectDataArray_f[2].inverted = false;
    CombatMagicEffectDataArray_f[2].enabled = true;
    CombatMagicEffectDataArray_f[2].scale = 0.33f;
    CombatMagicEffectDataArray_f[2].minimumCastTime = &fCombatMagicOffensiveMinCastTime_f;
    CombatMagicEffectDataArray_f[2].evaluate = 0;
    CombatMagicEffectDataArray_f[2].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[2].end = GetEffectScoreDamageStaminaMagicka_f;

    CombatMagicEffectDataArray_f[3].kind = 0x21;
    CombatMagicEffectDataArray_f[3].formId = 0;
    CombatMagicEffectDataArray_f[3].inverted = false;
    CombatMagicEffectDataArray_f[3].enabled = true;
    CombatMagicEffectDataArray_f[3].scale = 1e+01f;
    CombatMagicEffectDataArray_f[3].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[3].evaluate = CreateMagicItem_13;
    CombatMagicEffectDataArray_f[3].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[3].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[4].kind = 0x21;
    CombatMagicEffectDataArray_f[4].formId = 0;
    CombatMagicEffectDataArray_f[4].inverted = true;
    CombatMagicEffectDataArray_f[4].enabled = true;
    CombatMagicEffectDataArray_f[4].scale = 1e+01f;
    CombatMagicEffectDataArray_f[4].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[4].evaluate = CreateMagicItem_13;
    CombatMagicEffectDataArray_f[4].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[4].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[5].kind = 9;
    CombatMagicEffectDataArray_f[5].formId = 0;
    CombatMagicEffectDataArray_f[5].inverted = false;
    CombatMagicEffectDataArray_f[5].enabled = true;
    CombatMagicEffectDataArray_f[5].scale = 1e+01f;
    CombatMagicEffectDataArray_f[5].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[5].evaluate = CreateMagicItem_5;
    CombatMagicEffectDataArray_f[5].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[5].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[6].kind = 0xa;
    CombatMagicEffectDataArray_f[6].formId = 0;
    CombatMagicEffectDataArray_f[6].inverted = false;
    CombatMagicEffectDataArray_f[6].enabled = true;
    CombatMagicEffectDataArray_f[6].scale = 1e+01f;
    CombatMagicEffectDataArray_f[6].minimumCastTime = &fCombatMagicTargetEffectMinCastTime_f;
    CombatMagicEffectDataArray_f[6].evaluate = CreateMagicItem_15;
    CombatMagicEffectDataArray_f[6].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[6].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[7].kind = 0x2a;
    CombatMagicEffectDataArray_f[7].formId = BSTSingletonImplicit_QInstance()[19]->formId;
    CombatMagicEffectDataArray_f[7].inverted = false;
    CombatMagicEffectDataArray_f[7].enabled = true;
    CombatMagicEffectDataArray_f[7].scale = 5.0f;
    CombatMagicEffectDataArray_f[7].minimumCastTime = &fCombatMagicTargetEffectMinCastTime_f;
    CombatMagicEffectDataArray_f[7].evaluate = CreateMagicItem_15;
    CombatMagicEffectDataArray_f[7].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[7].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[8].kind = 0x18;
    CombatMagicEffectDataArray_f[8].formId = BSTSingletonImplicit_QInstance()[19]->formId;
    CombatMagicEffectDataArray_f[8].inverted = false;
    CombatMagicEffectDataArray_f[8].enabled = true;
    CombatMagicEffectDataArray_f[8].scale = 3.0f;
    CombatMagicEffectDataArray_f[8].minimumCastTime = &fCombatMagicTargetEffectMinCastTime_f;
    CombatMagicEffectDataArray_f[8].evaluate = CreateMagicItem_15;
    CombatMagicEffectDataArray_f[8].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[8].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[9].kind = 0x15;
    CombatMagicEffectDataArray_f[9].formId = BSTSingletonImplicit_QInstance()[100]->formId;
    CombatMagicEffectDataArray_f[9].inverted = false;
    CombatMagicEffectDataArray_f[9].enabled = true;
    CombatMagicEffectDataArray_f[9].scale = 2e+01f;
    CombatMagicEffectDataArray_f[9].minimumCastTime = &fCombatMagicParalyzeMinCastTime_f;
    CombatMagicEffectDataArray_f[9].evaluate = CreateMagicItem_9;
    CombatMagicEffectDataArray_f[9].begin = GetEffectMagnitudeCost_f;
    CombatMagicEffectDataArray_f[9].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[10].kind = 1;
    CombatMagicEffectDataArray_f[10].formId = 0;
    CombatMagicEffectDataArray_f[10].inverted = false;
    CombatMagicEffectDataArray_f[10].enabled = true;
    CombatMagicEffectDataArray_f[10].scale = 1.0f;
    CombatMagicEffectDataArray_f[10].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[10].evaluate = CreateMagicItem_12;
    CombatMagicEffectDataArray_f[10].begin = GetEffectMagnitudeCost_f;
    CombatMagicEffectDataArray_f[10].end = GetEffectScoreScript_f;

    CombatMagicEffectDataArray_f[11].kind = 0;
    CombatMagicEffectDataArray_f[11].formId = BSTSingletonImplicit_QInstance()[27]->formId;
    CombatMagicEffectDataArray_f[11].inverted = true;
    CombatMagicEffectDataArray_f[11].enabled = false;
    CombatMagicEffectDataArray_f[11].scale = 1.0f;
    CombatMagicEffectDataArray_f[11].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[11].evaluate = CreateMagicItem_11;
    CombatMagicEffectDataArray_f[11].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[11].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[12].kind = 0;
    CombatMagicEffectDataArray_f[12].formId = BSTSingletonImplicit_QInstance()[1]->formId;
    CombatMagicEffectDataArray_f[12].inverted = true;
    CombatMagicEffectDataArray_f[12].enabled = false;
    CombatMagicEffectDataArray_f[12].scale = 0.33f;
    CombatMagicEffectDataArray_f[12].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[12].evaluate = CreateMagicItem_11;
    CombatMagicEffectDataArray_f[12].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[12].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[13].kind = 0;
    CombatMagicEffectDataArray_f[13].formId = BSTSingletonImplicit_QInstance()[72]->formId;
    CombatMagicEffectDataArray_f[13].inverted = true;
    CombatMagicEffectDataArray_f[13].enabled = false;
    CombatMagicEffectDataArray_f[13].scale = 0.1f;
    CombatMagicEffectDataArray_f[13].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[13].evaluate = 0;
    CombatMagicEffectDataArray_f[13].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[13].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[14].kind = 0;
    CombatMagicEffectDataArray_f[14].formId = BSTSingletonImplicit_QInstance()[78]->formId;
    CombatMagicEffectDataArray_f[14].inverted = true;
    CombatMagicEffectDataArray_f[14].enabled = false;
    CombatMagicEffectDataArray_f[14].scale = 1.0f;
    CombatMagicEffectDataArray_f[14].minimumCastTime = &fCombatMagicWardMinCastTime_f;
    CombatMagicEffectDataArray_f[14].evaluate = CreateMagicItem_16;
    CombatMagicEffectDataArray_f[14].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[14].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[15].kind = 0x1f;
    CombatMagicEffectDataArray_f[15].formId = BSTSingletonImplicit_QInstance()[27]->formId;
    CombatMagicEffectDataArray_f[15].inverted = true;
    CombatMagicEffectDataArray_f[15].enabled = false;
    CombatMagicEffectDataArray_f[15].scale = 1.0f;
    CombatMagicEffectDataArray_f[15].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[15].evaluate = CreateMagicItem_11;
    CombatMagicEffectDataArray_f[15].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[15].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[16].kind = 0x12;
    CombatMagicEffectDataArray_f[16].formId = 0;
    CombatMagicEffectDataArray_f[16].inverted = true;
    CombatMagicEffectDataArray_f[16].enabled = false;
    CombatMagicEffectDataArray_f[16].scale = 1.0f;
    CombatMagicEffectDataArray_f[16].minimumCastTime = &fCombatMagicSummonMinCastTime_f;
    CombatMagicEffectDataArray_f[16].evaluate = CreateMagicItem_14;
    CombatMagicEffectDataArray_f[16].begin = GetEffectMagnitudeCost_f;
    CombatMagicEffectDataArray_f[16].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[17].kind = 0x12;
    CombatMagicEffectDataArray_f[17].formId = 0;
    CombatMagicEffectDataArray_f[17].inverted = false;
    CombatMagicEffectDataArray_f[17].enabled = false;
    CombatMagicEffectDataArray_f[17].scale = 1.0f;
    CombatMagicEffectDataArray_f[17].minimumCastTime = &fCombatMagicSummonMinCastTime_f;
    CombatMagicEffectDataArray_f[17].evaluate = CreateMagicItem_14;
    CombatMagicEffectDataArray_f[17].begin = GetEffectMagnitudeCost_f;
    CombatMagicEffectDataArray_f[17].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[18].kind = 0x23;
    CombatMagicEffectDataArray_f[18].formId = 0;
    CombatMagicEffectDataArray_f[18].inverted = true;
    CombatMagicEffectDataArray_f[18].enabled = false;
    CombatMagicEffectDataArray_f[18].scale = 1.0f;
    CombatMagicEffectDataArray_f[18].minimumCastTime = &fCombatMagicCloakMinCastTime_f;
    CombatMagicEffectDataArray_f[18].evaluate = CreateMagicItem_4;
    CombatMagicEffectDataArray_f[18].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[18].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[19].kind = 0xc;
    CombatMagicEffectDataArray_f[19].formId = 0;
    CombatMagicEffectDataArray_f[19].inverted = true;
    CombatMagicEffectDataArray_f[19].enabled = false;
    CombatMagicEffectDataArray_f[19].scale = 1.0f;
    CombatMagicEffectDataArray_f[19].minimumCastTime = &fCombatMagicLightMinCastTime_f;
    CombatMagicEffectDataArray_f[19].evaluate = CreateMagicItem_7;
    CombatMagicEffectDataArray_f[19].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[19].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[20].kind = 0xb;
    CombatMagicEffectDataArray_f[20].formId = BSTSingletonImplicit_QInstance()[33]->formId;
    CombatMagicEffectDataArray_f[20].inverted = true;
    CombatMagicEffectDataArray_f[20].enabled = false;
    CombatMagicEffectDataArray_f[20].scale = 1.0f;
    CombatMagicEffectDataArray_f[20].minimumCastTime = &fCombatMagicInvisibilityMinCastTime_f;
    CombatMagicEffectDataArray_f[20].evaluate = CreateMagicItem_6;
    CombatMagicEffectDataArray_f[20].begin = GetEffectMagnitudeCost_f;
    CombatMagicEffectDataArray_f[20].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[21].kind = 0x31;
    CombatMagicEffectDataArray_f[21].formId = BSTSingletonImplicit_QInstance()[33]->formId;
    CombatMagicEffectDataArray_f[21].inverted = true;
    CombatMagicEffectDataArray_f[21].enabled = false;
    CombatMagicEffectDataArray_f[21].scale = 1.0f;
    CombatMagicEffectDataArray_f[21].minimumCastTime = &fCombatMagicChameleonMinCastTime_f;
    CombatMagicEffectDataArray_f[21].evaluate = CreateMagicItem_3;
    CombatMagicEffectDataArray_f[21].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[21].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[22].kind = 0x11;
    CombatMagicEffectDataArray_f[22].formId = 0;
    CombatMagicEffectDataArray_f[22].inverted = true;
    CombatMagicEffectDataArray_f[22].enabled = false;
    CombatMagicEffectDataArray_f[22].scale = 1.0f;
    CombatMagicEffectDataArray_f[22].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[22].evaluate = CreateMagicItem_2;
    CombatMagicEffectDataArray_f[22].begin = GetEffectMagnitudeCost_f;
    CombatMagicEffectDataArray_f[22].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[23].kind = 0;
    CombatMagicEffectDataArray_f[23].formId = BSTSingletonImplicit_QInstance()[21]->formId;
    CombatMagicEffectDataArray_f[23].inverted = true;
    CombatMagicEffectDataArray_f[23].enabled = false;
    CombatMagicEffectDataArray_f[23].scale = 1.0f;
    CombatMagicEffectDataArray_f[23].minimumCastTime = &fCombatMagicArmorMinCastTime_f;
    CombatMagicEffectDataArray_f[23].evaluate = CreateMagicItem_f;
    CombatMagicEffectDataArray_f[23].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[23].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[24].kind = 0x16;
    CombatMagicEffectDataArray_f[24].formId = 0;
    CombatMagicEffectDataArray_f[24].inverted = false;
    CombatMagicEffectDataArray_f[24].enabled = false;
    CombatMagicEffectDataArray_f[24].scale = 1e+01f;
    CombatMagicEffectDataArray_f[24].minimumCastTime = &fCombatMagicReanimateMinCastTime_f;
    CombatMagicEffectDataArray_f[24].evaluate = CreateMagicItem_10;
    CombatMagicEffectDataArray_f[24].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[24].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[25].kind = 0x2f;
    CombatMagicEffectDataArray_f[25].formId = 0;
    CombatMagicEffectDataArray_f[25].inverted = true;
    CombatMagicEffectDataArray_f[25].enabled = false;
    CombatMagicEffectDataArray_f[25].scale = 1e+01f;
    CombatMagicEffectDataArray_f[25].minimumCastTime = &fCombatMagicReanimateMinCastTime_f;
    CombatMagicEffectDataArray_f[25].evaluate = CreateMagicItem_10;
    CombatMagicEffectDataArray_f[25].begin = GetEffectMagnitudeStandard_f;
    CombatMagicEffectDataArray_f[25].end = GetEffectScoreStandard_f;

    CombatMagicEffectDataArray_f[26].kind = 1;
    CombatMagicEffectDataArray_f[26].formId = 0;
    CombatMagicEffectDataArray_f[26].inverted = true;
    CombatMagicEffectDataArray_f[26].enabled = false;
    CombatMagicEffectDataArray_f[26].scale = 1.0f;
    CombatMagicEffectDataArray_f[26].minimumCastTime = &fCombatMagicDefaultMinCastTime_f;
    CombatMagicEffectDataArray_f[26].evaluate = CreateMagicItem_12;
    CombatMagicEffectDataArray_f[26].begin = GetEffectMagnitudeCost_f;
    CombatMagicEffectDataArray_f[26].end = GetEffectScoreScript_f;

}
}   // namespace f4m_142ab9530

// @f4 0x142ab9df0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab9e00 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab9e00

// @f4 0x142ab9e00
// `dynamic initializer for 'MagicDisarmRestrictionTimerKey''   combatmagiccaster.cpp:1471
namespace f4m_142ab9e10 {

extern char DAT_142d60c20;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicDisarmRestrictionTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_MagicDisarmRestrictionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicDisarmRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicDisarmRestrictionTimerKey_f, &DAT_142d60c20);
    MagicDisarmRestrictionTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &MagicDisarmRestrictionTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_MagicDisarmRestrictionTimerKey);
}

}   // namespace f4m_142ab9e10

// @f4 0x142ab9e80
// `dynamic initializer for 'MagicParalyzeRestrictionTimerKey''   combatmagiccaster.cpp:2180
namespace f4m_142ab9e90 {

extern char DAT_142d60c60;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicParalyzeRestrictionTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_MagicParalyzeRestrictionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicParalyzeRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicParalyzeRestrictionTimerKey_f, &DAT_142d60c60);
    MagicParalyzeRestrictionTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &MagicParalyzeRestrictionTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_MagicParalyzeRestrictionTimerKey);
}

}   // namespace f4m_142ab9e90

// @f4 0x142ab9f00
// `dynamic initializer for 'MagicReanimateRestrictionTimerKey''   combatmagiccaster.cpp:1979
namespace f4m_142ab9f10 {

extern char DAT_142d60c40;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicReanimateRestrictionTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_MagicReanimateRestrictionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicReanimateRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicReanimateRestrictionTimerKey_f, &DAT_142d60c40);
    MagicReanimateRestrictionTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &MagicReanimateRestrictionTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_MagicReanimateRestrictionTimerKey);
}

}   // namespace f4m_142ab9f10

// @f4 0x142ab9f80
// `dynamic initializer for 'MagicRestoreRestrictionTimerKey''   combatmagiccaster.cpp:1137
namespace f4m_142ab9f90 {

extern char DAT_142d60bc0;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicRestoreRestrictionTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_MagicRestoreRestrictionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicRestoreRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicRestoreRestrictionTimerKey_f, &DAT_142d60bc0);
    MagicRestoreRestrictionTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &MagicRestoreRestrictionTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_MagicRestoreRestrictionTimerKey);
}

}   // namespace f4m_142ab9f90

// @f4 0x142aba000
// `dynamic initializer for 'MagicScriptRestrictionTimerKey''   combatmagiccaster.cpp:2247
namespace f4m_142aba010 {
extern char DAT_142d60c80;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicScriptRestrictionTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_MagicScriptRestrictionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicScriptRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicScriptRestrictionTimerKey_f, &DAT_142d60c80);
    MagicScriptRestrictionTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &MagicScriptRestrictionTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_MagicScriptRestrictionTimerKey);
}
}   // namespace f4m_142aba010

// @f4 0x142aba080
// `dynamic initializer for 'MagicStaggerRestrictionTimerKey''   combatmagiccaster.cpp:1403
namespace f4m_142aba090 {
extern char DAT_142d60c00;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicStaggerRestrictionTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_MagicStaggerRestrictionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicStaggerRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicStaggerRestrictionTimerKey_f, &DAT_142d60c00);
    MagicStaggerRestrictionTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &MagicStaggerRestrictionTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_MagicStaggerRestrictionTimerKey);
}
}   // namespace f4m_142aba090

// @f4 0x142aba100
// `dynamic initializer for 'MagicSummonRestrictionTimerKey''   combatmagiccaster.cpp:1330
namespace f4m_142aba110 {
extern char DAT_142d60be0;

struct KeyObject {
    void* vtable;
};

extern KeyObject MagicSummonRestrictionTimerKey_f;
extern char DAT_142d10218;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_QInstance_3();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void destroy_MagicSummonRestrictionTimerKey();
int atexit_f(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_MagicSummonRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&MagicSummonRestrictionTimerKey_f, &DAT_142d60be0);
    MagicSummonRestrictionTimerKey_f.vtable = &DAT_142d10218;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_QInstance_3();
    CombatBlackboardManager_AddMember(manager, &MagicSummonRestrictionTimerKey_f);
    etMemContextS = saved;
    return atexit_f(destroy_MagicSummonRestrictionTimerKey);
}
}   // namespace f4m_142aba110

// @f4 0x142aba180
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142aba190 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142aba190

// @f4 0x142aba1a0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142aba1b0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142aba1b0

// @f4 0x142aba1c0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142aba1d0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142aba1d0

// @f4 0x142aba1e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142aba1f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142aba1f0

// @f4 0x142aba200
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142aba210 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142aba210

// @f4 0x142aba220
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterArmor''   combatmagiccaster.cpp:111
namespace f4m_142aba230 {
struct GlobalObject;
extern GlobalObject DAT_145ad7a20;
void AutoRegisterCombatMagicCaster_ctor(GlobalObject* object);
void destroy_registerCombatMagicCasterArmor();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterArmor()
{
    AutoRegisterCombatMagicCaster_ctor(&DAT_145ad7a20);
    return atexit_f(destroy_registerCombatMagicCasterArmor);
}
}   // namespace f4m_142aba230

// @f4 0x142aba240
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterBoundItem''   combatmagiccaster.cpp:110
namespace f4m_142aba250 {
struct GlobalObject;
extern GlobalObject DAT_145ad79f8;
void AutoRegisterCombatMagicCaster_ctor_2(GlobalObject* object);
void destroy_registerCombatMagicCasterBoundItem();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterBoundItem()
{
    AutoRegisterCombatMagicCaster_ctor_2(&DAT_145ad79f8);
    return atexit_f(destroy_registerCombatMagicCasterBoundItem);
}
}   // namespace f4m_142aba250

// @f4 0x142aba260
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterChameleon''   combatmagiccaster.cpp:109
namespace f4m_142aba270 {
struct GlobalObject;
extern GlobalObject DAT_145ad79d0;
void AutoRegisterCombatMagicCaster_ctor_3(GlobalObject* object);
void destroy_registerCombatMagicCasterChameleon();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterChameleon()
{
    AutoRegisterCombatMagicCaster_ctor_3(&DAT_145ad79d0);
    return atexit_f(destroy_registerCombatMagicCasterChameleon);
}
}   // namespace f4m_142aba270

// @f4 0x142aba280
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterCloak''   combatmagiccaster.cpp:106
namespace f4m_142aba290 {
struct GlobalObject;
extern GlobalObject DAT_145ad7958;
void AutoRegisterCombatMagicCaster_ctor_4(GlobalObject* object);
void destroy_registerCombatMagicCasterCloak();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterCloak()
{
    AutoRegisterCombatMagicCaster_ctor_4(&DAT_145ad7958);
    return atexit_f(destroy_registerCombatMagicCasterCloak);
}
}   // namespace f4m_142aba290

// @f4 0x142aba2a0
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterDisarm''   combatmagiccaster.cpp:105
namespace f4m_142aba2b0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7930;
void AutoRegisterCombatMagicCaster_ctor_5(GlobalObject* object);
void destroy_registerCombatMagicCasterDisarm();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterDisarm()
{
    AutoRegisterCombatMagicCaster_ctor_5(&DAT_145ad7930);
    return atexit_f(destroy_registerCombatMagicCasterDisarm);
}
}   // namespace f4m_142aba2b0

// @f4 0x142aba2c0
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterInvisibility''   combatmagiccaster.cpp:108
namespace f4m_142aba2d0 {
struct GlobalObject;
extern GlobalObject DAT_145ad79a8;
void AutoRegisterCombatMagicCaster_ctor_6(GlobalObject* object);
void destroy_registerCombatMagicCasterInvisibility();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterInvisibility()
{
    AutoRegisterCombatMagicCaster_ctor_6(&DAT_145ad79a8);
    return atexit_f(destroy_registerCombatMagicCasterInvisibility);
}
}   // namespace f4m_142aba2d0

// @f4 0x142aba2e0
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterLight''   combatmagiccaster.cpp:107
namespace f4m_142aba2f0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7980;
void AutoRegisterCombatMagicCaster_ctor_7(GlobalObject* object);
void destroy_registerCombatMagicCasterLight();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterLight()
{
    AutoRegisterCombatMagicCaster_ctor_7(&DAT_145ad7980);
    return atexit_f(destroy_registerCombatMagicCasterLight);
}
}   // namespace f4m_142aba2f0

// @f4 0x142aba300
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterOffensive''   combatmagiccaster.cpp:100
namespace f4m_142aba310 {
struct GlobalObject;
extern GlobalObject DAT_145ad7868;
void AutoRegisterCombatMagicCaster_ctor_8(GlobalObject* object);
void destroy_registerCombatMagicCasterOffensive();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterOffensive()
{
    AutoRegisterCombatMagicCaster_ctor_8(&DAT_145ad7868);
    return atexit_f(destroy_registerCombatMagicCasterOffensive);
}
}   // namespace f4m_142aba310

// @f4 0x142aba320
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterParalyze''   combatmagiccaster.cpp:114
namespace f4m_142aba330 {
struct GlobalObject;
extern GlobalObject DAT_145ad7a98;
void AutoRegisterCombatMagicCaster_ctor_9(GlobalObject* object);
void destroy_registerCombatMagicCasterParalyze();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterParalyze()
{
    AutoRegisterCombatMagicCaster_ctor_9(&DAT_145ad7a98);
    return atexit_f(destroy_registerCombatMagicCasterParalyze);
}
}   // namespace f4m_142aba330

// @f4 0x142aba340
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterReanimate''   combatmagiccaster.cpp:113
namespace f4m_142aba350 {
struct GlobalObject;
extern GlobalObject DAT_145ad7a70;
void AutoRegisterCombatMagicCaster_ctor_10(GlobalObject* object);
void destroy_registerCombatMagicCasterReanimate();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterReanimate()
{
    AutoRegisterCombatMagicCaster_ctor_10(&DAT_145ad7a70);
    return atexit_f(destroy_registerCombatMagicCasterReanimate);
}
}   // namespace f4m_142aba350

// @f4 0x142aba360
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterRestore''   combatmagiccaster.cpp:102
namespace f4m_142aba370 {
struct GlobalObject;
extern GlobalObject DAT_145ad78b8;
void AutoRegisterCombatMagicCaster_ctor_11(GlobalObject* object);
void destroy_registerCombatMagicCasterRestore();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterRestore()
{
    AutoRegisterCombatMagicCaster_ctor_11(&DAT_145ad78b8);
    return atexit_f(destroy_registerCombatMagicCasterRestore);
}
}   // namespace f4m_142aba370

// @f4 0x142aba380
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterScript''   combatmagiccaster.cpp:115
namespace f4m_142aba390 {
struct GlobalObject;
extern GlobalObject DAT_145ad7ac0;
void AutoRegisterCombatMagicCaster_ctor_12(GlobalObject* object);
void destroy_registerCombatMagicCasterScript();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterScript()
{
    AutoRegisterCombatMagicCaster_ctor_12(&DAT_145ad7ac0);
    return atexit_f(destroy_registerCombatMagicCasterScript);
}
}   // namespace f4m_142aba390

// @f4 0x142aba3a0
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterStagger''   combatmagiccaster.cpp:104
namespace f4m_142aba3b0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7908;
void AutoRegisterCombatMagicCaster_ctor_13(GlobalObject* object);
void destroy_registerCombatMagicCasterStagger();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterStagger()
{
    AutoRegisterCombatMagicCaster_ctor_13(&DAT_145ad7908);
    return atexit_f(destroy_registerCombatMagicCasterStagger);
}
}   // namespace f4m_142aba3b0

// @f4 0x142aba3c0
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterSummon''   combatmagiccaster.cpp:103
namespace f4m_142aba3d0 {
struct GlobalObject;
extern GlobalObject DAT_145ad78e0;
void AutoRegisterCombatMagicCaster_ctor_14(GlobalObject* object);
void destroy_registerCombatMagicCasterSummon();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterSummon()
{
    AutoRegisterCombatMagicCaster_ctor_14(&DAT_145ad78e0);
    return atexit_f(destroy_registerCombatMagicCasterSummon);
}
}   // namespace f4m_142aba3d0

// @f4 0x142aba3e0
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterTargetEffect''   combatmagiccaster.cpp:112
namespace f4m_142aba3f0 {
struct GlobalObject;
extern GlobalObject DAT_145ad7a48;
void AutoRegisterCombatMagicCaster_ctor_15(GlobalObject* object);
void destroy_registerCombatMagicCasterTargetEffect();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterTargetEffect()
{
    AutoRegisterCombatMagicCaster_ctor_15(&DAT_145ad7a48);
    return atexit_f(destroy_registerCombatMagicCasterTargetEffect);
}
}   // namespace f4m_142aba3f0

// @f4 0x142aba400
// `anonymous namespace'::`dynamic initializer for 'registerCombatMagicCasterWard''   combatmagiccaster.cpp:101
namespace f4m_142aba410 {
struct GlobalObject;
extern GlobalObject DAT_145ad7890;
void AutoRegisterCombatMagicCaster_ctor_16(GlobalObject* object);
void destroy_registerCombatMagicCasterWard();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatMagicCasterWard()
{
    AutoRegisterCombatMagicCaster_ctor_16(&DAT_145ad7890);
    return atexit_f(destroy_registerCombatMagicCasterWard);
}
}   // namespace f4m_142aba410

// @f4 0x142aba420
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142aba430 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145ad7b74;
extern float DAT_145ad7b78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145ad7b74 = fBS2HkScaleSC_f;
	DAT_145ad7b78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142aba430

// @f4 0x142aba450
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142aba460 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145ad7b64;
extern float DAT_145ad7b68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145ad7b64 = fHk2BSScaleSC;
	DAT_145ad7b68 = fHk2BSScaleSC;
}
}   // namespace f4m_142aba460

// @f4 0x142bea6c0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bea6d0 {
// A reference-counted object whose low 10 count bits hold the references.
struct HandleRefObject142be {
    virtual void Unused0();
    virtual void DeleteThis();
    long refCount;
};

struct HandleEntry142be {
    HandleRefObject142be* object;
    uint64_t handleBits;
};

extern HandleEntry142be DAT_1438cd038[0x200000];

// src: reasoned name (exit-time destructor releasing every object of a 0x200000-entry handle array)
void destroy_HandleEntries()
{
    int i = 0x1fffff;
    HandleEntry142be* entry = &DAT_1438cd038[0x200000];
    for (; i >= 0; --i) {
        --entry;
        HandleRefObject142be* object = entry->object;
        if (object && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
            object->DeleteThis();
    }
}
}   // namespace f4m_142bea6d0

// @f4 0x142bea720
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bea730 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bea730

// @f4 0x142bea730
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bea740 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bea740

// @f4 0x142bea740
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bea750 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bea750

// @f4 0x142bea750
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bea760 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bea760

// @f4 0x142bea760
// BSAttachTechniques::`dynamic atexit destructor for 'AttachTechniqueM''
namespace f4m_142bea770 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_1437b9b48;
void BSTScatterTableBase_dtor_2(void *object);

void BSAttachTechniques_destroy_AttachTechniqueM() { BSTScatterTableBase_dtor_2(&DAT_1437b9b48); }
}   // namespace f4m_142bea770

// @f4 0x142bea770
// `dynamic atexit destructor for 'MagicDisarmRestrictionTimerKey''
namespace f4m_142bea780 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicDisarmRestrictionTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_MagicDisarmRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicDisarmRestrictionTimerKey_f); }
}   // namespace f4m_142bea780

// @f4 0x142bea780
// `dynamic atexit destructor for 'MagicParalyzeRestrictionTimerKey''
namespace f4m_142bea790 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicParalyzeRestrictionTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_MagicParalyzeRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicParalyzeRestrictionTimerKey_f); }
}   // namespace f4m_142bea790

// @f4 0x142bea790
// `dynamic atexit destructor for 'MagicReanimateRestrictionTimerKey''
namespace f4m_142bea7a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicReanimateRestrictionTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_MagicReanimateRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicReanimateRestrictionTimerKey_f); }
}   // namespace f4m_142bea7a0

// @f4 0x142bea7a0
// `dynamic atexit destructor for 'MagicRestoreRestrictionTimerKey''
namespace f4m_142bea7b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicRestoreRestrictionTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_MagicRestoreRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicRestoreRestrictionTimerKey_f); }
}   // namespace f4m_142bea7b0

// @f4 0x142bea7b0
// `dynamic atexit destructor for 'MagicScriptRestrictionTimerKey''
namespace f4m_142bea7c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicScriptRestrictionTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_MagicScriptRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicScriptRestrictionTimerKey_f); }
}   // namespace f4m_142bea7c0

// @f4 0x142bea7c0
// `dynamic atexit destructor for 'MagicStaggerRestrictionTimerKey''
namespace f4m_142bea7d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicStaggerRestrictionTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_MagicStaggerRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicStaggerRestrictionTimerKey_f); }
}   // namespace f4m_142bea7d0

// @f4 0x142bea7d0
// `dynamic atexit destructor for 'MagicSummonRestrictionTimerKey''
namespace f4m_142bea7e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MagicSummonRestrictionTimerKey_f;
void CombatBlackboardMemberBase_dtor(void *object);

void destroy_MagicSummonRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&MagicSummonRestrictionTimerKey_f); }
}   // namespace f4m_142bea7e0

// @f4 0x142bea7e0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterArmor''
namespace f4m_142bea7f0 {
class CombatObjectBase;

// Creates objects of one kind for a factory.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

// Objects that register combat path and creator types while the program starts.
struct CreatorRegistrations
{
    IBSTCreator<CombatObjectBase> creator0;
    IBSTCreator<CombatObjectBase> creator1;
    IBSTCreator<CombatObjectBase> creator2;
    IBSTCreator<CombatObjectBase> creator3;
    IBSTCreator<CombatObjectBase> creator4;
};
extern CreatorRegistrations DAT_145ad7a20;

// Exit-time destructor of the registrations: the last one is destroyed first.
void destroy_registerCombatMagicCasterArmor()
{
    DAT_145ad7a20.~CreatorRegistrations();
}
}   // namespace f4m_142bea7f0

// @f4 0x142bea810
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterBoundItem''
namespace f4m_142bea820 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad79f8;
extern void* DAT_145ad7a00;
extern void* DAT_145ad7a08;
extern void* DAT_145ad7a10;
extern void* DAT_145ad7a18;

void* destroy_registerCombatMagicCasterBoundItem()
{
    DAT_145ad7a18 = DAT_142d096b8;
    DAT_145ad7a10 = DAT_142d096b8;
    DAT_145ad7a08 = DAT_142d096b8;
    DAT_145ad7a00 = DAT_142d096b8;
    DAT_145ad79f8 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea820

// @f4 0x142bea840
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterChameleon''
namespace f4m_142bea850 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad79d0;
extern void* DAT_145ad79d8;
extern void* DAT_145ad79e0;
extern void* DAT_145ad79e8;
extern void* DAT_145ad79f0;

void* destroy_registerCombatMagicCasterChameleon()
{
    DAT_145ad79f0 = DAT_142d096b8;
    DAT_145ad79e8 = DAT_142d096b8;
    DAT_145ad79e0 = DAT_142d096b8;
    DAT_145ad79d8 = DAT_142d096b8;
    DAT_145ad79d0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea850

// @f4 0x142bea870
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterCloak''
namespace f4m_142bea880 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7958;
extern void* DAT_145ad7960;
extern void* DAT_145ad7968;
extern void* DAT_145ad7970;
extern void* DAT_145ad7978;

void* destroy_registerCombatMagicCasterCloak()
{
    DAT_145ad7978 = DAT_142d096b8;
    DAT_145ad7970 = DAT_142d096b8;
    DAT_145ad7968 = DAT_142d096b8;
    DAT_145ad7960 = DAT_142d096b8;
    DAT_145ad7958 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea880

// @f4 0x142bea8a0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterDisarm''
namespace f4m_142bea8b0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7930;
extern void* DAT_145ad7938;
extern void* DAT_145ad7940;
extern void* DAT_145ad7948;
extern void* DAT_145ad7950;

void* destroy_registerCombatMagicCasterDisarm()
{
    DAT_145ad7950 = DAT_142d096b8;
    DAT_145ad7948 = DAT_142d096b8;
    DAT_145ad7940 = DAT_142d096b8;
    DAT_145ad7938 = DAT_142d096b8;
    DAT_145ad7930 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea8b0

// @f4 0x142bea8d0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterInvisibility''
namespace f4m_142bea8e0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad79a8;
extern void* DAT_145ad79b0;
extern void* DAT_145ad79b8;
extern void* DAT_145ad79c0;
extern void* DAT_145ad79c8;

void* destroy_registerCombatMagicCasterInvisibility()
{
    DAT_145ad79c8 = DAT_142d096b8;
    DAT_145ad79c0 = DAT_142d096b8;
    DAT_145ad79b8 = DAT_142d096b8;
    DAT_145ad79b0 = DAT_142d096b8;
    DAT_145ad79a8 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea8e0

// @f4 0x142bea900
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterLight''
namespace f4m_142bea910 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7980;
extern void* DAT_145ad7988;
extern void* DAT_145ad7990;
extern void* DAT_145ad7998;
extern void* DAT_145ad79a0;

void* destroy_registerCombatMagicCasterLight()
{
    DAT_145ad79a0 = DAT_142d096b8;
    DAT_145ad7998 = DAT_142d096b8;
    DAT_145ad7990 = DAT_142d096b8;
    DAT_145ad7988 = DAT_142d096b8;
    DAT_145ad7980 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea910

// @f4 0x142bea930
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterOffensive''
namespace f4m_142bea940 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7868;
extern void* DAT_145ad7870;
extern void* DAT_145ad7878;
extern void* DAT_145ad7880;
extern void* DAT_145ad7888;

void* destroy_registerCombatMagicCasterOffensive()
{
    DAT_145ad7888 = DAT_142d096b8;
    DAT_145ad7880 = DAT_142d096b8;
    DAT_145ad7878 = DAT_142d096b8;
    DAT_145ad7870 = DAT_142d096b8;
    DAT_145ad7868 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea940

// @f4 0x142bea960
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterParalyze''
namespace f4m_142bea970 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7a98;
extern void* DAT_145ad7aa0;
extern void* DAT_145ad7aa8;
extern void* DAT_145ad7ab0;
extern void* DAT_145ad7ab8;

void* destroy_registerCombatMagicCasterParalyze()
{
    DAT_145ad7ab8 = DAT_142d096b8;
    DAT_145ad7ab0 = DAT_142d096b8;
    DAT_145ad7aa8 = DAT_142d096b8;
    DAT_145ad7aa0 = DAT_142d096b8;
    DAT_145ad7a98 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea970

// @f4 0x142bea990
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterReanimate''
namespace f4m_142bea9a0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7a70;
extern void* DAT_145ad7a78;
extern void* DAT_145ad7a80;
extern void* DAT_145ad7a88;
extern void* DAT_145ad7a90;

void* destroy_registerCombatMagicCasterReanimate()
{
    DAT_145ad7a90 = DAT_142d096b8;
    DAT_145ad7a88 = DAT_142d096b8;
    DAT_145ad7a80 = DAT_142d096b8;
    DAT_145ad7a78 = DAT_142d096b8;
    DAT_145ad7a70 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea9a0

// @f4 0x142bea9c0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterRestore''
namespace f4m_142bea9d0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad78b8;
extern void* DAT_145ad78c0;
extern void* DAT_145ad78c8;
extern void* DAT_145ad78d0;
extern void* DAT_145ad78d8;

void* destroy_registerCombatMagicCasterRestore()
{
    DAT_145ad78d8 = DAT_142d096b8;
    DAT_145ad78d0 = DAT_142d096b8;
    DAT_145ad78c8 = DAT_142d096b8;
    DAT_145ad78c0 = DAT_142d096b8;
    DAT_145ad78b8 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142bea9d0

// @f4 0x142bea9f0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterScript''
namespace f4m_142beaa00 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7ac0;
extern void* DAT_145ad7ac8;
extern void* DAT_145ad7ad0;
extern void* DAT_145ad7ad8;
extern void* DAT_145ad7ae0;

void* destroy_registerCombatMagicCasterScript()
{
    DAT_145ad7ae0 = DAT_142d096b8;
    DAT_145ad7ad8 = DAT_142d096b8;
    DAT_145ad7ad0 = DAT_142d096b8;
    DAT_145ad7ac8 = DAT_142d096b8;
    DAT_145ad7ac0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaa00

// @f4 0x142beaa20
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterStagger''
namespace f4m_142beaa30 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7908;
extern void* DAT_145ad7910;
extern void* DAT_145ad7918;
extern void* DAT_145ad7920;
extern void* DAT_145ad7928;

void* destroy_registerCombatMagicCasterStagger()
{
    DAT_145ad7928 = DAT_142d096b8;
    DAT_145ad7920 = DAT_142d096b8;
    DAT_145ad7918 = DAT_142d096b8;
    DAT_145ad7910 = DAT_142d096b8;
    DAT_145ad7908 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaa30

// @f4 0x142beaa50
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterSummon''
namespace f4m_142beaa60 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad78e0;
extern void* DAT_145ad78e8;
extern void* DAT_145ad78f0;
extern void* DAT_145ad78f8;
extern void* DAT_145ad7900;

void* destroy_registerCombatMagicCasterSummon()
{
    DAT_145ad7900 = DAT_142d096b8;
    DAT_145ad78f8 = DAT_142d096b8;
    DAT_145ad78f0 = DAT_142d096b8;
    DAT_145ad78e8 = DAT_142d096b8;
    DAT_145ad78e0 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaa60

// @f4 0x142beaa80
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterTargetEffect''
namespace f4m_142beaa90 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7a48;
extern void* DAT_145ad7a50;
extern void* DAT_145ad7a58;
extern void* DAT_145ad7a60;
extern void* DAT_145ad7a68;

void* destroy_registerCombatMagicCasterTargetEffect()
{
    DAT_145ad7a68 = DAT_142d096b8;
    DAT_145ad7a60 = DAT_142d096b8;
    DAT_145ad7a58 = DAT_142d096b8;
    DAT_145ad7a50 = DAT_142d096b8;
    DAT_145ad7a48 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaa90

// @f4 0x142beaab0
// `anonymous namespace'::`dynamic atexit destructor for 'registerCombatMagicCasterWard''
namespace f4m_142beaac0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char DAT_142d096b8[];
extern void* DAT_145ad7890;
extern void* DAT_145ad7898;
extern void* DAT_145ad78a0;
extern void* DAT_145ad78a8;
extern void* DAT_145ad78b0;

void* destroy_registerCombatMagicCasterWard()
{
    DAT_145ad78b0 = DAT_142d096b8;
    DAT_145ad78a8 = DAT_142d096b8;
    DAT_145ad78a0 = DAT_142d096b8;
    DAT_145ad7898 = DAT_142d096b8;
    DAT_145ad7890 = DAT_142d096b8;
    return DAT_142d096b8;
}
}   // namespace f4m_142beaac0
