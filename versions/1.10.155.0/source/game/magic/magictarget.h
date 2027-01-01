#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/magicsystemdefs.h"

class ActiveEffect;
class ActiveEffectList;
class Actor;
class ActorValueInfo;
class AlchemyItem;
class BGSKeyword;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class EffectItem;
class EffectSetting;
class ExtraDataList;
class MagicCaster;
class MagicItem;
class MagicTarget;
class TESBoundObject;
class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <int T, int U> class BSUntypedPointerHandle;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

class ActiveEffectList {
    ActiveEffectList(const ActiveEffectList &);
public:
    ActiveEffectList();
    ~ActiveEffectList();
    bool QEmpty() const;
    bool QIterating() const;
    unsigned int QSize() const;
    bool IsInList(ActiveEffect * apEffect) const;
    void Insert(ActiveEffect & arEffect);
    void Remove(ActiveEffect & arEffect);
    void Save(BGSSaveFormBuffer * apSaveGameBuffer) const;
    void Load(BGSLoadFormBuffer * apLoadGameBuffer);
    void FinishLoad(BGSLoadFormBuffer * apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
private:
    ActiveEffectList & operator=(const ActiveEffectList &);
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;  // 0x0
    unsigned char ucIterating;  // 0x18
};

namespace ActiveEffectFactory {

class AutoAERegistrar {
public:
    AutoAERegistrar(EffectArchetypes::ArchetypeID aeArchetypeID, ActiveEffect * (*apInstantiateFunction)(Actor *, MagicItem *, EffectItem *), bool (*apCheckCastFunction)(MagicCaster *, MagicItem *, EffectItem *, unsigned int &), bool (*apCheckTargetFunction)(ActiveEffectFactory::CheckTargetArgs &));
};

}  // namespace ActiveEffectFactory

class MagicTarget {
public:
    struct IPostCreationModification {
        virtual ~IPostCreationModification();
        virtual void ModifyActiveEffect(ActiveEffect *) = 0;
    };
    class ResultsCollector {
        ResultsCollector(const MagicTarget::ResultsCollector &);
    public:
        ResultsCollector(MagicTarget * apTarget, Actor * apCaster, MagicItem * apSpell);
        void ReportResults();
        void AddImmunity();
        void AddNonTrivialEffect();
    private:
        MagicTarget::ResultsCollector & operator=(const MagicTarget::ResultsCollector &);
        MagicTarget * pTarget;  // 0x0
        Actor * pCaster;  // 0x8
        MagicItem * pSpell;  // 0x10
        unsigned short usImmunities;  // 0x18
        unsigned short usNonTrivials;  // 0x1a
    };
    struct AddTargetData {
        AddTargetData(Actor * apCaster, MagicSystem::CastingSource aeCastingSource, MagicItem * apSpell, EffectItem * apEffectItem, TESBoundObject * apSource, MagicTarget::ResultsCollector * apCollector);
        bool CheckAddEffect(ActiveEffectFactory::CheckTargetArgs & arArgs, float afResistance) const;
        Actor * pCaster;  // 0x0
        MagicItem * pSpell;  // 0x8
        EffectItem * pEffectItem;  // 0x10
        TESBoundObject * pSource;  // 0x18
        MagicTarget::IPostCreationModification * pCallback;  // 0x20
        MagicTarget::ResultsCollector * pResultsCollector;  // 0x28
        NiPoint3 ExplosionLocation;  // 0x30
        float fMagnitude;  // 0x3c
        MagicSystem::CastingSource eCastingSource;  // 0x40
        bool bAreaTarget;  // 0x44
        bool bDualCast;  // 0x45
    };
    enum Flag {
        MTF_UPDATING = 1,
        MTF_INVISIBLE,
    };
    struct DispelFromBoundObject {
        DispelFromBoundObject(const MagicItem * apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster, const TESBoundObject * apSource, const EffectItem * apSourceEffect, MagicTarget * apTarget, MagicSystem::CastingSource aeSource);
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
        const MagicItem * pSpell;  // 0x0
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;  // 0x8
        const TESBoundObject * pObject;  // 0x10
        const EffectItem * pEffectItem;  // 0x18
        MagicTarget * pTarget;  // 0x20
        MagicSystem::CastingSource eOnlyThisSource;  // 0x28
    };
    struct SpellDispelData {
        SpellDispelData();
        const MagicItem * pSpell;  // 0x0
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;  // 0x8
        BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spActiveEffect;  // 0x10
        MagicTarget::SpellDispelData * pNext;  // 0x18
    };
    virtual ~MagicTarget();
    virtual bool AddTarget(MagicTarget::AddTargetData & arData);
    virtual TESObjectREFR * GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect *);
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList * GetActiveEffectList() = 0;
    virtual float CheckResistance(const MagicItem *, EffectItem *, TESBoundObject *) const;
protected:
    virtual void EffectAdded(ActiveEffect *);
    virtual void EffectRemoved(ActiveEffect *);
    virtual void EffectActiveStatusChanged(ActiveEffect *);
    virtual bool CheckAbsorb(Actor *, MagicItem *, const EffectItem *);
public:
    MagicTarget();
    void Dispel(bool aeSpellType);
    void Dispel(const EffectArchetypes::ArchetypeID apEnchantmentSource, Actor * abNow);
    void Dispel(const EffectSetting * apEnchantmentSource, MagicItem * abNow);
    void Dispel(const EffectSetting * apEnchantmentSource, Actor * abNow);
    void Dispel(MagicSystem::SpellType aeSpellType);
    void Dispel(EffectItem * apEffect, MagicItem * apSpell, Actor * apCaster, bool abFirstOnly);
    bool Dispel(const MagicItem * apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster, ActiveEffect * apActiveEffect);
    void Dispel(const MagicItem * apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster, const TESBoundObject * apSourceObject, const EffectItem * apSourceEffect, MagicSystem::CastingSource aeSource);
    void Dispel(TESBoundObject * apEnchantmentSource, bool abNow);
    void DispelAllSpells(bool abNow);
    bool IsSpellTarget(MagicItem * apSpell);
    bool IsSpellTypeTarget(MagicSystem::SpellType aeSpellType);
    bool IsLastEffect(MagicItem * apSpell, ActiveEffect * apLastEffect);
    bool IsEffectTarget(EffectArchetypes::ArchetypeID aeID, bool abIncludeInactiveSpells);
    bool IsEnchantmentTarget(TESBoundObject * apEnchantmentSource, ExtraDataList * apExtra);
    bool HasEffect(const EffectSetting * apSetting);
    bool HasEffectWithKeyword(const BGSKeyword * apKeyword, MagicItem ** apSpellOUT);
    bool HasHostileEffect(Actor * apCaster);
    bool IsTakingHealthDamageFromActiveEffect();
    bool IsTakingRadDamageFromActiveEffect();
    float GetEffectMagnitude(const EffectSetting * apSetting);
    float GetUsageMonitorEffectMagnitude(MagicItem * apSpell);
    void HandleAddActiveEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    void HandleRemoveActiveEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    void HandleTransferEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect, MagicTarget & arNewTarget);
    void UpdateTarget(float afSecondsElapsed);
    void StartSpell(MagicItem * apSpell);
    Actor * GetTargetAsActor();
    void EvaluateSpellConditions();
    bool CheckAddiction(AlchemyItem * apSpell);
    void SetDisplacementSpell(MagicItem * apDisplacementSpell, MagicItem * apDisplacedSpell);
    bool IsAddicted(AlchemyItem * apAddictedToPotion);
    void TransferEffect(ActiveEffect * apEffect, MagicTarget * apNewTarget);
    ActiveEffect * FindEffect(EffectArchetypes::ArchetypeID apSpell, bool apEffectItem);
    ActiveEffect * FindEffect(MagicItem * apSpell, EffectItem * apEffectItem);
    unsigned int GetMagicTargetFormID();
    static MagicTarget * GetMagicTargetByNumericID(unsigned int aiFormID);
    ActiveEffect * FindActiveEffectByID(unsigned short ausID);
    void SetFlag(MagicTarget::Flag aeFlag, bool abSet);
    bool QFlag(MagicTarget::Flag aeFlag) const;
    void SetUpdating(bool abUpdating);
    bool QUpdating() const;
    void SetInvisible(bool abInvisible);
    bool QInvisible() const;
    void AdjustResistedEffects(const ActorValueInfo & arAffectedAV);
private:
    bool ResetEffectElapsedTime(MagicItem * apSpell, Actor * apCaster, ActiveEffect * apActiveEffect);
    bool CheckAddEffect(const MagicTarget::AddTargetData & arData);
    void QueueAddEffect(ActiveEffect & arEffect);
    void QueueRemoveEffect(ActiveEffect & arEffect);
    void QueueTransferEffect(ActiveEffect & arEffect, MagicTarget & arNewTarget);
    void RemoveEffect(ActiveEffect * apEffect, bool abImmediate);
    void QueueSpellDispel(const MagicItem * apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster, const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> & arspEffect);
    void DispelQueuedSpells();
    MagicTarget::SpellDispelData * pPostUpdateDispelList;  // 0x8
    unsigned char ucFlags;  // 0x10
};
