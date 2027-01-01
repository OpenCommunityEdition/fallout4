#pragma once
#include "bscore/bstarray.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/effectsetting.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/tesforms/objects/tesobject.h"

class Actor;
class ActorValueInfo;
class BGSKeyword;
class BSTArrayHeapAllocator;
class EffectItem;
class MagicItem;
class MagicItemTraversalFunctor;
class QueuedFile;
class Script;
class TBO_InstanceData;
class TESFile;
class TESForm;
class TESModel;
class TESObjectWEAP;
template <class T> struct BSTSmartPointerGamebryoRefCount;

class MagicItem : public TESBoundObject, public TESFullName, public BGSKeywordForm {
public:
    enum Flag {
        COST_OVERRIDE,
        FOOD_ITEM,
        EXTEND_DURATION,
        FLAG_BOUNDARY = 16,
    };
    class Data {
    public:
        Data() : iCostOverride(-1), iFlags(0) {}
        void Initialize() {
            iCostOverride = -1;
            iFlags = 0;
        }
        bool operator==(const MagicItem::Data &aCompare) const {
            return iCostOverride == aCompare.iCostOverride && iFlags == aCompare.iFlags;
        }
        bool operator!=(const MagicItem::Data &) const;
        MagicItem::Data &operator=(const MagicItem::Data &aCopy) {
            iCostOverride = aCopy.iCostOverride;
            iFlags = aCopy.iFlags;
            return *this;
        }
        bool IsFlagSet(unsigned int aiFlag) const { return aiFlag < 32 && (iFlags & (1 << aiFlag)); }
        void SetFlag(unsigned int, bool);
        void SetFlags(unsigned int auiFlags) { iFlags = auiFlags; }
        unsigned __int64 NumFlagsAvailable() const { return 32; }
        int QCostOverride() const { return iCostOverride; }
        unsigned int QFlags() const { return iFlags; }
        void SetCostOverride(int aiCostOverride) { iCostOverride = aiCostOverride; }
    private:
        int iCostOverride;  // 0x0
        unsigned int iFlags;  // 0x4
    };
    class PreloadableVisitor {
    public:
        virtual void VisitModel(TESModel *) = 0;
        virtual void VisitWeapon(TESObjectWEAP *) = 0;
    };
    struct SkillUsageData {
        SkillUsageData(EffectItem *apEffect) : pEffect(apEffect), pSkill(0), fMagnitude(0.0f), bCustom(false) {}
        EffectItem * pEffect;  // 0x0
        const ActorValueInfo * pSkill;  // 0x8
        float fMagnitude;  // 0x10
        bool bCustom;  // 0x14
    };
    virtual MagicSystem::SpellType GetSpellType() const = 0;
    virtual void SetCastingType(MagicSystem::CastingType aeCastingType);
    virtual MagicSystem::CastingType GetCastingType() const = 0;
    virtual void SetDelivery(MagicSystem::Delivery aeDelivery);
    virtual MagicSystem::Delivery GetDelivery() const = 0;
    virtual bool IsValidDelivery(MagicSystem::Delivery);
    virtual float GetFixedCastDuration() const;
    virtual float GetRange() const;
    virtual bool IgnoreResistance() const;
    virtual bool IgnoreLOS() const;
    virtual bool IsFood() const;
    virtual bool GetNoAbsorb() const;
    virtual bool GetNoDualCastModifications() const;
    virtual bool GetSkillUsageData(MagicItem::SkillUsageData &) const;
    virtual bool IsPoison() const { return GetSpellType() == MagicSystem::POISON; }
    virtual bool IsMedicine() const { return false; }
    virtual void AdjustCost(float &, Actor *) const;
    virtual float GetChargeTime() const { return 0.0f; }
    virtual unsigned int GetMaxEffectCount() const { return 0; }
    virtual const ActorValueInfo *GetAssociatedSkill() const { return 0; }
    virtual bool IsTwoHanded() const;
protected:
    virtual CHUNK_ID GetChunkID() = 0;
    virtual void CopyMagicItemData(MagicItem *) = 0;
    virtual void LoadMagicItemChunk(TESFile *, CHUNK_ID) {}
    virtual void LoadChunkDataPostProcess(TESFile *);
    virtual MagicItem::Data * GetData() = 0;
    virtual const MagicItem::Data * GetData() const = 0;
    virtual unsigned __int64 GetDataSize() const = 0;
    virtual void InitFromChunk(TESFile *) = 0;
public:
    MagicItem();
    virtual void InitializeData();
    virtual ~MagicItem();
    bool IsFlagSet(unsigned int aiFlag) const { return GetData()->IsFlagSet(aiFlag); }
    void SetFlag(unsigned int, bool);
    void SetCostOverride(int);
    int GetCostOverride() const { return GetData()->QCostOverride(); }
    virtual bool IsAutoCalc() const { return !GetData()->IsFlagSet(0); }
    bool UsesFixedCastDuration(float *apfCastDurationOut) const {
        float fduration = GetFixedCastDuration();
        if (apfCastDurationOut)
            *apfCastDurationOut = fduration;
        return fduration > 0.0f;
    }
    bool CanBeTrap();
    bool IsSelfTargetedOnly();
    bool IsTouchTargetedOnly();
    bool CanCastUnderwater() const;
    bool IsPermanent() const;
    virtual bool Load(TESFile * apFile);
    virtual void Copy(TESForm * apCopy);
    virtual void InitItemImpl();
    void LoadEffectItemList(TESFile * apFile, const char * apSpellName);
    virtual bool IsMagicItem() const { return true; }
    unsigned int GetMagicItemFormID();
    static MagicItem * GetMagicItemByNumericID(unsigned int aiFormID);
    EffectSetting * GetAVEffect();
    void Preload();
    bool IsLoaded();
    bool IsLoading();
    void Unload(bool);
    void ForAllPreloadables(MagicItem::PreloadableVisitor & arVisitor);
    unsigned int QPreloadCount() const { return uiPreloadCount; }
    static int GetSummonedCreatureLoadedCount();
    static void IncSummonedCreatureLoadedCount();
    static void DecSummonedCreatureLoadedCount();
    void AddEffect(EffectItem * apEffect);
    void RemoveEffect(EffectItem * apEffect);
    bool IsHostile() const { return iHostileCount > 0; }
    bool IsDisabled() const;
    bool HasEffect(EffectArchetypes::ArchetypeID apEffect) const;
    bool HasEffect(EffectSetting::EffectFlag apEffect) const;
    bool HasEffect(const EffectSetting * apEffect) const;
    bool HasEffect(EffectItem * apEffect) const;
    bool HasScript(Script * apScript);
    bool HasAreaEffect();
    bool HasActorValueEffect(const ActorValueInfo & arWhichActorValue);
    bool HasSummonedActorEffect();
    void RemoveAllEffects();
    float GetCost(Actor * apActor) const;
    float GetRawCost();
    EffectItem * GetUsageMonitorEffect();
    EffectItem * GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abAreaOnly) const;
    virtual bool HasKeyword(const BGSKeyword * apKeyword, const TBO_InstanceData * apData) const;
    int GetLongestDuration() const;
    int GetLargestArea() const;
    unsigned int GetEffectItemIndex(EffectItem * apEffect) const;
    unsigned int QNumEffects() const { return listOfEffects.QSize(); }
    bool QEmpty() const { return listOfEffects.QEmpty(); }
    EffectItem *GetEffect(int ai) const { return GetEffect(static_cast<unsigned int>(ai)); }
    EffectItem *GetEffect(unsigned int ai) const { return ai < listOfEffects.QSize() ? listOfEffects[ai] : 0; }
    EffectItem *QEffect(unsigned int ai) const { return listOfEffects[ai]; }
    template <class Functor>
    void ForEachEffectItem(const Functor &arFunctor) const { listOfEffects.ForEach(arFunctor); }
    void Traverse(MagicItemTraversalFunctor & arFunctor) const;
    static void CheckItemCost(EffectItem * apItem, MagicSystem::Delivery aeDelivery, bool abAreaOnly, EffectItem *& arpCostliestItem, int & ariMaxCost);
    bool UsesProjectile() const { return GetDelivery() == MagicSystem::AIMED; }
    bool ShouldAdjustEffects() const;
protected:
    static int iSummonedCreatureLoadedCount;
    BSTArray<EffectItem *, BSTArrayHeapAllocator> listOfEffects;  // 0x98
    int iHostileCount;  // 0xb0
    EffectSetting * pAVEffectSetting;  // 0xb8
    unsigned int uiPreloadCount;  // 0xc0
    BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount> spPreloadedItem;  // 0xc8
};
