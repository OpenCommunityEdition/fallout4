#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "Setting.h"
#include <intrin.h>

// @f4 0x140a38670
// HUDMarkerData::HUDMarkerData   hudmarkerdata.cpp:158
namespace f4m_140a38680 {
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
	unsigned __int64 u10;
	unsigned __int64 u18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	unsigned short u34;
};

extern unsigned int BSUntypedPointerHandle_hNull;
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned __int64 NiPoint2_ZERO;

Object* HUDMarkerData_ctor(Object* apThis)
{
	apThis->u0 = BSUntypedPointerHandle_hNull;
	apThis->f4 = NiPoint3_ZERO;
	apThis->f8 = DAT_145c08da4;
	float v0 = DAT_145c08da8;
	apThis->fc = v0;
	unsigned __int64 v1 = NiPoint2_ZERO;
	apThis->u30 = 0x5a;
	apThis->u10 = v1;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u34 = 0;
	return apThis;
}
}   // namespace f4m_140a38680

// @f4 0x140a38930
// HUDMarkerData::GetMajorFrame   hudmarkerdata.cpp:259
namespace f4m_140a38940 {
// src: PC_PDB_2019 0x140a38940

class BSFixedStringCS
{
public:
	void* pData;
};

namespace nsHUDMarkerData
{
	const BSFixedStringCS& QCSQuest();
	const BSFixedStringCS& QCSQuestDoor();
	const BSFixedStringCS& QCSPlayerSet();
	const BSFixedStringCS& QCSEnemy();
	const BSFixedStringCS& QCSLocation();
	const BSFixedStringCS& QCSEnemyTargeted();
	const BSFixedStringCS& QCSRecon();
}

class HUDMarkerData
{
public:
	const BSFixedStringCS& GetMajorFrame() const;

	unsigned int hMarkerTarget;  // 00
	float tMarkerLocation[3];  // 04
	float MovieCoords[2];  // 10
	float fHeading;  // 18
	float fDistanceToPlayerSqr;  // 1c
	float fMarkerDisplayDistance;  // 20
	int eMarkerIconType;  // 24
	unsigned int eRelativeMarkerHeight;  // 28
	unsigned int eMapMarkerSubCategories;  // 2c
	unsigned int eMapMarkerType;  // 30
	bool bShowFloatingQuestMarker;  // 34
	bool bHostile;  // 35
};

extern unsigned int DAT_1458d0688;
extern BSFixedStringCS DAT_1458d0680;
void BSFixedStringCS_ctor(BSFixedStringCS* apString, const char* apText);
void QEmptyString_2_destroy_empty();
int atexit(void (*)());

const BSFixedStringCS& HUDMarkerData::GetMajorFrame() const
{
	switch (eMarkerIconType) {
	case 1:
		return nsHUDMarkerData::QCSQuest();
	case 2:
		return nsHUDMarkerData::QCSQuestDoor();
	case 3:
		return nsHUDMarkerData::QCSPlayerSet();
	case 4:
		return nsHUDMarkerData::QCSEnemy();
	case 5:
	case 7:
	case 8:
	case 9:
		return nsHUDMarkerData::QCSLocation();
	case 6:
		return nsHUDMarkerData::QCSEnemyTargeted();
	case 10:
		return nsHUDMarkerData::QCSRecon();
	}
	if (!(DAT_1458d0688 & 1)) {
		DAT_1458d0688 |= 1;
		BSFixedStringCS_ctor(&DAT_1458d0680, "");
		atexit(QEmptyString_2_destroy_empty);
	}
	return DAT_1458d0680;
}
}   // namespace f4m_140a38940

// @f4 0x140a38b00
// HUDMarkerData::GetFlashSymbolNameForMapMarker   hudmarkerdata.cpp:346
namespace f4m_140a38b10 {
struct BSFixedString;
enum MapMarkerType {
    kCaveMarker = 0,
    kCityMarker = 1,
    kDiamondCityMarker = 2,
    kEncampmentMarker = 3,
    kFactoryMarker = 4,
    kMonumentMarker = 5,
    kMetroMarker = 6,
    kMilitaryBaseMarker = 7,
    kLandmarkMarker = 8,
    kOfficeMarker = 9,
    kTownRuinsMarker = 10,
    kUrbanRuinsMarker = 11,
    kSancHillsMarker = 12,
    kSettlementMarker = 13,
    kSewerMarker = 14,
    kVaultMarker = 15,
    kAirfieldMarker = 16,
    kBunkerHillMarker = 17,
    kCamperMarker = 18,
    kCarMarker = 19,
    kChurchMarker = 20,
    kCountryClubMarker = 21,
    kCustomHouseMarker = 22,
    kDriveInMarker = 23,
    kElevatedHighwayMarker = 24,
    kFaneuilHallMarker = 25,
    kFarmMarker = 26,
    kFillingStationMarker = 27,
    kForestedMarker = 28,
    kGoodneighborMarker = 29,
    kGraveyardMarker = 30,
    kHospitalMarker = 31,
    kIndustrialDomeMarker = 32,
    kIndustrialStacksMarker = 33,
    kInstituteMarker = 34,
    kIrishPrideMarker = 35,
    kJunkyardMarker = 36,
    kObservatoryMarker = 37,
    kPierMarker = 38,
    kPondLakeMarker = 39,
    kQuarryMarker = 40,
    kRadioactiveAreaMarker = 41,
    kRadioTowerMarker = 42,
    kSalemMarker = 43,
    kSchoolMarker = 44,
    kShipwreckMarker = 45,
    kSubmarineMarker = 46,
    kSwanPondMarker = 47,
    kSynthHeadMarker = 48,
    kTownMarker = 49,
    kBoSMarker = 50,
    kBrownstoneMarker = 51,
    kBunkerMarker = 52,
    kCastleMarker = 53,
    kSkyscraperMarker = 54,
    kLibertaliaMarker = 55,
    kLowRiseMarker = 56,
    kMinutemenMarker = 57,
    kPoliceStationMarker = 58,
    kPrydwenMarker = 59,
    kRailroadFactionMarker = 60,
    kRailroadMarker = 61,
    kSatelliteMarker = 62,
    kSentinelMarker = 63,
    kUSSConstitutionMarker = 64,
    kMechanistMarker = 65,
    kRaiderSettlementMarker = 66,
    kVassalSettlementMarker = 67,
    kPotentialVassalSettlementMarker = 68,
    kBottlingPlantMarker = 69,
    kGalacticMarker = 70,
    kHubMarker = 71,
    kKiddieKingdomeMarker = 72,
    kMonorailMarker = 73,
    kRidesMarker = 74,
    kSafariMarker = 75,
    kWildWestMarker = 76,
    kPOIMarker = 77,
    kDisciplesMarker = 78,
    kOperatorsMarker = 79,
    kPackMarker = 80,
    kDoorMarker = 81,
    kQuestMarker = 82,
    kDoorMarkerAlternate = 83,
    kQuestMarkerAlternate = 84,
    kPlayerSetMarker = 85,
    kPlayerLocMarker = 86,
    kPowerArmorLocMarker = 87,
    kDogmeatMarker = 88,
    kTeammateMarker = 89
};

struct MapMarker {
    char markerData[0x30];
    MapMarkerType type;
};

extern BSFixedString DAT_1458d0680;
extern unsigned DAT_1458d0688;
extern const char DAT_142c4bb83[];
void BSFixedStringCS_ctor(BSFixedString*, const char*);
void QEmptyString_2_destroy_empty_2();
int atexit_f(void (*cleanup)());
const BSFixedString& nsHUDMarkerData_QCSCaveMarker();
const BSFixedString& nsHUDMarkerData_QCSCityMarker();
const BSFixedString& nsHUDMarkerData_QCSDiamondCityMarker();
const BSFixedString& nsHUDMarkerData_QCSEncampmentMarker();
const BSFixedString& nsHUDMarkerData_QCSFactoryMarker();
const BSFixedString& nsHUDMarkerData_QCSMonumentMarker();
const BSFixedString& nsHUDMarkerData_QCSMetroMarker();
const BSFixedString& nsHUDMarkerData_QCSMilitaryBaseMarker();
const BSFixedString& nsHUDMarkerData_QCSLandmarkMarker();
const BSFixedString& nsHUDMarkerData_QCSOfficeMarker();
const BSFixedString& nsHUDMarkerData_QCSTownRuinsMarker();
const BSFixedString& nsHUDMarkerData_QCSUrbanRuinsMarker();
const BSFixedString& nsHUDMarkerData_QCSSancHillsMarker();
const BSFixedString& nsHUDMarkerData_QCSSettlementMarker();
const BSFixedString& nsHUDMarkerData_QCSSewerMarker();
const BSFixedString& nsHUDMarkerData_QCSVaultMarker();
const BSFixedString& nsHUDMarkerData_QCSAirfieldMarker();
const BSFixedString& nsHUDMarkerData_QCSBunkerHillMarker();
const BSFixedString& nsHUDMarkerData_QCSCamperMarker();
const BSFixedString& nsHUDMarkerData_QCSCarMarker();
const BSFixedString& nsHUDMarkerData_QCSChurchMarker();
const BSFixedString& nsHUDMarkerData_QCSCountryClubMarker();
const BSFixedString& nsHUDMarkerData_QCSCustomHouseMarker();
const BSFixedString& nsHUDMarkerData_QCSDriveInMarker();
const BSFixedString& nsHUDMarkerData_QCSElevatedHighwayMarker();
const BSFixedString& nsHUDMarkerData_QCSFaneuilHallMarker();
const BSFixedString& nsHUDMarkerData_QCSFarmMarker();
const BSFixedString& nsHUDMarkerData_QCSFillingStationMarker();
const BSFixedString& nsHUDMarkerData_QCSForestedMarker();
const BSFixedString& nsHUDMarkerData_QCSGoodneighborMarker();
const BSFixedString& nsHUDMarkerData_QCSGraveyardMarker();
const BSFixedString& nsHUDMarkerData_QCSHospitalMarker();
const BSFixedString& nsHUDMarkerData_QCSIndustrialDomeMarker();
const BSFixedString& nsHUDMarkerData_QCSIndustrialStacksMarker();
const BSFixedString& nsHUDMarkerData_QCSInstituteMarker();
const BSFixedString& nsHUDMarkerData_QCSIrishPrideMarker();
const BSFixedString& nsHUDMarkerData_QCSJunkyardMarker();
const BSFixedString& nsHUDMarkerData_QCSObservatoryMarker();
const BSFixedString& nsHUDMarkerData_QCSPierMarker();
const BSFixedString& nsHUDMarkerData_QCSPondLakeMarker();
const BSFixedString& nsHUDMarkerData_QCSQuarryMarker();
const BSFixedString& nsHUDMarkerData_QCSRadioactiveAreaMarker();
const BSFixedString& nsHUDMarkerData_QCSRadioTowerMarker();
const BSFixedString& nsHUDMarkerData_QCSSalemMarker();
const BSFixedString& nsHUDMarkerData_QCSSchoolMarker();
const BSFixedString& nsHUDMarkerData_QCSShipwreckMarker();
const BSFixedString& nsHUDMarkerData_QCSSubmarineMarker();
const BSFixedString& nsHUDMarkerData_QCSSwanPondMarker();
const BSFixedString& nsHUDMarkerData_QCSSynthHeadMarker();
const BSFixedString& nsHUDMarkerData_QCSTownMarker();
const BSFixedString& nsHUDMarkerData_QCSBoSMarker();
const BSFixedString& nsHUDMarkerData_QCSBrownstoneMarker();
const BSFixedString& nsHUDMarkerData_QCSBunkerMarker();
const BSFixedString& nsHUDMarkerData_QCSCastleMarker();
const BSFixedString& nsHUDMarkerData_QCSSkyscraperMarker();
const BSFixedString& nsHUDMarkerData_QCSLibertaliaMarker();
const BSFixedString& nsHUDMarkerData_QCSLowRiseMarker();
const BSFixedString& nsHUDMarkerData_QCSMinutemenMarker();
const BSFixedString& nsHUDMarkerData_QCSPoliceStationMarker();
const BSFixedString& nsHUDMarkerData_QCSPrydwenMarker();
const BSFixedString& nsHUDMarkerData_QCSRailroadFactionMarker();
const BSFixedString& nsHUDMarkerData_QCSRailroadMarker();
const BSFixedString& nsHUDMarkerData_QCSSatelliteMarker();
const BSFixedString& nsHUDMarkerData_QCSSentinelMarker();
const BSFixedString& nsHUDMarkerData_QCSUSSConstitutionMarker();
const BSFixedString& nsHUDMarkerData_QCSMechanistMarker();
const BSFixedString& nsHUDMarkerData_QCSRaiderSettlementMarker();
const BSFixedString& nsHUDMarkerData_QCSVassalSettlementMarker();
const BSFixedString& nsHUDMarkerData_QCSPotentialVassalSettlementMarker();
const BSFixedString& nsHUDMarkerData_QCSBottlingPlantMarker();
const BSFixedString& nsHUDMarkerData_QCSGalacticMarker();
const BSFixedString& nsHUDMarkerData_QCSHubMarker();
const BSFixedString& nsHUDMarkerData_QCSKiddieKingdomeMarker();
const BSFixedString& nsHUDMarkerData_QCSMonorailMarker();
const BSFixedString& nsHUDMarkerData_QCSRidesMarker();
const BSFixedString& nsHUDMarkerData_QCSSafariMarker();
const BSFixedString& nsHUDMarkerData_QCSWildWestMarker();
const BSFixedString& nsHUDMarkerData_QCSPOIMarker();
const BSFixedString& nsHUDMarkerData_QCSDisciplesMarker();
const BSFixedString& nsHUDMarkerData_QCSOperatorsMarker();
const BSFixedString& nsHUDMarkerData_QCSPackMarker();
const BSFixedString& nsHUDMarkerData_QCSDoorMarker();
const BSFixedString& nsHUDMarkerData_QCSQuestMarker();
const BSFixedString& nsHUDMarkerData_QCSPlayerSetMarker();
const BSFixedString& nsHUDMarkerData_QCSPlayerLocMarker();
const BSFixedString& nsHUDMarkerData_QCSPowerArmorLocMarker();
const BSFixedString& nsHUDMarkerData_QCSDogmeatMarker();
const BSFixedString& nsHUDMarkerData_QCSTeammateMarker();

const BSFixedString& HUDMarkerData_GetFlashSymbolNameForMapMarker(const MapMarker* marker)
{
    switch (marker->type) {
    case kCaveMarker: return nsHUDMarkerData_QCSCaveMarker();
    case kCityMarker: return nsHUDMarkerData_QCSCityMarker();
    case kDiamondCityMarker: return nsHUDMarkerData_QCSDiamondCityMarker();
    case kEncampmentMarker: return nsHUDMarkerData_QCSEncampmentMarker();
    case kFactoryMarker: return nsHUDMarkerData_QCSFactoryMarker();
    case kMonumentMarker: return nsHUDMarkerData_QCSMonumentMarker();
    case kMetroMarker: return nsHUDMarkerData_QCSMetroMarker();
    case kMilitaryBaseMarker: return nsHUDMarkerData_QCSMilitaryBaseMarker();
    case kLandmarkMarker: return nsHUDMarkerData_QCSLandmarkMarker();
    case kOfficeMarker: return nsHUDMarkerData_QCSOfficeMarker();
    case kTownRuinsMarker: return nsHUDMarkerData_QCSTownRuinsMarker();
    case kUrbanRuinsMarker: return nsHUDMarkerData_QCSUrbanRuinsMarker();
    case kSancHillsMarker: return nsHUDMarkerData_QCSSancHillsMarker();
    case kSettlementMarker: return nsHUDMarkerData_QCSSettlementMarker();
    case kSewerMarker: return nsHUDMarkerData_QCSSewerMarker();
    case kVaultMarker: return nsHUDMarkerData_QCSVaultMarker();
    case kAirfieldMarker: return nsHUDMarkerData_QCSAirfieldMarker();
    case kBunkerHillMarker: return nsHUDMarkerData_QCSBunkerHillMarker();
    case kCamperMarker: return nsHUDMarkerData_QCSCamperMarker();
    case kCarMarker: return nsHUDMarkerData_QCSCarMarker();
    case kChurchMarker: return nsHUDMarkerData_QCSChurchMarker();
    case kCountryClubMarker: return nsHUDMarkerData_QCSCountryClubMarker();
    case kCustomHouseMarker: return nsHUDMarkerData_QCSCustomHouseMarker();
    case kDriveInMarker: return nsHUDMarkerData_QCSDriveInMarker();
    case kElevatedHighwayMarker: return nsHUDMarkerData_QCSElevatedHighwayMarker();
    case kFaneuilHallMarker: return nsHUDMarkerData_QCSFaneuilHallMarker();
    case kFarmMarker: return nsHUDMarkerData_QCSFarmMarker();
    case kFillingStationMarker: return nsHUDMarkerData_QCSFillingStationMarker();
    case kForestedMarker: return nsHUDMarkerData_QCSForestedMarker();
    case kGoodneighborMarker: return nsHUDMarkerData_QCSGoodneighborMarker();
    case kGraveyardMarker: return nsHUDMarkerData_QCSGraveyardMarker();
    case kHospitalMarker: return nsHUDMarkerData_QCSHospitalMarker();
    case kIndustrialDomeMarker: return nsHUDMarkerData_QCSIndustrialDomeMarker();
    case kIndustrialStacksMarker: return nsHUDMarkerData_QCSIndustrialStacksMarker();
    case kInstituteMarker: return nsHUDMarkerData_QCSInstituteMarker();
    case kIrishPrideMarker: return nsHUDMarkerData_QCSIrishPrideMarker();
    case kJunkyardMarker: return nsHUDMarkerData_QCSJunkyardMarker();
    case kObservatoryMarker: return nsHUDMarkerData_QCSObservatoryMarker();
    case kPierMarker: return nsHUDMarkerData_QCSPierMarker();
    case kPondLakeMarker: return nsHUDMarkerData_QCSPondLakeMarker();
    case kQuarryMarker: return nsHUDMarkerData_QCSQuarryMarker();
    case kRadioactiveAreaMarker: return nsHUDMarkerData_QCSRadioactiveAreaMarker();
    case kRadioTowerMarker: return nsHUDMarkerData_QCSRadioTowerMarker();
    case kSalemMarker: return nsHUDMarkerData_QCSSalemMarker();
    case kSchoolMarker: return nsHUDMarkerData_QCSSchoolMarker();
    case kShipwreckMarker: return nsHUDMarkerData_QCSShipwreckMarker();
    case kSubmarineMarker: return nsHUDMarkerData_QCSSubmarineMarker();
    case kSwanPondMarker: return nsHUDMarkerData_QCSSwanPondMarker();
    case kSynthHeadMarker: return nsHUDMarkerData_QCSSynthHeadMarker();
    case kTownMarker: return nsHUDMarkerData_QCSTownMarker();
    case kBoSMarker: return nsHUDMarkerData_QCSBoSMarker();
    case kBrownstoneMarker: return nsHUDMarkerData_QCSBrownstoneMarker();
    case kBunkerMarker: return nsHUDMarkerData_QCSBunkerMarker();
    case kCastleMarker: return nsHUDMarkerData_QCSCastleMarker();
    case kSkyscraperMarker: return nsHUDMarkerData_QCSSkyscraperMarker();
    case kLibertaliaMarker: return nsHUDMarkerData_QCSLibertaliaMarker();
    case kLowRiseMarker: return nsHUDMarkerData_QCSLowRiseMarker();
    case kMinutemenMarker: return nsHUDMarkerData_QCSMinutemenMarker();
    case kPoliceStationMarker: return nsHUDMarkerData_QCSPoliceStationMarker();
    case kPrydwenMarker: return nsHUDMarkerData_QCSPrydwenMarker();
    case kRailroadFactionMarker: return nsHUDMarkerData_QCSRailroadFactionMarker();
    case kRailroadMarker: return nsHUDMarkerData_QCSRailroadMarker();
    case kSatelliteMarker: return nsHUDMarkerData_QCSSatelliteMarker();
    case kSentinelMarker: return nsHUDMarkerData_QCSSentinelMarker();
    case kUSSConstitutionMarker: return nsHUDMarkerData_QCSUSSConstitutionMarker();
    case kDoorMarker:
    case kDoorMarkerAlternate: return nsHUDMarkerData_QCSDoorMarker();
    case kQuestMarker:
    case kQuestMarkerAlternate: return nsHUDMarkerData_QCSQuestMarker();
    case kPlayerSetMarker: return nsHUDMarkerData_QCSPlayerSetMarker();
    case kPlayerLocMarker: return nsHUDMarkerData_QCSPlayerLocMarker();
    case kPowerArmorLocMarker: return nsHUDMarkerData_QCSPowerArmorLocMarker();
    case kDogmeatMarker: return nsHUDMarkerData_QCSDogmeatMarker();
    case kTeammateMarker: return nsHUDMarkerData_QCSTeammateMarker();
    case kMechanistMarker: return nsHUDMarkerData_QCSMechanistMarker();
    case kRaiderSettlementMarker: return nsHUDMarkerData_QCSRaiderSettlementMarker();
    case kVassalSettlementMarker: return nsHUDMarkerData_QCSVassalSettlementMarker();
    case kPotentialVassalSettlementMarker: return nsHUDMarkerData_QCSPotentialVassalSettlementMarker();
    case kBottlingPlantMarker: return nsHUDMarkerData_QCSBottlingPlantMarker();
    case kGalacticMarker: return nsHUDMarkerData_QCSGalacticMarker();
    case kHubMarker: return nsHUDMarkerData_QCSHubMarker();
    case kKiddieKingdomeMarker: return nsHUDMarkerData_QCSKiddieKingdomeMarker();
    case kMonorailMarker: return nsHUDMarkerData_QCSMonorailMarker();
    case kRidesMarker: return nsHUDMarkerData_QCSRidesMarker();
    case kSafariMarker: return nsHUDMarkerData_QCSSafariMarker();
    case kWildWestMarker: return nsHUDMarkerData_QCSWildWestMarker();
    case kPOIMarker: return nsHUDMarkerData_QCSPOIMarker();
    case kDisciplesMarker: return nsHUDMarkerData_QCSDisciplesMarker();
    case kPackMarker: return nsHUDMarkerData_QCSPackMarker();
    case kOperatorsMarker: return nsHUDMarkerData_QCSOperatorsMarker();
    default:
        if (!(DAT_1458d0688 & 1)) {
            DAT_1458d0688 |= 1;
            BSFixedStringCS_ctor(&DAT_1458d0680, DAT_142c4bb83);
            atexit_f(QEmptyString_2_destroy_empty_2);
        }
        return DAT_1458d0680;
    }
}
}   // namespace f4m_140a38b10

// @f4 0x140a38ff0
// HUDMarkerData::CalculateQuestMarkerDisplayScale   hudmarkerdata.cpp:449
namespace f4m_140a39000 {
extern float DAT_1437303d0;
extern float DAT_1437303e8;
extern float DAT_143730400;
extern float DAT_143730418;

float HUDMarkerData_CalculateQuestMarkerDisplayScale(int64_t argument1)
{
  float value1;
  float value2;

  value2 = ((*(float *)(argument1 + 0x20) - DAT_143730400) / (DAT_143730418 - DAT_143730400)) *
          (DAT_1437303d0 - DAT_1437303e8) + DAT_1437303e8;
  if (DAT_1437303e8 < value2) {
    return DAT_1437303e8;
  }
  value1 = DAT_1437303d0;
  if (DAT_1437303d0 <= value2) {
    value1 = value2;
  }
  return value1;
}
}   // namespace f4m_140a39000

// @f4 0x140a39140
// HUDMarkerData::IsMatchFor   hudmarkerdata.cpp:455
namespace f4m_140a39150 {
// src: reasoned name. The fields this function touches.
struct Record_140a39150 {
    uint32_t id;  // 0
    char unk4[0x20];
    uint32_t kind;  // 24
};

// src: reasoned name. Whether both records have the same id and kind.
bool HUDMarkerData_IsMatchFor(const Record_140a39150* record, const Record_140a39150* other)
{
    if (record->id == other->id && record->kind == other->kind) {
        return true;
    }
    return false;
}
}   // namespace f4m_140a39150

// @f4 0x142a7a620
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a7a630 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a7a630

// @f4 0x142a7a650
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a7a660 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a7a660

// @f4 0x142a7a660
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bstsingleton.h:138
namespace f4m_142a7a670 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a7a670()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a7a670

// @f4 0x142a7a6e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a7a6f0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_4;

void init_MaxKeyValue_4()
{
    atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a7a6f0

// @f4 0x142a7a6f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a7a700 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_5;

void init_MaxKeyValue_5()
{
    atexit_f(&destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a7a700

// @f4 0x142a7a700
// `dynamic initializer for 'HUDMarkerData::fMarkerFullAlphaDistanceSqr''   hudmarkerdata.cpp:143
namespace f4m_142a7a710 {
extern int32_t DAT_143730340;
extern float HUDMarkerData_fMarkerFullAlphaDistanceSqr;

// Stores the square of the setting at 0x143730340 as a float in 0x145a61484.
void init_fMarkerFullAlphaDistanceSqr()
{
    HUDMarkerData_fMarkerFullAlphaDistanceSqr = static_cast<float>(DAT_143730340 * DAT_143730340);
}
}   // namespace f4m_142a7a710

// @f4 0x142a7a720
// `dynamic initializer for 'HUDMarkerData::fMarkerRevealDistSqr''   hudmarkerdata.cpp:142
namespace f4m_142a7a730 {
extern int32_t DAT_143730358;
extern float HUDMarkerData_fMarkerRevealDistSqr;

// Stores the square of the setting at 0x143730358 as a float in 0x145a61480.
void init_fMarkerRevealDistSqr()
{
    HUDMarkerData_fMarkerRevealDistSqr = static_cast<float>(DAT_143730358 * DAT_143730358);
}
}   // namespace f4m_142a7a730

// @f4 0x142bc8d90
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc8da0 {
extern "C" {
extern uint8_t DAT_1458cd038;
long _InterlockedExchangeAdd(long* p, long value);
}

struct Elem {
    void* obj;
    uint64_t pad;
};

// destroy_HandleEntries: release a batch of referenced objects.
void destroy_HandleEntries()
{
    int i = 0x1fffff;
    Elem* p = (Elem*)&DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        void* obj = p->obj;
        if (obj) {
            long old = _InterlockedExchangeAdd((long*)((char*)obj + 8), -1);
            long now = old - 1;
            if ((now & 0x3ff) == 0) {
                void** vt = *(void***)obj;
                ((void(__fastcall*)(void*))vt[1])(obj);
            }
        }
    }
}
}   // namespace f4m_142bc8da0

// @f4 0x142bc8e20
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bc8e30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_9()
{
}
}   // namespace f4m_142bc8e30

// @f4 0x142bc8e30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bc8e40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_10()
{
}
}   // namespace f4m_142bc8e40
