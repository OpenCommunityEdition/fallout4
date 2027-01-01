#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsingleton.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/combat/combatinventoryitem.h"
#include "game/ai/combat/combatobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/magicitemtraversalfunctor.h"

class Actor;
class ActorValueInfo;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class CombatController;
class CombatInventoryItemMagic;
class CombatMagicEffectDataManager;
class CombatProjectileAimController;
class EffectItem;
class EffectSetting;
class MagicItem;
class NiPoint3;
class TESForm;
struct CombatMagicEffectData;
template <class T, class U> class BSPointerHandle;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> class CombatHandlePtrProxy;
template <class T> struct BSTSingletonSDMOpStaticBuffer;
template <int T, int U> class BSUntypedPointerHandle;

class CombatMagicItemData : public MagicItemTraversalFunctor {
public:
    CombatMagicItemData(const MagicItem * apMagic, CombatController * apCombatController);
    bool GatherData();
    virtual BSContainer::ForEachResult operator()(EffectItem * apEffect);
    CombatInventoryItemMagic * CreateMagicItem(CombatInventoryItem::TYPE aeType, TESForm * apItem, float afScore) const;
    float QTotalScore() const { return fTotalScore; }
    const NiPointer<Actor> & QAttacker() const;
    const NiPointer<Actor> & QTarget() const { return spTarget; }
    const MagicItem * QMagic() const { return pMagic; }
    float CalculateCost() const;
    static unsigned __int64 CalculateEffectKey(EffectArchetypes::ArchetypeID aeArchetype, unsigned int aActorValueID, bool abHostile, bool abSelf);
protected:
    void AddEffect(EffectItem * apEffect, CombatMagicEffectData * apEffectData, float afWeight);
    const MagicItem * pMagic;  // 0x10
    CombatController * pCombatController;  // 0x18
    NiPointer<Actor> spAttacker;  // 0x20
    NiPointer<Actor> spTarget;  // 0x28
    EffectItem * pBestEffect;  // 0x30
    float fBestEffectScore;  // 0x38
    CombatMagicEffectData * pBestEffectData;  // 0x40
    float fTotalScore;  // 0x48
    bool bSelf;  // 0x4c
    bool bConcentration;  // 0x4d
};

class CombatMagicEffectDataManager : public BSTSingletonSDM<CombatMagicEffectDataManager, BSTSingletonSDMOpStaticBuffer> {
public:
    CombatMagicEffectDataManager();
    void AddEffectData(unsigned __int64 auiKey, CombatMagicEffectData * apEffectData);
    bool GetEffectData(unsigned __int64 auiKey, CombatMagicEffectData *& arpEffectData) const;
protected:
    BSTHashMap<unsigned __int64, CombatMagicEffectData *, BSTDefaultScatterTable> EffectDataMap;  // 0x8
};

class CombatMagicItemSkillChecker : public MagicItemTraversalFunctor {
public:
    CombatMagicItemSkillChecker(Actor * apCaster, const MagicItem * apMagic);
    virtual BSContainer::ForEachResult operator()(EffectItem * apEffect);
    bool CheckValid();
protected:
    Actor * pCaster;  // 0x10
    const MagicItem * pMagic;  // 0x18
    bool bValid;  // 0x20
};

class CombatMagicCaster : public CombatFormObject {
public:
    virtual CombatInventoryItem::CATEGORY GetCategory() const = 0;
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual bool CheckStopCast(const CombatController *);
    virtual float CalcCastMagicChance(const CombatController *) const;
    virtual float CalcMagicHoldTime(const CombatController *) const;
    virtual CombatHandlePtrProxy<Actor> GetMagicTarget(const CombatController * apCombatController) const;
    virtual void NotifyStartCast(const CombatController *);
    virtual void NotifyStopCast(const CombatController *);
    virtual void SetupAimController(CombatProjectileAimController *);
    CombatMagicCaster(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCaster();
    virtual ~CombatMagicCaster();
    static bool CheckShouldEquip(const CombatController *, const CombatInventoryItemMagic *);
protected:
    static CombatHandlePtrProxy<Actor> GetMagicTarget(const CombatController * apCombatController, const MagicItem * apMagic);
public:
    static void Equip(const CombatController *, const CombatInventoryItemMagic *) {}
    static void Unequip(const CombatController *, const CombatInventoryItemMagic *) {}
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
protected:
    bool CheckCost(const CombatController * apCombatController) const;
    static bool CheckCost(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    bool CheckTargetValid(const CombatController * apCombatController) const;
    static bool CheckTargetValid(const CombatController * apCombatController, Actor * apTarget, const CombatInventoryItemMagic * apMagicItem);
    bool CheckAlreadyCast(const CombatController * apCombatController) const;
    static bool CheckAlreadyCast(Actor * apTarget, const MagicItem * apMagic);
    static bool CheckTargetEngaged(const CombatController * apCombatController);
    static bool CheckTargetDetected(const CombatController * apCombatController);
    static bool FindAreaEffectTargets(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem, const NiPoint3 & arLocation, float afRadius, BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > & arTargetArray);
    NiPointer<CombatInventoryItemMagic> spMagicItem;  // 0x10
    MagicItem * pMagic;  // 0x18
};

class CombatMagicCasterOffensive : public CombatMagicCaster {
public:
    CombatMagicCasterOffensive(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterOffensive();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *) { return CombatInventoryItem::OFFENSIVE; }
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual bool CheckStopCast(const CombatController * apCombatController);
    virtual float CalcCastMagicChance(const CombatController * apCombatController) const;
    virtual float CalcMagicHoldTime(const CombatController * apCombatController) const;
    virtual void NotifyStartCast(const CombatController * apCombatController);
    virtual void NotifyStopCast(const CombatController * apCombatController);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterOffensive");
        return uiclassType;
    }
protected:
    AITimer CastTimer;  // 0x20
    AITimer WaitTimer;  // 0x28
};

class CombatMagicCasterWard : public CombatMagicCaster {
public:
    CombatMagicCasterWard(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterWard();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual bool CheckStopCast(const CombatController * apCombatController);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterWard");
        return uiclassType;
    }
protected:
    bool CheckForHostileTarget(const CombatController * apCombatController, bool abAlreadyCast) const;
    bool CheckForIncomingProjectile(const CombatController * apCombatController) const;
    AITimer CooldownTimer;  // 0x20
};

class CombatMagicCasterRestore : public CombatMagicCaster {
public:
    CombatMagicCasterRestore(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterRestore();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *) { return CombatInventoryItem::RESTORE; }
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual bool CheckStopCast(const CombatController * apCombatController);
    virtual void NotifyStartCast(const CombatController * apCombatController);
    virtual void NotifyStopCast(const CombatController * apCombatController);
    static bool CheckRestoreTarget(const CombatController * apCombatController, Actor * apTarget, const EffectSetting & arMagicEffect, const ActorValueInfo * apActorValue, bool abStop);
    static void Unequip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterRestore");
        return uiclassType;
    }
protected:
    void CheckTotalMagnitude(const CombatController * apCombatController, float afAdditionalMagnitude);
    AITimeStamp fCastStartTimeStamp;  // 0x20
    float fTotalMagnitude;  // 0x24
    const ActorValueInfo * pActorValue;  // 0x28
};

class CombatMagicCasterSummon : public CombatMagicCaster {
public:
    CombatMagicCasterSummon(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterSummon();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual void NotifyStopCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterSummon");
        return uiclassType;
    }
};

class CombatMagicCasterStagger : public CombatMagicCaster {
public:
    CombatMagicCasterStagger(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterStagger();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController *, const CombatInventoryItemMagic *);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual bool CheckStopCast(const CombatController * apCombatController);
    virtual void NotifyStopCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterStagger");
        return uiclassType;
    }
};

class CombatMagicCasterDisarm : public CombatMagicCaster {
public:
    CombatMagicCasterDisarm(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterDisarm();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *) { return CombatInventoryItem::TACTICAL; }
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual void NotifyStopCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterDisarm");
        return uiclassType;
    }
};

class CombatMagicCasterCloak : public CombatMagicCaster {
public:
    CombatMagicCasterCloak(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterCloak();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual bool CheckStopCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterCloak");
        return uiclassType;
    }
};

class CombatMagicCasterLight : public CombatMagicCaster {
public:
    CombatMagicCasterLight(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterLight();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic *) { return CombatInventoryItem::TACTICAL; }
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual bool CheckStopCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterLight");
        return uiclassType;
    }
};

class CombatMagicCasterInvisibility : public CombatMagicCaster {
public:
    CombatMagicCasterInvisibility(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterInvisibility();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterInvisibility");
        return uiclassType;
    }
};

class CombatMagicCasterChameleon : public CombatMagicCaster {
public:
    CombatMagicCasterChameleon(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterChameleon();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterChameleon");
        return uiclassType;
    }
};

class CombatMagicCasterBoundItem : public CombatMagicCaster {
public:
    CombatMagicCasterBoundItem(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterBoundItem();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterBoundItem");
        return uiclassType;
    }
};

class CombatMagicCasterArmor : public CombatMagicCaster {
public:
    CombatMagicCasterArmor(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterArmor();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual bool CheckStopCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterArmor");
        return uiclassType;
    }
};

class CombatMagicCasterTargetEffect : public CombatMagicCaster {
public:
    CombatMagicCasterTargetEffect(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterTargetEffect();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterTargetEffect");
        return uiclassType;
    }
protected:
    static float CalculatePhysicalAttackRange(Actor *, Actor *);
};

class CombatMagicCasterReanimate : public CombatMagicCaster {
public:
    CombatMagicCasterReanimate(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterReanimate();
    virtual ~CombatMagicCasterReanimate();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    virtual CombatHandlePtrProxy<Actor> GetMagicTarget(const CombatController *) const;
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual void NotifyStopCast(const CombatController * apCombatController);
    virtual void SetupAimController(CombatProjectileAimController * apAimController);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterReanimate");
        return uiclassType;
    }
protected:
    static BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > FindTarget(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    static bool IsTargetValid(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem, Actor * apTarget);
    NiPointer<CombatProjectileAimController> spAimController;  // 0x20
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x28
};

class CombatMagicCasterParalyze : public CombatMagicCaster {
public:
    CombatMagicCasterParalyze(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterParalyze();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual void NotifyStopCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterParalyze");
        return uiclassType;
    }
};

class CombatMagicCasterScript : public CombatMagicCaster {
public:
    CombatMagicCasterScript(CombatInventoryItemMagic * apMagicItem);
    CombatMagicCasterScript();
    virtual CombatInventoryItem::CATEGORY GetCategory() const;
    static CombatInventoryItem::CATEGORY GetCategory(const CombatInventoryItemMagic * apMagicItem);
    static bool CheckShouldEquip(const CombatController * apCombatController, const CombatInventoryItemMagic * apMagicItem);
    virtual bool CheckStartCast(const CombatController * apCombatController);
    virtual void NotifyStopCast(const CombatController * apCombatController);
    virtual unsigned int GetObjectType() const;
    static unsigned int GetClassType() {
        static unsigned int uiclassType = CombatObjectBase::GenerateClassType("CombatMagicCasterScript");
        return uiclassType;
    }
};
