#pragma once
#include "shared/formcomponents/tesfullname.h"

class BGSLocalizedString;
class MapMarkerData;
class TESFile;

enum MARKER_TYPE {
    MARKER_CAVE,
    MARKER_CITY,
    MARKER_DIAMOND_CITY,
    MARKER_ENCAMPMENT,
    MARKER_INDUSTRIAL,
    MARKER_GOVT_BUILDING,
    MARKER_METRO,
    MARKER_MILITARY_BASE,
    MARKER_LANDMARK,
    MARKER_OFFICE,
    MARKER_RUINS_TOWN,
    MARKER_RUINS_URBAN,
    MARKER_SANCTUARY,
    MARKER_SETTLEMENT,
    MARKER_SEWER,
    MARKER_VAULT,
    MARKER_AIRFIELD,
    MARKER_BUNKER_HILL,
    MARKER_CAMPER,
    MARKER_CAR,
    MARKER_CHURCH,
    MARKER_COUNTRY_CLUB,
    MARKER_CUSTOM_HOUSE,
    MARKER_DRIVE_IN,
    MARKER_ELEVATED_HIGHWAY,
    MARKER_FANEUIL_HALL,
    MARKER_FARM,
    MARKER_FILLING_STATION,
    MARKER_FOREST,
    MARKER_GOOD_NEIGHBOR,
    MARKER_GRAVEYARD,
    MARKER_HOSPITAL,
    MARKER_INDUSTRIAL_DOME,
    MARKER_INDUSTRIAL_STACKS,
    MARKER_INSTITUTE,
    MARKER_IRISH_PRIDE,
    MARKER_JUNKYARD,
    MARKER_OBSERVATORY,
    MARKER_PIER,
    MARKER_POND_OR_LAKE,
    MARKER_QUARRY,
    MARKER_RADIOACTIVE_AREA,
    MARKER_RADIO_TOWER,
    MARKER_SALEM,
    MARKER_SCHOOL,
    MARKER_SHIPWRECK,
    MARKER_SUBMARINE,
    MARKER_SWAN_POND,
    MARKER_SYNTH_HEAD,
    MARKER_TOWN,
    MARKER_BOS,
    MARKER_BROWNSTONE,
    MARKER_BUNKER,
    MARKER_CASTLE,
    MARKER_SKYSCRAPER,
    MARKER_LIBERTALIA,
    MARKER_LOWRISE,
    MARKER_MINUTEMEN,
    MARKER_POLICE_STATION,
    MARKER_PRYDWEN,
    MARKER_RAILROAD_FACTION,
    MARKER_RAILROAD,
    MARKER_SATELLITE,
    MARKER_SENTINEL,
    MARKER_USS_CONSTITUTION,
    MARKER_MECHANIST,
    MARKER_RAIDER_SETTLEMENT,
    MARKER_VASSAL_SETTLEMENT,
    MARKER_POTENTIAL_VASSAL_SETTLEMENT,
    MARKER_BOTTLING_PLANT,
    MARKER_GALACTIC,
    MARKER_HUB,
    MARKER_KIDDIE_KINGDOM,
    MARKER_MONORAIL,
    MARKER_RIDES,
    MARKER_SAFARI,
    MARKER_WILD_WEST,
    MARKER_POI,
    MARKER_DISCIPLES,
    MARKER_OPERATORS,
    MARKER_PACK,
    MARKER_DOOR,
    MARKER_QUEST,
    MARKER_QUEST_DOOR,
    MARKER_QUEST_MULTIPLE,
    MARKER_PLAYER_SET,
    MARKER_PLAYER_LOCATION,
    MARKER_POWER_ARMOR_LOCATION,
    MARKER_DOGMEAT,
    MARKER_TEAMMATE,
    MARKER_COUNT_TOTAL,
    MARKER_COUNT_EDITOR = 81,
};

class MapMarkerData {
public:
    MapMarkerData();
    ~MapMarkerData();
    bool Load(TESFile *apFile);
    void Copy(MapMarkerData *apCopy);
    bool Compare(MapMarkerData *apCompare);
    const char *GetLocationName() const;
    void SetLocationName(const char *apName);
    const BGSLocalizedString &QLocationFixedString() const;
    bool GetVisible() const;
    void SetVisible(bool abVal);
    bool GetTravelLoc() const;
    void SetTravelLoc(bool abVal);
    bool GetHidden() const;
    void SetHidden(bool abVal);
    bool GetUseLocName() const { return (cFlags >> 3) & 1; }
    void SetUseLocName(bool abVal) {
        if (abVal)
            cFlags |= 8;
        else
            cFlags &= ~8;
    }
    MARKER_TYPE GetMarkerType() const;
    void SetMarkerType(MARKER_TYPE aVal);
    unsigned char GetFlags() const { return cFlags; }
    void SetFlags(unsigned char acFlags) { cFlags = acFlags; }
    void ResetFlags() { cFlags = cOriginalFlags; }
private:
    TESFullName LocationName;
    unsigned char cFlags;
    unsigned char cOriginalFlags;
    unsigned short sType;
#ifdef BETAVERSION
public:
    static const char *QMarkerTypeName(MARKER_TYPE aeMarkerType);
#endif
};
