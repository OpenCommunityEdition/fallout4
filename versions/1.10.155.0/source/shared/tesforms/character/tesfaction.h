#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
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
    FACTION_RANK(TESFaction *apFaction, char acRank) : pFaction(apFaction), cRank(acRank) {}
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    TESFaction *pFaction;
    char cRank;
};

struct RANK_DATA {
    BGSLocalizedString MaleRankTitle;
    BGSLocalizedString FemaleRankTitle;
    TESTexture TextureInsignia;
};

struct FACTION_DATA_OLD {
    char cFlags;
};

struct FACTION_DATA {
    unsigned int iFlags;
};

struct FACTION_CRIME_DATA_VALUES {
    bool bArrest;
    bool bAttackOnSight;
    unsigned short iMurderCrimeGold;
    unsigned short iAssaultCrimeGold;
    unsigned short iTrespassCrimeGold;
    unsigned short iPickpocketCrimeGold;
    float fStealCrimeGoldMult;
    unsigned short iEscapeCrimeGold;
    unsigned short iUnused;
};

struct FACTION_VENDOR_DATA_VALUES {
    unsigned short iStartHour;
    unsigned short iEndHour;
    unsigned int iLocationRadius;
    bool bBuysStolen;
    bool bNotBuySell;
    bool bBuysNonStolen;
};

struct FACTION_CRIME_DATA {
    TESObjectREFR *pFactionJailMarker;
    TESObjectREFR *pFactionWaitMarker;
    TESObjectREFR *pFactionStolenContainer;
    TESObjectREFR *pFactionPlayerInventoryContainer;
    BGSListForm *pCrimeGroup;
    BGSOutfit *pJailOutfit;
    FACTION_CRIME_DATA_VALUES Crimevalues;
};

struct FACTION_VENDOR_DATA {
    FACTION_VENDOR_DATA_VALUES VendorValues;
    PackageLocation *pVendorLocation;
    TESCondition *pVendorConditions;
    BGSListForm *pVendorSellBuyList;
    TESObjectREFR *pMerchantContainer;
    unsigned int uiLastDayReset;
};

class TESFaction : public TESForm, public TESFullName, public TESReactionForm {
public:
    TESFaction();
    virtual ~TESFaction();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    FACTION_DATA *GetData();
    const FACTION_CRIME_DATA *GetCrimeData() const;
    const FACTION_VENDOR_DATA *GetVendorData() const { return &VendorData; }
    bool TryResetVendorContainer();
    int GetMaxRank();
    const char *GetRankName(SEX aiRank, RANK_DATA *aiSex) const;
    const char *GetRankName(int aiRank, SEX aiSex) const;
    const char *GetRankInsignia(int aiRank);
    void SetRankInsignia(int aiRank, const char *apImageFile);
    bool GetHidden() const;
    void SetHidden(bool);
    bool QIgnoreMurder() const { return (data.iFlags & 0x80) ? true : false; }
    void SetIgnoreMurder(bool);
    bool QIgnoreAssault() const { return (data.iFlags & 0x100) ? true : false; }
    void SetIgnoreAssault(bool);
    bool QIgnoreStealing() const { return (data.iFlags & 0x200) ? true : false; }
    void SetIgnoreStealing(bool);
    bool QIgnoreTrespass() const { return (data.iFlags & 0x400) ? true : false; }
    void SetIgnoreTrespass(bool);
    bool QIgnorePickpocket() const { return (data.iFlags & 0x2000) ? true : false; }
    void SetIgnorePickpocket(bool);
    bool QReportCrimesAgainstMembers() const { return !((data.iFlags >> 11) & 1); }
    void SetReportCrimesAgainstMembers(bool);
    bool QCrimeGoldUseDefaults() const { return (data.iFlags >> 12) & 1; }
    void SetCrimeGoldUseDefaults(bool);
    bool GetSpecialCombat() const { return (data.iFlags >> 1) & 1; }
    void SetSpecialCombat(bool);
    bool GetPCExpelled() const { return (data.iFlags & 0x4) ? true : false; }
    void SetPCExpelled(bool abVal) { SetFlag(4, abVal); }
    bool GetPCAnEnemy();
    void SetPCAnEnemy(bool abVal, bool abClearCrime);
    bool GetPCMurder() const { return (data.iFlags & 0x20) ? true : false; }
    void SetPCMurder(bool abVal) { SetFlag(32, abVal); }
    bool GetPCAttack() const { return (data.iFlags & 0x10) ? true : false; }
    void SetPCAttack(bool abVal) { SetFlag(16, abVal); }
    bool GetTrackCrime() const { return (data.iFlags & 0x40) ? true : false; }
    void SetTrackCrime(bool);
    bool GetVendorFaction() const { return (data.iFlags & 0x4000) ? true : false; }
    void SetVendorFaction(bool);
    bool QOwnershipFaction() const { return (data.iFlags >> 15) & 1; }
    void SetOwnershipFaction(bool);
    bool QVendorBuysStolen() const { return VendorData.VendorValues.bBuysStolen; }
    void SetVendorBuysStolen(bool);
    bool QVendorBuysNonStolen() const { return VendorData.VendorValues.bBuysNonStolen; }
    void SetVendorBuysNonStolen(bool);
    unsigned int QVendorRadius() const;
    void SetVendorRadius(unsigned int);
    unsigned short QVendorStartHour() const;
    void SetVendorStartHour(unsigned short);
    unsigned short QVendorEndHour() const;
    void SetVendorEndHour(unsigned short);
    bool QVendorNotBuySell() const { return VendorData.VendorValues.bNotBuySell; }
    void SetVendorNotBuySell(bool);
    bool QHasItemsForSale() const { return VendorData.pVendorSellBuyList || VendorData.VendorValues.bNotBuySell != false; }
    TESObjectREFR *QJailMarker() const { return CrimeData.pFactionJailMarker; }
    void SetJailMarker(TESObjectREFR *apJailMarker);
    TESObjectREFR *QWaitMarker() const;
    void SetWaitMarker(TESObjectREFR *);
    TESObjectREFR *QStolenContainer() const;
    void SetStolenContainer(TESObjectREFR *);
    TESObjectREFR *QPlayerInventoryContainer() const;
    void SetPlayerInventoryContainer(TESObjectREFR *);
    BGSListForm *QCrimeGroup() const { return CrimeData.pCrimeGroup; }
    void SetCrimeGroup(BGSListForm *);
    BGSOutfit *QJailOutfit() const;
    void SetJailOutfit(BGSOutfit *);
    unsigned short QMurderCrimeGold() const { return CrimeData.Crimevalues.iMurderCrimeGold; }
    void SetMurderCrimeGold(unsigned short);
    unsigned short QAssaultCrimeGold() const { return CrimeData.Crimevalues.iAssaultCrimeGold; }
    void SetAssaultCrimeGold(unsigned short);
    unsigned short QTrespassCrimeGold() const { return CrimeData.Crimevalues.iTrespassCrimeGold; }
    void SetTrespassCrimeGold(unsigned short);
    unsigned short QPickpocketCrimeGold() const { return CrimeData.Crimevalues.iPickpocketCrimeGold; }
    void SetPickpocketCrimeGold(unsigned short);
    float QStealCrimeGoldMult() const { return CrimeData.Crimevalues.fStealCrimeGoldMult; }
    void SetStealCrimeGoldMult(float);
    unsigned short QEscapeCrimeGold() const { return CrimeData.Crimevalues.iEscapeCrimeGold; }
    void SetEscapeCrimeGold(unsigned short);
    bool QAttackOnSight() const;
    void SetAttackOnSight(bool);
    bool QArrest() const;
    void SetArrest(bool);
    bool GetIgnoringCrimeType(PackageNS::CRIME_TYPE aeType) const;
    bool IsFactionInCrimeGroup(TESFaction *apFaction) const;
    void AddMinorCrime(int aiCount);
    void SetMinorCrime(int aiCount);
    int GetMinorCrime() { return iMinorCrime; }
    void AddMajorCrime(int aiCount);
    void SetMajorCrime(int aiCount);
    int GetMajorCrime() { return iMajorCrime; }
    int AddRankData();
    void SetFactionReaction(TESFaction *pFaction, int reaction);
    int GetFactionReaction(TESFaction *pFaction);
    void ModFactionReaction(TESFaction *pFaction, int reaction);
    void SetFactionFightReaction(TESFaction *apFaction, int aiFightReaction);
    FIGHT_REACTION GetFactionFightReaction(TESFaction *apFaction);
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    void SetCrimeGoldValue(TESNPC *apNPC, unsigned int aiValue);
    void ModCrimeGoldValue(TESNPC *apNPC, int aiValue);
    unsigned int GetCrimeGoldValue(const TESNPC *apNPC) const;
    void SetUpResistArrestTimeStamp();
    void RemoveResistArrestTimeStamp();
    bool IsPlayerResistingArrest();
    static void CheckFactionReactions();
protected:
    void SetFlag(unsigned int aiFlag, bool abVal);
    BSSimpleList<RANK_DATA *> *GetRankDataList() { return &m_rankDataList; }
    void ClearRankDataList();
    void RemoveRankData(RANK_DATA *apRemove);
    RANK_DATA *GetRankData(int aiRank) const;
    void AddRankDataAtIndex(int aiRank, RANK_DATA *apData);
public:
    static const unsigned int uiTypeID = FACT_ID;
protected:
    BSTHashMap<const TESNPC *, unsigned int, BSTDefaultScatterTable> *pCrimeGoldMap;
    FACTION_DATA data;
    FACTION_CRIME_DATA CrimeData;
    FACTION_VENDOR_DATA VendorData;
    BSSimpleList<RANK_DATA *> m_rankDataList;
    int iMajorCrime;
    int iMinorCrime;
    AITimeStamp fResistArrestTimeStamp;
    float fPCEnemyFlagTimeStamp;
};
