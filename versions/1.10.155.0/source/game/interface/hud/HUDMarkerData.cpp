#include "bsmain/bspointerhandle.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "game/interface/hud/hudmarkerdata.h"
#include "shared/misc/xgamesetting.h"

namespace nsHUDMarkerData { const BSFixedStringCS &QCSEnemy(); }
namespace nsHUDMarkerData { const BSFixedStringCS &QCSEnemyTargeted(); }
namespace nsHUDMarkerData { const BSFixedStringCS &QCSLocation(); }
namespace nsHUDMarkerData { const BSFixedStringCS &QCSPlayerSet(); }
namespace nsHUDMarkerData { const BSFixedStringCS &QCSQuest(); }
namespace nsHUDMarkerData { const BSFixedStringCS &QCSQuestDoor(); }
namespace nsHUDMarkerData { const BSFixedStringCS &QCSRecon(); }
extern SettingT<GameSettingCollection> iMapMarkerFullAlphaDistance;
extern SettingT<GameSettingCollection> iMapMarkerFadeStartDistance;
extern SettingT<GameSettingCollection> fFloatQuestMarkerMaxDistance;

SettingT<INISettingCollection> fCompMarkerHeight("fCompMarkerHeight:Interface", 18.0f);

namespace nsHUDMarkerData {

const BSFixedStringCS &QCSQuest() {
    static BSFixedStringCS QuestStr("Quest");
    return QuestStr;
}

const BSFixedStringCS &QCSQuestDoor() {
    static BSFixedStringCS QuestDoorStr("QuestDoor");
    return QuestDoorStr;
}

const BSFixedStringCS &QCSPlayerSet() {
    static BSFixedStringCS PlayerSetStr("PlayerSet");
    return PlayerSetStr;
}

const BSFixedStringCS &QCSEnemy() {
    static BSFixedStringCS EnemyStr("Enemy");
    return EnemyStr;
}

const BSFixedStringCS &QCSLocation() {
    static BSFixedStringCS LocationStr("Location");
    return LocationStr;
}

const BSFixedStringCS &QCSEnemyTargeted() {
    static BSFixedStringCS EnemyTargetedStr("EnemyTargeted");
    return EnemyTargetedStr;
}

const BSFixedStringCS &QCSFollower() {
    static BSFixedStringCS FollowerStr("Follower");
    return FollowerStr;
}

const BSFixedStringCS &QCSRecon() {
    static BSFixedStringCS ReconStr("Recon");
    return ReconStr;
}

const BSFixedStringCS &QCSDirection() {
    static BSFixedStringCS DirectionStr("Direction");
    return DirectionStr;
}

const BSFixedStringCS &QCSBelowPlayer() {
    static BSFixedStringCS BelowPlayerStr("BelowPlayer");
    return BelowPlayerStr;
}

const BSFixedStringCS &QCSLevelWithPlayer() {
    static BSFixedStringCS LevelWithPlayerStr("LevelWithPlayer");
    return LevelWithPlayerStr;
}

const BSFixedStringCS &QCSAbovePlayer() {
    static BSFixedStringCS AbovePlayerStr("AbovePlayer");
    return AbovePlayerStr;
}

const BSFixedStringCS &QCSDiscovered() {
    static BSFixedStringCS DiscoveredStr("Discovered");
    return DiscoveredStr;
}

const BSFixedStringCS &QCSUndiscovered() {
    static BSFixedStringCS UndiscoveredStr("Undiscovered");
    return UndiscoveredStr;
}

const BSFixedStringCS &QCSTargeted() {
    static BSFixedStringCS TargetedStr("Targeted");
    return TargetedStr;
}

const BSFixedStringCS &QCSCaveMarker() {
    static BSFixedStringCS CaveMarkerStr("CaveMarker");
    return CaveMarkerStr;
}

const BSFixedStringCS &QCSCityMarker() {
    static BSFixedStringCS CityMarkerStr("CityMarker");
    return CityMarkerStr;
}

const BSFixedStringCS &QCSDiamondCityMarker() {
    static BSFixedStringCS DiamondCityMarkerStr("DiamondCityMarker");
    return DiamondCityMarkerStr;
}

const BSFixedStringCS &QCSEncampmentMarker() {
    static BSFixedStringCS EncampmentMarkerStr("EncampmentMarker");
    return EncampmentMarkerStr;
}

const BSFixedStringCS &QCSFactoryMarker() {
    static BSFixedStringCS FactoryMarkerStr("FactoryMarker");
    return FactoryMarkerStr;
}

const BSFixedStringCS &QCSMonumentMarker() {
    static BSFixedStringCS MonumentMarkerStr("MonumentMarker");
    return MonumentMarkerStr;
}

const BSFixedStringCS &QCSMetroMarker() {
    static BSFixedStringCS MetroMarkerStr("MetroMarker");
    return MetroMarkerStr;
}

const BSFixedStringCS &QCSMilitaryBaseMarker() {
    static BSFixedStringCS MilitaryBaseMarkerStr("MilitaryBaseMarker");
    return MilitaryBaseMarkerStr;
}

const BSFixedStringCS &QCSLandmarkMarker() {
    static BSFixedStringCS LandmarkMarkerStr("LandmarkMarker");
    return LandmarkMarkerStr;
}

const BSFixedStringCS &QCSOfficeMarker() {
    static BSFixedStringCS OfficeMarkerStr("OfficeMarker");
    return OfficeMarkerStr;
}

const BSFixedStringCS &QCSTownRuinsMarker() {
    static BSFixedStringCS TownRuinsMarkerStr("TownRuinsMarker");
    return TownRuinsMarkerStr;
}

const BSFixedStringCS &QCSUrbanRuinsMarker() {
    static BSFixedStringCS UrbanRuinsMarkerStr("UrbanRuinsMarker");
    return UrbanRuinsMarkerStr;
}

const BSFixedStringCS &QCSSancHillsMarker() {
    static BSFixedStringCS SancHillsMarkerStr("SancHillsMarker");
    return SancHillsMarkerStr;
}

const BSFixedStringCS &QCSSettlementMarker() {
    static BSFixedStringCS SettlementMarkerStr("SettlementMarker");
    return SettlementMarkerStr;
}

const BSFixedStringCS &QCSSewerMarker() {
    static BSFixedStringCS SewerMarkerStr("SewerMarker");
    return SewerMarkerStr;
}

const BSFixedStringCS &QCSVaultMarker() {
    static BSFixedStringCS VaultMarkerStr("VaultMarker");
    return VaultMarkerStr;
}

const BSFixedStringCS &QCSAirfieldMarker() {
    static BSFixedStringCS AirfieldMarkerStr("AirfieldMarker");
    return AirfieldMarkerStr;
}

const BSFixedStringCS &QCSBunkerHillMarker() {
    static BSFixedStringCS BunkerHillMarkerStr("BunkerHillMarker");
    return BunkerHillMarkerStr;
}

const BSFixedStringCS &QCSCamperMarker() {
    static BSFixedStringCS CamperMarkerStr("CamperMarker");
    return CamperMarkerStr;
}

const BSFixedStringCS &QCSCarMarker() {
    static BSFixedStringCS CarMarkerStr("CarMarker");
    return CarMarkerStr;
}

const BSFixedStringCS &QCSChurchMarker() {
    static BSFixedStringCS ChurchMarkerStr("ChurchMarker");
    return ChurchMarkerStr;
}

const BSFixedStringCS &QCSCountryClubMarker() {
    static BSFixedStringCS CountryClubMarkerStr("CountryClubMarker");
    return CountryClubMarkerStr;
}

const BSFixedStringCS &QCSCustomHouseMarker() {
    static BSFixedStringCS CustomHouseMarkerStr("CustomHouseMarker");
    return CustomHouseMarkerStr;
}

const BSFixedStringCS &QCSDriveInMarker() {
    static BSFixedStringCS DriveInMarkerStr("DriveInMarker");
    return DriveInMarkerStr;
}

const BSFixedStringCS &QCSElevatedHighwayMarker() {
    static BSFixedStringCS ElevatedHighwayMarkerStr("ElevatedHighwayMarker");
    return ElevatedHighwayMarkerStr;
}

const BSFixedStringCS &QCSFaneuilHallMarker() {
    static BSFixedStringCS FaneuilHallMarkerStr("FaneuilHallMarker");
    return FaneuilHallMarkerStr;
}

const BSFixedStringCS &QCSFarmMarker() {
    static BSFixedStringCS FarmMarkerStr("FarmMarker");
    return FarmMarkerStr;
}

const BSFixedStringCS &QCSFillingStationMarker() {
    static BSFixedStringCS FillingStationMarkerStr("FillingStationMarker");
    return FillingStationMarkerStr;
}

const BSFixedStringCS &QCSForestedMarker() {
    static BSFixedStringCS ForestedMarkerStr("ForestedMarker");
    return ForestedMarkerStr;
}

const BSFixedStringCS &QCSGoodneighborMarker() {
    static BSFixedStringCS GoodneighborMarkerStr("GoodneighborMarker");
    return GoodneighborMarkerStr;
}

const BSFixedStringCS &QCSGraveyardMarker() {
    static BSFixedStringCS GraveyardMarkerStr("GraveyardMarker");
    return GraveyardMarkerStr;
}

const BSFixedStringCS &QCSHospitalMarker() {
    static BSFixedStringCS HospitalMarkerStr("HospitalMarker");
    return HospitalMarkerStr;
}

const BSFixedStringCS &QCSIndustrialDomeMarker() {
    static BSFixedStringCS IndustrialDomeMarkerStr("IndustrialDomeMarker");
    return IndustrialDomeMarkerStr;
}

const BSFixedStringCS &QCSIndustrialStacksMarker() {
    static BSFixedStringCS IndustrialStacksMarkerStr("IndustrialStacksMarker");
    return IndustrialStacksMarkerStr;
}

const BSFixedStringCS &QCSInstituteMarker() {
    static BSFixedStringCS InstituteMarkerStr("InstituteMarker");
    return InstituteMarkerStr;
}

const BSFixedStringCS &QCSIrishPrideMarker() {
    static BSFixedStringCS IrishPrideMarkerStr("IrishPrideMarker");
    return IrishPrideMarkerStr;
}

const BSFixedStringCS &QCSJunkyardMarker() {
    static BSFixedStringCS JunkyardMarkerStr("JunkyardMarker");
    return JunkyardMarkerStr;
}

const BSFixedStringCS &QCSObservatoryMarker() {
    static BSFixedStringCS ObservatoryMarkerStr("ObservatoryMarker");
    return ObservatoryMarkerStr;
}

const BSFixedStringCS &QCSMechanistMarker() {
    static BSFixedStringCS MechanistMarkerStr("MechanistMarker");
    return MechanistMarkerStr;
}

const BSFixedStringCS &QCSRaiderSettlementMarker() {
    static BSFixedStringCS RaiderSettlementMarkerStr("RaiderSettlementMarker");
    return RaiderSettlementMarkerStr;
}

const BSFixedStringCS &QCSVassalSettlementMarker() {
    static BSFixedStringCS VassalSettlementMarkerStr("VassalSettlementMarker");
    return VassalSettlementMarkerStr;
}

const BSFixedStringCS &QCSPotentialVassalSettlementMarker() {
    static BSFixedStringCS PotentialVassalSettlementMarkerStr("PotentialVassalSettlementMarker");
    return PotentialVassalSettlementMarkerStr;
}

const BSFixedStringCS &QCSPierMarker() {
    static BSFixedStringCS PierMarkerStr("PierMarker");
    return PierMarkerStr;
}

const BSFixedStringCS &QCSPondLakeMarker() {
    static BSFixedStringCS PondLakeMarkerStr("PondLakeMarker");
    return PondLakeMarkerStr;
}

const BSFixedStringCS &QCSQuarryMarker() {
    static BSFixedStringCS QuarryMarkerStr("QuarryMarker");
    return QuarryMarkerStr;
}

const BSFixedStringCS &QCSRadioactiveAreaMarker() {
    static BSFixedStringCS RadioactiveAreaMarkerStr("RadioactiveAreaMarker");
    return RadioactiveAreaMarkerStr;
}

const BSFixedStringCS &QCSRadioTowerMarker() {
    static BSFixedStringCS RadioTowerMarkerStr("RadioTowerMarker");
    return RadioTowerMarkerStr;
}

const BSFixedStringCS &QCSSalemMarker() {
    static BSFixedStringCS SalemMarkerStr("SalemMarker");
    return SalemMarkerStr;
}

const BSFixedStringCS &QCSSchoolMarker() {
    static BSFixedStringCS SchoolMarkerStr("SchoolMarker");
    return SchoolMarkerStr;
}

const BSFixedStringCS &QCSShipwreckMarker() {
    static BSFixedStringCS ShipwreckMarkerStr("ShipwreckMarker");
    return ShipwreckMarkerStr;
}

const BSFixedStringCS &QCSSubmarineMarker() {
    static BSFixedStringCS SubmarineMarkerStr("SubmarineMarker");
    return SubmarineMarkerStr;
}

const BSFixedStringCS &QCSSwanPondMarker() {
    static BSFixedStringCS SwanPondMarkerStr("SwanPondMarker");
    return SwanPondMarkerStr;
}

const BSFixedStringCS &QCSSynthHeadMarker() {
    static BSFixedStringCS SynthHeadMarkerStr("SynthHeadMarker");
    return SynthHeadMarkerStr;
}

const BSFixedStringCS &QCSTownMarker() {
    static BSFixedStringCS TownMarkerStr("TownMarker");
    return TownMarkerStr;
}

const BSFixedStringCS &QCSBoSMarker() {
    static BSFixedStringCS BoSMarkerStr("BoSMarker");
    return BoSMarkerStr;
}

const BSFixedStringCS &QCSBrownstoneMarker() {
    static BSFixedStringCS BrownstoneMarkerStr("BrownstoneMarker");
    return BrownstoneMarkerStr;
}

const BSFixedStringCS &QCSBunkerMarker() {
    static BSFixedStringCS BunkerMarkerStr("BunkerMarker");
    return BunkerMarkerStr;
}

const BSFixedStringCS &QCSCastleMarker() {
    static BSFixedStringCS CastleMarkerStr("CastleMarker");
    return CastleMarkerStr;
}

const BSFixedStringCS &QCSSkyscraperMarker() {
    static BSFixedStringCS SkyscraperMarkerStr("SkyscraperMarker");
    return SkyscraperMarkerStr;
}

const BSFixedStringCS &QCSLibertaliaMarker() {
    static BSFixedStringCS LibertaliaMarkerStr("LibertaliaMarker");
    return LibertaliaMarkerStr;
}

const BSFixedStringCS &QCSLowRiseMarker() {
    static BSFixedStringCS LowRiseMarkerStr("LowRiseMarker");
    return LowRiseMarkerStr;
}

const BSFixedStringCS &QCSMinutemenMarker() {
    static BSFixedStringCS MinutemenMarkerStr("MinutemenMarker");
    return MinutemenMarkerStr;
}

const BSFixedStringCS &QCSPoliceStationMarker() {
    static BSFixedStringCS PoliceStationMarkerStr("PoliceStationMarker");
    return PoliceStationMarkerStr;
}

const BSFixedStringCS &QCSPrydwenMarker() {
    static BSFixedStringCS PrydwenMarkerStr("PrydwenMarker");
    return PrydwenMarkerStr;
}

const BSFixedStringCS &QCSRailroadFactionMarker() {
    static BSFixedStringCS RailroadFactionMarkerStr("RailroadFactionMarker");
    return RailroadFactionMarkerStr;
}

const BSFixedStringCS &QCSRailroadMarker() {
    static BSFixedStringCS RailroadMarkerStr("RailroadMarker");
    return RailroadMarkerStr;
}

const BSFixedStringCS &QCSSatelliteMarker() {
    static BSFixedStringCS SatelliteMarkerStr("SatelliteMarker");
    return SatelliteMarkerStr;
}

const BSFixedStringCS &QCSSentinelMarker() {
    static BSFixedStringCS SentinelMarkerStr("SentinelMarker");
    return SentinelMarkerStr;
}

const BSFixedStringCS &QCSUSSConstitutionMarker() {
    static BSFixedStringCS USSConstitutionMarkerStr("USSConstitutionMarker");
    return USSConstitutionMarkerStr;
}

const BSFixedStringCS &QCSDoorMarker() {
    static BSFixedStringCS DoorMarkerStr("DoorMarker");
    return DoorMarkerStr;
}

const BSFixedStringCS &QCSQuestMarker() {
    static BSFixedStringCS QuestMarkerStr("QuestMarker");
    return QuestMarkerStr;
}

const BSFixedStringCS &QCSPlayerSetMarker() {
    static BSFixedStringCS PlayerSetMarkerStr("PlayerSetMarker");
    return PlayerSetMarkerStr;
}

const BSFixedStringCS &QCSPlayerLocMarker() {
    static BSFixedStringCS PlayerLocMarkerStr("PlayerLocMarker");
    return PlayerLocMarkerStr;
}

const BSFixedStringCS &QCSPowerArmorLocMarker() {
    static BSFixedStringCS PowerArmorLocMarkerStr("PowerArmorLocMarker");
    return PowerArmorLocMarkerStr;
}

const BSFixedStringCS &QCSDogmeatMarker() {
    static BSFixedStringCS DogmeatMarkerStr("DogmeatMarker");
    return DogmeatMarkerStr;
}

const BSFixedStringCS &QCSTeammateMarker() {
    static BSFixedStringCS TeammateMarkerStr("TeammateMarker");
    return TeammateMarkerStr;
}

const BSFixedStringCS &QCSBottlingPlantMarker() {
    static BSFixedStringCS BottlingPlantMarkerStr("BottlingPlantMarker");
    return BottlingPlantMarkerStr;
}

const BSFixedStringCS &QCSGalacticMarker() {
    static BSFixedStringCS GalacticMarkerStr("GalacticMarker");
    return GalacticMarkerStr;
}

const BSFixedStringCS &QCSHubMarker() {
    static BSFixedStringCS HubMarkerStr("HubMarker");
    return HubMarkerStr;
}

const BSFixedStringCS &QCSKiddieKingdomeMarker() {
    static BSFixedStringCS KiddieKingdomeMarkerStr("KiddieKingdomeMarker");
    return KiddieKingdomeMarkerStr;
}

const BSFixedStringCS &QCSMonorailMarker() {
    static BSFixedStringCS MonorailMarkerStr("MonorailMarker");
    return MonorailMarkerStr;
}

const BSFixedStringCS &QCSRidesMarker() {
    static BSFixedStringCS RidesMarkerStr("RidesMarker");
    return RidesMarkerStr;
}

const BSFixedStringCS &QCSSafariMarker() {
    static BSFixedStringCS SafariMarkerStr("SafariMarker");
    return SafariMarkerStr;
}

const BSFixedStringCS &QCSWildWestMarker() {
    static BSFixedStringCS WildWestMarkerStr("WildWestMarker");
    return WildWestMarkerStr;
}

const BSFixedStringCS &QCSPOIMarker() {
    static BSFixedStringCS POIMarkerStr("POIMarker");
    return POIMarkerStr;
}

const BSFixedStringCS &QCSDisciplesMarker() {
    static BSFixedStringCS DisciplesMarkerStr("DisciplesMarker");
    return DisciplesMarkerStr;
}

const BSFixedStringCS &QCSPackMarker() {
    static BSFixedStringCS PackMarkerStr("PackMarker");
    return PackMarkerStr;
}

const BSFixedStringCS &QCSOperatorsMarker() {
    static BSFixedStringCS OperatorsMarkerStr("OperatorsMarker");
    return OperatorsMarkerStr;
}

}  // namespace nsHUDMarkerData

float HUDMarkerData::fMarkerRevealDistSqr = static_cast<float>(iMapMarkerFadeStartDistance.Int() * iMapMarkerFadeStartDistance.Int());

float HUDMarkerData::fMarkerFullAlphaDistanceSqr =
    static_cast<float>(iMapMarkerFullAlphaDistance.Int() * iMapMarkerFullAlphaDistance.Int());

const BSFixedStringCS &HUDMarkerData::GetMajorFrame() const {
    switch (eMarkerIconType) {
    case MIT_MARKER_QUEST:
        return nsHUDMarkerData::QCSQuest();
    case MIT_MARKER_QUEST_DOOR:
        return nsHUDMarkerData::QCSQuestDoor();
    case MIT_MARKER_PLAYERSET:
        return nsHUDMarkerData::QCSPlayerSet();
    case MIT_MARKER_ENEMY:
        return nsHUDMarkerData::QCSEnemy();
    case MIT_MARKER_LOCATIONS:
    case MIT_MARKER_POWER_ARMOR:
    case MIT_MARKER_DOGMEAT:
    case MIT_MARKER_TEAMMATE:
        return nsHUDMarkerData::QCSLocation();
    case MIT_MARKER_ENEMY_TARGETED:
        return nsHUDMarkerData::QCSEnemyTargeted();
    case MIT_MARKER_RECON:
        return nsHUDMarkerData::QCSRecon();
    }
    return BSFixedStringCS::QEmptyString();
}

bool HUDMarkerData::IsMatchFor(const HUDMarkerData &arRHS) const {
    return hMarkerTarget == arRHS.hMarkerTarget && eMarkerIconType == arRHS.eMarkerIconType;
}

bool HUDMarkerData::FloatingMarkerCanBeVisible(float fdist) const {
    bool bcanBeVisible = true;
    switch (eMarkerIconType) {
    case MIT_MARKER_QUEST:
    case MIT_MARKER_QUEST_DOOR:
        bcanBeVisible = fdist <= fFloatQuestMarkerMaxDistance.Float();
        break;
    }
    return bcanBeVisible;
}
