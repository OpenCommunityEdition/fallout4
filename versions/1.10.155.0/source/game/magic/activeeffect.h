#pragma once
#include "bsaudio/bssoundhandle.h"
#include "bscore/bscoretypes.h"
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
    CheckTargetArgs(MagicTarget * apTarget, Actor * apCaster, float afMagnitude, EffectSetting * apEffect, MagicItem * apSpell);
    CheckTargetArgs();
    MagicTarget * pTarget;  // 0x0
    Actor * pCaster;  // 0x8
    float fMagnitude;  // 0x10
    EffectSetting * pEffectSetting;  // 0x18
    MagicItem * pSpell;  // 0x20
    bool bDualCast;  // 0x28
    ActiveEffectFactory::CheckTargetArgs::FailReason eFailReason;  // 0x2c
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
        virtual ~ForEachHitEffectVisitor();
        virtual BSContainer::ForEachResult operator()(ReferenceEffect &) = 0;
    };
    virtual ~ActiveEffect();
    virtual void AdjustForPerks(Actor * apCaster, MagicTarget * apTarget);
    virtual void OnAdd(MagicTarget *);
    virtual void OnRemove();
    virtual TESObjectREFR * GetVisualsTarget() const;
    virtual void Update(float);
    virtual void EvaluateConditions(float afTimeDelta, bool abForceUpdate);
    virtual void EvaluateActiveStatus(float afTimeDelta, bool abForceUpdate);
    virtual bool IsCausingHealthDamage();
    virtual bool IsCausingRadDamage();
    virtual void SetLocation(const NiPoint3 &);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void FinishLoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *);
    virtual int Compare(ActiveEffect * apCompare);
    virtual void HandleEvent(const BSFixedString &);
    virtual void SwitchAttachedRoot(NiNode *, NiNode *);
    virtual void HandleQueuedStart();
    virtual bool ShouldDispelOnDeath() const;
    virtual bool GetAllowMultipleCastingSourceStacking() const;
    virtual void ClearTargetImpl();
protected:
    virtual void Start();
    virtual void Finish();
    virtual bool CanFinish() const;
    virtual bool CheckCustomSkillUseConditions() const;
    virtual float GetCustomSkillUseMagnitudeMultiplier(float) const;
public:
    ActiveEffect(Actor * apCaster, MagicItem * apSpell, EffectItem * apEffect);
    void StopHitEffects();
    static bool CheckTargetActorsOnly(ActiveEffectFactory::CheckTargetArgs & arArgs);
    void Adjust(float afMultiplier, bool abOnlyHostile);
    void SetTarget(MagicTarget * apTarget);
    MagicTarget * QTarget() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QCaster() const;
    void SetSourceNode(NiNode * apSourceNode);
    NiNode * QSourceNode() const;
    MagicItem * QSpell() const;
    EffectItem * QEffectItem() const;
    EffectSetting * QEffectSetting() const;
    float GetMagnitude() const;
    void SetMagnitude(float afMagnitude);
    float QDuration() const;
    void SetDuration(float afDuration);
    void SetElapsedTime(float afValue);
    float QElapsedTime() const;
    bool QQueuedForRemoval() const;
    void SetQueuedForRemoval(bool abValue);
    void Restart();
    void SetEnchantmentSource(TESBoundObject * apSource, bool abWornEnchantment);
    TESBoundObject * QEnchantmentSource() const;
    void SetDisplacementSpell(MagicItem * apObject);
    MagicItem * QDisplacementSpell() const;
    bool CheckDisplacementSpellOnTarget();
    void Dispel(bool abForceNow);
    bool QConditionsOK() const;
    bool ShouldUpdate() const;
    void RemoveHitEffect(ReferenceEffect * apHitEffect);
    void InstantiateHitEffects();
    void ForceNoHitEffect();
    bool IsFlagSet(unsigned int aiFlag) const;
    bool IsFlagSet(ActiveEffect::ActiveEffectFlags aiFlag) const;
    bool IsDead() const;
    bool IsDone() const;
    bool IsFinished() const;
    bool IsStarted() const;
    bool IsActive() const;
    bool FromWornEnchantment() const;
    bool HasConditions() const;
    bool IsExpired() const;
    void SetDead(bool abDead);
    void EnableAudioVisuals(bool abOn);
    void SetDualCasting(bool abDual);
    void SetLoadCasting(bool abLoadCast);
    void SetCustomSkillUseFlag(bool abVal);
    void SaveActiveEffect(BGSSaveFormBuffer * apSaveGameBuffer) const;
    static ActiveEffect * LoadActiveEffect(BGSLoadFormBuffer * apLoadGameBuffer);
    bool IsCaster(const Actor * apActor) const;
    void SetCastingSource(MagicSystem::CastingSource aeSource);
    MagicSystem::CastingSource QCastingSource() const;
    void ForEachHitEffect(ActiveEffect::ForEachHitEffectVisitor & arVisitor);
    bool InRange(Actor * apCasterOverride) const;
    unsigned short QUniqueID() const;
    void SetExplosionLocation(const NiPoint3 & arExplosionLocation);
    void ClearTarget();
    void GetDescription(BSStringT<char, -1, DynamicMemoryManagementPol> & arBuffer, const char * apBeginTagFormat, const char * apEndTagFormat);
protected:
    void UpdateEffect(float afSecondsElapsed);
    void StartSound();
    void StartHitEffects();
    ActiveEffectReferenceEffectController & QHitEffectController();
    void SetFlag(ActiveEffect::ActiveEffectFlags aiFlag, bool abOn);
    void SetConditionStatus(ActiveEffect::ConditionStatus aeConditionStatus);
    void DoStandardCustomSkillUsage(float afSecondsElapsed);
    bool CheckSkillUseConditions() const;
    float QMagnitudeRaw() const;
private:
    unsigned short FindNextUniqueID() const;
public:
    static const unsigned int uiTypeID;
private:
    ActiveEffectReferenceEffectController HitEffectController;  // 0x10
    BSSoundHandle PersistentSound;  // 0x30
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;  // 0x38
    NiPointer<NiNode> spSourceNode;  // 0x40
    MagicItem * pSpell;  // 0x48
    EffectItem * pEffect;  // 0x50
    MagicTarget * pTarget;  // 0x58
    TESBoundObject * pSource;  // 0x60
    BSSimpleList<ReferenceEffect *> * pHitEffects;  // 0x68
    MagicItem * pDisplacementSpell;  // 0x70
    float fElapsedSeconds;  // 0x78
    float fDuration;  // 0x7c
    float fMagnitude;  // 0x80
    unsigned int uiFlags;  // 0x84
    ActiveEffect::ConditionStatus eConditionStatus;  // 0x88
    unsigned short usUniqueID;  // 0x8c
    MagicSystem::CastingSource eCastingSource;  // 0x90
};
