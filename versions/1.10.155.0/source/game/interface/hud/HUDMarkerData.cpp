#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include <stdint.h>
#include "Setting.h"
#include <intrin.h>

// @f4 0x140a385d0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a385e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a385e0

// @f4 0x140a38620
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a38630 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a38630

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

// @f4 0x140a39310
// nsHUDMarkerData::QCSQuest   hudmarkerdata.cpp:33
namespace f4m_140a39320 {
extern int DAT_145a614b8;
extern unsigned char QuestStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSQuest_2_destroy_QuestStr();

void* nsHUDMarkerData_QCSQuest()
{
    if ((DAT_145a614b8 & 1) == 0)
    {
        DAT_145a614b8 = DAT_145a614b8 | 1;
        BSFixedStringCS_ctor(QuestStr_f, "Quest");
        atexit_f(QCSQuest_2_destroy_QuestStr);
    }
    return QuestStr_f;
}
}   // namespace f4m_140a39320

// @f4 0x140a39370
// nsHUDMarkerData::QCSQuestDoor   hudmarkerdata.cpp:34
namespace f4m_140a39380 {
extern int DAT_145a614c8;
extern unsigned char QuestDoorStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSQuestDoor_2_destroy_QuestDoorStr();

void* nsHUDMarkerData_QCSQuestDoor()
{
    if ((DAT_145a614c8 & 1) == 0)
    {
        DAT_145a614c8 = DAT_145a614c8 | 1;
        BSFixedStringCS_ctor(QuestDoorStr_f, "QuestDoor");
        atexit_f(QCSQuestDoor_2_destroy_QuestDoorStr);
    }
    return QuestDoorStr_f;
}
}   // namespace f4m_140a39380

// @f4 0x140a393d0
// nsHUDMarkerData::QCSPlayerSet   hudmarkerdata.cpp:35
namespace f4m_140a393e0 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_145a614d8;
extern Obj PlayerSetStr_f;
extern void* QCSPlayerSet_2_destroy_PlayerSetStr;
void BSFixedStringCS_ctor(Obj* obj, const char* name);
void atexit_f(void* reg);
// Returns the singleton, constructing it on first use.
Obj* nsHUDMarkerData_QCSPlayerSet()
{
    if (!(DAT_145a614d8 & 1)) {
        DAT_145a614d8 |= 1;
        BSFixedStringCS_ctor(&PlayerSetStr_f, "PlayerSet");
        atexit_f(&QCSPlayerSet_2_destroy_PlayerSetStr);
    }
    return &PlayerSetStr_f;
}
}   // namespace f4m_140a393e0

// @f4 0x140a39430
// nsHUDMarkerData::QCSEnemy   hudmarkerdata.cpp:36
namespace f4m_140a39440 {
extern int DAT_145a614e8;
extern unsigned char EnemyStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSEnemy_2_destroy_EnemyStr();

void* nsHUDMarkerData_QCSEnemy()
{
    if ((DAT_145a614e8 & 1) == 0)
    {
        DAT_145a614e8 = DAT_145a614e8 | 1;
        BSFixedStringCS_ctor(EnemyStr_f, "Enemy");
        atexit_f(QCSEnemy_2_destroy_EnemyStr);
    }
    return EnemyStr_f;
}
}   // namespace f4m_140a39440

// @f4 0x140a39490
// nsHUDMarkerData::QCSLocation   hudmarkerdata.cpp:37
namespace f4m_140a394a0 {
extern int DAT_145a614f8;
extern unsigned char LocationStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSLocation_2_destroy_LocationStr();

void* nsHUDMarkerData_QCSLocation()
{
    if ((DAT_145a614f8 & 1) == 0)
    {
        DAT_145a614f8 = DAT_145a614f8 | 1;
        BSFixedStringCS_ctor(LocationStr_f, "Location");
        atexit_f(QCSLocation_2_destroy_LocationStr);
    }
    return LocationStr_f;
}
}   // namespace f4m_140a394a0

// @f4 0x140a394f0
// nsHUDMarkerData::QCSEnemyTargeted   hudmarkerdata.cpp:38
namespace f4m_140a39500 {
extern int DAT_145a61508;
extern unsigned char EnemyTargetedStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSEnemyTargeted_2_destroy_EnemyTargetedStr();

void* nsHUDMarkerData_QCSEnemyTargeted()
{
    if ((DAT_145a61508 & 1) == 0)
    {
        DAT_145a61508 = DAT_145a61508 | 1;
        BSFixedStringCS_ctor(EnemyTargetedStr_f, "EnemyTargeted");
        atexit_f(QCSEnemyTargeted_2_destroy_EnemyTargetedStr);
    }
    return EnemyTargetedStr_f;
}
}   // namespace f4m_140a39500

// @f4 0x140a39550
// nsHUDMarkerData::QCSFollower   hudmarkerdata.cpp:39
namespace f4m_140a39560 {
extern int DAT_145a61518;
extern unsigned char FollowerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSFollower_2_destroy_FollowerStr();

void* nsHUDMarkerData_QCSFollower()
{
    if ((DAT_145a61518 & 1) == 0)
    {
        DAT_145a61518 = DAT_145a61518 | 1;
        BSFixedStringCS_ctor(FollowerStr_f, "Follower");
        atexit_f(QCSFollower_2_destroy_FollowerStr);
    }
    return FollowerStr_f;
}
}   // namespace f4m_140a39560

// @f4 0x140a395b0
// nsHUDMarkerData::QCSRecon   hudmarkerdata.cpp:40
namespace f4m_140a395c0 {
extern int DAT_145a61528;
extern unsigned char ReconStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSRecon_2_destroy_ReconStr();

void* nsHUDMarkerData_QCSRecon()
{
    if ((DAT_145a61528 & 1) == 0)
    {
        DAT_145a61528 = DAT_145a61528 | 1;
        BSFixedStringCS_ctor(ReconStr_f, "Recon");
        atexit_f(QCSRecon_2_destroy_ReconStr);
    }
    return ReconStr_f;
}
}   // namespace f4m_140a395c0

// @f4 0x140a39610
// nsHUDMarkerData::QCSDirection   hudmarkerdata.cpp:41
namespace f4m_140a39620 {
extern int DAT_145a61538;
extern unsigned char DirectionStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSDirection_2_destroy_DirectionStr();

void* nsHUDMarkerData_QCSDirection()
{
    if ((DAT_145a61538 & 1) == 0)
    {
        DAT_145a61538 = DAT_145a61538 | 1;
        BSFixedStringCS_ctor(DirectionStr_f, "Direction");
        atexit_f(QCSDirection_2_destroy_DirectionStr);
    }
    return DirectionStr_f;
}
}   // namespace f4m_140a39620

// @f4 0x140a39670
// nsHUDMarkerData::QCSBelowPlayer   hudmarkerdata.cpp:44
namespace f4m_140a39680 {
extern int DAT_145a61548;
extern unsigned char BelowPlayerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSBelowPlayer_2_destroy_BelowPlayerStr();

void* nsHUDMarkerData_QCSBelowPlayer()
{
    if ((DAT_145a61548 & 1) == 0)
    {
        DAT_145a61548 = DAT_145a61548 | 1;
        BSFixedStringCS_ctor(BelowPlayerStr_f, "BelowPlayer");
        atexit_f(QCSBelowPlayer_2_destroy_BelowPlayerStr);
    }
    return BelowPlayerStr_f;
}
}   // namespace f4m_140a39680

// @f4 0x140a396d0
// nsHUDMarkerData::QCSLevelWithPlayer   hudmarkerdata.cpp:45
namespace f4m_140a396e0 {
extern int DAT_145a61558;
extern unsigned char LevelWithPlayerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSLevelWithPlayer_2_destroy_LevelWithPlayerStr();

void* nsHUDMarkerData_QCSLevelWithPlayer()
{
    if ((DAT_145a61558 & 1) == 0)
    {
        DAT_145a61558 = DAT_145a61558 | 1;
        BSFixedStringCS_ctor(LevelWithPlayerStr_f, "LevelWithPlayer");
        atexit_f(QCSLevelWithPlayer_2_destroy_LevelWithPlayerStr);
    }
    return LevelWithPlayerStr_f;
}
}   // namespace f4m_140a396e0

// @f4 0x140a39730
// nsHUDMarkerData::QCSAbovePlayer   hudmarkerdata.cpp:46
namespace f4m_140a39740 {
extern int DAT_145a61568;
extern unsigned char AbovePlayerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSAbovePlayer_2_destroy_AbovePlayerStr();

void* nsHUDMarkerData_QCSAbovePlayer()
{
    if ((DAT_145a61568 & 1) == 0)
    {
        DAT_145a61568 = DAT_145a61568 | 1;
        BSFixedStringCS_ctor(AbovePlayerStr_f, "AbovePlayer");
        atexit_f(QCSAbovePlayer_2_destroy_AbovePlayerStr);
    }
    return AbovePlayerStr_f;
}
}   // namespace f4m_140a39740

// @f4 0x140a39790
// nsHUDMarkerData::QCSDiscovered   hudmarkerdata.cpp:47
namespace f4m_140a397a0 {
extern int DAT_145a61578;
extern unsigned char DiscoveredStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSDiscovered_2_destroy_DiscoveredStr();

void* nsHUDMarkerData_QCSDiscovered()
{
    if ((DAT_145a61578 & 1) == 0)
    {
        DAT_145a61578 = DAT_145a61578 | 1;
        BSFixedStringCS_ctor(DiscoveredStr_f, "Discovered");
        atexit_f(QCSDiscovered_2_destroy_DiscoveredStr);
    }
    return DiscoveredStr_f;
}
}   // namespace f4m_140a397a0

// @f4 0x140a397f0
// nsHUDMarkerData::QCSUndiscovered   hudmarkerdata.cpp:48
namespace f4m_140a39800 {
extern int DAT_145a61588;
extern unsigned char UndiscoveredStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSUndiscovered_2_destroy_UndiscoveredStr();

void* nsHUDMarkerData_QCSUndiscovered()
{
    if ((DAT_145a61588 & 1) == 0)
    {
        DAT_145a61588 = DAT_145a61588 | 1;
        BSFixedStringCS_ctor(UndiscoveredStr_f, "Undiscovered");
        atexit_f(QCSUndiscovered_2_destroy_UndiscoveredStr);
    }
    return UndiscoveredStr_f;
}
}   // namespace f4m_140a39800

// @f4 0x140a39850
// nsHUDMarkerData::QCSTargeted   hudmarkerdata.cpp:49
namespace f4m_140a39860 {
extern int DAT_145a61598;
extern unsigned char TargetedStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSTargeted_2_destroy_TargetedStr();

void* nsHUDMarkerData_QCSTargeted()
{
    if ((DAT_145a61598 & 1) == 0)
    {
        DAT_145a61598 = DAT_145a61598 | 1;
        BSFixedStringCS_ctor(TargetedStr_f, "Targeted");
        atexit_f(QCSTargeted_2_destroy_TargetedStr);
    }
    return TargetedStr_f;
}
}   // namespace f4m_140a39860

// @f4 0x140a398b0
// nsHUDMarkerData::QCSCaveMarker   hudmarkerdata.cpp:52
namespace f4m_140a398c0 {
extern int DAT_145a615a8;
extern unsigned char CaveMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSCaveMarker_2_destroy_CaveMarkerStr();

void* nsHUDMarkerData_QCSCaveMarker()
{
    if ((DAT_145a615a8 & 1) == 0)
    {
        DAT_145a615a8 = DAT_145a615a8 | 1;
        BSFixedStringCS_ctor(CaveMarkerStr_f, "CaveMarker");
        atexit_f(QCSCaveMarker_2_destroy_CaveMarkerStr);
    }
    return CaveMarkerStr_f;
}
}   // namespace f4m_140a398c0

// @f4 0x140a39910
// nsHUDMarkerData::QCSCityMarker   hudmarkerdata.cpp:53
namespace f4m_140a39920 {
extern int DAT_145a615b8;
extern unsigned char CityMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSCityMarker_2_destroy_CityMarkerStr();

void* nsHUDMarkerData_QCSCityMarker()
{
    if ((DAT_145a615b8 & 1) == 0)
    {
        DAT_145a615b8 = DAT_145a615b8 | 1;
        BSFixedStringCS_ctor(CityMarkerStr_f, "CityMarker");
        atexit_f(QCSCityMarker_2_destroy_CityMarkerStr);
    }
    return CityMarkerStr_f;
}
}   // namespace f4m_140a39920

// @f4 0x140a39970
// nsHUDMarkerData::QCSDiamondCityMarker   hudmarkerdata.cpp:54
namespace f4m_140a39980 {
extern int DAT_145a615c8;
extern unsigned char DiamondCityMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSDiamondCityMarker_2_destroy_DiamondCityMarkerStr();

void* nsHUDMarkerData_QCSDiamondCityMarker()
{
    if ((DAT_145a615c8 & 1) == 0)
    {
        DAT_145a615c8 = DAT_145a615c8 | 1;
        BSFixedStringCS_ctor(DiamondCityMarkerStr_f, "DiamondCityMarker");
        atexit_f(QCSDiamondCityMarker_2_destroy_DiamondCityMarkerStr);
    }
    return DiamondCityMarkerStr_f;
}
}   // namespace f4m_140a39980

// @f4 0x140a399d0
// nsHUDMarkerData::QCSEncampmentMarker   hudmarkerdata.cpp:55
namespace f4m_140a399e0 {
extern int DAT_145a615d8;
extern unsigned char EncampmentMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSEncampmentMarker_2_destroy_EncampmentMarkerStr();

void* nsHUDMarkerData_QCSEncampmentMarker()
{
    if ((DAT_145a615d8 & 1) == 0)
    {
        DAT_145a615d8 = DAT_145a615d8 | 1;
        BSFixedStringCS_ctor(EncampmentMarkerStr_f, "EncampmentMarker");
        atexit_f(QCSEncampmentMarker_2_destroy_EncampmentMarkerStr);
    }
    return EncampmentMarkerStr_f;
}
}   // namespace f4m_140a399e0

// @f4 0x140a39a30
// nsHUDMarkerData::QCSFactoryMarker   hudmarkerdata.cpp:56
namespace f4m_140a39a40 {
extern int DAT_145a615e8;
extern unsigned char FactoryMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSFactoryMarker_2_destroy_FactoryMarkerStr();

void* nsHUDMarkerData_QCSFactoryMarker()
{
    if ((DAT_145a615e8 & 1) == 0)
    {
        DAT_145a615e8 = DAT_145a615e8 | 1;
        BSFixedStringCS_ctor(FactoryMarkerStr_f, "FactoryMarker");
        atexit_f(QCSFactoryMarker_2_destroy_FactoryMarkerStr);
    }
    return FactoryMarkerStr_f;
}
}   // namespace f4m_140a39a40

// @f4 0x140a39a90
// nsHUDMarkerData::QCSMonumentMarker   hudmarkerdata.cpp:57
namespace f4m_140a39aa0 {
extern int DAT_145a615f8;
extern unsigned char MonumentMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSMonumentMarker_2_destroy_MonumentMarkerStr();

void* nsHUDMarkerData_QCSMonumentMarker()
{
    if ((DAT_145a615f8 & 1) == 0)
    {
        DAT_145a615f8 = DAT_145a615f8 | 1;
        BSFixedStringCS_ctor(MonumentMarkerStr_f, "MonumentMarker");
        atexit_f(QCSMonumentMarker_2_destroy_MonumentMarkerStr);
    }
    return MonumentMarkerStr_f;
}
}   // namespace f4m_140a39aa0

// @f4 0x140a39af0
// nsHUDMarkerData::QCSMetroMarker   hudmarkerdata.cpp:58
namespace f4m_140a39b00 {
extern int DAT_145a61608;
extern unsigned char MetroMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSMetroMarker_2_destroy_MetroMarkerStr();

void* nsHUDMarkerData_QCSMetroMarker()
{
    if ((DAT_145a61608 & 1) == 0)
    {
        DAT_145a61608 = DAT_145a61608 | 1;
        BSFixedStringCS_ctor(MetroMarkerStr_f, "MetroMarker");
        atexit_f(QCSMetroMarker_2_destroy_MetroMarkerStr);
    }
    return MetroMarkerStr_f;
}
}   // namespace f4m_140a39b00

// @f4 0x140a39b50
// nsHUDMarkerData::QCSMilitaryBaseMarker   hudmarkerdata.cpp:59
namespace f4m_140a39b60 {
extern uint32_t DAT_145a61618;
extern BSFixedString MilitaryBaseMarkerStr_f;
void BSFixedStringCS_ctor(BSFixedString* string, const char* text);
void QCSMilitaryBaseMarker_2_destroy_MilitaryBaseMarkerStr();
int atexit_f(void (*func)());

// src: STRING "MilitaryBaseMarker" (function-local static keyword name)
BSFixedString* GetMilitaryBaseMarkerString()
{
    if (!(DAT_145a61618 & 1)) {
        DAT_145a61618 |= 1;
        BSFixedStringCS_ctor(&MilitaryBaseMarkerStr_f, "MilitaryBaseMarker");
        atexit_f(QCSMilitaryBaseMarker_2_destroy_MilitaryBaseMarkerStr);
    }
    return &MilitaryBaseMarkerStr_f;
}
}   // namespace f4m_140a39b60

// @f4 0x140a39bb0
// nsHUDMarkerData::QCSLandmarkMarker   hudmarkerdata.cpp:60
namespace f4m_140a39bc0 {
extern int DAT_145a61628;
extern unsigned char LandmarkMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSLandmarkMarker_2_destroy_LandmarkMarkerStr();

void* nsHUDMarkerData_QCSLandmarkMarker()
{
    if ((DAT_145a61628 & 1) == 0)
    {
        DAT_145a61628 = DAT_145a61628 | 1;
        BSFixedStringCS_ctor(LandmarkMarkerStr_f, "LandmarkMarker");
        atexit_f(QCSLandmarkMarker_2_destroy_LandmarkMarkerStr);
    }
    return LandmarkMarkerStr_f;
}
}   // namespace f4m_140a39bc0

// @f4 0x140a39c10
// nsHUDMarkerData::QCSOfficeMarker   hudmarkerdata.cpp:61
namespace f4m_140a39c20 {
extern int DAT_145a61638;
extern unsigned char OfficeMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSOfficeMarker_2_destroy_OfficeMarkerStr();

void* nsHUDMarkerData_QCSOfficeMarker()
{
    if ((DAT_145a61638 & 1) == 0)
    {
        DAT_145a61638 = DAT_145a61638 | 1;
        BSFixedStringCS_ctor(OfficeMarkerStr_f, "OfficeMarker");
        atexit_f(QCSOfficeMarker_2_destroy_OfficeMarkerStr);
    }
    return OfficeMarkerStr_f;
}
}   // namespace f4m_140a39c20

// @f4 0x140a39c70
// nsHUDMarkerData::QCSTownRuinsMarker   hudmarkerdata.cpp:62
namespace f4m_140a39c80 {
extern int DAT_145a61648;
extern unsigned char TownRuinsMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSTownRuinsMarker_2_destroy_TownRuinsMarkerStr();

void* nsHUDMarkerData_QCSTownRuinsMarker()
{
    if ((DAT_145a61648 & 1) == 0)
    {
        DAT_145a61648 = DAT_145a61648 | 1;
        BSFixedStringCS_ctor(TownRuinsMarkerStr_f, "TownRuinsMarker");
        atexit_f(QCSTownRuinsMarker_2_destroy_TownRuinsMarkerStr);
    }
    return TownRuinsMarkerStr_f;
}
}   // namespace f4m_140a39c80

// @f4 0x140a39cd0
// nsHUDMarkerData::QCSUrbanRuinsMarker   hudmarkerdata.cpp:63
namespace f4m_140a39ce0 {
struct FixedString
{
    const char* text;
};

extern FixedString UrbanRuinsMarkerStr_f;
extern uint32_t DAT_145a61658;
void QCSUrbanRuinsMarker_2_destroy_UrbanRuinsMarkerStr();

void BSFixedStringCS_ctor(FixedString* destination, const char* text);
int atexit_f(void (*cleanup)());

FixedString* nsHUDMarkerData_QCSUrbanRuinsMarker()
{
    const uint32_t initialized = 1;
    if (!(DAT_145a61658 & initialized))
    {
        DAT_145a61658 |= initialized;
        BSFixedStringCS_ctor(&UrbanRuinsMarkerStr_f, "UrbanRuinsMarker");
        atexit_f(QCSUrbanRuinsMarker_2_destroy_UrbanRuinsMarkerStr);
    }
    return &UrbanRuinsMarkerStr_f;
}
}   // namespace f4m_140a39ce0

// @f4 0x140a39d30
// nsHUDMarkerData::QCSSancHillsMarker   hudmarkerdata.cpp:64
namespace f4m_140a39d40 {
extern int DAT_145a61668;
extern unsigned char SancHillsMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSancHillsMarker_2_destroy_SancHillsMarkerStr();

void* nsHUDMarkerData_QCSSancHillsMarker()
{
    if ((DAT_145a61668 & 1) == 0)
    {
        DAT_145a61668 = DAT_145a61668 | 1;
        BSFixedStringCS_ctor(SancHillsMarkerStr_f, "SancHillsMarker");
        atexit_f(QCSSancHillsMarker_2_destroy_SancHillsMarkerStr);
    }
    return SancHillsMarkerStr_f;
}
}   // namespace f4m_140a39d40

// @f4 0x140a39d90
// nsHUDMarkerData::QCSSettlementMarker   hudmarkerdata.cpp:65
namespace f4m_140a39da0 {
extern int DAT_145a61678;
extern unsigned char SettlementMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSettlementMarker_2_destroy_SettlementMarkerStr();

void* nsHUDMarkerData_QCSSettlementMarker()
{
    if ((DAT_145a61678 & 1) == 0)
    {
        DAT_145a61678 = DAT_145a61678 | 1;
        BSFixedStringCS_ctor(SettlementMarkerStr_f, "SettlementMarker");
        atexit_f(QCSSettlementMarker_2_destroy_SettlementMarkerStr);
    }
    return SettlementMarkerStr_f;
}
}   // namespace f4m_140a39da0

// @f4 0x140a39df0
// nsHUDMarkerData::QCSSewerMarker   hudmarkerdata.cpp:66
namespace f4m_140a39e00 {
extern int DAT_145a61688;
extern unsigned char SewerMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSewerMarker_2_destroy_SewerMarkerStr();

void* nsHUDMarkerData_QCSSewerMarker()
{
    if ((DAT_145a61688 & 1) == 0)
    {
        DAT_145a61688 = DAT_145a61688 | 1;
        BSFixedStringCS_ctor(SewerMarkerStr_f, "SewerMarker");
        atexit_f(QCSSewerMarker_2_destroy_SewerMarkerStr);
    }
    return SewerMarkerStr_f;
}
}   // namespace f4m_140a39e00

// @f4 0x140a39e50
// nsHUDMarkerData::QCSVaultMarker   hudmarkerdata.cpp:67
namespace f4m_140a39e60 {
extern int DAT_145a61698;
extern unsigned char VaultMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSVaultMarker_2_destroy_VaultMarkerStr();

void* nsHUDMarkerData_QCSVaultMarker()
{
    if ((DAT_145a61698 & 1) == 0)
    {
        DAT_145a61698 = DAT_145a61698 | 1;
        BSFixedStringCS_ctor(VaultMarkerStr_f, "VaultMarker");
        atexit_f(QCSVaultMarker_2_destroy_VaultMarkerStr);
    }
    return VaultMarkerStr_f;
}
}   // namespace f4m_140a39e60

// @f4 0x140a39eb0
// nsHUDMarkerData::QCSAirfieldMarker   hudmarkerdata.cpp:68
namespace f4m_140a39ec0 {
extern int DAT_145a616a8;
extern unsigned char AirfieldMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSAirfieldMarker_2_destroy_AirfieldMarkerStr();

void* nsHUDMarkerData_QCSAirfieldMarker()
{
    if ((DAT_145a616a8 & 1) == 0)
    {
        DAT_145a616a8 = DAT_145a616a8 | 1;
        BSFixedStringCS_ctor(AirfieldMarkerStr_f, "AirfieldMarker");
        atexit_f(QCSAirfieldMarker_2_destroy_AirfieldMarkerStr);
    }
    return AirfieldMarkerStr_f;
}
}   // namespace f4m_140a39ec0

// @f4 0x140a39f10
// nsHUDMarkerData::QCSBunkerHillMarker   hudmarkerdata.cpp:69
namespace f4m_140a39f20 {
struct Obj { uint8_t unknown0[8]; };
extern int DAT_145a616b8;
extern Obj BunkerHillMarkerStr_f;
extern void* QCSBunkerHillMarker_2_destroy_BunkerHillMarkerStr;
void BSFixedStringCS_ctor(Obj* obj, const char* name);
void atexit_f(void* reg);
// Returns the singleton, constructing it on first use.
Obj* nsHUDMarkerData_QCSBunkerHillMarker()
{
    if (!(DAT_145a616b8 & 1)) {
        DAT_145a616b8 |= 1;
        BSFixedStringCS_ctor(&BunkerHillMarkerStr_f, "BunkerHillMarker");
        atexit_f(&QCSBunkerHillMarker_2_destroy_BunkerHillMarkerStr);
    }
    return &BunkerHillMarkerStr_f;
}
}   // namespace f4m_140a39f20

// @f4 0x140a39f70
// nsHUDMarkerData::QCSCamperMarker   hudmarkerdata.cpp:70
namespace f4m_140a39f80 {
extern int DAT_145a616c8;
extern unsigned char CamperMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSCamperMarker_2_destroy_CamperMarkerStr();

void* nsHUDMarkerData_QCSCamperMarker()
{
    if ((DAT_145a616c8 & 1) == 0)
    {
        DAT_145a616c8 = DAT_145a616c8 | 1;
        BSFixedStringCS_ctor(CamperMarkerStr_f, "CamperMarker");
        atexit_f(QCSCamperMarker_2_destroy_CamperMarkerStr);
    }
    return CamperMarkerStr_f;
}
}   // namespace f4m_140a39f80

// @f4 0x140a39fd0
// nsHUDMarkerData::QCSCarMarker   hudmarkerdata.cpp:71
namespace f4m_140a39fe0 {
extern int DAT_145a616d8;
extern unsigned char CarMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSCarMarker_2_destroy_CarMarkerStr();

void* nsHUDMarkerData_QCSCarMarker()
{
    if ((DAT_145a616d8 & 1) == 0)
    {
        DAT_145a616d8 = DAT_145a616d8 | 1;
        BSFixedStringCS_ctor(CarMarkerStr_f, "CarMarker");
        atexit_f(QCSCarMarker_2_destroy_CarMarkerStr);
    }
    return CarMarkerStr_f;
}
}   // namespace f4m_140a39fe0

// @f4 0x140a3a030
// nsHUDMarkerData::QCSChurchMarker   hudmarkerdata.cpp:72
namespace f4m_140a3a040 {
extern int DAT_145a616e8;
extern unsigned char ChurchMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSChurchMarker_2_destroy_ChurchMarkerStr();

void* nsHUDMarkerData_QCSChurchMarker()
{
    if ((DAT_145a616e8 & 1) == 0)
    {
        DAT_145a616e8 = DAT_145a616e8 | 1;
        BSFixedStringCS_ctor(ChurchMarkerStr_f, "ChurchMarker");
        atexit_f(QCSChurchMarker_2_destroy_ChurchMarkerStr);
    }
    return ChurchMarkerStr_f;
}
}   // namespace f4m_140a3a040

// @f4 0x140a3a090
// nsHUDMarkerData::QCSCountryClubMarker   hudmarkerdata.cpp:73
namespace f4m_140a3a0a0 {
extern int DAT_145a616f8;
extern unsigned char CountryClubMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSCountryClubMarker_2_destroy_CountryClubMarkerStr();

void* nsHUDMarkerData_QCSCountryClubMarker()
{
    if ((DAT_145a616f8 & 1) == 0)
    {
        DAT_145a616f8 = DAT_145a616f8 | 1;
        BSFixedStringCS_ctor(CountryClubMarkerStr_f, "CountryClubMarker");
        atexit_f(QCSCountryClubMarker_2_destroy_CountryClubMarkerStr);
    }
    return CountryClubMarkerStr_f;
}
}   // namespace f4m_140a3a0a0

// @f4 0x140a3a0f0
// nsHUDMarkerData::QCSCustomHouseMarker   hudmarkerdata.cpp:74
namespace f4m_140a3a100 {
extern int DAT_145a61708;
extern unsigned char CustomHouseMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSCustomHouseMarker_2_destroy_CustomHouseMarkerStr();

void* nsHUDMarkerData_QCSCustomHouseMarker()
{
    if ((DAT_145a61708 & 1) == 0)
    {
        DAT_145a61708 = DAT_145a61708 | 1;
        BSFixedStringCS_ctor(CustomHouseMarkerStr_f, "CustomHouseMarker");
        atexit_f(QCSCustomHouseMarker_2_destroy_CustomHouseMarkerStr);
    }
    return CustomHouseMarkerStr_f;
}
}   // namespace f4m_140a3a100

// @f4 0x140a3a150
// nsHUDMarkerData::QCSDriveInMarker   hudmarkerdata.cpp:75
namespace f4m_140a3a160 {
extern int DAT_145a61718;
extern unsigned char DriveInMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSDriveInMarker_2_destroy_DriveInMarkerStr();

void* nsHUDMarkerData_QCSDriveInMarker()
{
    if ((DAT_145a61718 & 1) == 0)
    {
        DAT_145a61718 = DAT_145a61718 | 1;
        BSFixedStringCS_ctor(DriveInMarkerStr_f, "DriveInMarker");
        atexit_f(QCSDriveInMarker_2_destroy_DriveInMarkerStr);
    }
    return DriveInMarkerStr_f;
}
}   // namespace f4m_140a3a160

// @f4 0x140a3a1b0
// nsHUDMarkerData::QCSElevatedHighwayMarker   hudmarkerdata.cpp:76
namespace f4m_140a3a1c0 {
extern int DAT_145a61728;
extern unsigned char ElevatedHighwayMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSElevatedHighwayMarker_2_destroy_ElevatedHighwayMarkerStr();

void* nsHUDMarkerData_QCSElevatedHighwayMarker()
{
    if ((DAT_145a61728 & 1) == 0)
    {
        DAT_145a61728 = DAT_145a61728 | 1;
        BSFixedStringCS_ctor(ElevatedHighwayMarkerStr_f, "ElevatedHighwayMarker");
        atexit_f(QCSElevatedHighwayMarker_2_destroy_ElevatedHighwayMarkerStr);
    }
    return ElevatedHighwayMarkerStr_f;
}
}   // namespace f4m_140a3a1c0

// @f4 0x140a3a210
// nsHUDMarkerData::QCSFaneuilHallMarker   hudmarkerdata.cpp:77
namespace f4m_140a3a220 {
extern int DAT_145a61738;
extern unsigned char FaneuilHallMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSFaneuilHallMarker_2_destroy_FaneuilHallMarkerStr();

void* nsHUDMarkerData_QCSFaneuilHallMarker()
{
    if ((DAT_145a61738 & 1) == 0)
    {
        DAT_145a61738 = DAT_145a61738 | 1;
        BSFixedStringCS_ctor(FaneuilHallMarkerStr_f, "FaneuilHallMarker");
        atexit_f(QCSFaneuilHallMarker_2_destroy_FaneuilHallMarkerStr);
    }
    return FaneuilHallMarkerStr_f;
}
}   // namespace f4m_140a3a220

// @f4 0x140a3a270
// nsHUDMarkerData::QCSFarmMarker   hudmarkerdata.cpp:78
namespace f4m_140a3a280 {
extern int DAT_145a61748;
extern unsigned char FarmMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSFarmMarker_2_destroy_FarmMarkerStr();

void* nsHUDMarkerData_QCSFarmMarker()
{
    if ((DAT_145a61748 & 1) == 0)
    {
        DAT_145a61748 = DAT_145a61748 | 1;
        BSFixedStringCS_ctor(FarmMarkerStr_f, "FarmMarker");
        atexit_f(QCSFarmMarker_2_destroy_FarmMarkerStr);
    }
    return FarmMarkerStr_f;
}
}   // namespace f4m_140a3a280

// @f4 0x140a3a2d0
// nsHUDMarkerData::QCSFillingStationMarker   hudmarkerdata.cpp:79
namespace f4m_140a3a2e0 {
extern int DAT_145a61758;
extern unsigned char FillingStationMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSFillingStationMarker_2_destroy_FillingStationMarkerStr();

void* nsHUDMarkerData_QCSFillingStationMarker()
{
    if ((DAT_145a61758 & 1) == 0)
    {
        DAT_145a61758 = DAT_145a61758 | 1;
        BSFixedStringCS_ctor(FillingStationMarkerStr_f, "FillingStationMarker");
        atexit_f(QCSFillingStationMarker_2_destroy_FillingStationMarkerStr);
    }
    return FillingStationMarkerStr_f;
}
}   // namespace f4m_140a3a2e0

// @f4 0x140a3a330
// nsHUDMarkerData::QCSForestedMarker   hudmarkerdata.cpp:80
namespace f4m_140a3a340 {
extern int DAT_145a61768;
extern unsigned char ForestedMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSForestedMarker_2_destroy_ForestedMarkerStr();

void* nsHUDMarkerData_QCSForestedMarker()
{
    if ((DAT_145a61768 & 1) == 0)
    {
        DAT_145a61768 = DAT_145a61768 | 1;
        BSFixedStringCS_ctor(ForestedMarkerStr_f, "ForestedMarker");
        atexit_f(QCSForestedMarker_2_destroy_ForestedMarkerStr);
    }
    return ForestedMarkerStr_f;
}
}   // namespace f4m_140a3a340

// @f4 0x140a3a390
// nsHUDMarkerData::QCSGoodneighborMarker   hudmarkerdata.cpp:81
namespace f4m_140a3a3a0 {
extern int DAT_145a61778;
extern unsigned char GoodneighborMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSGoodneighborMarker_2_destroy_GoodneighborMarkerStr();

void* nsHUDMarkerData_QCSGoodneighborMarker()
{
    if ((DAT_145a61778 & 1) == 0)
    {
        DAT_145a61778 = DAT_145a61778 | 1;
        BSFixedStringCS_ctor(GoodneighborMarkerStr_f, "GoodneighborMarker");
        atexit_f(QCSGoodneighborMarker_2_destroy_GoodneighborMarkerStr);
    }
    return GoodneighborMarkerStr_f;
}
}   // namespace f4m_140a3a3a0

// @f4 0x140a3a3f0
// nsHUDMarkerData::QCSGraveyardMarker   hudmarkerdata.cpp:82
namespace f4m_140a3a400 {
class BSFixedString;

extern uint32_t DAT_145a61788;
extern BSFixedString GraveyardMarkerStr_f;

BSFixedString* BSFixedStringCS_ctor(BSFixedString* self, const char* text);
int atexit_f(void (*func)());
void QCSGraveyardMarker_2_destroy_GraveyardMarkerStr();

// Returns the shared "GraveyardMarker" string, creating it on first use.
BSFixedString* nsHUDMarkerData_QCSGraveyardMarker()
{
    if (!(DAT_145a61788 & 1)) {
        DAT_145a61788 |= 1;
        BSFixedStringCS_ctor(&GraveyardMarkerStr_f, "GraveyardMarker");
        atexit_f(QCSGraveyardMarker_2_destroy_GraveyardMarkerStr);
    }
    return &GraveyardMarkerStr_f;
}
}   // namespace f4m_140a3a400

// @f4 0x140a3a450
// nsHUDMarkerData::QCSHospitalMarker   hudmarkerdata.cpp:83
namespace f4m_140a3a460 {
extern int DAT_145a61798;
extern unsigned char HospitalMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSHospitalMarker_2_destroy_HospitalMarkerStr();

void* nsHUDMarkerData_QCSHospitalMarker()
{
    if ((DAT_145a61798 & 1) == 0)
    {
        DAT_145a61798 = DAT_145a61798 | 1;
        BSFixedStringCS_ctor(HospitalMarkerStr_f, "HospitalMarker");
        atexit_f(QCSHospitalMarker_2_destroy_HospitalMarkerStr);
    }
    return HospitalMarkerStr_f;
}
}   // namespace f4m_140a3a460

// @f4 0x140a3a4b0
// nsHUDMarkerData::QCSIndustrialDomeMarker   hudmarkerdata.cpp:84
namespace f4m_140a3a4c0 {
extern int DAT_145a617a8;
extern unsigned char IndustrialDomeMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSIndustrialDomeMarker_2_destroy_IndustrialDomeMarkerStr();

void* nsHUDMarkerData_QCSIndustrialDomeMarker()
{
    if ((DAT_145a617a8 & 1) == 0)
    {
        DAT_145a617a8 = DAT_145a617a8 | 1;
        BSFixedStringCS_ctor(IndustrialDomeMarkerStr_f, "IndustrialDomeMarker");
        atexit_f(QCSIndustrialDomeMarker_2_destroy_IndustrialDomeMarkerStr);
    }
    return IndustrialDomeMarkerStr_f;
}
}   // namespace f4m_140a3a4c0

// @f4 0x140a3a510
// nsHUDMarkerData::QCSIndustrialStacksMarker   hudmarkerdata.cpp:85
namespace f4m_140a3a520 {
extern int DAT_145a617b8;
extern unsigned char IndustrialStacksMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSIndustrialStacksMarker_2_destroy_IndustrialStacksMarkerStr();

void* nsHUDMarkerData_QCSIndustrialStacksMarker()
{
    if ((DAT_145a617b8 & 1) == 0)
    {
        DAT_145a617b8 = DAT_145a617b8 | 1;
        BSFixedStringCS_ctor(IndustrialStacksMarkerStr_f, "IndustrialStacksMarker");
        atexit_f(QCSIndustrialStacksMarker_2_destroy_IndustrialStacksMarkerStr);
    }
    return IndustrialStacksMarkerStr_f;
}
}   // namespace f4m_140a3a520

// @f4 0x140a3a570
// nsHUDMarkerData::QCSInstituteMarker   hudmarkerdata.cpp:86
namespace f4m_140a3a580 {
extern int DAT_145a617c8;
extern unsigned char InstituteMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSInstituteMarker_2_destroy_InstituteMarkerStr();

void* nsHUDMarkerData_QCSInstituteMarker()
{
    if ((DAT_145a617c8 & 1) == 0)
    {
        DAT_145a617c8 = DAT_145a617c8 | 1;
        BSFixedStringCS_ctor(InstituteMarkerStr_f, "InstituteMarker");
        atexit_f(QCSInstituteMarker_2_destroy_InstituteMarkerStr);
    }
    return InstituteMarkerStr_f;
}
}   // namespace f4m_140a3a580

// @f4 0x140a3a5d0
// nsHUDMarkerData::QCSIrishPrideMarker   hudmarkerdata.cpp:87
namespace f4m_140a3a5e0 {
extern int DAT_145a617d8;
extern unsigned char IrishPrideMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSIrishPrideMarker_2_destroy_IrishPrideMarkerStr();

void* nsHUDMarkerData_QCSIrishPrideMarker()
{
    if ((DAT_145a617d8 & 1) == 0)
    {
        DAT_145a617d8 = DAT_145a617d8 | 1;
        BSFixedStringCS_ctor(IrishPrideMarkerStr_f, "IrishPrideMarker");
        atexit_f(QCSIrishPrideMarker_2_destroy_IrishPrideMarkerStr);
    }
    return IrishPrideMarkerStr_f;
}
}   // namespace f4m_140a3a5e0

// @f4 0x140a3a630
// nsHUDMarkerData::QCSJunkyardMarker   hudmarkerdata.cpp:88
namespace f4m_140a3a640 {
extern int DAT_145a617e8;
extern unsigned char JunkyardMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSJunkyardMarker_2_destroy_JunkyardMarkerStr();

void* nsHUDMarkerData_QCSJunkyardMarker()
{
    if ((DAT_145a617e8 & 1) == 0)
    {
        DAT_145a617e8 = DAT_145a617e8 | 1;
        BSFixedStringCS_ctor(JunkyardMarkerStr_f, "JunkyardMarker");
        atexit_f(QCSJunkyardMarker_2_destroy_JunkyardMarkerStr);
    }
    return JunkyardMarkerStr_f;
}
}   // namespace f4m_140a3a640

// @f4 0x140a3a690
// nsHUDMarkerData::QCSObservatoryMarker   hudmarkerdata.cpp:89
namespace f4m_140a3a6a0 {
extern int DAT_145a617f8;
extern unsigned char ObservatoryMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSObservatoryMarker_2_destroy_ObservatoryMarkerStr();

void* nsHUDMarkerData_QCSObservatoryMarker()
{
    if ((DAT_145a617f8 & 1) == 0)
    {
        DAT_145a617f8 = DAT_145a617f8 | 1;
        BSFixedStringCS_ctor(ObservatoryMarkerStr_f, "ObservatoryMarker");
        atexit_f(QCSObservatoryMarker_2_destroy_ObservatoryMarkerStr);
    }
    return ObservatoryMarkerStr_f;
}
}   // namespace f4m_140a3a6a0

// @f4 0x140a3a6f0
// nsHUDMarkerData::QCSMechanistMarker   hudmarkerdata.cpp:90
namespace f4m_140a3a700 {
extern int DAT_145a61808;
extern unsigned char MechanistMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSMechanistMarker_2_destroy_MechanistMarkerStr();

void* nsHUDMarkerData_QCSMechanistMarker()
{
    if ((DAT_145a61808 & 1) == 0)
    {
        DAT_145a61808 = DAT_145a61808 | 1;
        BSFixedStringCS_ctor(MechanistMarkerStr_f, "MechanistMarker");
        atexit_f(QCSMechanistMarker_2_destroy_MechanistMarkerStr);
    }
    return MechanistMarkerStr_f;
}
}   // namespace f4m_140a3a700

// @f4 0x140a3a750
// nsHUDMarkerData::QCSRaiderSettlementMarker   hudmarkerdata.cpp:91
namespace f4m_140a3a760 {
extern int DAT_145a61818;
extern unsigned char RaiderSettlementMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSRaiderSettlementMarker_2_destroy_RaiderSettlementMarkerStr();

void* nsHUDMarkerData_QCSRaiderSettlementMarker()
{
    if ((DAT_145a61818 & 1) == 0)
    {
        DAT_145a61818 = DAT_145a61818 | 1;
        BSFixedStringCS_ctor(RaiderSettlementMarkerStr_f, "RaiderSettlementMarker");
        atexit_f(QCSRaiderSettlementMarker_2_destroy_RaiderSettlementMarkerStr);
    }
    return RaiderSettlementMarkerStr_f;
}
}   // namespace f4m_140a3a760

// @f4 0x140a3a7b0
// nsHUDMarkerData::QCSVassalSettlementMarker   hudmarkerdata.cpp:92
namespace f4m_140a3a7c0 {
extern int DAT_145a61828;
extern unsigned char VassalSettlementMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSVassalSettlementMarker_2_destroy_VassalSettlementMarkerStr();

void* nsHUDMarkerData_QCSVassalSettlementMarker()
{
    if ((DAT_145a61828 & 1) == 0)
    {
        DAT_145a61828 = DAT_145a61828 | 1;
        BSFixedStringCS_ctor(VassalSettlementMarkerStr_f, "VassalSettlementMarker");
        atexit_f(QCSVassalSettlementMarker_2_destroy_VassalSettlementMarkerStr);
    }
    return VassalSettlementMarkerStr_f;
}
}   // namespace f4m_140a3a7c0

// @f4 0x140a3a810
// nsHUDMarkerData::QCSPotentialVassalSettlementMarker   hudmarkerdata.cpp:93
namespace f4m_140a3a820 {
extern int DAT_145a61838;
extern unsigned char PotentialVassalSettlementMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPotentialVassalSettlementMarker_2_destroy_PotentialVassalSettlementMarkerStr();

void* nsHUDMarkerData_QCSPotentialVassalSettlementMarker()
{
    if ((DAT_145a61838 & 1) == 0)
    {
        DAT_145a61838 = DAT_145a61838 | 1;
        BSFixedStringCS_ctor(PotentialVassalSettlementMarkerStr_f, "PotentialVassalSettlementMarker");
        atexit_f(QCSPotentialVassalSettlementMarker_2_destroy_PotentialVassalSettlementMarkerStr);
    }
    return PotentialVassalSettlementMarkerStr_f;
}
}   // namespace f4m_140a3a820

// @f4 0x140a3a870
// nsHUDMarkerData::QCSPierMarker   hudmarkerdata.cpp:94
namespace f4m_140a3a880 {
extern int DAT_145a61848;
extern unsigned char PierMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPierMarker_2_destroy_PierMarkerStr();

void* nsHUDMarkerData_QCSPierMarker()
{
    if ((DAT_145a61848 & 1) == 0)
    {
        DAT_145a61848 = DAT_145a61848 | 1;
        BSFixedStringCS_ctor(PierMarkerStr_f, "PierMarker");
        atexit_f(QCSPierMarker_2_destroy_PierMarkerStr);
    }
    return PierMarkerStr_f;
}
}   // namespace f4m_140a3a880

// @f4 0x140a3a8d0
// nsHUDMarkerData::QCSPondLakeMarker   hudmarkerdata.cpp:95
namespace f4m_140a3a8e0 {
extern int DAT_145a61858;
extern unsigned char PondLakeMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPondLakeMarker_2_destroy_PondLakeMarkerStr();

void* nsHUDMarkerData_QCSPondLakeMarker()
{
    if ((DAT_145a61858 & 1) == 0)
    {
        DAT_145a61858 = DAT_145a61858 | 1;
        BSFixedStringCS_ctor(PondLakeMarkerStr_f, "PondLakeMarker");
        atexit_f(QCSPondLakeMarker_2_destroy_PondLakeMarkerStr);
    }
    return PondLakeMarkerStr_f;
}
}   // namespace f4m_140a3a8e0

// @f4 0x140a3a930
// nsHUDMarkerData::QCSQuarryMarker   hudmarkerdata.cpp:96
namespace f4m_140a3a940 {
// src: string "QuarryMarker"
// Returns the marker object, constructing it on first use.

extern char QuarryMarkerStr_f[];
extern int32_t DAT_145a61868;
extern char QCSQuarryMarker_2_destroy_QuarryMarkerStr[];

void BSFixedStringCS_ctor(void* self, const char* name);
void atexit_f(void* dtor);

void* GetQuarryMarker(void) {
    int32_t guard = DAT_145a61868;
    if ((guard & 1) == 0) {
        guard |= 1;
        DAT_145a61868 = guard;
        BSFixedStringCS_ctor(QuarryMarkerStr_f, "QuarryMarker");
        atexit_f(QCSQuarryMarker_2_destroy_QuarryMarkerStr);
    }
    return QuarryMarkerStr_f;
}
}   // namespace f4m_140a3a940

// @f4 0x140a3a990
// nsHUDMarkerData::QCSRadioactiveAreaMarker   hudmarkerdata.cpp:97
namespace f4m_140a3a9a0 {
extern int DAT_145a61878;
extern unsigned char RadioactiveAreaMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSRadioactiveAreaMarker_2_destroy_RadioactiveAreaMarkerStr();

void* nsHUDMarkerData_QCSRadioactiveAreaMarker()
{
    if ((DAT_145a61878 & 1) == 0)
    {
        DAT_145a61878 = DAT_145a61878 | 1;
        BSFixedStringCS_ctor(RadioactiveAreaMarkerStr_f, "RadioactiveAreaMarker");
        atexit_f(QCSRadioactiveAreaMarker_2_destroy_RadioactiveAreaMarkerStr);
    }
    return RadioactiveAreaMarkerStr_f;
}
}   // namespace f4m_140a3a9a0

// @f4 0x140a3a9f0
// nsHUDMarkerData::QCSRadioTowerMarker   hudmarkerdata.cpp:98
namespace f4m_140a3aa00 {
extern int DAT_145a61888;
extern unsigned char RadioTowerMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSRadioTowerMarker_2_destroy_RadioTowerMarkerStr();

void* nsHUDMarkerData_QCSRadioTowerMarker()
{
    if ((DAT_145a61888 & 1) == 0)
    {
        DAT_145a61888 = DAT_145a61888 | 1;
        BSFixedStringCS_ctor(RadioTowerMarkerStr_f, "RadioTowerMarker");
        atexit_f(QCSRadioTowerMarker_2_destroy_RadioTowerMarkerStr);
    }
    return RadioTowerMarkerStr_f;
}
}   // namespace f4m_140a3aa00

// @f4 0x140a3aa50
// nsHUDMarkerData::QCSSalemMarker   hudmarkerdata.cpp:99
namespace f4m_140a3aa60 {
extern int DAT_145a61898;
extern unsigned char SalemMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSalemMarker_2_destroy_SalemMarkerStr();

void* nsHUDMarkerData_QCSSalemMarker()
{
    if ((DAT_145a61898 & 1) == 0)
    {
        DAT_145a61898 = DAT_145a61898 | 1;
        BSFixedStringCS_ctor(SalemMarkerStr_f, "SalemMarker");
        atexit_f(QCSSalemMarker_2_destroy_SalemMarkerStr);
    }
    return SalemMarkerStr_f;
}
}   // namespace f4m_140a3aa60

// @f4 0x140a3aab0
// nsHUDMarkerData::QCSSchoolMarker   hudmarkerdata.cpp:100
namespace f4m_140a3aac0 {
extern int DAT_145a618a8;
extern unsigned char SchoolMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSchoolMarker_2_destroy_SchoolMarkerStr();

void* nsHUDMarkerData_QCSSchoolMarker()
{
    if ((DAT_145a618a8 & 1) == 0)
    {
        DAT_145a618a8 = DAT_145a618a8 | 1;
        BSFixedStringCS_ctor(SchoolMarkerStr_f, "SchoolMarker");
        atexit_f(QCSSchoolMarker_2_destroy_SchoolMarkerStr);
    }
    return SchoolMarkerStr_f;
}
}   // namespace f4m_140a3aac0

// @f4 0x140a3ab10
// nsHUDMarkerData::QCSShipwreckMarker   hudmarkerdata.cpp:101
namespace f4m_140a3ab20 {
extern int DAT_145a618b8;
extern unsigned char ShipwreckMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSShipwreckMarker_2_destroy_ShipwreckMarkerStr();

void* nsHUDMarkerData_QCSShipwreckMarker()
{
    if ((DAT_145a618b8 & 1) == 0)
    {
        DAT_145a618b8 = DAT_145a618b8 | 1;
        BSFixedStringCS_ctor(ShipwreckMarkerStr_f, "ShipwreckMarker");
        atexit_f(QCSShipwreckMarker_2_destroy_ShipwreckMarkerStr);
    }
    return ShipwreckMarkerStr_f;
}
}   // namespace f4m_140a3ab20

// @f4 0x140a3ab70
// nsHUDMarkerData::QCSSubmarineMarker   hudmarkerdata.cpp:102
namespace f4m_140a3ab80 {
extern int DAT_145a618c8;
extern unsigned char SubmarineMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSubmarineMarker_2_destroy_SubmarineMarkerStr();

void* nsHUDMarkerData_QCSSubmarineMarker()
{
    if ((DAT_145a618c8 & 1) == 0)
    {
        DAT_145a618c8 = DAT_145a618c8 | 1;
        BSFixedStringCS_ctor(SubmarineMarkerStr_f, "SubmarineMarker");
        atexit_f(QCSSubmarineMarker_2_destroy_SubmarineMarkerStr);
    }
    return SubmarineMarkerStr_f;
}
}   // namespace f4m_140a3ab80

// @f4 0x140a3abd0
// nsHUDMarkerData::QCSSwanPondMarker   hudmarkerdata.cpp:103
namespace f4m_140a3abe0 {
struct FUN_140a3abe0_String {
    const char* data;
};

FUN_140a3abe0_String* BSFixedStringCS_ctor(FUN_140a3abe0_String* string, const char* text);
int atexit_f(void (*handler)());
void QCSSwanPondMarker_2_destroy_SwanPondMarkerStr();

extern FUN_140a3abe0_String SwanPondMarkerStr_f;
extern uint32_t DAT_145a618d8;

// Returns the shared "SwanPondMarker" string, creating it and registering its exit-time destructor on first use.
FUN_140a3abe0_String* nsHUDMarkerData_QCSSwanPondMarker()
{
    if (!(DAT_145a618d8 & 1)) {
        DAT_145a618d8 |= 1;
        BSFixedStringCS_ctor(&SwanPondMarkerStr_f, "SwanPondMarker");
        atexit_f(QCSSwanPondMarker_2_destroy_SwanPondMarkerStr);
    }
    return &SwanPondMarkerStr_f;
}
}   // namespace f4m_140a3abe0

// @f4 0x140a3ac30
// nsHUDMarkerData::QCSSynthHeadMarker   hudmarkerdata.cpp:104
namespace f4m_140a3ac40 {
extern int DAT_145a618e8;
extern unsigned char SynthHeadMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSynthHeadMarker_2_destroy_SynthHeadMarkerStr();

void* nsHUDMarkerData_QCSSynthHeadMarker()
{
    if ((DAT_145a618e8 & 1) == 0)
    {
        DAT_145a618e8 = DAT_145a618e8 | 1;
        BSFixedStringCS_ctor(SynthHeadMarkerStr_f, "SynthHeadMarker");
        atexit_f(QCSSynthHeadMarker_2_destroy_SynthHeadMarkerStr);
    }
    return SynthHeadMarkerStr_f;
}
}   // namespace f4m_140a3ac40

// @f4 0x140a3ac90
// nsHUDMarkerData::QCSTownMarker   hudmarkerdata.cpp:105
namespace f4m_140a3aca0 {
extern int DAT_145a618f8;
extern unsigned char TownMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSTownMarker_2_destroy_TownMarkerStr();

void* nsHUDMarkerData_QCSTownMarker()
{
    if ((DAT_145a618f8 & 1) == 0)
    {
        DAT_145a618f8 = DAT_145a618f8 | 1;
        BSFixedStringCS_ctor(TownMarkerStr_f, "TownMarker");
        atexit_f(QCSTownMarker_2_destroy_TownMarkerStr);
    }
    return TownMarkerStr_f;
}
}   // namespace f4m_140a3aca0

// @f4 0x140a3acf0
// nsHUDMarkerData::QCSBoSMarker   hudmarkerdata.cpp:106
namespace f4m_140a3ad00 {
extern int DAT_145a61908;
extern unsigned char BoSMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSBoSMarker_2_destroy_BoSMarkerStr();

void* nsHUDMarkerData_QCSBoSMarker()
{
    if ((DAT_145a61908 & 1) == 0)
    {
        DAT_145a61908 = DAT_145a61908 | 1;
        BSFixedStringCS_ctor(BoSMarkerStr_f, "BoSMarker");
        atexit_f(QCSBoSMarker_2_destroy_BoSMarkerStr);
    }
    return BoSMarkerStr_f;
}
}   // namespace f4m_140a3ad00

// @f4 0x140a3ad50
// nsHUDMarkerData::QCSBrownstoneMarker   hudmarkerdata.cpp:107
namespace f4m_140a3ad60 {
extern int DAT_145a61918;
extern unsigned char BrownstoneMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSBrownstoneMarker_2_destroy_BrownstoneMarkerStr();

void* nsHUDMarkerData_QCSBrownstoneMarker()
{
    if ((DAT_145a61918 & 1) == 0)
    {
        DAT_145a61918 = DAT_145a61918 | 1;
        BSFixedStringCS_ctor(BrownstoneMarkerStr_f, "BrownstoneMarker");
        atexit_f(QCSBrownstoneMarker_2_destroy_BrownstoneMarkerStr);
    }
    return BrownstoneMarkerStr_f;
}
}   // namespace f4m_140a3ad60

// @f4 0x140a3adb0
// nsHUDMarkerData::QCSBunkerMarker   hudmarkerdata.cpp:108
namespace f4m_140a3adc0 {
extern int DAT_145a61928;
extern unsigned char BunkerMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSBunkerMarker_2_destroy_BunkerMarkerStr();

void* nsHUDMarkerData_QCSBunkerMarker()
{
    if ((DAT_145a61928 & 1) == 0)
    {
        DAT_145a61928 = DAT_145a61928 | 1;
        BSFixedStringCS_ctor(BunkerMarkerStr_f, "BunkerMarker");
        atexit_f(QCSBunkerMarker_2_destroy_BunkerMarkerStr);
    }
    return BunkerMarkerStr_f;
}
}   // namespace f4m_140a3adc0

// @f4 0x140a3ae10
// nsHUDMarkerData::QCSCastleMarker   hudmarkerdata.cpp:109
namespace f4m_140a3ae20 {
extern int DAT_145a61938;
extern unsigned char CastleMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSCastleMarker_2_destroy_CastleMarkerStr();

void* nsHUDMarkerData_QCSCastleMarker()
{
    if ((DAT_145a61938 & 1) == 0)
    {
        DAT_145a61938 = DAT_145a61938 | 1;
        BSFixedStringCS_ctor(CastleMarkerStr_f, "CastleMarker");
        atexit_f(QCSCastleMarker_2_destroy_CastleMarkerStr);
    }
    return CastleMarkerStr_f;
}
}   // namespace f4m_140a3ae20

// @f4 0x140a3ae70
// nsHUDMarkerData::QCSSkyscraperMarker   hudmarkerdata.cpp:110
namespace f4m_140a3ae80 {
extern int DAT_145a61948;
extern unsigned char SkyscraperMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSkyscraperMarker_2_destroy_SkyscraperMarkerStr();

void* nsHUDMarkerData_QCSSkyscraperMarker()
{
    if ((DAT_145a61948 & 1) == 0)
    {
        DAT_145a61948 = DAT_145a61948 | 1;
        BSFixedStringCS_ctor(SkyscraperMarkerStr_f, "SkyscraperMarker");
        atexit_f(QCSSkyscraperMarker_2_destroy_SkyscraperMarkerStr);
    }
    return SkyscraperMarkerStr_f;
}
}   // namespace f4m_140a3ae80

// @f4 0x140a3aed0
// nsHUDMarkerData::QCSLibertaliaMarker   hudmarkerdata.cpp:111
namespace f4m_140a3aee0 {
extern int DAT_145a61958;
extern unsigned char LibertaliaMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSLibertaliaMarker_2_destroy_LibertaliaMarkerStr();

void* nsHUDMarkerData_QCSLibertaliaMarker()
{
    if ((DAT_145a61958 & 1) == 0)
    {
        DAT_145a61958 = DAT_145a61958 | 1;
        BSFixedStringCS_ctor(LibertaliaMarkerStr_f, "LibertaliaMarker");
        atexit_f(QCSLibertaliaMarker_2_destroy_LibertaliaMarkerStr);
    }
    return LibertaliaMarkerStr_f;
}
}   // namespace f4m_140a3aee0

// @f4 0x140a3af30
// nsHUDMarkerData::QCSLowRiseMarker   hudmarkerdata.cpp:112
namespace f4m_140a3af40 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145a61968;
extern FixedString LowRiseMarkerStr_f;

void BSFixedStringCS_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QCSLowRiseMarker_2_destroy_LowRiseMarkerStr();

// The marker name, built on first use and released at exit.
const FixedString* nsHUDMarkerData_QCSLowRiseMarker()
{
    if (!(DAT_145a61968 & 1))
    {
        DAT_145a61968 |= 1;
        BSFixedStringCS_ctor(&LowRiseMarkerStr_f, "LowRiseMarker");
        atexit_f(QCSLowRiseMarker_2_destroy_LowRiseMarkerStr);
    }
    return &LowRiseMarkerStr_f;
}
}   // namespace f4m_140a3af40

// @f4 0x140a3af90
// nsHUDMarkerData::QCSMinutemenMarker   hudmarkerdata.cpp:113
namespace f4m_140a3afa0 {
inline void* operator new(size_t, void* aPlace) { return aPlace; }
inline void operator delete(void*, void*) {}

// Marker object created once and registered.  src: string "MinutemenMarker".
struct _FUN_141b42740 {
    __declspec(nothrow) _FUN_141b42740(const char* name);
    const char* name;
};

extern "C" {
extern _FUN_141b42740 MinutemenMarkerStr_f;
extern int DAT_145a61978;
extern char QCSMinutemenMarker_2_destroy_MinutemenMarkerStr;
__declspec(nothrow) void atexit_f(char* aRegistry);
}

_FUN_141b42740& GetMinutemenMarker()
{
    const int guard = DAT_145a61978;
    if ((guard & 1) == 0) {
        DAT_145a61978 = guard | 1;
        new (&MinutemenMarkerStr_f) _FUN_141b42740("MinutemenMarker");
        atexit_f(&QCSMinutemenMarker_2_destroy_MinutemenMarkerStr);
    }
    return MinutemenMarkerStr_f;
}
}   // namespace f4m_140a3afa0

// @f4 0x140a3aff0
// nsHUDMarkerData::QCSPoliceStationMarker   hudmarkerdata.cpp:114
namespace f4m_140a3b000 {
extern int DAT_145a61988;
extern unsigned char PoliceStationMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPoliceStationMarker_2_destroy_PoliceStationMarkerStr();

void* nsHUDMarkerData_QCSPoliceStationMarker()
{
    if ((DAT_145a61988 & 1) == 0)
    {
        DAT_145a61988 = DAT_145a61988 | 1;
        BSFixedStringCS_ctor(PoliceStationMarkerStr_f, "PoliceStationMarker");
        atexit_f(QCSPoliceStationMarker_2_destroy_PoliceStationMarkerStr);
    }
    return PoliceStationMarkerStr_f;
}
}   // namespace f4m_140a3b000

// @f4 0x140a3b050
// nsHUDMarkerData::QCSPrydwenMarker   hudmarkerdata.cpp:115
namespace f4m_140a3b060 {
extern int DAT_145a61998;
extern unsigned char PrydwenMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPrydwenMarker_2_destroy_PrydwenMarkerStr();

void* nsHUDMarkerData_QCSPrydwenMarker()
{
    if ((DAT_145a61998 & 1) == 0)
    {
        DAT_145a61998 = DAT_145a61998 | 1;
        BSFixedStringCS_ctor(PrydwenMarkerStr_f, "PrydwenMarker");
        atexit_f(QCSPrydwenMarker_2_destroy_PrydwenMarkerStr);
    }
    return PrydwenMarkerStr_f;
}
}   // namespace f4m_140a3b060

// @f4 0x140a3b0b0
// nsHUDMarkerData::QCSRailroadFactionMarker   hudmarkerdata.cpp:116
namespace f4m_140a3b0c0 {
extern int DAT_145a619a8;
extern unsigned char RailroadFactionMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSRailroadFactionMarker_2_destroy_RailroadFactionMarkerStr();

void* nsHUDMarkerData_QCSRailroadFactionMarker()
{
    if ((DAT_145a619a8 & 1) == 0)
    {
        DAT_145a619a8 = DAT_145a619a8 | 1;
        BSFixedStringCS_ctor(RailroadFactionMarkerStr_f, "RailroadFactionMarker");
        atexit_f(QCSRailroadFactionMarker_2_destroy_RailroadFactionMarkerStr);
    }
    return RailroadFactionMarkerStr_f;
}
}   // namespace f4m_140a3b0c0

// @f4 0x140a3b110
// nsHUDMarkerData::QCSRailroadMarker   hudmarkerdata.cpp:117
namespace f4m_140a3b120 {
extern int DAT_145a619b8;
extern unsigned char RailroadMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSRailroadMarker_2_destroy_RailroadMarkerStr();

void* nsHUDMarkerData_QCSRailroadMarker()
{
    if ((DAT_145a619b8 & 1) == 0)
    {
        DAT_145a619b8 = DAT_145a619b8 | 1;
        BSFixedStringCS_ctor(RailroadMarkerStr_f, "RailroadMarker");
        atexit_f(QCSRailroadMarker_2_destroy_RailroadMarkerStr);
    }
    return RailroadMarkerStr_f;
}
}   // namespace f4m_140a3b120

// @f4 0x140a3b170
// nsHUDMarkerData::QCSSatelliteMarker   hudmarkerdata.cpp:118
namespace f4m_140a3b180 {
extern int DAT_145a619c8;
extern unsigned char SatelliteMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSatelliteMarker_2_destroy_SatelliteMarkerStr();

void* nsHUDMarkerData_QCSSatelliteMarker()
{
    if ((DAT_145a619c8 & 1) == 0)
    {
        DAT_145a619c8 = DAT_145a619c8 | 1;
        BSFixedStringCS_ctor(SatelliteMarkerStr_f, "SatelliteMarker");
        atexit_f(QCSSatelliteMarker_2_destroy_SatelliteMarkerStr);
    }
    return SatelliteMarkerStr_f;
}
}   // namespace f4m_140a3b180

// @f4 0x140a3b1d0
// nsHUDMarkerData::QCSSentinelMarker   hudmarkerdata.cpp:119
namespace f4m_140a3b1e0 {
extern int DAT_145a619d8;
extern unsigned char SentinelMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSentinelMarker_2_destroy_SentinelMarkerStr();

void* nsHUDMarkerData_QCSSentinelMarker()
{
    if ((DAT_145a619d8 & 1) == 0)
    {
        DAT_145a619d8 = DAT_145a619d8 | 1;
        BSFixedStringCS_ctor(SentinelMarkerStr_f, "SentinelMarker");
        atexit_f(QCSSentinelMarker_2_destroy_SentinelMarkerStr);
    }
    return SentinelMarkerStr_f;
}
}   // namespace f4m_140a3b1e0

// @f4 0x140a3b230
// nsHUDMarkerData::QCSUSSConstitutionMarker   hudmarkerdata.cpp:120
namespace f4m_140a3b240 {
extern int DAT_145a619e8;
extern unsigned char USSConstitutionMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSUSSConstitutionMarker_2_destroy_USSConstitutionMarkerStr();

void* nsHUDMarkerData_QCSUSSConstitutionMarker()
{
    if ((DAT_145a619e8 & 1) == 0)
    {
        DAT_145a619e8 = DAT_145a619e8 | 1;
        BSFixedStringCS_ctor(USSConstitutionMarkerStr_f, "USSConstitutionMarker");
        atexit_f(QCSUSSConstitutionMarker_2_destroy_USSConstitutionMarkerStr);
    }
    return USSConstitutionMarkerStr_f;
}
}   // namespace f4m_140a3b240

// @f4 0x140a3b290
// nsHUDMarkerData::QCSDoorMarker   hudmarkerdata.cpp:121
namespace f4m_140a3b2a0 {
extern int DAT_145a619f8;
extern unsigned char DoorMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSDoorMarker_2_destroy_DoorMarkerStr();

void* nsHUDMarkerData_QCSDoorMarker()
{
    if ((DAT_145a619f8 & 1) == 0)
    {
        DAT_145a619f8 = DAT_145a619f8 | 1;
        BSFixedStringCS_ctor(DoorMarkerStr_f, "DoorMarker");
        atexit_f(QCSDoorMarker_2_destroy_DoorMarkerStr);
    }
    return DoorMarkerStr_f;
}
}   // namespace f4m_140a3b2a0

// @f4 0x140a3b2f0
// nsHUDMarkerData::QCSQuestMarker   hudmarkerdata.cpp:122
namespace f4m_140a3b300 {
extern int DAT_145a61a08;
extern unsigned char QuestMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSQuestMarker_2_destroy_QuestMarkerStr();

void* nsHUDMarkerData_QCSQuestMarker()
{
    if ((DAT_145a61a08 & 1) == 0)
    {
        DAT_145a61a08 = DAT_145a61a08 | 1;
        BSFixedStringCS_ctor(QuestMarkerStr_f, "QuestMarker");
        atexit_f(QCSQuestMarker_2_destroy_QuestMarkerStr);
    }
    return QuestMarkerStr_f;
}
}   // namespace f4m_140a3b300

// @f4 0x140a3b350
// nsHUDMarkerData::QCSPlayerSetMarker   hudmarkerdata.cpp:123
namespace f4m_140a3b360 {
extern int DAT_145a61a18;
extern unsigned char PlayerSetMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPlayerSetMarker_2_destroy_PlayerSetMarkerStr();

void* nsHUDMarkerData_QCSPlayerSetMarker()
{
    if ((DAT_145a61a18 & 1) == 0)
    {
        DAT_145a61a18 = DAT_145a61a18 | 1;
        BSFixedStringCS_ctor(PlayerSetMarkerStr_f, "PlayerSetMarker");
        atexit_f(QCSPlayerSetMarker_2_destroy_PlayerSetMarkerStr);
    }
    return PlayerSetMarkerStr_f;
}
}   // namespace f4m_140a3b360

// @f4 0x140a3b3b0
// nsHUDMarkerData::QCSPlayerLocMarker   hudmarkerdata.cpp:124
namespace f4m_140a3b3c0 {
extern int DAT_145a61a28;
extern unsigned char PlayerLocMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPlayerLocMarker_2_destroy_PlayerLocMarkerStr();

void* nsHUDMarkerData_QCSPlayerLocMarker()
{
    if ((DAT_145a61a28 & 1) == 0)
    {
        DAT_145a61a28 = DAT_145a61a28 | 1;
        BSFixedStringCS_ctor(PlayerLocMarkerStr_f, "PlayerLocMarker");
        atexit_f(QCSPlayerLocMarker_2_destroy_PlayerLocMarkerStr);
    }
    return PlayerLocMarkerStr_f;
}
}   // namespace f4m_140a3b3c0

// @f4 0x140a3b410
// nsHUDMarkerData::QCSPowerArmorLocMarker   hudmarkerdata.cpp:125
namespace f4m_140a3b420 {
extern int DAT_145a61a38;
extern unsigned char PowerArmorLocMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPowerArmorLocMarker_2_destroy_PowerArmorLocMarkerStr();

void* nsHUDMarkerData_QCSPowerArmorLocMarker()
{
    if ((DAT_145a61a38 & 1) == 0)
    {
        DAT_145a61a38 = DAT_145a61a38 | 1;
        BSFixedStringCS_ctor(PowerArmorLocMarkerStr_f, "PowerArmorLocMarker");
        atexit_f(QCSPowerArmorLocMarker_2_destroy_PowerArmorLocMarkerStr);
    }
    return PowerArmorLocMarkerStr_f;
}
}   // namespace f4m_140a3b420

// @f4 0x140a3b470
// nsHUDMarkerData::QCSDogmeatMarker   hudmarkerdata.cpp:126
namespace f4m_140a3b480 {
extern int DAT_145a61a48;
extern unsigned char DogmeatMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSDogmeatMarker_2_destroy_DogmeatMarkerStr();

void* nsHUDMarkerData_QCSDogmeatMarker()
{
    if ((DAT_145a61a48 & 1) == 0)
    {
        DAT_145a61a48 = DAT_145a61a48 | 1;
        BSFixedStringCS_ctor(DogmeatMarkerStr_f, "DogmeatMarker");
        atexit_f(QCSDogmeatMarker_2_destroy_DogmeatMarkerStr);
    }
    return DogmeatMarkerStr_f;
}
}   // namespace f4m_140a3b480

// @f4 0x140a3b4d0
// nsHUDMarkerData::QCSTeammateMarker   hudmarkerdata.cpp:127
namespace f4m_140a3b4e0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145a61a58;
extern FixedString TeammateMarkerStr_f;

void BSFixedStringCS_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QCSTeammateMarker_2_destroy_TeammateMarkerStr();

// The "TeammateMarker" name, built on first use and released at exit.
const FixedString* nsHUDMarkerData_QCSTeammateMarker()
{
    if (!(DAT_145a61a58 & 1))
    {
        DAT_145a61a58 |= 1;
        BSFixedStringCS_ctor(&TeammateMarkerStr_f, "TeammateMarker");
        atexit_f(QCSTeammateMarker_2_destroy_TeammateMarkerStr);
    }
    return &TeammateMarkerStr_f;
}
}   // namespace f4m_140a3b4e0

// @f4 0x140a3b530
// nsHUDMarkerData::QCSBottlingPlantMarker   hudmarkerdata.cpp:128
namespace f4m_140a3b540 {
extern int DAT_145a61a68;
extern unsigned char BottlingPlantMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSBottlingPlantMarker_2_destroy_BottlingPlantMarkerStr();

void* nsHUDMarkerData_QCSBottlingPlantMarker()
{
    if ((DAT_145a61a68 & 1) == 0)
    {
        DAT_145a61a68 = DAT_145a61a68 | 1;
        BSFixedStringCS_ctor(BottlingPlantMarkerStr_f, "BottlingPlantMarker");
        atexit_f(QCSBottlingPlantMarker_2_destroy_BottlingPlantMarkerStr);
    }
    return BottlingPlantMarkerStr_f;
}
}   // namespace f4m_140a3b540

// @f4 0x140a3b590
// nsHUDMarkerData::QCSGalacticMarker   hudmarkerdata.cpp:129
namespace f4m_140a3b5a0 {
extern int DAT_145a61a78;
extern unsigned char GalacticMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSGalacticMarker_2_destroy_GalacticMarkerStr();

void* nsHUDMarkerData_QCSGalacticMarker()
{
    if ((DAT_145a61a78 & 1) == 0)
    {
        DAT_145a61a78 = DAT_145a61a78 | 1;
        BSFixedStringCS_ctor(GalacticMarkerStr_f, "GalacticMarker");
        atexit_f(QCSGalacticMarker_2_destroy_GalacticMarkerStr);
    }
    return GalacticMarkerStr_f;
}
}   // namespace f4m_140a3b5a0

// @f4 0x140a3b5f0
// nsHUDMarkerData::QCSHubMarker   hudmarkerdata.cpp:130
namespace f4m_140a3b600 {
extern int DAT_145a61a88;
extern unsigned char HubMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSHubMarker_2_destroy_HubMarkerStr();

void* nsHUDMarkerData_QCSHubMarker()
{
    if ((DAT_145a61a88 & 1) == 0)
    {
        DAT_145a61a88 = DAT_145a61a88 | 1;
        BSFixedStringCS_ctor(HubMarkerStr_f, "HubMarker");
        atexit_f(QCSHubMarker_2_destroy_HubMarkerStr);
    }
    return HubMarkerStr_f;
}
}   // namespace f4m_140a3b600

// @f4 0x140a3b650
// nsHUDMarkerData::QCSKiddieKingdomeMarker   hudmarkerdata.cpp:131
namespace f4m_140a3b660 {
extern const char DAT_142d164f8[];  // "KiddieKingdomeMarker"
extern unsigned char KiddieKingdomeMarkerStr_f[];  // the static KiddieKingdomeMarkerStr
extern unsigned DAT_145a61a98;         // its one-time-initialization guard

void BSFixedStringCS_ctor(__int64, __int64);  // BSFixedStringCS::BSFixedStringCS(const char*)  // src: PDB 1.10.155
void atexit_f(__int64);           // register an atexit callback
void QCSKiddieKingdomeMarker_2_destroy_KiddieKingdomeMarkerStr();                  // dynamic atexit destructor for KiddieKingdomeMarkerStr  // src: PDB 1.10.155

// nsHUDMarkerData::QCSKiddieKingdomeMarker  // src: PDB 1.10.155
const unsigned char* nsHUDMarkerData_QCSKiddieKingdomeMarker()
{
	if ((DAT_145a61a98 & 1) == 0)
	{
		DAT_145a61a98 |= 1;
		BSFixedStringCS_ctor((__int64)KiddieKingdomeMarkerStr_f, (__int64)DAT_142d164f8);
		atexit_f((__int64)&QCSKiddieKingdomeMarker_2_destroy_KiddieKingdomeMarkerStr);
	}
	return KiddieKingdomeMarkerStr_f;
}
}   // namespace f4m_140a3b660

// @f4 0x140a3b6b0
// nsHUDMarkerData::QCSMonorailMarker   hudmarkerdata.cpp:132
namespace f4m_140a3b6c0 {
struct MonorailMarkerName {
    const char* text;
};

extern MonorailMarkerName MonorailMarkerStr_f;
extern uint32_t DAT_145a61aa8;

void BSFixedStringCS_ctor(MonorailMarkerName* name, const char* text);
void QCSMonorailMarker_2_destroy_MonorailMarkerStr();
int atexit_f(void (*callback)());

// src: string "MonorailMarker" used to initialize the cached marker name.
const MonorailMarkerName& GetMonorailMarkerName()
{
    const uint32_t flags = DAT_145a61aa8;
    MonorailMarkerName* name = &MonorailMarkerStr_f;
    if ((flags & 1) == 0) {
        DAT_145a61aa8 = flags | 1;
        BSFixedStringCS_ctor(name, "MonorailMarker");
        atexit_f(QCSMonorailMarker_2_destroy_MonorailMarkerStr);
    }
    return *name;
}
}   // namespace f4m_140a3b6c0

// @f4 0x140a3b710
// nsHUDMarkerData::QCSRidesMarker   hudmarkerdata.cpp:133
namespace f4m_140a3b720 {
extern int DAT_145a61ab8;
extern unsigned char RidesMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSRidesMarker_2_destroy_RidesMarkerStr();

void* nsHUDMarkerData_QCSRidesMarker()
{
    if ((DAT_145a61ab8 & 1) == 0)
    {
        DAT_145a61ab8 = DAT_145a61ab8 | 1;
        BSFixedStringCS_ctor(RidesMarkerStr_f, "RidesMarker");
        atexit_f(QCSRidesMarker_2_destroy_RidesMarkerStr);
    }
    return RidesMarkerStr_f;
}
}   // namespace f4m_140a3b720

// @f4 0x140a3b770
// nsHUDMarkerData::QCSSafariMarker   hudmarkerdata.cpp:134
namespace f4m_140a3b780 {
extern int DAT_145a61ac8;
extern unsigned char SafariMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSSafariMarker_2_destroy_SafariMarkerStr();

void* nsHUDMarkerData_QCSSafariMarker()
{
    if ((DAT_145a61ac8 & 1) == 0)
    {
        DAT_145a61ac8 = DAT_145a61ac8 | 1;
        BSFixedStringCS_ctor(SafariMarkerStr_f, "SafariMarker");
        atexit_f(QCSSafariMarker_2_destroy_SafariMarkerStr);
    }
    return SafariMarkerStr_f;
}
}   // namespace f4m_140a3b780

// @f4 0x140a3b7d0
// nsHUDMarkerData::QCSWildWestMarker   hudmarkerdata.cpp:135
namespace f4m_140a3b7e0 {
extern int DAT_145a61ad8;
extern unsigned char WildWestMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSWildWestMarker_2_destroy_WildWestMarkerStr();

void* nsHUDMarkerData_QCSWildWestMarker()
{
    if ((DAT_145a61ad8 & 1) == 0)
    {
        DAT_145a61ad8 = DAT_145a61ad8 | 1;
        BSFixedStringCS_ctor(WildWestMarkerStr_f, "WildWestMarker");
        atexit_f(QCSWildWestMarker_2_destroy_WildWestMarkerStr);
    }
    return WildWestMarkerStr_f;
}
}   // namespace f4m_140a3b7e0

// @f4 0x140a3b830
// nsHUDMarkerData::QCSPOIMarker   hudmarkerdata.cpp:136
namespace f4m_140a3b840 {
extern int DAT_145a61ae8;
extern unsigned char POIMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPOIMarker_2_destroy_POIMarkerStr();

void* nsHUDMarkerData_QCSPOIMarker()
{
    if ((DAT_145a61ae8 & 1) == 0)
    {
        DAT_145a61ae8 = DAT_145a61ae8 | 1;
        BSFixedStringCS_ctor(POIMarkerStr_f, "POIMarker");
        atexit_f(QCSPOIMarker_2_destroy_POIMarkerStr);
    }
    return POIMarkerStr_f;
}
}   // namespace f4m_140a3b840

// @f4 0x140a3b890
// nsHUDMarkerData::QCSDisciplesMarker   hudmarkerdata.cpp:137
namespace f4m_140a3b8a0 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_145a61af8;
extern FixedString DisciplesMarkerStr_f;

void BSFixedStringCS_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QCSDisciplesMarker_2_destroy_DisciplesMarkerStr();

// The marker name, built on first use and released at exit.
const FixedString* nsHUDMarkerData_QCSDisciplesMarker()
{
    if (!(DAT_145a61af8 & 1))
    {
        DAT_145a61af8 |= 1;
        BSFixedStringCS_ctor(&DisciplesMarkerStr_f, "DisciplesMarker");
        atexit_f(QCSDisciplesMarker_2_destroy_DisciplesMarkerStr);
    }
    return &DisciplesMarkerStr_f;
}
}   // namespace f4m_140a3b8a0

// @f4 0x140a3b8f0
// nsHUDMarkerData::QCSPackMarker   hudmarkerdata.cpp:138
namespace f4m_140a3b900 {
extern int DAT_145a61b08;
extern unsigned char PackMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSPackMarker_2_destroy_PackMarkerStr();

void* nsHUDMarkerData_QCSPackMarker()
{
    if ((DAT_145a61b08 & 1) == 0)
    {
        DAT_145a61b08 = DAT_145a61b08 | 1;
        BSFixedStringCS_ctor(PackMarkerStr_f, "PackMarker");
        atexit_f(QCSPackMarker_2_destroy_PackMarkerStr);
    }
    return PackMarkerStr_f;
}
}   // namespace f4m_140a3b900

// @f4 0x140a3b950
// nsHUDMarkerData::QCSOperatorsMarker   hudmarkerdata.cpp:139
namespace f4m_140a3b960 {
extern int DAT_145a61b18;
extern unsigned char OperatorsMarkerStr_f[];
void BSFixedStringCS_ctor(void*, const char*);
void atexit_f(void (*)());
void QCSOperatorsMarker_2_destroy_OperatorsMarkerStr();

void* nsHUDMarkerData_QCSOperatorsMarker()
{
    if ((DAT_145a61b18 & 1) == 0)
    {
        DAT_145a61b18 = DAT_145a61b18 | 1;
        BSFixedStringCS_ctor(OperatorsMarkerStr_f, "OperatorsMarker");
        atexit_f(QCSOperatorsMarker_2_destroy_OperatorsMarkerStr);
    }
    return OperatorsMarkerStr_f;
}
}   // namespace f4m_140a3b960

// @f4 0x140a3b9c0
// <lambda_89de75972057862cb03db2e1dc73f4b8>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a3b9d0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_89de7597_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3b9d0

// @f4 0x140a3ba40
// <lambda_696d31bf5c67cb8cbc1da34167a2091c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a3ba50 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_696d31bf_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140a3ba50

// @f4 0x140a3bad0
// <lambda_a1da7e2742d6aaa470d10d8f4eeb6044>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a3bae0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a1da7e27_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a3bae0

// @f4 0x140a3bb20
// <lambda_a1da7e2742d6aaa470d10d8f4eeb6044>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a3bb30 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_a1da7e27(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a3bb30

// @f4 0x140a3bba0
// <lambda_2b60c1688a0885cd3feb6d84ce6379ce>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a3bbb0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_2b60c168_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a3bbb0

// @f4 0x140a3bbc0
// <lambda_2b60c1688a0885cd3feb6d84ce6379ce>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a3bbd0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_2b60c168(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a3bbd0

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

// @f4 0x142a7a6b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a7a6c0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a7a6c0

// @f4 0x142a7a6c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a7a6d0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a7a6d0

// @f4 0x142a7a6d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a7a6e0 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_3;

void init_MaxKeyValue_3()
{
    atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a7a6e0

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

// @f4 0x142a7a740
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a7a750 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a7a750

// @f4 0x142a7a760
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a7a770 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a7a770

// @f4 0x142a7a780
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a7a790 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a7a790

// @f4 0x142a7a790
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a7a7a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a7a7a0

// @f4 0x142a7a820
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a7a830 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a7a830

// @f4 0x142a7a840
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a7a850 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a7a850

// @f4 0x142a7a860
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a7a870 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a7a870

// @f4 0x142a7a880
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a7a890 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a614a4;
extern float DAT_145a614a8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a614a4 = fBS2HkScaleSC_f;
	DAT_145a614a8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a7a890

// @f4 0x142a7a8b0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a7a8c0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a61494;
extern float DAT_145a61498;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a61494 = fHk2BSScaleSC;
	DAT_145a61498 = fHk2BSScaleSC;
}
}   // namespace f4m_142a7a8c0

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

// @f4 0x142bc8df0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc8e00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bc8e00

// @f4 0x142bc8e00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bc8e10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142bc8e10

// @f4 0x142bc8e10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc8e20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142bc8e20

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

// @f4 0x142bc8e40
// `nsHUDMarkerData::QCSAbovePlayer'::`2'::`dynamic atexit destructor for 'AbovePlayerStr''
namespace f4m_142bc8e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AbovePlayerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSAbovePlayer_2_destroy_AbovePlayerStr() { BSFixedStringCS_dtor(&AbovePlayerStr_f); }
}   // namespace f4m_142bc8e50

// @f4 0x142bc8e50
// `nsHUDMarkerData::QCSAirfieldMarker'::`2'::`dynamic atexit destructor for 'AirfieldMarkerStr''
namespace f4m_142bc8e60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AirfieldMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSAirfieldMarker_2_destroy_AirfieldMarkerStr() { BSFixedStringCS_dtor(&AirfieldMarkerStr_f); }
}   // namespace f4m_142bc8e60

// @f4 0x142bc8e60
// `nsHUDMarkerData::QCSBelowPlayer'::`2'::`dynamic atexit destructor for 'BelowPlayerStr''
namespace f4m_142bc8e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BelowPlayerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSBelowPlayer_2_destroy_BelowPlayerStr() { BSFixedStringCS_dtor(&BelowPlayerStr_f); }
}   // namespace f4m_142bc8e70

// @f4 0x142bc8e70
// `nsHUDMarkerData::QCSBoSMarker'::`2'::`dynamic atexit destructor for 'BoSMarkerStr''
namespace f4m_142bc8e80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BoSMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSBoSMarker_2_destroy_BoSMarkerStr() { BSFixedStringCS_dtor(&BoSMarkerStr_f); }
}   // namespace f4m_142bc8e80

// @f4 0x142bc8e80
// `nsHUDMarkerData::QCSBottlingPlantMarker'::`2'::`dynamic atexit destructor for 'BottlingPlantMarkerStr''
namespace f4m_142bc8e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BottlingPlantMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSBottlingPlantMarker_2_destroy_BottlingPlantMarkerStr() { BSFixedStringCS_dtor(&BottlingPlantMarkerStr_f); }
}   // namespace f4m_142bc8e90

// @f4 0x142bc8e90
// `nsHUDMarkerData::QCSBrownstoneMarker'::`2'::`dynamic atexit destructor for 'BrownstoneMarkerStr''
namespace f4m_142bc8ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BrownstoneMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSBrownstoneMarker_2_destroy_BrownstoneMarkerStr() { BSFixedStringCS_dtor(&BrownstoneMarkerStr_f); }
}   // namespace f4m_142bc8ea0

// @f4 0x142bc8ea0
// `nsHUDMarkerData::QCSBunkerHillMarker'::`2'::`dynamic atexit destructor for 'BunkerHillMarkerStr''
namespace f4m_142bc8eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BunkerHillMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSBunkerHillMarker_2_destroy_BunkerHillMarkerStr_2() { BSFixedStringCS_dtor(&BunkerHillMarkerStr_f); }
}   // namespace f4m_142bc8eb0

// @f4 0x142bc8eb0
// `nsHUDMarkerData::QCSBunkerMarker'::`2'::`dynamic atexit destructor for 'BunkerMarkerStr''
namespace f4m_142bc8ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BunkerMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSBunkerMarker_2_destroy_BunkerMarkerStr() { BSFixedStringCS_dtor(&BunkerMarkerStr_f); }
}   // namespace f4m_142bc8ec0

// @f4 0x142bc8ec0
// `nsHUDMarkerData::QCSCamperMarker'::`2'::`dynamic atexit destructor for 'CamperMarkerStr''
namespace f4m_142bc8ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CamperMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSCamperMarker_2_destroy_CamperMarkerStr() { BSFixedStringCS_dtor(&CamperMarkerStr_f); }
}   // namespace f4m_142bc8ed0

// @f4 0x142bc8ed0
// `nsHUDMarkerData::QCSCarMarker'::`2'::`dynamic atexit destructor for 'CarMarkerStr''
namespace f4m_142bc8ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CarMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSCarMarker_2_destroy_CarMarkerStr() { BSFixedStringCS_dtor(&CarMarkerStr_f); }
}   // namespace f4m_142bc8ee0

// @f4 0x142bc8ee0
// `nsHUDMarkerData::QCSCastleMarker'::`2'::`dynamic atexit destructor for 'CastleMarkerStr''
namespace f4m_142bc8ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CastleMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSCastleMarker_2_destroy_CastleMarkerStr() { BSFixedStringCS_dtor(&CastleMarkerStr_f); }
}   // namespace f4m_142bc8ef0

// @f4 0x142bc8ef0
// `nsHUDMarkerData::QCSCaveMarker'::`2'::`dynamic atexit destructor for 'CaveMarkerStr''
namespace f4m_142bc8f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CaveMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSCaveMarker_2_destroy_CaveMarkerStr() { BSFixedStringCS_dtor(&CaveMarkerStr_f); }
}   // namespace f4m_142bc8f00

// @f4 0x142bc8f00
// `nsHUDMarkerData::QCSChurchMarker'::`2'::`dynamic atexit destructor for 'ChurchMarkerStr''
namespace f4m_142bc8f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ChurchMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSChurchMarker_2_destroy_ChurchMarkerStr() { BSFixedStringCS_dtor(&ChurchMarkerStr_f); }
}   // namespace f4m_142bc8f10

// @f4 0x142bc8f10
// `nsHUDMarkerData::QCSCityMarker'::`2'::`dynamic atexit destructor for 'CityMarkerStr''
namespace f4m_142bc8f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CityMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSCityMarker_2_destroy_CityMarkerStr() { BSFixedStringCS_dtor(&CityMarkerStr_f); }
}   // namespace f4m_142bc8f20

// @f4 0x142bc8f20
// `nsHUDMarkerData::QCSCountryClubMarker'::`2'::`dynamic atexit destructor for 'CountryClubMarkerStr''
namespace f4m_142bc8f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CountryClubMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSCountryClubMarker_2_destroy_CountryClubMarkerStr() { BSFixedStringCS_dtor(&CountryClubMarkerStr_f); }
}   // namespace f4m_142bc8f30

// @f4 0x142bc8f30
// `nsHUDMarkerData::QCSCustomHouseMarker'::`2'::`dynamic atexit destructor for 'CustomHouseMarkerStr''
namespace f4m_142bc8f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CustomHouseMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSCustomHouseMarker_2_destroy_CustomHouseMarkerStr() { BSFixedStringCS_dtor(&CustomHouseMarkerStr_f); }
}   // namespace f4m_142bc8f40

// @f4 0x142bc8f40
// `nsHUDMarkerData::QCSDiamondCityMarker'::`2'::`dynamic atexit destructor for 'DiamondCityMarkerStr''
namespace f4m_142bc8f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DiamondCityMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSDiamondCityMarker_2_destroy_DiamondCityMarkerStr() { BSFixedStringCS_dtor(&DiamondCityMarkerStr_f); }
}   // namespace f4m_142bc8f50

// @f4 0x142bc8f50
// `nsHUDMarkerData::QCSDirection'::`2'::`dynamic atexit destructor for 'DirectionStr''
namespace f4m_142bc8f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DirectionStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSDirection_2_destroy_DirectionStr() { BSFixedStringCS_dtor(&DirectionStr_f); }
}   // namespace f4m_142bc8f60

// @f4 0x142bc8f60
// `nsHUDMarkerData::QCSDisciplesMarker'::`2'::`dynamic atexit destructor for 'DisciplesMarkerStr''
namespace f4m_142bc8f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DisciplesMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSDisciplesMarker_2_destroy_DisciplesMarkerStr_2() { BSFixedStringCS_dtor(&DisciplesMarkerStr_f); }
}   // namespace f4m_142bc8f70

// @f4 0x142bc8f70
// `nsHUDMarkerData::QCSDiscovered'::`2'::`dynamic atexit destructor for 'DiscoveredStr''
namespace f4m_142bc8f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DiscoveredStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSDiscovered_2_destroy_DiscoveredStr() { BSFixedStringCS_dtor(&DiscoveredStr_f); }
}   // namespace f4m_142bc8f80

// @f4 0x142bc8f80
// `nsHUDMarkerData::QCSDogmeatMarker'::`2'::`dynamic atexit destructor for 'DogmeatMarkerStr''
namespace f4m_142bc8f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DogmeatMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSDogmeatMarker_2_destroy_DogmeatMarkerStr() { BSFixedStringCS_dtor(&DogmeatMarkerStr_f); }
}   // namespace f4m_142bc8f90

// @f4 0x142bc8f90
// `nsHUDMarkerData::QCSDoorMarker'::`2'::`dynamic atexit destructor for 'DoorMarkerStr''
namespace f4m_142bc8fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DoorMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSDoorMarker_2_destroy_DoorMarkerStr() { BSFixedStringCS_dtor(&DoorMarkerStr_f); }
}   // namespace f4m_142bc8fa0

// @f4 0x142bc8fa0
// `nsHUDMarkerData::QCSDriveInMarker'::`2'::`dynamic atexit destructor for 'DriveInMarkerStr''
namespace f4m_142bc8fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DriveInMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSDriveInMarker_2_destroy_DriveInMarkerStr() { BSFixedStringCS_dtor(&DriveInMarkerStr_f); }
}   // namespace f4m_142bc8fb0

// @f4 0x142bc8fb0
// `nsHUDMarkerData::QCSElevatedHighwayMarker'::`2'::`dynamic atexit destructor for 'ElevatedHighwayMarkerStr''
namespace f4m_142bc8fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ElevatedHighwayMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSElevatedHighwayMarker_2_destroy_ElevatedHighwayMarkerStr() { BSFixedStringCS_dtor(&ElevatedHighwayMarkerStr_f); }
}   // namespace f4m_142bc8fc0

// @f4 0x142bc8fc0
// `nsHUDMarkerData::QCSEncampmentMarker'::`2'::`dynamic atexit destructor for 'EncampmentMarkerStr''
namespace f4m_142bc8fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EncampmentMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSEncampmentMarker_2_destroy_EncampmentMarkerStr() { BSFixedStringCS_dtor(&EncampmentMarkerStr_f); }
}   // namespace f4m_142bc8fd0

// @f4 0x142bc8fd0
// `nsHUDMarkerData::QCSEnemy'::`2'::`dynamic atexit destructor for 'EnemyStr''
namespace f4m_142bc8fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EnemyStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSEnemy_2_destroy_EnemyStr() { BSFixedStringCS_dtor(&EnemyStr_f); }
}   // namespace f4m_142bc8fe0

// @f4 0x142bc8fe0
// `nsHUDMarkerData::QCSEnemyTargeted'::`2'::`dynamic atexit destructor for 'EnemyTargetedStr''
namespace f4m_142bc8ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char EnemyTargetedStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSEnemyTargeted_2_destroy_EnemyTargetedStr() { BSFixedStringCS_dtor(&EnemyTargetedStr_f); }
}   // namespace f4m_142bc8ff0

// @f4 0x142bc8ff0
// `nsHUDMarkerData::QCSFactoryMarker'::`2'::`dynamic atexit destructor for 'FactoryMarkerStr''
namespace f4m_142bc9000 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FactoryMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSFactoryMarker_2_destroy_FactoryMarkerStr() { BSFixedStringCS_dtor(&FactoryMarkerStr_f); }
}   // namespace f4m_142bc9000

// @f4 0x142bc9000
// `nsHUDMarkerData::QCSFaneuilHallMarker'::`2'::`dynamic atexit destructor for 'FaneuilHallMarkerStr''
namespace f4m_142bc9010 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FaneuilHallMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSFaneuilHallMarker_2_destroy_FaneuilHallMarkerStr() { BSFixedStringCS_dtor(&FaneuilHallMarkerStr_f); }
}   // namespace f4m_142bc9010

// @f4 0x142bc9010
// `nsHUDMarkerData::QCSFarmMarker'::`2'::`dynamic atexit destructor for 'FarmMarkerStr''
namespace f4m_142bc9020 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FarmMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSFarmMarker_2_destroy_FarmMarkerStr() { BSFixedStringCS_dtor(&FarmMarkerStr_f); }
}   // namespace f4m_142bc9020

// @f4 0x142bc9020
// `nsHUDMarkerData::QCSFillingStationMarker'::`2'::`dynamic atexit destructor for 'FillingStationMarkerStr''
namespace f4m_142bc9030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FillingStationMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSFillingStationMarker_2_destroy_FillingStationMarkerStr() { BSFixedStringCS_dtor(&FillingStationMarkerStr_f); }
}   // namespace f4m_142bc9030

// @f4 0x142bc9030
// `nsHUDMarkerData::QCSFollower'::`2'::`dynamic atexit destructor for 'FollowerStr''
namespace f4m_142bc9040 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FollowerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSFollower_2_destroy_FollowerStr() { BSFixedStringCS_dtor(&FollowerStr_f); }
}   // namespace f4m_142bc9040

// @f4 0x142bc9040
// `nsHUDMarkerData::QCSForestedMarker'::`2'::`dynamic atexit destructor for 'ForestedMarkerStr''
namespace f4m_142bc9050 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ForestedMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSForestedMarker_2_destroy_ForestedMarkerStr() { BSFixedStringCS_dtor(&ForestedMarkerStr_f); }
}   // namespace f4m_142bc9050

// @f4 0x142bc9050
// `nsHUDMarkerData::QCSGalacticMarker'::`2'::`dynamic atexit destructor for 'GalacticMarkerStr''
namespace f4m_142bc9060 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GalacticMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSGalacticMarker_2_destroy_GalacticMarkerStr() { BSFixedStringCS_dtor(&GalacticMarkerStr_f); }
}   // namespace f4m_142bc9060

// @f4 0x142bc9060
// `nsHUDMarkerData::QCSGoodneighborMarker'::`2'::`dynamic atexit destructor for 'GoodneighborMarkerStr''
namespace f4m_142bc9070 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GoodneighborMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSGoodneighborMarker_2_destroy_GoodneighborMarkerStr() { BSFixedStringCS_dtor(&GoodneighborMarkerStr_f); }
}   // namespace f4m_142bc9070

// @f4 0x142bc9070
// `nsHUDMarkerData::QCSGraveyardMarker'::`2'::`dynamic atexit destructor for 'GraveyardMarkerStr''
namespace f4m_142bc9080 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GraveyardMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSGraveyardMarker_2_destroy_GraveyardMarkerStr() { BSFixedStringCS_dtor(&GraveyardMarkerStr_f); }
}   // namespace f4m_142bc9080

// @f4 0x142bc9080
// `nsHUDMarkerData::QCSHospitalMarker'::`2'::`dynamic atexit destructor for 'HospitalMarkerStr''
namespace f4m_142bc9090 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HospitalMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSHospitalMarker_2_destroy_HospitalMarkerStr() { BSFixedStringCS_dtor(&HospitalMarkerStr_f); }
}   // namespace f4m_142bc9090

// @f4 0x142bc9090
// `nsHUDMarkerData::QCSHubMarker'::`2'::`dynamic atexit destructor for 'HubMarkerStr''
namespace f4m_142bc90a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char HubMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSHubMarker_2_destroy_HubMarkerStr() { BSFixedStringCS_dtor(&HubMarkerStr_f); }
}   // namespace f4m_142bc90a0

// @f4 0x142bc90a0
// `nsHUDMarkerData::QCSIndustrialDomeMarker'::`2'::`dynamic atexit destructor for 'IndustrialDomeMarkerStr''
namespace f4m_142bc90b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IndustrialDomeMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSIndustrialDomeMarker_2_destroy_IndustrialDomeMarkerStr() { BSFixedStringCS_dtor(&IndustrialDomeMarkerStr_f); }
}   // namespace f4m_142bc90b0

// @f4 0x142bc90b0
// `nsHUDMarkerData::QCSIndustrialStacksMarker'::`2'::`dynamic atexit destructor for 'IndustrialStacksMarkerStr''
namespace f4m_142bc90c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IndustrialStacksMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSIndustrialStacksMarker_2_destroy_IndustrialStacksMarkerStr() { BSFixedStringCS_dtor(&IndustrialStacksMarkerStr_f); }
}   // namespace f4m_142bc90c0

// @f4 0x142bc90c0
// `nsHUDMarkerData::QCSInstituteMarker'::`2'::`dynamic atexit destructor for 'InstituteMarkerStr''
namespace f4m_142bc90d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char InstituteMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSInstituteMarker_2_destroy_InstituteMarkerStr() { BSFixedStringCS_dtor(&InstituteMarkerStr_f); }
}   // namespace f4m_142bc90d0

// @f4 0x142bc90d0
// `nsHUDMarkerData::QCSIrishPrideMarker'::`2'::`dynamic atexit destructor for 'IrishPrideMarkerStr''
namespace f4m_142bc90e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IrishPrideMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSIrishPrideMarker_2_destroy_IrishPrideMarkerStr() { BSFixedStringCS_dtor(&IrishPrideMarkerStr_f); }
}   // namespace f4m_142bc90e0

// @f4 0x142bc90e0
// `nsHUDMarkerData::QCSJunkyardMarker'::`2'::`dynamic atexit destructor for 'JunkyardMarkerStr''
namespace f4m_142bc90f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char JunkyardMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSJunkyardMarker_2_destroy_JunkyardMarkerStr() { BSFixedStringCS_dtor(&JunkyardMarkerStr_f); }
}   // namespace f4m_142bc90f0

// @f4 0x142bc90f0
// `nsHUDMarkerData::QCSKiddieKingdomeMarker'::`2'::`dynamic atexit destructor for 'KiddieKingdomeMarkerStr''
namespace f4m_142bc9100 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char KiddieKingdomeMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSKiddieKingdomeMarker_2_destroy_KiddieKingdomeMarkerStr() { BSFixedStringCS_dtor(&KiddieKingdomeMarkerStr_f); }
}   // namespace f4m_142bc9100

// @f4 0x142bc9100
// `nsHUDMarkerData::QCSLandmarkMarker'::`2'::`dynamic atexit destructor for 'LandmarkMarkerStr''
namespace f4m_142bc9110 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LandmarkMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSLandmarkMarker_2_destroy_LandmarkMarkerStr() { BSFixedStringCS_dtor(&LandmarkMarkerStr_f); }
}   // namespace f4m_142bc9110

// @f4 0x142bc9110
// `nsHUDMarkerData::QCSLevelWithPlayer'::`2'::`dynamic atexit destructor for 'LevelWithPlayerStr''
namespace f4m_142bc9120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LevelWithPlayerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSLevelWithPlayer_2_destroy_LevelWithPlayerStr() { BSFixedStringCS_dtor(&LevelWithPlayerStr_f); }
}   // namespace f4m_142bc9120

// @f4 0x142bc9120
// `nsHUDMarkerData::QCSLibertaliaMarker'::`2'::`dynamic atexit destructor for 'LibertaliaMarkerStr''
namespace f4m_142bc9130 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LibertaliaMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSLibertaliaMarker_2_destroy_LibertaliaMarkerStr() { BSFixedStringCS_dtor(&LibertaliaMarkerStr_f); }
}   // namespace f4m_142bc9130

// @f4 0x142bc9130
// `nsHUDMarkerData::QCSLocation'::`2'::`dynamic atexit destructor for 'LocationStr''
namespace f4m_142bc9140 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LocationStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSLocation_2_destroy_LocationStr() { BSFixedStringCS_dtor(&LocationStr_f); }
}   // namespace f4m_142bc9140

// @f4 0x142bc9140
// `nsHUDMarkerData::QCSLowRiseMarker'::`2'::`dynamic atexit destructor for 'LowRiseMarkerStr''
namespace f4m_142bc9150 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LowRiseMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSLowRiseMarker_2_destroy_LowRiseMarkerStr_2() { BSFixedStringCS_dtor(&LowRiseMarkerStr_f); }
}   // namespace f4m_142bc9150

// @f4 0x142bc9150
// `nsHUDMarkerData::QCSMechanistMarker'::`2'::`dynamic atexit destructor for 'MechanistMarkerStr''
namespace f4m_142bc9160 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MechanistMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSMechanistMarker_2_destroy_MechanistMarkerStr() { BSFixedStringCS_dtor(&MechanistMarkerStr_f); }
}   // namespace f4m_142bc9160

// @f4 0x142bc9160
// `nsHUDMarkerData::QCSMetroMarker'::`2'::`dynamic atexit destructor for 'MetroMarkerStr''
namespace f4m_142bc9170 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MetroMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSMetroMarker_2_destroy_MetroMarkerStr() { BSFixedStringCS_dtor(&MetroMarkerStr_f); }
}   // namespace f4m_142bc9170

// @f4 0x142bc9170
// `nsHUDMarkerData::QCSMilitaryBaseMarker'::`2'::`dynamic atexit destructor for 'MilitaryBaseMarkerStr''
namespace f4m_142bc9180 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MilitaryBaseMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSMilitaryBaseMarker_2_destroy_MilitaryBaseMarkerStr_2() { BSFixedStringCS_dtor(&MilitaryBaseMarkerStr_f); }
}   // namespace f4m_142bc9180

// @f4 0x142bc9180
// `nsHUDMarkerData::QCSMinutemenMarker'::`2'::`dynamic atexit destructor for 'MinutemenMarkerStr''
namespace f4m_142bc9190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MinutemenMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSMinutemenMarker_2_destroy_MinutemenMarkerStr_2() { BSFixedStringCS_dtor(&MinutemenMarkerStr_f); }
}   // namespace f4m_142bc9190

// @f4 0x142bc9190
// `nsHUDMarkerData::QCSMonorailMarker'::`2'::`dynamic atexit destructor for 'MonorailMarkerStr''
namespace f4m_142bc91a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MonorailMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSMonorailMarker_2_destroy_MonorailMarkerStr() { BSFixedStringCS_dtor(&MonorailMarkerStr_f); }
}   // namespace f4m_142bc91a0

// @f4 0x142bc91a0
// `nsHUDMarkerData::QCSMonumentMarker'::`2'::`dynamic atexit destructor for 'MonumentMarkerStr''
namespace f4m_142bc91b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MonumentMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSMonumentMarker_2_destroy_MonumentMarkerStr() { BSFixedStringCS_dtor(&MonumentMarkerStr_f); }
}   // namespace f4m_142bc91b0

// @f4 0x142bc91b0
// `nsHUDMarkerData::QCSObservatoryMarker'::`2'::`dynamic atexit destructor for 'ObservatoryMarkerStr''
namespace f4m_142bc91c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ObservatoryMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSObservatoryMarker_2_destroy_ObservatoryMarkerStr() { BSFixedStringCS_dtor(&ObservatoryMarkerStr_f); }
}   // namespace f4m_142bc91c0

// @f4 0x142bc91c0
// `nsHUDMarkerData::QCSOfficeMarker'::`2'::`dynamic atexit destructor for 'OfficeMarkerStr''
namespace f4m_142bc91d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OfficeMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSOfficeMarker_2_destroy_OfficeMarkerStr() { BSFixedStringCS_dtor(&OfficeMarkerStr_f); }
}   // namespace f4m_142bc91d0

// @f4 0x142bc91d0
// `nsHUDMarkerData::QCSOperatorsMarker'::`2'::`dynamic atexit destructor for 'OperatorsMarkerStr''
namespace f4m_142bc91e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OperatorsMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSOperatorsMarker_2_destroy_OperatorsMarkerStr() { BSFixedStringCS_dtor(&OperatorsMarkerStr_f); }
}   // namespace f4m_142bc91e0

// @f4 0x142bc91e0
// `nsHUDMarkerData::QCSPOIMarker'::`2'::`dynamic atexit destructor for 'POIMarkerStr''
namespace f4m_142bc91f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char POIMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPOIMarker_2_destroy_POIMarkerStr() { BSFixedStringCS_dtor(&POIMarkerStr_f); }
}   // namespace f4m_142bc91f0

// @f4 0x142bc91f0
// `nsHUDMarkerData::QCSPackMarker'::`2'::`dynamic atexit destructor for 'PackMarkerStr''
namespace f4m_142bc9200 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PackMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPackMarker_2_destroy_PackMarkerStr() { BSFixedStringCS_dtor(&PackMarkerStr_f); }
}   // namespace f4m_142bc9200

// @f4 0x142bc9200
// `nsHUDMarkerData::QCSPierMarker'::`2'::`dynamic atexit destructor for 'PierMarkerStr''
namespace f4m_142bc9210 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PierMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPierMarker_2_destroy_PierMarkerStr() { BSFixedStringCS_dtor(&PierMarkerStr_f); }
}   // namespace f4m_142bc9210

// @f4 0x142bc9210
// `nsHUDMarkerData::QCSPlayerLocMarker'::`2'::`dynamic atexit destructor for 'PlayerLocMarkerStr''
namespace f4m_142bc9220 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerLocMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPlayerLocMarker_2_destroy_PlayerLocMarkerStr() { BSFixedStringCS_dtor(&PlayerLocMarkerStr_f); }
}   // namespace f4m_142bc9220

// @f4 0x142bc9220
// `nsHUDMarkerData::QCSPlayerSetMarker'::`2'::`dynamic atexit destructor for 'PlayerSetMarkerStr''
namespace f4m_142bc9230 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSetMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPlayerSetMarker_2_destroy_PlayerSetMarkerStr() { BSFixedStringCS_dtor(&PlayerSetMarkerStr_f); }
}   // namespace f4m_142bc9230

// @f4 0x142bc9230
// `nsHUDMarkerData::QCSPlayerSet'::`2'::`dynamic atexit destructor for 'PlayerSetStr''
namespace f4m_142bc9240 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PlayerSetStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPlayerSet_2_destroy_PlayerSetStr_2() { BSFixedStringCS_dtor(&PlayerSetStr_f); }
}   // namespace f4m_142bc9240

// @f4 0x142bc9240
// `nsHUDMarkerData::QCSPoliceStationMarker'::`2'::`dynamic atexit destructor for 'PoliceStationMarkerStr''
namespace f4m_142bc9250 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PoliceStationMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPoliceStationMarker_2_destroy_PoliceStationMarkerStr() { BSFixedStringCS_dtor(&PoliceStationMarkerStr_f); }
}   // namespace f4m_142bc9250

// @f4 0x142bc9250
// `nsHUDMarkerData::QCSPondLakeMarker'::`2'::`dynamic atexit destructor for 'PondLakeMarkerStr''
namespace f4m_142bc9260 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PondLakeMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPondLakeMarker_2_destroy_PondLakeMarkerStr() { BSFixedStringCS_dtor(&PondLakeMarkerStr_f); }
}   // namespace f4m_142bc9260

// @f4 0x142bc9260
// `nsHUDMarkerData::QCSPotentialVassalSettlementMarker'::`2'::`dynamic atexit destructor for 'PotentialVassalSettlementMarkerStr''
namespace f4m_142bc9270 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PotentialVassalSettlementMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPotentialVassalSettlementMarker_2_destroy_PotentialVassalSettlementMarkerStr() { BSFixedStringCS_dtor(&PotentialVassalSettlementMarkerStr_f); }
}   // namespace f4m_142bc9270

// @f4 0x142bc9270
// `nsHUDMarkerData::QCSPowerArmorLocMarker'::`2'::`dynamic atexit destructor for 'PowerArmorLocMarkerStr''
namespace f4m_142bc9280 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PowerArmorLocMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPowerArmorLocMarker_2_destroy_PowerArmorLocMarkerStr() { BSFixedStringCS_dtor(&PowerArmorLocMarkerStr_f); }
}   // namespace f4m_142bc9280

// @f4 0x142bc9280
// `nsHUDMarkerData::QCSPrydwenMarker'::`2'::`dynamic atexit destructor for 'PrydwenMarkerStr''
namespace f4m_142bc9290 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char PrydwenMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSPrydwenMarker_2_destroy_PrydwenMarkerStr() { BSFixedStringCS_dtor(&PrydwenMarkerStr_f); }
}   // namespace f4m_142bc9290

// @f4 0x142bc9290
// `nsHUDMarkerData::QCSQuarryMarker'::`2'::`dynamic atexit destructor for 'QuarryMarkerStr''
namespace f4m_142bc92a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuarryMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSQuarryMarker_2_destroy_QuarryMarkerStr_2() { BSFixedStringCS_dtor(&QuarryMarkerStr_f); }
}   // namespace f4m_142bc92a0

// @f4 0x142bc92a0
// `nsHUDMarkerData::QCSQuestDoor'::`2'::`dynamic atexit destructor for 'QuestDoorStr''
namespace f4m_142bc92b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuestDoorStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSQuestDoor_2_destroy_QuestDoorStr() { BSFixedStringCS_dtor(&QuestDoorStr_f); }
}   // namespace f4m_142bc92b0

// @f4 0x142bc92b0
// `nsHUDMarkerData::QCSQuestMarker'::`2'::`dynamic atexit destructor for 'QuestMarkerStr''
namespace f4m_142bc92c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuestMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSQuestMarker_2_destroy_QuestMarkerStr() { BSFixedStringCS_dtor(&QuestMarkerStr_f); }
}   // namespace f4m_142bc92c0

// @f4 0x142bc92c0
// `nsHUDMarkerData::QCSQuest'::`2'::`dynamic atexit destructor for 'QuestStr''
namespace f4m_142bc92d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char QuestStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSQuest_2_destroy_QuestStr() { BSFixedStringCS_dtor(&QuestStr_f); }
}   // namespace f4m_142bc92d0

// @f4 0x142bc92d0
// `nsHUDMarkerData::QCSRadioTowerMarker'::`2'::`dynamic atexit destructor for 'RadioTowerMarkerStr''
namespace f4m_142bc92e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioTowerMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSRadioTowerMarker_2_destroy_RadioTowerMarkerStr() { BSFixedStringCS_dtor(&RadioTowerMarkerStr_f); }
}   // namespace f4m_142bc92e0

// @f4 0x142bc92e0
// `nsHUDMarkerData::QCSRadioactiveAreaMarker'::`2'::`dynamic atexit destructor for 'RadioactiveAreaMarkerStr''
namespace f4m_142bc92f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RadioactiveAreaMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSRadioactiveAreaMarker_2_destroy_RadioactiveAreaMarkerStr() { BSFixedStringCS_dtor(&RadioactiveAreaMarkerStr_f); }
}   // namespace f4m_142bc92f0

// @f4 0x142bc92f0
// `nsHUDMarkerData::QCSRaiderSettlementMarker'::`2'::`dynamic atexit destructor for 'RaiderSettlementMarkerStr''
namespace f4m_142bc9300 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RaiderSettlementMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSRaiderSettlementMarker_2_destroy_RaiderSettlementMarkerStr() { BSFixedStringCS_dtor(&RaiderSettlementMarkerStr_f); }
}   // namespace f4m_142bc9300

// @f4 0x142bc9300
// `nsHUDMarkerData::QCSRailroadFactionMarker'::`2'::`dynamic atexit destructor for 'RailroadFactionMarkerStr''
namespace f4m_142bc9310 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RailroadFactionMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSRailroadFactionMarker_2_destroy_RailroadFactionMarkerStr() { BSFixedStringCS_dtor(&RailroadFactionMarkerStr_f); }
}   // namespace f4m_142bc9310

// @f4 0x142bc9310
// `nsHUDMarkerData::QCSRailroadMarker'::`2'::`dynamic atexit destructor for 'RailroadMarkerStr''
namespace f4m_142bc9320 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RailroadMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSRailroadMarker_2_destroy_RailroadMarkerStr() { BSFixedStringCS_dtor(&RailroadMarkerStr_f); }
}   // namespace f4m_142bc9320

// @f4 0x142bc9320
// `nsHUDMarkerData::QCSRecon'::`2'::`dynamic atexit destructor for 'ReconStr''
namespace f4m_142bc9330 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ReconStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSRecon_2_destroy_ReconStr() { BSFixedStringCS_dtor(&ReconStr_f); }
}   // namespace f4m_142bc9330

// @f4 0x142bc9330
// `nsHUDMarkerData::QCSRidesMarker'::`2'::`dynamic atexit destructor for 'RidesMarkerStr''
namespace f4m_142bc9340 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char RidesMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSRidesMarker_2_destroy_RidesMarkerStr() { BSFixedStringCS_dtor(&RidesMarkerStr_f); }
}   // namespace f4m_142bc9340

// @f4 0x142bc9340
// `nsHUDMarkerData::QCSSafariMarker'::`2'::`dynamic atexit destructor for 'SafariMarkerStr''
namespace f4m_142bc9350 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SafariMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSafariMarker_2_destroy_SafariMarkerStr() { BSFixedStringCS_dtor(&SafariMarkerStr_f); }
}   // namespace f4m_142bc9350

// @f4 0x142bc9350
// `nsHUDMarkerData::QCSSalemMarker'::`2'::`dynamic atexit destructor for 'SalemMarkerStr''
namespace f4m_142bc9360 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SalemMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSalemMarker_2_destroy_SalemMarkerStr() { BSFixedStringCS_dtor(&SalemMarkerStr_f); }
}   // namespace f4m_142bc9360

// @f4 0x142bc9360
// `nsHUDMarkerData::QCSSancHillsMarker'::`2'::`dynamic atexit destructor for 'SancHillsMarkerStr''
namespace f4m_142bc9370 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SancHillsMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSancHillsMarker_2_destroy_SancHillsMarkerStr() { BSFixedStringCS_dtor(&SancHillsMarkerStr_f); }
}   // namespace f4m_142bc9370

// @f4 0x142bc9370
// `nsHUDMarkerData::QCSSatelliteMarker'::`2'::`dynamic atexit destructor for 'SatelliteMarkerStr''
namespace f4m_142bc9380 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SatelliteMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSatelliteMarker_2_destroy_SatelliteMarkerStr() { BSFixedStringCS_dtor(&SatelliteMarkerStr_f); }
}   // namespace f4m_142bc9380

// @f4 0x142bc9380
// `nsHUDMarkerData::QCSSchoolMarker'::`2'::`dynamic atexit destructor for 'SchoolMarkerStr''
namespace f4m_142bc9390 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SchoolMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSchoolMarker_2_destroy_SchoolMarkerStr() { BSFixedStringCS_dtor(&SchoolMarkerStr_f); }
}   // namespace f4m_142bc9390

// @f4 0x142bc9390
// `nsHUDMarkerData::QCSSentinelMarker'::`2'::`dynamic atexit destructor for 'SentinelMarkerStr''
namespace f4m_142bc93a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SentinelMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSentinelMarker_2_destroy_SentinelMarkerStr() { BSFixedStringCS_dtor(&SentinelMarkerStr_f); }
}   // namespace f4m_142bc93a0

// @f4 0x142bc93a0
// `nsHUDMarkerData::QCSSettlementMarker'::`2'::`dynamic atexit destructor for 'SettlementMarkerStr''
namespace f4m_142bc93b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SettlementMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSettlementMarker_2_destroy_SettlementMarkerStr() { BSFixedStringCS_dtor(&SettlementMarkerStr_f); }
}   // namespace f4m_142bc93b0

// @f4 0x142bc93b0
// `nsHUDMarkerData::QCSSewerMarker'::`2'::`dynamic atexit destructor for 'SewerMarkerStr''
namespace f4m_142bc93c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SewerMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSewerMarker_2_destroy_SewerMarkerStr() { BSFixedStringCS_dtor(&SewerMarkerStr_f); }
}   // namespace f4m_142bc93c0

// @f4 0x142bc93c0
// `nsHUDMarkerData::QCSShipwreckMarker'::`2'::`dynamic atexit destructor for 'ShipwreckMarkerStr''
namespace f4m_142bc93d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ShipwreckMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSShipwreckMarker_2_destroy_ShipwreckMarkerStr() { BSFixedStringCS_dtor(&ShipwreckMarkerStr_f); }
}   // namespace f4m_142bc93d0

// @f4 0x142bc93d0
// `nsHUDMarkerData::QCSSkyscraperMarker'::`2'::`dynamic atexit destructor for 'SkyscraperMarkerStr''
namespace f4m_142bc93e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SkyscraperMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSkyscraperMarker_2_destroy_SkyscraperMarkerStr() { BSFixedStringCS_dtor(&SkyscraperMarkerStr_f); }
}   // namespace f4m_142bc93e0

// @f4 0x142bc93e0
// `nsHUDMarkerData::QCSSubmarineMarker'::`2'::`dynamic atexit destructor for 'SubmarineMarkerStr''
namespace f4m_142bc93f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SubmarineMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSubmarineMarker_2_destroy_SubmarineMarkerStr() { BSFixedStringCS_dtor(&SubmarineMarkerStr_f); }
}   // namespace f4m_142bc93f0

// @f4 0x142bc93f0
// `nsHUDMarkerData::QCSSwanPondMarker'::`2'::`dynamic atexit destructor for 'SwanPondMarkerStr''
namespace f4m_142bc9400 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SwanPondMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSwanPondMarker_2_destroy_SwanPondMarkerStr() { BSFixedStringCS_dtor(&SwanPondMarkerStr_f); }
}   // namespace f4m_142bc9400

// @f4 0x142bc9400
// `nsHUDMarkerData::QCSSynthHeadMarker'::`2'::`dynamic atexit destructor for 'SynthHeadMarkerStr''
namespace f4m_142bc9410 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SynthHeadMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSSynthHeadMarker_2_destroy_SynthHeadMarkerStr() { BSFixedStringCS_dtor(&SynthHeadMarkerStr_f); }
}   // namespace f4m_142bc9410

// @f4 0x142bc9410
// `nsHUDMarkerData::QCSTargeted'::`2'::`dynamic atexit destructor for 'TargetedStr''
namespace f4m_142bc9420 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TargetedStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSTargeted_2_destroy_TargetedStr() { BSFixedStringCS_dtor(&TargetedStr_f); }
}   // namespace f4m_142bc9420

// @f4 0x142bc9420
// `nsHUDMarkerData::QCSTeammateMarker'::`2'::`dynamic atexit destructor for 'TeammateMarkerStr''
namespace f4m_142bc9430 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TeammateMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSTeammateMarker_2_destroy_TeammateMarkerStr_2() { BSFixedStringCS_dtor(&TeammateMarkerStr_f); }
}   // namespace f4m_142bc9430

// @f4 0x142bc9430
// `nsHUDMarkerData::QCSTownMarker'::`2'::`dynamic atexit destructor for 'TownMarkerStr''
namespace f4m_142bc9440 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TownMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSTownMarker_2_destroy_TownMarkerStr() { BSFixedStringCS_dtor(&TownMarkerStr_f); }
}   // namespace f4m_142bc9440

// @f4 0x142bc9440
// `nsHUDMarkerData::QCSTownRuinsMarker'::`2'::`dynamic atexit destructor for 'TownRuinsMarkerStr''
namespace f4m_142bc9450 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TownRuinsMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSTownRuinsMarker_2_destroy_TownRuinsMarkerStr() { BSFixedStringCS_dtor(&TownRuinsMarkerStr_f); }
}   // namespace f4m_142bc9450

// @f4 0x142bc9450
// `nsHUDMarkerData::QCSUSSConstitutionMarker'::`2'::`dynamic atexit destructor for 'USSConstitutionMarkerStr''
namespace f4m_142bc9460 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char USSConstitutionMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSUSSConstitutionMarker_2_destroy_USSConstitutionMarkerStr() { BSFixedStringCS_dtor(&USSConstitutionMarkerStr_f); }
}   // namespace f4m_142bc9460

// @f4 0x142bc9460
// `nsHUDMarkerData::QCSUndiscovered'::`2'::`dynamic atexit destructor for 'UndiscoveredStr''
namespace f4m_142bc9470 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UndiscoveredStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSUndiscovered_2_destroy_UndiscoveredStr() { BSFixedStringCS_dtor(&UndiscoveredStr_f); }
}   // namespace f4m_142bc9470

// @f4 0x142bc9470
// `nsHUDMarkerData::QCSUrbanRuinsMarker'::`2'::`dynamic atexit destructor for 'UrbanRuinsMarkerStr''
namespace f4m_142bc9480 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UrbanRuinsMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSUrbanRuinsMarker_2_destroy_UrbanRuinsMarkerStr() { BSFixedStringCS_dtor(&UrbanRuinsMarkerStr_f); }
}   // namespace f4m_142bc9480

// @f4 0x142bc9480
// `nsHUDMarkerData::QCSVassalSettlementMarker'::`2'::`dynamic atexit destructor for 'VassalSettlementMarkerStr''
namespace f4m_142bc9490 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VassalSettlementMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSVassalSettlementMarker_2_destroy_VassalSettlementMarkerStr() { BSFixedStringCS_dtor(&VassalSettlementMarkerStr_f); }
}   // namespace f4m_142bc9490

// @f4 0x142bc9490
// `nsHUDMarkerData::QCSVaultMarker'::`2'::`dynamic atexit destructor for 'VaultMarkerStr''
namespace f4m_142bc94a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VaultMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSVaultMarker_2_destroy_VaultMarkerStr() { BSFixedStringCS_dtor(&VaultMarkerStr_f); }
}   // namespace f4m_142bc94a0

// @f4 0x142bc94a0
// `nsHUDMarkerData::QCSWildWestMarker'::`2'::`dynamic atexit destructor for 'WildWestMarkerStr''
namespace f4m_142bc94b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char WildWestMarkerStr_f;
void BSFixedStringCS_dtor(void *object);

void QCSWildWestMarker_2_destroy_WildWestMarkerStr() { BSFixedStringCS_dtor(&WildWestMarkerStr_f); }
}   // namespace f4m_142bc94b0
