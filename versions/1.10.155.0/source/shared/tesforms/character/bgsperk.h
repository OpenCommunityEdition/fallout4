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
    Event(const Actor * apAdder, const BGSPerk * apPerk, unsigned char auiRank);
    const Actor * pAdder;  // 0x0
    const BGSPerk * pPerk;  // 0x8
    unsigned char uiRank;  // 0x10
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
    unsigned char cPerkEntryType;  // 0x0
    unsigned char cRank;  // 0x1
    unsigned char cPriority;  // 0x2
};

class BGSPerkEntry {
public:
    virtual bool CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance ** apFilterForms, ConditionCheckParams & arConditionParams);
    virtual unsigned char GetFunction();
    virtual void * GetFunctionData();
    virtual ~BGSPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const = 0;
    virtual void ClearData();
    virtual void InitItem(TESForm * apOwner);
    virtual bool Load(TESFile * apFile);
    virtual void SetConditionParams(ConditionCheckParams & arParams, BGSObjectInstance ** apFilterForms);
    virtual void SetParent(BGSPerk *);
    virtual unsigned short GetID() const;
    virtual void ApplyPerkEntry(Actor *) = 0;
    virtual void RemovePerkEntry(Actor *) = 0;
    BGSPerkEntry();
    void InitializeFromSaveData(PerkEntrySaveData * apSaveData);
    static BGSPerkEntry * CreatePerkEntryOfType(PERK_ENTRY_TYPE aePerkEntryType, BGSPerk * apParent);
    unsigned char GetRank();
    unsigned char GetPriority();
    void SetRank(unsigned char);
    void SetPriority(unsigned char);
    static const unsigned short usInvalidIDC;
protected:
    unsigned char cRank;  // 0x8
    unsigned char cPriority;  // 0x9
};

struct QuestPerkEntryData {
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    TESQuest * pQuest;  // 0x0
    unsigned short uiQuestStage;  // 0x8
};

class BGSQuestPerkEntry : public BGSPerkEntry {
public:
    BGSQuestPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const;
    virtual void InitItem(TESForm * apOwner);
    virtual bool Load(TESFile * apFile);
    virtual void ApplyPerkEntry(Actor * apActor);
    virtual void RemovePerkEntry(Actor * apActor);
    TESQuest * GetQuest() const;
protected:
    QuestPerkEntryData Data;  // 0x10
};

class BGSAbilityPerkEntry : public BGSPerkEntry {
public:
    BGSAbilityPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const;
    virtual void InitItem(TESForm * apOwner);
    virtual bool Load(TESFile * apFile);
    virtual void ApplyPerkEntry(Actor * apActor);
    virtual void RemovePerkEntry(Actor * apActor);
    SpellItem * GetAbility() const;
protected:
    SpellItem * pAbility;  // 0x10
};

struct EntryPointPerkEntryData {
    void Endian();
    unsigned char cEntryPoint;  // 0x0
    unsigned char cFunction;  // 0x1
    unsigned char cNumConditions;  // 0x2
};

class BGSEntryPointPerkEntry : public BGSPerkEntry {
public:
    BGSEntryPointPerkEntry();
    virtual ~BGSEntryPointPerkEntry();
    virtual PERK_ENTRY_TYPE GetType() const;
    virtual bool CheckConditionFilters(unsigned int aiNumFilterForms, BGSObjectInstance ** apFilterForms, ConditionCheckParams & arConditionParams);
    virtual unsigned char GetFunction();
    virtual void * GetFunctionData();
    virtual void ClearData();
    virtual void InitItem(TESForm * apOwner);
    virtual bool Load(TESFile * apFile);
    unsigned char GetEntryPoint() const;
    virtual void SetParent(BGSPerk * apParent);
    virtual unsigned short GetID() const;
    virtual void SetConditionParams(ConditionCheckParams & arParams, BGSObjectInstance ** apFilterForms);
    virtual void ApplyPerkEntry(Actor * apActor);
    virtual void RemovePerkEntry(Actor * apActor);
protected:
    EntryPointPerkEntryData Data;  // 0x10
    BGSEntryPointFunctionData * pFunctionData;  // 0x18
    TESCondition * pConditionsArray;  // 0x20
    BGSPerk * pParent;  // 0x28
};

struct PerkData {
    void Endian();
    bool bTrait;  // 0x0
    unsigned char cLevel;  // 0x1
    unsigned char cNumRanks;  // 0x2
    bool bPlayable;  // 0x3
    bool bHidden;  // 0x4
};

struct PerkRankData {
    PerkRankData();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    bool operator==(const PerkRankData & arCompare);
    BGSPerk * pPerk;  // 0x0
    unsigned char cCurrentRank;  // 0x8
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
        FindPerkInRanksVisitor(const BGSPerk * apPerk);
        virtual BSContainer::ForEachResult operator()(PerkRankData * apPerkRankData);
        PerkRankData * QResult();
    private:
        const BGSPerk * pPerk;  // 0x8
        PerkRankData * pResult;  // 0x10
    };
    class AddPerkVisitor : public PerkRankVisitor {
        AddPerkVisitor();
    public:
        AddPerkVisitor(Actor * apOwner, BGSPerk * apPerk, unsigned char acRank);
        virtual BSContainer::ForEachResult operator()(PerkRankData * apPerkRankData);
        bool QApplied() const;
    private:
        Actor * pOwner;  // 0x8
        BGSPerk * pPerk;  // 0x10
        unsigned char cRank;  // 0x18
        bool bApplied;  // 0x19
    };
    class ApplyPerksVisitor : public PerkRankVisitor {
        ApplyPerksVisitor();
    public:
        ApplyPerksVisitor(Actor * apOwner);
        virtual BSContainer::ForEachResult operator()(PerkRankData * apPerkRankData);
    private:
        Actor * pOwner;  // 0x8
    };
    BGSPerk();
    virtual ~BGSPerk();
    static void Init();
    static void Kill();
    static void ValidatePerkChains();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void InitItemImpl();
    virtual bool Load(TESFile * apFile);
    bool AddPerkEntry(BGSPerkEntry * apPerkEntry);
    void RemovePerkEntry(BGSPerkEntry * apPerkEntry);
    unsigned int QNumPerkEntries() const;
    unsigned char GetNumRanks() const;
    void SetNumRanks(unsigned char);
    bool GetIsTrait() const;
    bool GetIsPlayable() const;
    char GetLevel() const;
    bool HasRequirements() const;
    bool IsPerkAvailable(TESObjectREFR * apActionRef) const;
    bool IsPerkAttainable(TESObjectREFR * apActionRef) const;
    bool IsPerkHidden() const;
    BGSPerk * QNextPerk() const;
    void SetNextPerk(BGSPerk * apPerk);
    BGSSoundDescriptorForm * QSound() const;
    void SetSound(BGSSoundDescriptorForm *);
    const BSFixedStringCS & QSWFFile() const;
    void SetSWFFile(const char *);
    static int PerkEntryRankSortFunction(BGSPerkEntry * apPerkEntry1, BGSPerkEntry * apPerkEntry2);
    static int PerkEntryPrioritySortFunction(BGSPerkEntry * apPerkEntry1, BGSPerkEntry * apPerkEntry2);
    void ApplyPerk(Actor * apActor, unsigned char acOldRank, unsigned char acNewRank);
    void RevertPerk(Actor * apActor, unsigned char acRank);
    void RemovePerk(Actor * apActor);
    void AddPerkEntryPoints(Actor * apActor, unsigned char acRank);
    void BuildDescriptionString(BSStringT<char, -1, DynamicMemoryManagementPol> & arOutText) const;
    void GetSPECIALForPerk(ActorValueInfo *& arSPECIALInfo, unsigned int & aSPECIALValue) const;
    static const unsigned int uiTypeID;
protected:
    PerkData Data;  // 0x58
    TESCondition PerkConditions;  // 0x60
    BSTArray<BGSPerkEntry *, BSTArrayHeapAllocator> PerkEntries;  // 0x68
    BGSPerk * pNextPerk;  // 0x80
    BGSSoundDescriptorForm * pSound;  // 0x88
    BSFixedStringCS SWFFile;  // 0x90
};
