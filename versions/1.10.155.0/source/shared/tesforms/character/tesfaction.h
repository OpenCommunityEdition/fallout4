#pragma once
#include "bscore/bssimplelist.h"
#include "game/ai/aitimer.h"
#include "shared/ai/packagedefs.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesreactionform.h"
#include "shared/formcomponents/testexture.h"
#include "shared/misc/bgslocalizedstring.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/tesnpcdef.h"

class BGSListForm;
class BGSLoadFormBuffer;
class BGSOutfit;
class BGSSaveFormBuffer;
class PackageLocation;
class TESCondition;
class TESFaction;
class TESFile;
class TESNPC;
class TESObjectREFR;
struct FACTION_CRIME_DATA;
struct FACTION_DATA;
struct FACTION_VENDOR_DATA;
struct RANK_DATA;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BSStreamer { class ScrapStreamer; }

struct FACTION_RANK {
    FACTION_RANK(TESFaction * apFaction, char acRank);
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    TESFaction * pFaction;  // 0x0
    char cRank;  // 0x8
};

struct RANK_DATA {
    BGSLocalizedString MaleRankTitle;  // 0x0
    BGSLocalizedString FemaleRankTitle;  // 0x8
    TESTexture TextureInsignia;  // 0x10
};

struct FACTION_DATA_OLD {
    char cFlags;  // 0x0
};

struct FACTION_DATA {
    unsigned int iFlags;  // 0x0
};

struct FACTION_CRIME_DATA_VALUES {
    bool bArrest;  // 0x0
    bool bAttackOnSight;  // 0x1
    unsigned short iMurderCrimeGold;  // 0x2
    unsigned short iAssaultCrimeGold;  // 0x4
    unsigned short iTrespassCrimeGold;  // 0x6
    unsigned short iPickpocketCrimeGold;  // 0x8
    float fStealCrimeGoldMult;  // 0xc
    unsigned short iEscapeCrimeGold;  // 0x10
    unsigned short iUnused;  // 0x12
};

struct FACTION_VENDOR_DATA_VALUES {
    unsigned short iStartHour;  // 0x0
    unsigned short iEndHour;  // 0x2
    unsigned int iLocationRadius;  // 0x4
    bool bBuysStolen;  // 0x8
    bool bNotBuySell;  // 0x9
    bool bBuysNonStolen;  // 0xa
};

struct FACTION_CRIME_DATA {
    TESObjectREFR * pFactionJailMarker;  // 0x0
    TESObjectREFR * pFactionWaitMarker;  // 0x8
    TESObjectREFR * pFactionStolenContainer;  // 0x10
    TESObjectREFR * pFactionPlayerInventoryContainer;  // 0x18
    BGSListForm * pCrimeGroup;  // 0x20
    BGSOutfit * pJailOutfit;  // 0x28
    FACTION_CRIME_DATA_VALUES Crimevalues;  // 0x30
};

struct FACTION_VENDOR_DATA {
    FACTION_VENDOR_DATA_VALUES VendorValues;  // 0x0
    PackageLocation * pVendorLocation;  // 0x10
    TESCondition * pVendorConditions;  // 0x18
    BGSListForm * pVendorSellBuyList;  // 0x20
    TESObjectREFR * pMerchantContainer;  // 0x28
    unsigned int uiLastDayReset;  // 0x30
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    TESFaction();
    virtual ~TESFaction();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    FACTION_DATA * GetData();
    const FACTION_CRIME_DATA * GetCrimeData() const;
    const FACTION_VENDOR_DATA * GetVendorData() const;
    bool TryResetVendorContainer();
    int GetMaxRank();
    const char * GetRankName(SEX aiRank, RANK_DATA * aiSex) const;
    const char * GetRankName(int aiRank, SEX aiSex) const;
    const char * GetRankInsignia(int aiRank);
    void SetRankInsignia(int aiRank, const char * apImageFile);
    bool GetHidden() const;
    void SetHidden(bool);
    bool QIgnoreMurder() const;
    void SetIgnoreMurder(bool);
    bool QIgnoreAssault() const;
    void SetIgnoreAssault(bool);
    bool QIgnoreStealing() const;
    void SetIgnoreStealing(bool);
    bool QIgnoreTrespass() const;
    void SetIgnoreTrespass(bool);
    bool QIgnorePickpocket() const;
    void SetIgnorePickpocket(bool);
    bool QReportCrimesAgainstMembers() const;
    void SetReportCrimesAgainstMembers(bool);
    bool QCrimeGoldUseDefaults() const;
    void SetCrimeGoldUseDefaults(bool);
    bool GetSpecialCombat() const;
    void SetSpecialCombat(bool);
    bool GetPCExpelled() const;
    void SetPCExpelled(bool abVal);
    bool GetPCAnEnemy();
    void SetPCAnEnemy(bool abVal, bool abClearCrime);
    bool GetPCMurder() const;
    void SetPCMurder(bool abVal);
    bool GetPCAttack() const;
    void SetPCAttack(bool abVal);
    bool GetTrackCrime() const;
    void SetTrackCrime(bool);
    bool GetVendorFaction() const;
    void SetVendorFaction(bool);
    bool QOwnershipFaction() const;
    void SetOwnershipFaction(bool);
    bool QVendorBuysStolen() const;
    void SetVendorBuysStolen(bool);
    bool QVendorBuysNonStolen() const;
    void SetVendorBuysNonStolen(bool);
    unsigned int QVendorRadius() const;
    void SetVendorRadius(unsigned int);
    unsigned short QVendorStartHour() const;
    void SetVendorStartHour(unsigned short);
    unsigned short QVendorEndHour() const;
    void SetVendorEndHour(unsigned short);
    bool QVendorNotBuySell() const;
    void SetVendorNotBuySell(bool);
    bool QHasItemsForSale() const;
    TESObjectREFR * QJailMarker() const;
    void SetJailMarker(TESObjectREFR * apJailMarker);
    TESObjectREFR * QWaitMarker() const;
    void SetWaitMarker(TESObjectREFR *);
    TESObjectREFR * QStolenContainer() const;
    void SetStolenContainer(TESObjectREFR *);
    TESObjectREFR * QPlayerInventoryContainer() const;
    void SetPlayerInventoryContainer(TESObjectREFR *);
    BGSListForm * QCrimeGroup() const;
    void SetCrimeGroup(BGSListForm *);
    BGSOutfit * QJailOutfit() const;
    void SetJailOutfit(BGSOutfit *);
    unsigned short QMurderCrimeGold() const;
    void SetMurderCrimeGold(unsigned short);
    unsigned short QAssaultCrimeGold() const;
    void SetAssaultCrimeGold(unsigned short);
    unsigned short QTrespassCrimeGold() const;
    void SetTrespassCrimeGold(unsigned short);
    unsigned short QPickpocketCrimeGold() const;
    void SetPickpocketCrimeGold(unsigned short);
    float QStealCrimeGoldMult() const;
    void SetStealCrimeGoldMult(float);
    unsigned short QEscapeCrimeGold() const;
    void SetEscapeCrimeGold(unsigned short);
    bool QAttackOnSight() const;
    void SetAttackOnSight(bool);
    bool QArrest() const;
    void SetArrest(bool);
    bool GetIgnoringCrimeType(PackageNS::CRIME_TYPE aeType) const;
    bool IsFactionInCrimeGroup(TESFaction * apFaction) const;
    void AddMinorCrime(int aiCount);
    void SetMinorCrime(int aiCount);
    int GetMinorCrime();
    void AddMajorCrime(int aiCount);
    void SetMajorCrime(int aiCount);
    int GetMajorCrime();
    int AddRankData();
    void SetFactionReaction(TESFaction * pFaction, int reaction);
    int GetFactionReaction(TESFaction * pFaction);
    void ModFactionReaction(TESFaction * pFaction, int reaction);
    void SetFactionFightReaction(TESFaction * apFaction, int aiFightReaction);
    FIGHT_REACTION GetFactionFightReaction(TESFaction * apFaction);
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    void SetCrimeGoldValue(TESNPC * apNPC, unsigned int aiValue);
    void ModCrimeGoldValue(TESNPC * apNPC, int aiValue);
    unsigned int GetCrimeGoldValue(const TESNPC * apNPC) const;
    void SetUpResistArrestTimeStamp();
    void RemoveResistArrestTimeStamp();
    bool IsPlayerResistingArrest();
    static void CheckFactionReactions();
protected:
    void SetFlag(unsigned int aiFlag, bool abVal);
    BSSimpleList<RANK_DATA *> * GetRankDataList();
    void ClearRankDataList();
    void RemoveRankData(RANK_DATA * apRemove);
    RANK_DATA * GetRankData(int aiRank) const;
    void AddRankDataAtIndex(int aiRank, RANK_DATA * apData);
public:
    static const unsigned int uiTypeID;
protected:
    BSTHashMap<const TESNPC *, unsigned int, BSTDefaultScatterTable> * pCrimeGoldMap;  // 0x50
    FACTION_DATA data;  // 0x58
    FACTION_CRIME_DATA CrimeData;  // 0x60
    FACTION_VENDOR_DATA VendorData;  // 0xa8
    BSSimpleList<RANK_DATA *> m_rankDataList;  // 0xe0
    int iMajorCrime;  // 0xf0
    int iMinorCrime;  // 0xf4
    AITimeStamp fResistArrestTimeStamp;  // 0xf8
    float fPCEnemyFlagTimeStamp;  // 0xfc
};
