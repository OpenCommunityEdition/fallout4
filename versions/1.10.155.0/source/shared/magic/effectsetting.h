#pragma once
#include "bscore/bssimplelist.h"
#include "bscore/bstarray.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmenudisplayobject.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/magic/effectarchetype.h"
#include "shared/magic/magicsystemdefs.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/tesforms/world/bgsreferenceeffect.h"

class ActorValueInfo;
class BGSArtObject;
class BGSDualCastData;
class BGSExplosion;
class BGSImpactData;
class BGSImpactDataSet;
class BGSKeyword;
class BGSPerk;
class BGSProjectile;
class BGSReferenceEffect;
class BGSSoundDescriptorForm;
class BSTArrayHeapAllocator;
class EffectSetting;
class SpellItem;
class TBO_InstanceData;
class TESEffectShader;
class TESFile;
class TESImageSpaceModifier;
class TESObjectLIGH;
class TESObjectREFR;
namespace BSStreamer { class ScrapStreamer; }

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    enum EffectFlag {
        HOSTILE = 1,
        RECOVER,
        DETRIMENTAL = 4,
        SNAP_TO_NAVMESH = 8,
        NO_HIT_EVENT = 16,
        DYNAMIC_RESTART = 32,
        DISPEL_SAME_KEYWORD = 256,
        NO_DURATION = 512,
        NO_MAGNITUDE = 0x400,
        NO_AREA = 0x800,
        PERSIST = 0x1000,
        CREATE_SPELLMAKING = 0x2000,
        GORY_VISUALS = 0x4000,
        HIDDEN = 0x8000,
        NO_RECAST = 0x20000,
        USE_ASSOCIATED_WEAPON = 0x40000,
        DIFFICULTY_AFFECTS_MAGNITUDE = 0x80000,
        DIFFICULTY_AFFECTS_DURATION = 0x100000,
        POWER_AFFECTS_MAGNITUDE = 0x200000,
        POWER_AFFECTS_DURATION = 0x400000,
        DISABLED = 0x1000000,
        BARRIER_EFFECT = 0x2000000,
        PAINLESS = 0x4000000,
        NO_HIT_EFFECT = 0x8000000,
        NO_DEATH_DISPEL = 0x10000000,
        HAVOK_EXPLOSION = 0x20000000,
        ACCUMULATE = 0x40000000,
    };
    struct EffectSettingData {
        EffectSettingData()
            : iFlags(0), fBaseCost(0.0f), pAssociatedForm(0), pAssociatedSkill(0), pResistVariable(0), iNumCounterEffects(0), pLight(0),
              fTaperWeight(0.0f), pEffectShader(0), pEnchantEffect(0), iMinimumSkill(0), iSpellmakingArea(0),
              fSpellmakingChargeTime(0.0f), fTaperCurve(0.0f), fTaperDuration(0.0f), fSecondaryAVWeight(0.0f),
              eArchetype(EffectArchetypes::VALUE_MODIFIER), pPrimaryAV(0), pProjectileBase(0), pExplosion(0),
              eCastingType(MagicSystem::CASTING_COUNT), eDelivery(MagicSystem::DELIVERY_COUNT), pSecondaryAV(0), pCastingArt(0),
              pHitEffectArt(0), pImpactDataSet(0), fSkillUsageMult(0.0f), pDualCastData(0), fDualCastScale(1.0f), pEnchantEffectArt(0),
              pHitVisuals(0), pEnchantVisuals(0), pEquipAbility(0), pImageSpaceMod(0), pPerk(0),
              eCastingSoundLevel(static_cast<SOUND_LEVEL>(1)), fAIScore(0.0f), fAIDelayTime(0.0f) {}
        unsigned int iFlags;  // 0x0
        float fBaseCost;  // 0x4
        TESForm * pAssociatedForm;  // 0x8
        ActorValueInfo * pAssociatedSkill;  // 0x10
        ActorValueInfo * pResistVariable;  // 0x18
        short iNumCounterEffects;  // 0x20
        TESObjectLIGH * pLight;  // 0x28
        float fTaperWeight;  // 0x30
        TESEffectShader * pEffectShader;  // 0x38
        TESEffectShader * pEnchantEffect;  // 0x40
        int iMinimumSkill;  // 0x48
        int iSpellmakingArea;  // 0x4c
        float fSpellmakingChargeTime;  // 0x50
        float fTaperCurve;  // 0x54
        float fTaperDuration;  // 0x58
        float fSecondaryAVWeight;  // 0x5c
        EffectArchetypes::ArchetypeID eArchetype;  // 0x60
        ActorValueInfo * pPrimaryAV;  // 0x68
        BGSProjectile * pProjectileBase;  // 0x70
        BGSExplosion * pExplosion;  // 0x78
        MagicSystem::CastingType eCastingType;  // 0x80
        MagicSystem::Delivery eDelivery;  // 0x84
        ActorValueInfo * pSecondaryAV;  // 0x88
        BGSArtObject * pCastingArt;  // 0x90
        BGSArtObject * pHitEffectArt;  // 0x98
        BGSImpactDataSet * pImpactDataSet;  // 0xa0
        float fSkillUsageMult;  // 0xa8
        BGSDualCastData * pDualCastData;  // 0xb0
        float fDualCastScale;  // 0xb8
        BGSArtObject * pEnchantEffectArt;  // 0xc0
        BGSReferenceEffect * pHitVisuals;  // 0xc8
        BGSReferenceEffect * pEnchantVisuals;  // 0xd0
        SpellItem * pEquipAbility;  // 0xd8
        TESImageSpaceModifier * pImageSpaceMod;  // 0xe0
        BGSPerk * pPerk;  // 0xe8
        SOUND_LEVEL eCastingSoundLevel;  // 0xf0
        float fAIScore;  // 0xf4
        float fAIDelayTime;  // 0xf8
    };
    struct SoundPair {
        SoundPair(MagicSystem::SoundID aeID, BGSSoundDescriptorForm *apSound) : eID(aeID), pSound(apSound) {}
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        static unsigned int GetSaveSize();
        bool operator==(const EffectSetting::SoundPair &) const;
        MagicSystem::SoundID eID;  // 0x0
        BGSSoundDescriptorForm * pSound;  // 0x8
    };
    EffectSetting();
    virtual ~EffectSetting();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void Copy(TESForm * apCopy);
    virtual void ClearData();

    template <class Functor>
    static void ForEachCastingSound(Functor &arFunctor) {
        for (int i = MagicSystem::QFirstCastingSoundID(); i <= MagicSystem::QLastCastingSoundID(); ++i)
            arFunctor(static_cast<MagicSystem::SoundID>(i));
    }

    bool IsFlagSet(EffectSetting::EffectFlag aiFlag) const { return (data.iFlags & aiFlag) != 0; }
    bool IsFlagSetAll(unsigned int aiFlags) const { return (data.iFlags & aiFlags) == aiFlags; }
    bool IsFlagSetAny(unsigned int aiFlags) const { return (data.iFlags & aiFlags) != 0; }
    void SetFlag(EffectSetting::EffectFlag aiFlag, bool abValue) {
        if (abValue)
            data.iFlags |= aiFlag;
        else
            data.iFlags &= ~aiFlag;
    }
    void Disable() { data.iFlags |= 0x1000000; }
    void Enable() { data.iFlags &= ~0x1000000; }
    bool IsDisabled() const { return (data.iFlags & 0x1000000) != 0; }
    bool ShouldNegateMagnitude(const ActorValueInfo & arActorValue);
    bool IsAssociatedFormUsed() { return EffectArchetypes::GetAssociatedFormType(data.eArchetype) != 0; }
    bool IsAssociatedActorValueUsed() const { return EffectArchetypes::IsFlagSet(data.eArchetype, 2); }
    bool IsSecondaryActorValueUsed() const { return data.eArchetype == EffectArchetypes::DUAL_VALUE_MODIFIER; }
    bool IsKeywordUsed() const { return EffectArchetypes::GetAssociatedFormType(data.eArchetype) == KYWD_ID; }
    bool IsScriptEffect() const;
    bool IsBarrierEffect() const { return (data.iFlags >> 25) & 1; }
    bool CreatesProjectileOnLocation() const { return data.eDelivery == MagicSystem::TARGET_LOCATION && data.pProjectileBase; }
    bool IsSummonCreatureEffect() const { return EffectArchetypes::GetAssociatedFormType(data.eArchetype) == NPC__ID; }
    const BGSLocalizedString &GetEffectName() const { return GetFullNameString(); }
    void SetEffectName(const char * apEffectName);
    float QBaseCost() const { return data.fBaseCost; }
    void SetBaseCost(float afBaseCost) { data.fBaseCost = afBaseCost; }
    TESForm *QAssociatedForm() const { return data.pAssociatedForm; }
    void SetAssociatedForm(TESForm *);
    const ActorValueInfo *QPrimaryAV() const { return data.pPrimaryAV; }
    void SetPrimaryAV(ActorValueInfo *apInfo) { data.pPrimaryAV = apInfo; }
    const ActorValueInfo *QSecondaryAV() const { return data.pSecondaryAV; }
    void SetSecondaryAV(ActorValueInfo *apInfo) { data.pSecondaryAV = apInfo; }
    float GetSecondaryAVWeight() const { return data.pSecondaryAV ? data.fSecondaryAVWeight : 0.0f; }
    void SetSecondaryAVWeight(float afWeight) { data.fSecondaryAVWeight = data.pSecondaryAV ? afWeight : 0.0f; }
    bool QTaperEligible() const { return (data.iFlags & 0x600) == 0; }
    float GetTaperDuration() const { return QTaperEligible() ? data.fTaperDuration : 0.0f; }
    void SetTaperDuration(float afDuration) {
        if (QTaperEligible() && afDuration >= 0.0f)
            data.fTaperDuration = afDuration;
    }
    float GetTaperWeight() const { return QTaperEligible() ? data.fTaperWeight : 0.0f; }
    void SetTaperWeight(float afWeight) {
        if (QTaperEligible())
            data.fTaperWeight = afWeight;
    }
    float GetTaperCurve() const { return QTaperEligible() ? data.fTaperCurve : 0.0f; }
    void SetTaperCurve(float afCurve) {
        if (QTaperEligible())
            data.fTaperCurve = afCurve;
    }
    const ActorValueInfo *QAssociatedSkill() const { return data.pAssociatedSkill; }
    void SetAssociatedSkill(ActorValueInfo *apSkill) { data.pAssociatedSkill = apSkill; }
    const BSSimpleList<EffectSetting *> &QCounterEffects() const { return counterEffects; }
    int QNumCounterEffects() const;
    void SetCounterEffects(const BSSimpleList<EffectSetting *> & arCounterEffects);
    const ActorValueInfo * GetResistanceVariable() const;
    static EffectSetting * CreateFilter();
    bool FilterCompare(EffectSetting * apFilter, bool abAnyFlags, unsigned int aiFlagsNotSet);
    TESObjectLIGH *QLight() const { return data.pLight; }
    void SetLight(TESObjectLIGH *);
    TESImageSpaceModifier *QImageSpaceMod() const { return data.pImageSpaceMod; }
    void SetImageSpaceMod(TESImageSpaceModifier *);
    TESEffectShader *QEffectShader() const {
        if (data.pHitVisuals)
            return data.pHitVisuals->QEffectShader();
        return data.pEffectShader;
    }
    void SetEffectShader(TESEffectShader *);
    TESEffectShader *QEnchantEffectShader() const {
        if (data.pEnchantVisuals)
            return data.pEnchantVisuals->QEffectShader();
        return data.pEnchantEffect;
    }
    void SetEnchantEffectShader(TESEffectShader *);
    BGSArtObject *QEnchantEffectArt() const {
        if (data.pEnchantVisuals)
            return data.pEnchantVisuals->QArtObject();
        return data.pEnchantEffectArt;
    }
    void SetEnchantEffectArt(BGSArtObject *);
    void SetProjectile(BGSProjectile * apProjectile);
    BGSProjectile *QProjectile() const { return data.pProjectileBase; }
    void SetExplosion(BGSExplosion *);
    BGSExplosion *QExplosion() const { return data.pExplosion; }
    EffectArchetypes::ArchetypeID QEffectArchetype() const { return data.eArchetype; }
    void SetEffectArchetype(EffectArchetypes::ArchetypeID aeID);
    void SetCastingType(MagicSystem::CastingType aeCastingType) { data.eCastingType = aeCastingType; }
    MagicSystem::CastingType QCastingType() const { return data.eCastingType; }
    void SetDelivery(MagicSystem::Delivery aeDelivery) { data.eDelivery = aeDelivery; }
    MagicSystem::Delivery QDelivery() const { return data.eDelivery; }
    virtual const char * GetObjectTypeName() const;
    BGSArtObject *QCastingArt() const { return data.pCastingArt; }
    void SetCastingArt(BGSArtObject *);
    BGSArtObject *QHitEffectArt() const {
        if (data.pHitVisuals)
            return data.pHitVisuals->QArtObject();
        return data.pHitEffectArt;
    }
    void SetHitEffectArt(BGSArtObject *);
    BGSReferenceEffect *QHitVisuals() const { return data.pHitVisuals; }
    BGSReferenceEffect * QEnchantVisuals() const;
    BGSImpactDataSet *QImpactDataSet() const { return data.pImpactDataSet; }
    void SetImpactDataSet(BGSImpactDataSet *);
    BGSImpactData * GetImpactData(bool abDualCasting, unsigned int aehkMatType);
    float QSkillUsageMult() const { return data.fSkillUsageMult; }
    void SetSkillUsageMult(float afVal) { data.fSkillUsageMult = afVal; }
    BGSKeyword * GetAssociatedKeyword() const;
    virtual bool HasKeyword(const BGSKeyword * apKeyword, const TBO_InstanceData * apData) const;
    BGSSoundDescriptorForm * GetSound(MagicSystem::SoundID aeID) const;
    void SetSound(MagicSystem::SoundID aeID, BGSSoundDescriptorForm * apSound);
    int QMinimumSkill() const { return data.iMinimumSkill; }
    void SetMinimumSkill(int aiValue) { data.iMinimumSkill = aiValue; }
    int QSpellmakingArea() const { return data.iSpellmakingArea; }
    void SetSpellmakingArea(int aiValue) { data.iSpellmakingArea = aiValue; }
    float QSpellmakingChargeTime() const { return data.fSpellmakingChargeTime; }
    void SetSpellmakingChargeTime(float afValue) { data.fSpellmakingChargeTime = afValue; }
    BGSDualCastData *QDualCastData() const { return data.pDualCastData; }
    void SetDualCastData(BGSDualCastData *);
    float QDualCastScale() const { return data.fDualCastScale; }
    void SetDualCastScale(float afValue) { data.fDualCastScale = afValue; }
    SpellItem *QEquipAbility() const { return data.pEquipAbility; }
    void SetEquipAbility(SpellItem *);
    BGSProjectile * GetProjectile(bool abDualCasting);
    BGSExplosion * GetExplosion(bool abDualCasting);
    TESEffectShader * GetEffectShader(bool abDualCasting);
    BGSArtObject * GetHitEffectArt(bool abDualCasting);
    BGSImpactDataSet * GetImpactDataSet(bool abDualCasting);
    BGSPerk *QPerk() const { return data.pPerk; }
    void SetPerk(BGSPerk *);
    bool DoesExplosionHandleMagicFindTargets() const;
    bool IsHitEffectArtScaleOverridden() const;
    bool IsProjectileScaleOverridden() const;
    bool IsExplosionScaleOverridden() const;
    bool RewardsSkillUseWithoutTarget() const;
    const char *QMagicItemDescription() const { return strMagicItemDescription.QString(); }
    void SetMagicItemDescription(const char *);
    bool CheckConditions(TESObjectREFR * apEffectTarget, TESObjectREFR * apSpellCaster);
    bool HasConditions() const { return !Conditions.IsEmpty(); }
    void SetCastingSoundLevel(SOUND_LEVEL aeLevel) { data.eCastingSoundLevel = aeLevel; }
    SOUND_LEVEL QCastingSoundLevel() const { return data.eCastingSoundLevel; }
    void SetAIScore(float afValue) { data.fAIScore = afValue; }
    void SetAIDelayTime(float afValue) { data.fAIDelayTime = afValue; }
    float QAIScore() const { return data.fAIScore; }
    float QAIDelayTime() const { return data.fAIDelayTime; }
    bool IsAssociatedItemLoaded();
    bool IsAssociatedItemQueued();
    int IncAssociatedItemLoadedCount();
    int DecAssociatedItemLoadedCount();
    int QueueAssociatedItem();
    int QueueAssociatedItemFinished();
    bool IsEffectLoaded();
    bool IsEffectQueued();
    int IncEffectLoadedCount();
    int DecEffectLoadedCount();
    int QueueEffect();
    int QueueEffectFinished();
private:
    const ActorValueInfo *QResistanceVariable() const { return data.pResistVariable; }
    void SetResistanceVariable(ActorValueInfo *apInfo) { data.pResistVariable = apInfo; }
    unsigned int QFlags() { return data.iFlags; }
    void SetFlags(unsigned int aiFlags) { data.iFlags = aiFlags; }
    void SetNumCounterEffects(short);
public:
    static const unsigned int uiTypeID = MGEF_ID;
    bool (*pFilterValidationFunction)(EffectSetting *, void *);  // 0x60
    void * pFilterValidationItem;  // 0x68
protected:
    EffectSetting::EffectSettingData data;  // 0x70
    BSSimpleList<EffectSetting *> counterEffects;  // 0x170
    BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator> EffectSounds;  // 0x180
    BGSLocalizedString strMagicItemDescription;  // 0x198
    int iEffectLoadedCount;  // 0x1a0
    int iAssociatedItemLoadedCount;  // 0x1a4
    TESCondition Conditions;  // 0x1a8
};

struct EffectSettingDataSaveStruct {
    EffectSettingDataSaveStruct(EffectSetting::EffectSettingData * apData);
    EffectSettingDataSaveStruct();
    void CopyTo(EffectSetting::EffectSettingData * apData);
    unsigned int iFlags;  // 0x0
    float fBaseCost;  // 0x4
    unsigned int uiAssociatedForm;  // 0x8
    unsigned int uiAssociatedSkill;  // 0xc
    unsigned int uiResistVariable;  // 0x10
    short iNumCounterEffects;  // 0x14
    unsigned int uiLight;  // 0x18
    float fTaperWeight;  // 0x1c
    unsigned int uiEffectShader;  // 0x20
    unsigned int uiEnchantEffect;  // 0x24
    int iMinimumSkill;  // 0x28
    int iSpellmakingArea;  // 0x2c
    float fSpellmakingChargeTime;  // 0x30
    float fTaperCurve;  // 0x34
    float fTaperDuration;  // 0x38
    float fSecondaryAVWeight;  // 0x3c
    EffectArchetypes::ArchetypeID eArchetype;  // 0x40
    unsigned int uiPrimaryAV;  // 0x44
    unsigned int uiProjectileBase;  // 0x48
    unsigned int uiExplosion;  // 0x4c
    MagicSystem::CastingType eCastingType;  // 0x50
    MagicSystem::Delivery eDelivery;  // 0x54
    unsigned int uiSecondaryAV;  // 0x58
    unsigned int uiCastingArt;  // 0x5c
    unsigned int uiHitEffectArt;  // 0x60
    unsigned int uiImpactDataSet;  // 0x64
    float fSkillUsageMult;  // 0x68
    unsigned int uiDualCastData;  // 0x6c
    float fDualCastScale;  // 0x70
    unsigned int uiEnchantEffectArt;  // 0x74
    unsigned int uiHitVisuals;  // 0x78
    unsigned int uiEnchantVisuals;  // 0x7c
    unsigned int uiEquipAbility;  // 0x80
    unsigned int uiImageSpaceMod;  // 0x84
    unsigned int uiPerk;  // 0x88
    SOUND_LEVEL eCastingSoundLevel;  // 0x8c
    float fAIScore;  // 0x90
    float fAIDelayTime;  // 0x94
};
