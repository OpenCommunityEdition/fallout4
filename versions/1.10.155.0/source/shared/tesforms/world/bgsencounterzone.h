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
    ENCOUNTER_ZONE_DATA();
    void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
    TESForm * pZoneOwner;  // 0x0
    BGSLocation * pLocation;  // 0x8
    char iOwnerRank;  // 0x10
    unsigned char cMinLevel;  // 0x11
    char cFlags;  // 0x12
    char cMaxLevel;  // 0x13
};

struct ENCOUNTER_ZONE_GAME_DATA {
    unsigned int iDetachTime;  // 0x0
    unsigned int iAttachTime;  // 0x4
    unsigned int iResetTime;  // 0x8
    unsigned short sZoneLevel;  // 0xc
};

class BGSEncounterZone : public TESForm {
public:
    BGSEncounterZone();
    virtual ~BGSEncounterZone();
    virtual void InitializeData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    TESForm * QOwnerForm() const;
    void SetOwnerForm(TESForm *);
    char QOwnerFactionRank() const;
    void SetOwnerFactionRank(char);
    unsigned char QMinLevel() const;
    void SetMinLevel(unsigned char);
    unsigned char QMaxLevel() const;
    BGSLocation * QLocation() const;
    bool QWorkshopZone() const;
    void SetWorkshopZone(bool);
    bool QNeverReset() const;
    void SetNeverReset(bool abVal);
    bool QMatchPCBelowMin() const;
    void SetMatchPCBelowMin(bool);
    bool QDisableCombatBoundary() const;
    void SetDisableCombatBoundary(bool);
    unsigned int QDetachTime() const;
    void SetDetachTime(unsigned int aiVal);
    unsigned int QAttachTime() const;
    void SetAttachTime(unsigned int aiVal);
    bool ShouldCellRecalc(TESObjectCELL * apCell);
    unsigned short QZoneLevel();
    void SetZoneLevel(unsigned short aiVal);
    unsigned short GetCalcedZoneLevel();
    void DetermineLevel();
    bool ShouldReset();
    bool GetLocationCleared() const;
    virtual void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    virtual void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    virtual void Revert(BGSLoadFormBuffer * apLoadGameBuffer);
    static void CreateNoZone();
    static void ClearNoZone();
    static BGSEncounterZone * GetNoZone();
    static const unsigned int uiTypeID;
protected:
    static BGSEncounterZone * pNoZone;
    ENCOUNTER_ZONE_DATA Data;  // 0x20
    ENCOUNTER_ZONE_GAME_DATA GameData;  // 0x38
};
