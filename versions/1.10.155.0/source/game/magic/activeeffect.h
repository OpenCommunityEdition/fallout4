#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
#include "bscore/bssimplelist.h"
#include "bsmain/bspointerhandle.h"
#include "bssystem/bstsmartpointer.h"
#include "game/magic/referenceeffectcontrollers.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/magic/magicsystemdefs.h"

class ActiveEffect;
class Actor;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class EffectItem;
class EffectSetting;
class MagicItem;
class MagicTarget;
class NiNode;
class NiPoint3;
class ReferenceEffect;
class TESBoundObject;
class TESObjectREFR;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSSimpleList;
template <int T, int U> class BSUntypedPointerHandle;
namespace ActiveEffectFactory { struct CheckTargetArgs; }

namespace ActiveEffectFactory {

struct CheckTargetArgs {
    enum FailReason {
        CTFR_OK,
        CTFR_UNKNOWN,
        CTFR_TARGET_LEVEL_TOO_HIGH,
    };

    CheckTargetArgs(MagicTarget *apTarget, Actor *apCaster, float afMagnitude, EffectSetting *apEffect, MagicItem *apSpell)
        : pTarget(apTarget), pCaster(apCaster), fMagnitude(afMagnitude), pEffectSetting(apEffect), pSpell(apSpell), eFailReason(CTFR_OK) {}

    CheckTargetArgs()
        : pTarget(nullptr), pCaster(nullptr), fMagnitude(1.0f), pEffectSetting(nullptr), pSpell(nullptr), bDualCast(false),
          eFailReason(CTFR_OK) {}

    MagicTarget *pTarget;
    Actor *pCaster;
    float fMagnitude;
    EffectSetting *pEffectSetting;
    MagicItem *pSpell;
    bool bDualCast;
    ActiveEffectFactory::CheckTargetArgs::FailReason eFailReason;
};

}  // namespace ActiveEffectFactory

class ActiveEffect : public BSIntrusiveRefCounted {
public:
    enum ConditionStatus {
        COND_NA = -1,
        COND_FALSE,
        COND_TRUE,
    };
    enum ActiveEffectFlags {
        NO_HITEFFECT_FORCED = 1,
        NO_HITEFFECT_SHADER,
        NO_HITEFFECT_NIF = 4,
        NO_SOUND = 8,
        NO_INTIAL_FLARE = 16,
        DEFERRED_SOUND = 32,
        DEFERRED_HITEFFECT = 64,
        HAS_CONDITIONS = 128,
        FROM_WORN_ENCHANTMENT = 256,
        USE_CACHED_MAGNITUDE = 512,
        IS_PEAK_LIST_HEAD = 0x400,
        IS_PEAK_OVERRIDE = 0x800,
        DUAL_CAST = 0x1000,
        CASTER_MAINTAINED = 0x2000,
        PERMANENT = 0x4000,
        INACTIVE = 0x8000,
        STARTED = 0x10000,
        FINISHED = 0x20000,
        DONE = 0x40000,
        CUSTOM_SKILL_USE_FLAG = 0x80000,
        QUEUED_FOR_REMOVAL = 0x40000000,
        EFFECT_DEAD = -2147483648,
    };
    class ForEachHitEffectVisitor {
    public:
        virtual ~ForEachHitEffectVisitor() {}
        virtual BSContainer::ForEachResult operator()(ReferenceEffect &) = 0;
    };
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor *apCaster, MagicTarget *apTarget);
    virtual void OnAdd(MagicTarget *);
    virtual void OnRemove() {}
    virtual TESObjectREFR *GetVisualsTarget() const;
    virtual void Update(float) {}
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3 &) {}
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual int Compare(ActiveEffect *apCompare);
    virtual void HandleEvent(const BSFixedString &) {}
    virtual void SwitchAttachedRoot(NiNode *, NiNode *) {}
    virtual void HandleQueuedStart() {}
    virtual bool ShouldDispelOnDeath() const;
    virtual bool GetAllowMultipleCastingSourceStacking() const;
    virtual void ClearTargetImpl();
protected:
    virtual void Start() {}
    virtual void Finish() {}
    virtual bool CanFinish() const;
    virtual bool CheckCustomSkillUseConditions() const;
    virtual float GetCustomSkillUseMagnitudeMultiplier(float) const;
public:
    ActiveEffect(Actor *apCaster, MagicItem *apSpell, EffectItem *apEffect);
    void StopHitEffects();
    static bool CheckTargetActorsOnly(ActiveEffectFactory::CheckTargetArgs &arArgs);
    void Adjust(float afMultiplier, bool abOnlyHostile);
    void SetTarget(MagicTarget *apTarget) { pTarget = apTarget; }
    MagicTarget *QTarget() const { return pTarget; }
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QCaster() const;
    void SetSourceNode(NiNode *apSourceNode) { spSourceNode = apSourceNode; }
    NiNode *QSourceNode() const { return spSourceNode; }
    MagicItem *QSpell() const { return pSpell; }
    EffectItem *QEffectItem() const { return pEffect; }
    EffectSetting *QEffectSetting() const;
    float GetMagnitude() const;
    void SetMagnitude(float afMagnitude) { fMagnitude = afMagnitude; }
    float QDuration() const { return fDuration; }
    void SetDuration(float afDuration) { fDuration = afDuration; }
    void SetElapsedTime(float afValue) { fElapsedSeconds = afValue; }
    float QElapsedTime() const { return fElapsedSeconds; }
    bool QQueuedForRemoval() const { return (uiFlags >> 30) & 1; }
    void SetQueuedForRemoval(bool abValue) { SetFlag(QUEUED_FOR_REMOVAL, abValue); }
    void Restart();
    void SetEnchantmentSource(TESBoundObject *apSource, bool abWornEnchantment);
    TESBoundObject *QEnchantmentSource() const { return pSource; }
    void SetDisplacementSpell(MagicItem *apObject) { pDisplacementSpell = apObject; }
    MagicItem *QDisplacementSpell() const { return pDisplacementSpell; }
    bool CheckDisplacementSpellOnTarget();
    void Dispel(bool abForceNow);
    bool QConditionsOK() const { return eConditionStatus != COND_FALSE; }
    bool ShouldUpdate() const;

    void RemoveHitEffect(ReferenceEffect *apHitEffect) {
        if (pHitEffects)
            pHitEffects->Remove(apHitEffect, nullptr, nullptr);
    }

    void InstantiateHitEffects();
    void ForceNoHitEffect();
    bool IsFlagSet(unsigned int aiFlag) const { return (uiFlags & aiFlag) != 0; }
    bool IsFlagSet(ActiveEffect::ActiveEffectFlags aiFlag) const { return (uiFlags & aiFlag) != 0; }
    bool IsDead() const { return (uiFlags & EFFECT_DEAD) != 0; }
    bool IsDone() const { return (uiFlags >> 18) & 1; }
    bool IsFinished() const { return (uiFlags >> 17) & 1; }
    bool IsStarted() const { return (uiFlags & STARTED) != 0; }
    bool IsActive() const { return (uiFlags & INACTIVE) == 0; }
    bool FromWornEnchantment() const { return (uiFlags >> 8) & 1; }
    bool HasConditions() const { return (uiFlags >> 7) & 1; }
    bool IsExpired() const;
    void SetDead(bool abDead) { SetFlag(EFFECT_DEAD, abDead); }
    void EnableAudioVisuals(bool abOn);
    void SetDualCasting(bool abDual) { SetFlag(DUAL_CAST, abDual); }
    void SetLoadCasting(bool abLoadCast);
    void SetCustomSkillUseFlag(bool abVal) { SetFlag(CUSTOM_SKILL_USE_FLAG, abVal); }
    void SaveActiveEffect(BGSSaveFormBuffer *apSaveGameBuffer) const;
    static ActiveEffect *LoadActiveEffect(BGSLoadFormBuffer *apLoadGameBuffer);
    bool IsCaster(const Actor *apActor) const;
    void SetCastingSource(MagicSystem::CastingSource aeSource) { eCastingSource = aeSource; }
    MagicSystem::CastingSource QCastingSource() const { return eCastingSource; }
    void ForEachHitEffect(ActiveEffect::ForEachHitEffectVisitor &arVisitor);
    bool InRange(Actor *apCasterOverride) const;
    unsigned short QUniqueID() const { return usUniqueID; }
    void SetExplosionLocation(const NiPoint3 &arExplosionLocation);
    void ClearTarget();
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> &arBuffer, const char *apBeginTagFormat, const char *apEndTagFormat);
protected:
    void UpdateEffect(float afSecondsElapsed);
    void StartSound();
    void StartHitEffects();
    ActiveEffectReferenceEffectController &QHitEffectController() { return HitEffectController; }

    void SetFlag(ActiveEffect::ActiveEffectFlags aiFlag, bool abOn) {
        if (abOn)
            uiFlags |= aiFlag;
        else
            uiFlags &= ~aiFlag;
    }

    void SetConditionStatus(ActiveEffect::ConditionStatus aeConditionStatus) { eConditionStatus = aeConditionStatus; }
    void DoStandardCustomSkillUsage(float afSecondsElapsed);
    bool CheckSkillUseConditions() const;
    float QMagnitudeRaw() const { return fMagnitude; }
private:
    unsigned short FindNextUniqueID() const;
public:
    static const unsigned int uiTypeID;
private:
    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem *pSpell;
    EffectItem *pEffect;
    MagicTarget *pTarget;
    TESBoundObject *pSource;
    BSSimpleList<ReferenceEffect *> *pHitEffects;
    MagicItem *pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    unsigned int uiFlags;
    ActiveEffect::ConditionStatus eConditionStatus;
    unsigned short usUniqueID;
    MagicSystem::CastingSource eCastingSource;
};
