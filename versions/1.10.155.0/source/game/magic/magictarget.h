#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/activeeffect.h"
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
    ActiveEffectList() : ucIterating(0) {}
    ~ActiveEffectList() { Revert(nullptr); }

    template <class Functor>
    void ForEach(Functor &arFunctor) {
        ++ucIterating;
        DataA.ForEach(arFunctor);
        --ucIterating;
    }

    bool QEmpty() const;
    bool QIterating() const { return ucIterating > 0; }
    unsigned int QSize() const;
    bool IsInList(ActiveEffect *apEffect) const { return Find(DataA, apEffect) < DataA.QSize(); }

    void Insert(ActiveEffect &arEffect);
    void Remove(ActiveEffect &arEffect);
    void Save(BGSSaveFormBuffer *apSaveGameBuffer) const;
    void Load(BGSLoadFormBuffer *apLoadGameBuffer);
    void FinishLoad(BGSLoadFormBuffer *apLoadGameBuffer);
    void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
private:
    ActiveEffectList &operator=(const ActiveEffectList &);
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;
    unsigned char ucIterating;
};

namespace ActiveEffectFactory {

class AutoAERegistrar {
public:
    AutoAERegistrar(EffectArchetypes::ArchetypeID aeArchetypeID,
                    ActiveEffect *(*apInstantiateFunction)(Actor *, MagicItem *, EffectItem *),
                    bool (*apCheckCastFunction)(MagicCaster *, MagicItem *, EffectItem *, unsigned int &),
                    bool (*apCheckTargetFunction)(ActiveEffectFactory::CheckTargetArgs &));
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
        ResultsCollector(MagicTarget *apTarget, Actor *apCaster, MagicItem *apSpell)
            : pTarget(apTarget), pCaster(apCaster), pSpell(apSpell), usImmunities(0), usNonTrivials(0) {}

        void ReportResults();
        void AddImmunity() { ++usImmunities; }
        void AddNonTrivialEffect() { ++usNonTrivials; }

    private:
        MagicTarget::ResultsCollector &operator=(const MagicTarget::ResultsCollector &);
        MagicTarget *pTarget;
        Actor *pCaster;
        MagicItem *pSpell;
        unsigned short usImmunities;
        unsigned short usNonTrivials;
    };
    struct AddTargetData {
        AddTargetData(Actor *apCaster, MagicSystem::CastingSource aeCastingSource, MagicItem *apSpell, EffectItem *apEffectItem,
                      TESBoundObject *apSource, MagicTarget::ResultsCollector *apCollector)
            : pCaster(apCaster), pSpell(apSpell), pEffectItem(apEffectItem), pSource(apSource), pCallback(nullptr),
              pResultsCollector(apCollector), ExplosionLocation(NiPoint3::ZERO), fMagnitude(1.0f), eCastingSource(aeCastingSource),
              bAreaTarget(false), bDualCast(false) {}

        bool CheckAddEffect(ActiveEffectFactory::CheckTargetArgs &arArgs, float afResistance) const;
        Actor *pCaster;
        MagicItem *pSpell;
        EffectItem *pEffectItem;
        TESBoundObject *pSource;
        MagicTarget::IPostCreationModification *pCallback;
        MagicTarget::ResultsCollector *pResultsCollector;
        NiPoint3 ExplosionLocation;
        float fMagnitude;
        MagicSystem::CastingSource eCastingSource;
        bool bAreaTarget;
        bool bDualCast;
    };
    enum Flag {
        MTF_UPDATING = 1,
        MTF_INVISIBLE,
    };
    struct DispelFromBoundObject {
        DispelFromBoundObject(const MagicItem *apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
                              const TESBoundObject *apSource, const EffectItem *apSourceEffect, MagicTarget *apTarget,
                              MagicSystem::CastingSource aeSource);
        BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
        const MagicItem *pSpell;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
        const TESBoundObject *pObject;
        const EffectItem *pEffectItem;
        MagicTarget *pTarget;
        MagicSystem::CastingSource eOnlyThisSource;
    };
    struct SpellDispelData {
        SpellDispelData() : pSpell(nullptr), pNext(nullptr) {}

        const MagicItem *pSpell;
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
        BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spActiveEffect;
        MagicTarget::SpellDispelData *pNext;
    };
    virtual ~MagicTarget();
    virtual bool AddTarget(MagicTarget::AddTargetData &arData);
    virtual TESObjectREFR *GetTargetStatsObject() { return 0; }
    virtual bool MagicTargetIsActor() { return false; }
    virtual bool IsInvulnerable() const { return false; }
    virtual void InvalidateCommandedActorEffect(ActiveEffect *);
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList *GetActiveEffectList() = 0;
    virtual float CheckResistance(const MagicItem *, EffectItem *, TESBoundObject *) const;
protected:
    virtual void EffectAdded(ActiveEffect *);
    virtual void EffectRemoved(ActiveEffect *);
    virtual void EffectActiveStatusChanged(ActiveEffect *);
    virtual bool CheckAbsorb(Actor *, MagicItem *, const EffectItem *);
public:
    MagicTarget() : pPostUpdateDispelList(nullptr), ucFlags(0) {}

    template <class Functor>
    void ForEachActiveEffect(Functor &arFunctor) {
        ActiveEffectList *pEffects = GetActiveEffectList();
        if (pEffects)
            pEffects->ForEach(arFunctor);
    }

    void Dispel(bool aeSpellType);
    void Dispel(const EffectArchetypes::ArchetypeID apEnchantmentSource, Actor *abNow);
    void Dispel(const EffectSetting *apEnchantmentSource, MagicItem *abNow);
    void Dispel(const EffectSetting *apEnchantmentSource, Actor *abNow);
    void Dispel(MagicSystem::SpellType aeSpellType);
    void Dispel(EffectItem *apEffect, MagicItem *apSpell, Actor *apCaster, bool abFirstOnly);
    bool Dispel(const MagicItem *apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster, ActiveEffect *apActiveEffect);
    void Dispel(const MagicItem *apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
                const TESBoundObject *apSourceObject, const EffectItem *apSourceEffect, MagicSystem::CastingSource aeSource);
    void Dispel(TESBoundObject *apEnchantmentSource, bool abNow);
    void DispelAllSpells(bool abNow);
    bool IsSpellTarget(MagicItem *apSpell);
    bool IsSpellTypeTarget(MagicSystem::SpellType aeSpellType);
    bool IsLastEffect(MagicItem *apSpell, ActiveEffect *apLastEffect);

    bool IsEffectTarget(EffectArchetypes::ArchetypeID aeID, bool abIncludeInactiveSpells) {
        return FindEffect(aeID, abIncludeInactiveSpells) != nullptr;
    }

    bool IsEnchantmentTarget(TESBoundObject *apEnchantmentSource, ExtraDataList *apExtra);
    bool HasEffect(const EffectSetting *apSetting);
    bool HasEffectWithKeyword(const BGSKeyword *apKeyword, MagicItem **apSpellOUT);
    bool HasHostileEffect(Actor *apCaster);
    bool IsTakingHealthDamageFromActiveEffect();
    bool IsTakingRadDamageFromActiveEffect();
    float GetEffectMagnitude(const EffectSetting *apSetting);
    float GetUsageMonitorEffectMagnitude(MagicItem *apSpell);
    void HandleAddActiveEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
    void HandleRemoveActiveEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
    void HandleTransferEffect(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect, MagicTarget &arNewTarget);
    void UpdateTarget(float afSecondsElapsed);
    void StartSpell(MagicItem *apSpell);
    Actor *GetTargetAsActor();
    void EvaluateSpellConditions();
    bool CheckAddiction(AlchemyItem *apSpell);
    void SetDisplacementSpell(MagicItem *apDisplacementSpell, MagicItem *apDisplacedSpell);
    bool IsAddicted(AlchemyItem *apAddictedToPotion);
    void TransferEffect(ActiveEffect *apEffect, MagicTarget *apNewTarget);
    ActiveEffect *FindEffect(EffectArchetypes::ArchetypeID apSpell, bool apEffectItem);
    ActiveEffect *FindEffect(MagicItem *apSpell, EffectItem *apEffectItem);
    unsigned int GetMagicTargetFormID();
    static MagicTarget *GetMagicTargetByNumericID(unsigned int aiFormID);
    ActiveEffect *FindActiveEffectByID(unsigned short ausID);

    void SetFlag(MagicTarget::Flag aeFlag, bool abSet) {
        if (abSet)
            ucFlags |= aeFlag;
        else
            ucFlags &= ~aeFlag;
    }

    bool QFlag(MagicTarget::Flag aeFlag) const { return (ucFlags & aeFlag) != 0; }
    void SetUpdating(bool abUpdating) { SetFlag(MTF_UPDATING, abUpdating); }
    bool QUpdating() const { return ucFlags &1; }
    void SetInvisible(bool abInvisible) { SetFlag(MTF_INVISIBLE, abInvisible); }
    bool QInvisible() const { return (ucFlags >> 1) & 1; }
    void AdjustResistedEffects(const ActorValueInfo &arAffectedAV);
private:
    bool ResetEffectElapsedTime(MagicItem *apSpell, Actor *apCaster, ActiveEffect *apActiveEffect);
    bool CheckAddEffect(const MagicTarget::AddTargetData &arData);
    void QueueAddEffect(ActiveEffect &arEffect);
    void QueueRemoveEffect(ActiveEffect &arEffect);
    void QueueTransferEffect(ActiveEffect &arEffect, MagicTarget &arNewTarget);
    void RemoveEffect(ActiveEffect *apEffect, bool abImmediate);
    void QueueSpellDispel(const MagicItem *apSpell, BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ahCaster,
                          const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> &arspEffect);
    void DispelQueuedSpells();
    MagicTarget::SpellDispelData *pPostUpdateDispelList;
    unsigned char ucFlags;
};
