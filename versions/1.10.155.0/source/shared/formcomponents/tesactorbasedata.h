#pragma once
#include "shared/misc/xgamesetting.h"
#include "bscore/bstarray.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/sharedenums.h"

class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BGSVoiceType;
class BSTArrayHeapAllocator;
class GameSettingCollection;
class TESActorBase;
class TESActorBaseData;
class TESFaction;
class TESForm;
class TESGlobal;
class TESLevItem;
class TESObjectREFR;
struct FACTION_RANK;
template <class T> class SettingT;

struct ACTOR_BASE_DATA {
    int iActorBaseFlags;
    short sXPValueOffset;
    unsigned short sLevel;
    unsigned short usCalcLevelMin;
    unsigned short usCalcLevelMax;
    unsigned short usBaseDisposition;
    unsigned short sTemplateUseFlags;
    short sBleedoutOverride;
};

class TESActorBaseData : public BaseFormComponent {
public:
    enum TEMPLATE_USE_FLAG {
        TU_TRAITS,
        TU_STATS,
        TU_FACTIONS,
        TU_SPELLS,
        TU_AIDATA,
        TU_AIPACKAGES,
        TU_UNUSED,
        TU_BASEDATA,
        TU_INVENTORY,
        TU_SCRIPT,
        TU_AIDEFPACKLIST,
        TU_ATTACKDATA,
        TU_KEYWORDS,
        TU_COUNT,
        TU_COPIED = 15,
    };
    enum ALIGNMENT {
        ALIGNMENT_GOOD,
        ALIGNMENT_NEUTRAL,
        ALIGNMENT_EVIL,
        ALIGNMENT_VERY_GOOD,
        ALIGNMENT_VERY_EVIL,
        ALIGNMENT_COUNT,
    };
    virtual void CopyFromTemplateForms(TESActorBase **appForceTemplateA) {}
    virtual bool GetIsGhost() const { return (actorData.iActorBaseFlags & 0x20000000) ? true : false; }
    virtual bool GetInvulnerable() const { return (actorData.iActorBaseFlags & 0x80000000) ? true : false; }
    TESActorBaseData();
    virtual ~TESActorBaseData();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    bool QCalcForAllTemplates() const { return (actorData.iActorBaseFlags & 0x200) ? true : false; }
    bool QCopiedTemplate();
    void SetCopiedTemplate(bool abVal);
    void SetTemplateUseFlag(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag, bool abVal);
    bool GetTemplateUseFlag(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag) const;
    TESForm *QBaseTemplateForm() const;
    TESForm *GetTemplateForm(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag) const;
    void SetBaseTemplateForm(TESForm *apTemplate);
    void SetTemplateForm(TESForm *apTemplate, TESActorBaseData::TEMPLATE_USE_FLAG aeFlag);
    unsigned short QTemplateUseFlags();
    void SetTemplateUseFlags(unsigned short asVal);
    bool GetUsesLeveledTemplate(unsigned int aCheckFlags) const;
    bool GetUsesTemplate() const;
    bool IsTemplateLeveled(unsigned int aCheckFlags) const;
    bool ShouldCalcLegendary() const;
    void CalcTemplateForRef(TESObjectREFR *apRef, bool abSkipInit);
    static TESActorBase *CreateTemplateActorBase(TESActorBase *apOriginalBase, TESActorBase **appTemplateBaseA);
    static bool HasCircularTemplateHierarchy(TESActorBase *apBase);
    static bool IsActorBaseInTemplateHierarchy(TESActorBase *apCheckBase, TESActorBase *apBase);
    static TESForm *GetLeveledTemplateForFlagInHierarchy(TESActorBase *apBase, TESActorBaseData::TEMPLATE_USE_FLAG aeFlag);
    int *GetFlags() { return &actorData.iActorBaseFlags; }
    void SetFlags(int aiNewFlags);
    bool GetFlagBit(int aiFlag) const { return (actorData.iActorBaseFlags & aiFlag) != 0; }
    void SetFlagBit(int aiFlag, bool abVal, bool abAddChange);
    bool GetEssential() { return (actorData.iActorBaseFlags & 0x2) ? true : false; }
    void SetEssential(bool abVal) {
        if (abVal)
            SetFlagBit(0x800, false, true);
        SetFlagBit(0x2, abVal, true);
    }
    bool GetNotEffectStealthMeter() { return (actorData.iActorBaseFlags & 0x40) ? true : false; }
    void SetNotEffectStealthMeter(bool);
    bool GetNoActivation() const { return (actorData.iActorBaseFlags & 0x800000) ? true : false; }
    void SetNoActivation(bool);
    bool GetProtected() { return (actorData.iActorBaseFlags & 0x800) ? true : false; }
    void SetProtected(bool abVal) {
        if (abVal)
            SetFlagBit(0x2, false, true);
        SetFlagBit(0x800, abVal, true);
    }
    bool GetSimple() const { return (actorData.iActorBaseFlags & 0x100000) ? true : false; }
    void SetSimple(bool);
    bool QUnique() const { return (actorData.iActorBaseFlags & 0x20) ? true : false; }
    void SetUnique(bool);
    bool GetRespawn() const { return (actorData.iActorBaseFlags & 0x8) ? true : false; }
    void SetRespawn(bool);
    bool GetMatchesPCLevel() const { return (actorData.iActorBaseFlags & 0x80) ? true : false; }
    void SetMatchesPCLevel(bool abVal) { SetFlagBit(128, abVal, true); }
    bool GetSummonable() const;
    void SetSummonable(bool);
    bool GetNoRumors() const { return (actorData.iActorBaseFlags & 0x2000) ? true : false; }
    void SetNoRumors(bool);
    void SetIsGhost(bool);
    void SetInvulnerable(bool abVal) { SetFlagBit(-2147483648, abVal, true); }
    bool GetIsBleedoutOverridden() const { return (actorData.iActorBaseFlags & 0x40000) ? true : false; }
    void SetBleedoutOverridden(bool abVal) { SetFlagBit(0x40000, abVal, true); }
    short QBleedoutOverride() const { return actorData.sBleedoutOverride; }
    void SetBleedoutOverride(short asBleedoutOverride) { actorData.sBleedoutOverride = asBleedoutOverride; }
    unsigned short GetLevelExact() const { return actorData.sLevel; }
    unsigned short GetLevel() const;
    void SetLevel(unsigned short asValue);
    unsigned short GetCalcLevelMin() const { return actorData.usCalcLevelMin; }
    void SetCalcLevelMin(unsigned short asVal);
    unsigned short GetCalcLevelMax() const { return actorData.usCalcLevelMax; }
    void SetCalcLevelMax(unsigned short asVal);
    unsigned short GetBaseDisposition() { return actorData.usBaseDisposition; }
    void SetBaseDisposition(unsigned short asVal);
    TESLevItem *GetDeathItem() { return pDeathItem; }
    void SetDeathItem(TESLevItem *apItem) { pDeathItem = apItem; }
    short QXPValueOffset() const { return actorData.sXPValueOffset; }
    void SetXPValueOffset(short asXPValue);
    int GetFactionReaction(TESActorBase *apActorBase, int &airank);
    char GetFactionRank(const TESFaction *apFactionC, bool abPC) const;
    void SetFactionRank(TESFaction *apFaction, char acRank);
    bool IsInCombatantFaction() const;
    const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &GetFactionRanks() const { return FactionsA; }
    void SetVoiceType(BGSVoiceType *apVoiceType);
    BGSVoiceType *GetVoiceType() const { return pVoiceType; }
    void AddFormChange(int aiChangeFlags);
    void RemoveFormChange(int aiChangeFlags);
    void AddChangeFlags(int aiChangeFlags);
    void RemoveChangeFlags(int aiChangeFlags);
    int GetChangeFlags() { return iChangeFlags; }
    void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    void SetPCFactionFlags(PC_FACTION_FLAG aeflag);
    bool IsInFaction(const TESFaction *apFaction) const;
protected:
    void ClearFactions();
    void CopyFactions(const TESActorBaseData &arCopyFrom);
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> &GetFactionRanksP();
public:
    static const unsigned int uiComponentType = 'DBAC';
    static const char *pAlignmentNames[5];
    static float pfDefaultAlignmentValues[5];
    static SettingT<GameSettingCollection> fAlignVeryEvilMaxKarma;
    static SettingT<GameSettingCollection> fAlignEvilMaxKarma;
    static SettingT<GameSettingCollection> fAlignGoodMinKarma;
    static SettingT<GameSettingCollection> fAlignVeryGoodMinKarma;
    static SettingT<GameSettingCollection> iBaseDisposition;
protected:
    ACTOR_BASE_DATA actorData;
    int iChangeFlags;
    TESLevItem *pDeathItem;
    BGSVoiceType *pVoiceType;
    TESForm *pBaseTemplateForm;
    TESForm **ppTemplateFormA;
    TESGlobal *pLegendChance;
    TESForm *pLegendTemplate;
private:
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;
};
