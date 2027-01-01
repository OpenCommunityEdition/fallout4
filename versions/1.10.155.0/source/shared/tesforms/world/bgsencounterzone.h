#pragma once
#include "shared/formcomponents/tesform.h"

class BGSEncounterZone;
class BGSLoadFormBuffer;
class BGSLocation;
class BGSSaveFormBuffer;
class TESFile;
class TESForm;
class TESObjectCELL;
namespace BSStreamer { class ScrapStreamer; }

struct ENCOUNTER_ZONE_DATA {
    ENCOUNTER_ZONE_DATA() : pZoneOwner(0), pLocation(0), iOwnerRank(0), cMinLevel(0), cFlags(0), cMaxLevel(0) {}
    void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
    TESForm *pZoneOwner;
    BGSLocation *pLocation;
    char iOwnerRank;
    unsigned char cMinLevel;
    char cFlags;
    char cMaxLevel;
};

struct ENCOUNTER_ZONE_GAME_DATA {
    unsigned int iDetachTime;
    unsigned int iAttachTime;
    unsigned int iResetTime;
    unsigned short sZoneLevel;
};

class BGSEncounterZone : public TESForm {
public:
    BGSEncounterZone();
    virtual ~BGSEncounterZone();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    TESForm *QOwnerForm() const { return Data.pZoneOwner; }
    void SetOwnerForm(TESForm *);
    char QOwnerFactionRank() const { return Data.iOwnerRank; }
    void SetOwnerFactionRank(char);
    unsigned char QMinLevel() const { return Data.cMinLevel; }
    void SetMinLevel(unsigned char);
    unsigned char QMaxLevel() const { return Data.cMaxLevel; }
    BGSLocation *QLocation() const { return Data.pLocation; }
    bool QWorkshopZone() const { return (Data.cFlags & 0x8) ? true : false; }
    void SetWorkshopZone(bool);
    bool QNeverReset() const { return (Data.cFlags & 1) ? true : false; }
    void SetNeverReset(bool abVal) {
        if (abVal)
            Data.cFlags |= 0x1;
        else
            Data.cFlags &= ~0x1;
    }
    bool QMatchPCBelowMin() const { return (Data.cFlags & 0x2) ? true : false; }
    void SetMatchPCBelowMin(bool);
    bool QDisableCombatBoundary() const { return (Data.cFlags & 0x4) ? true : false; }
    void SetDisableCombatBoundary(bool);
    unsigned int QDetachTime() const { return GameData.iDetachTime; }
    void SetDetachTime(unsigned int aiVal);
    unsigned int QAttachTime() const { return GameData.iAttachTime; }
    void SetAttachTime(unsigned int aiVal);
    bool ShouldCellRecalc(TESObjectCELL *apCell);
    unsigned short QZoneLevel() { return GameData.sZoneLevel ? GameData.sZoneLevel : GetCalcedZoneLevel(); }
    void SetZoneLevel(unsigned short aiVal);
    unsigned short GetCalcedZoneLevel();
    void DetermineLevel();
    bool ShouldReset();
    bool GetLocationCleared() const;
    virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer *apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
    static void CreateNoZone();
    static void ClearNoZone() { pNoZone = 0; }
    static BGSEncounterZone *GetNoZone() { return pNoZone; }
    static const unsigned int uiTypeID = ECZN_ID;
protected:
    static BGSEncounterZone *pNoZone;
    ENCOUNTER_ZONE_DATA Data;
    ENCOUNTER_ZONE_GAME_DATA GameData;
};
