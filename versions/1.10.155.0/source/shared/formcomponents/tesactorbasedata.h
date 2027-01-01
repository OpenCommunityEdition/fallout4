#pragma once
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
    int iActorBaseFlags;  // 0x0
    short sXPValueOffset;  // 0x4
    unsigned short sLevel;  // 0x6
    unsigned short usCalcLevelMin;  // 0x8
    unsigned short usCalcLevelMax;  // 0xa
    unsigned short usBaseDisposition;  // 0xc
    unsigned short sTemplateUseFlags;  // 0xe
    short sBleedoutOverride;  // 0x10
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
    virtual void CopyFromTemplateForms(TESActorBase ** appForceTemplateA);
    virtual bool GetIsGhost() const;
    virtual bool GetInvulnerable() const;
    TESActorBaseData();
    virtual ~TESActorBaseData();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    bool QCalcForAllTemplates() const;
    bool QCopiedTemplate();
    void SetCopiedTemplate(bool abVal);
    void SetTemplateUseFlag(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag, bool abVal);
    bool GetTemplateUseFlag(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag) const;
    TESForm * QBaseTemplateForm() const;
    TESForm * GetTemplateForm(TESActorBaseData::TEMPLATE_USE_FLAG aeFlag) const;
    void SetBaseTemplateForm(TESForm * apTemplate);
    void SetTemplateForm(TESForm * apTemplate, TESActorBaseData::TEMPLATE_USE_FLAG aeFlag);
    unsigned short QTemplateUseFlags();
    void SetTemplateUseFlags(unsigned short asVal);
    bool GetUsesLeveledTemplate(unsigned int aCheckFlags) const;
    bool GetUsesTemplate() const;
    bool IsTemplateLeveled(unsigned int aCheckFlags) const;
    bool ShouldCalcLegendary() const;
    void CalcTemplateForRef(TESObjectREFR * apRef, bool abSkipInit);
    static TESActorBase * CreateTemplateActorBase(TESActorBase * apOriginalBase, TESActorBase ** appTemplateBaseA);
    static bool HasCircularTemplateHierarchy(TESActorBase * apBase);
    static bool IsActorBaseInTemplateHierarchy(TESActorBase * apCheckBase, TESActorBase * apBase);
    static TESForm * GetLeveledTemplateForFlagInHierarchy(TESActorBase * apBase, TESActorBaseData::TEMPLATE_USE_FLAG aeFlag);
    int * GetFlags();
    void SetFlags(int aiNewFlags);
    bool GetFlagBit(int aiFlag) const;
    void SetFlagBit(int aiFlag, bool abVal, bool abAddChange);
    bool GetEssential();
    void SetEssential(bool abVal);
    bool GetNotEffectStealthMeter();
    void SetNotEffectStealthMeter(bool);
    bool GetNoActivation() const;
    void SetNoActivation(bool);
    bool GetProtected();
    void SetProtected(bool abVal);
    bool GetSimple() const;
    void SetSimple(bool);
    bool QUnique() const;
    void SetUnique(bool);
    bool GetRespawn() const;
    void SetRespawn(bool);
    bool GetMatchesPCLevel() const;
    void SetMatchesPCLevel(bool abVal);
    bool GetSummonable() const;
    void SetSummonable(bool);
    bool GetNoRumors() const;
    void SetNoRumors(bool);
    void SetIsGhost(bool);
    void SetInvulnerable(bool abVal);
    bool GetIsBleedoutOverridden() const;
    void SetBleedoutOverridden(bool abVal);
    short QBleedoutOverride() const;
    void SetBleedoutOverride(short asBleedoutOverride);
    unsigned short GetLevelExact() const;
    unsigned short GetLevel() const;
    void SetLevel(unsigned short asValue);
    unsigned short GetCalcLevelMin() const;
    void SetCalcLevelMin(unsigned short asVal);
    unsigned short GetCalcLevelMax() const;
    void SetCalcLevelMax(unsigned short asVal);
    unsigned short GetBaseDisposition();
    void SetBaseDisposition(unsigned short asVal);
    TESLevItem * GetDeathItem();
    void SetDeathItem(TESLevItem * apItem);
    short QXPValueOffset() const;
    void SetXPValueOffset(short asXPValue);
    int GetFactionReaction(TESActorBase * apActorBase, int & airank);
    char GetFactionRank(const TESFaction * apFactionC, bool abPC) const;
    void SetFactionRank(TESFaction * apFaction, char acRank);
    bool IsInCombatantFaction() const;
    const BSTArray<FACTION_RANK, BSTArrayHeapAllocator> & GetFactionRanks() const;
    void SetVoiceType(BGSVoiceType * apVoiceType);
    BGSVoiceType * GetVoiceType() const;
    void AddFormChange(int aiChangeFlags);
    void RemoveFormChange(int aiChangeFlags);
    void AddChangeFlags(int aiChangeFlags);
    void RemoveChangeFlags(int aiChangeFlags);
    int GetChangeFlags();
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void SetPCFactionFlags(PC_FACTION_FLAG aeflag);
    bool IsInFaction(const TESFaction * apFaction) const;
protected:
    void ClearFactions();
    void CopyFactions(const TESActorBaseData & arCopyFrom);
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> & GetFactionRanksP();
public:
    static const unsigned int uiComponentType;
    static const char * pAlignmentNames[5];
    static float pfDefaultAlignmentValues[5];
    static SettingT<GameSettingCollection> fAlignVeryEvilMaxKarma;
    static SettingT<GameSettingCollection> fAlignEvilMaxKarma;
    static SettingT<GameSettingCollection> fAlignGoodMinKarma;
    static SettingT<GameSettingCollection> fAlignVeryGoodMinKarma;
    static SettingT<GameSettingCollection> iBaseDisposition;
protected:
    ACTOR_BASE_DATA actorData;  // 0x8
    int iChangeFlags;  // 0x1c
    TESLevItem * pDeathItem;  // 0x20
    BGSVoiceType * pVoiceType;  // 0x28
    TESForm * pBaseTemplateForm;  // 0x30
    TESForm ** ppTemplateFormA;  // 0x38
    TESGlobal * pLegendChance;  // 0x40
    TESForm * pLegendTemplate;  // 0x48
private:
    BSTArray<FACTION_RANK, BSTArrayHeapAllocator> FactionsA;  // 0x50
};
