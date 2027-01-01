#pragma once
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "shared/ai/tescondition.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesicon.h"

class Actor;
class ActorValueInfo;
class BGSEntryPointFunctionData;
class BGSObjectInstance;
class BGSPerk;
class BGSPerkEntry;
class BGSSoundDescriptorForm;
class BSTArrayHeapAllocator;
class SpellItem;
class TESCondition;
class TESFile;
class TESForm;
class TESObjectREFR;
class TESQuest;
struct ConditionCheckParams;
struct PerkEntrySaveData;
struct PerkRankData;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;
namespace BSStreamer { class ScrapStreamer; }

namespace PerkAdded {

struct Event {
    Event(const Actor *apAdder, const BGSPerk *apPerk, unsigned char auiRank) : pAdder(apAdder), pPerk(apPerk), uiRank(auiRank) {}
    const Actor *pAdder;
    const BGSPerk *pPerk;
    unsigned char uiRank;
};

}  // namespace PerkAdded

enum PERK_ENTRY_TYPE {
    PERK_ENTRY_TYPE_QUEST,
    PERK_ENTRY_TYPE_ABILITY,
    PERK_ENTRY_TYPE_ENTRY_POINT,
    PERK_ENTRY_TYPE_COUNT,
};

struct PerkEntrySaveData {
    void Endian();
    unsigned char cPerkEntryType;
    unsigned char cRank;
    unsigned char cPriority;
};

class BGSPerkEntry {
public:
    virtual bool CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance **apFilterForms, ConditionCheckParams &arConditionParams) {
        return false;
    }
    virtual unsigned char GetFunction() { return 0; }
    virtual void *GetFunctionData() { return 0; }
    virtual ~BGSPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const = 0;
    virtual void ClearData() {}
    virtual void InitItem(TESForm *apOwner) {}
    virtual bool Load(TESFile *apFile) { return true; }
    virtual void SetConditionParams(ConditionCheckParams &arParams, BGSObjectInstance **apFilterForms) {}
    virtual void SetParent(BGSPerk *);
    virtual unsigned short GetID() const;
    virtual void ApplyPerkEntry(Actor *) = 0;
    virtual void RemovePerkEntry(Actor *) = 0;
    BGSPerkEntry();
    void InitializeFromSaveData(PerkEntrySaveData *apSaveData);
    static BGSPerkEntry *CreatePerkEntryOfType(PERK_ENTRY_TYPE aePerkEntryType, BGSPerk *apParent);
    unsigned char GetRank() { return cRank; }
    unsigned char GetPriority() { return cPriority; }
    void SetRank(unsigned char);
    void SetPriority(unsigned char);
    static const unsigned short usInvalidIDC = 0xFFFF;
protected:
    unsigned char cRank;
    unsigned char cPriority;
};

struct QuestPerkEntryData {
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    TESQuest *pQuest;
    unsigned short uiQuestStage;
};

class BGSQuestPerkEntry : public BGSPerkEntry {
public:
    BGSQuestPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const { return PERK_ENTRY_TYPE_QUEST; }
    virtual void InitItem(TESForm *apOwner);
    virtual bool Load(TESFile *apFile);
    virtual void ApplyPerkEntry(Actor *apActor);
    virtual void RemovePerkEntry(Actor *apActor);
    TESQuest *GetQuest() const { return Data.pQuest; }
protected:
    QuestPerkEntryData Data;
};

class BGSAbilityPerkEntry : public BGSPerkEntry {
public:
    BGSAbilityPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const { return PERK_ENTRY_TYPE_ABILITY; }
    virtual void InitItem(TESForm *apOwner);
    virtual bool Load(TESFile *apFile);
    virtual void ApplyPerkEntry(Actor *apActor);
    virtual void RemovePerkEntry(Actor *apActor);
    SpellItem *GetAbility() const { return pAbility; }
protected:
    SpellItem *pAbility;
};

struct EntryPointPerkEntryData {
    void Endian();
    unsigned char cEntryPoint;
    unsigned char cFunction;
    unsigned char cNumConditions;
};

class BGSEntryPointPerkEntry : public BGSPerkEntry {
public:
    BGSEntryPointPerkEntry();
    virtual ~BGSEntryPointPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const { return PERK_ENTRY_TYPE_ENTRY_POINT; }
    virtual bool CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance **apFilterForms, ConditionCheckParams &arConditionParams);
    virtual unsigned char GetFunction() { return Data.cFunction; }
    virtual void *GetFunctionData() { return pFunctionData; }
    virtual void ClearData();
    virtual void InitItem(TESForm *apOwner);
    virtual bool Load(TESFile *apFile);
    unsigned char GetEntryPoint() const { return Data.cEntryPoint; }
    virtual void SetParent(BGSPerk *apParent);
    virtual unsigned short GetID() const;
    virtual void SetConditionParams(ConditionCheckParams &arParams, BGSObjectInstance **apFilterForms);
    virtual void ApplyPerkEntry(Actor *apActor);
    virtual void RemovePerkEntry(Actor *apActor);
protected:
    EntryPointPerkEntryData Data;
    BGSEntryPointFunctionData *pFunctionData;
    TESCondition *pConditionsArray;
    BGSPerk *pParent;
};

struct PerkData {
    void Endian();
    bool bTrait;
    unsigned char cLevel;
    unsigned char cNumRanks;
    bool bPlayable;
    bool bHidden;
};

struct PerkRankData {
    PerkRankData() : pPerk(0), cCurrentRank(1) {}
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    bool operator==(const PerkRankData &arCompare);
    BGSPerk *pPerk;
    unsigned char cCurrentRank;
};

class PerkEntryVisitor {
public:
    virtual BSContainer::ForEachResult operator()(BGSPerkEntry *) = 0;
};

class PerkRankVisitor {
public:
    virtual BSContainer::ForEachResult operator()(PerkRankData *) = 0;
};

class BGSPerk : public TESForm, public TESFullName, public TESDescription, public TESIcon {
public:
    class FindPerkInRanksVisitor : public PerkRankVisitor {
        FindPerkInRanksVisitor();
    public:
        FindPerkInRanksVisitor(const BGSPerk *apPerk) : pPerk(apPerk), pResult(0) {}
        virtual BSContainer::ForEachResult operator()(PerkRankData *apPerkRankData);
        PerkRankData *QResult() { return pResult; }
    private:
        const BGSPerk *pPerk;
        PerkRankData *pResult;
    };
    class AddPerkVisitor : public PerkRankVisitor {
        AddPerkVisitor();
    public:
        AddPerkVisitor(Actor *apOwner, BGSPerk *apPerk, unsigned char acRank)
            : pOwner(apOwner), pPerk(apPerk), cRank(acRank), bApplied(false) {}
        virtual BSContainer::ForEachResult operator()(PerkRankData *apPerkRankData);
        bool QApplied() const { return bApplied; }
    private:
        Actor *pOwner;
        BGSPerk *pPerk;
        unsigned char cRank;
        bool bApplied;
    };
    class ApplyPerksVisitor : public PerkRankVisitor {
        ApplyPerksVisitor();
    public:
        ApplyPerksVisitor(Actor *apOwner) : pOwner(apOwner) {}
        virtual BSContainer::ForEachResult operator()(PerkRankData *apPerkRankData);
    private:
        Actor *pOwner;
    };
    BGSPerk();
    virtual ~BGSPerk();
    static void Init();
    static void Kill();
    static void ValidatePerkChains();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    virtual bool Load(TESFile *apFile);
    bool AddPerkEntry(BGSPerkEntry *apPerkEntry);
    void RemovePerkEntry(BGSPerkEntry *apPerkEntry);
    unsigned int QNumPerkEntries() const;
    unsigned char GetNumRanks() const { return Data.cNumRanks; }
    void SetNumRanks(unsigned char);
    bool GetIsTrait() const;
    bool GetIsPlayable() const;
    char GetLevel() const { return Data.cLevel; }
    bool HasRequirements() const { return PerkConditions.GetConditionItems() != 0; }
    bool IsPerkAvailable(TESObjectREFR *apActionRef) const { return PerkConditions.IsTrue(apActionRef, 0); }
    bool IsPerkAttainable(TESObjectREFR *apActionRef) const;
    bool IsPerkHidden() const { return Data.bHidden; }
    BGSPerk *QNextPerk() const { return pNextPerk; }
    void SetNextPerk(BGSPerk *apPerk) { pNextPerk = apPerk; }
    BGSSoundDescriptorForm *QSound() const { return pSound; }
    void SetSound(BGSSoundDescriptorForm *);
    const BSFixedStringCS &QSWFFile() const { return SWFFile; }
    void SetSWFFile(const char *);
    static int PerkEntryRankSortFunction(BGSPerkEntry *apPerkEntry1, BGSPerkEntry *apPerkEntry2);
    static int PerkEntryPrioritySortFunction(BGSPerkEntry *apPerkEntry1, BGSPerkEntry *apPerkEntry2);
    void ApplyPerk(Actor *apActor, unsigned char acOldRank, unsigned char acNewRank);
    void RevertPerk(Actor *apActor, unsigned char acRank);
    void RemovePerk(Actor *apActor);
    void AddPerkEntryPoints(Actor *apActor, unsigned char acRank);
    void BuildDescriptionString(BSStringT<char, -1, DynamicMemoryManagementPol> &arOutText) const;
    void GetSPECIALForPerk(ActorValueInfo *&arSPECIALInfo, unsigned int &aSPECIALValue) const;
    static const unsigned int uiTypeID = PERK_ID;
protected:
    PerkData Data;
    TESCondition PerkConditions;
    BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> PerkEntries;
    BGSPerk *pNextPerk;
    BGSSoundDescriptorForm *pSound;
    BSFixedStringCS SWFFile;
};
