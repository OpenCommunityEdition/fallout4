#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> iPrefetchCellBufferSize("iPrefetchCellBufferSize:General", 65536);

namespace {

SettingT<INISettingCollection> bDisableLargeRefs("bDisableLargeRefs:General", true);

}  // namespace

SettingT<INISettingCollection> bExternalLODDataFiles("bExternalLODDataFiles:General", true);
SettingT<GameSettingCollection> fDragonLandingZoneClearRadius("fDragonLandingZoneClearRadius", 256.0f);
SettingT<INISettingCollection> bCheckCellOffsetsOnInit("bCheckCellOffsetsOnInit:General", false);

namespace {

SettingT<GameSettingCollection> uDefaultLevelZone01min("uDefaultLevelZone01min", 1u);
SettingT<GameSettingCollection> uDefaultLevelZone01max("uDefaultLevelZone01max", 9u);
SettingT<GameSettingCollection> uDefaultLevelZone02min("uDefaultLevelZone02min", 10u);
SettingT<GameSettingCollection> uDefaultLevelZone02max("uDefaultLevelZone02max", 14u);
SettingT<GameSettingCollection> uDefaultLevelZone03min("uDefaultLevelZone03min", 15u);
SettingT<GameSettingCollection> uDefaultLevelZone03max("uDefaultLevelZone03max", 19u);
SettingT<GameSettingCollection> uDefaultLevelZone04min("uDefaultLevelZone04min", 20u);
SettingT<GameSettingCollection> uDefaultLevelZone04max("uDefaultLevelZone04max", 24u);
SettingT<GameSettingCollection> uDefaultLevelZone05min("uDefaultLevelZone05min", 25u);
SettingT<GameSettingCollection> uDefaultLevelZone05max("uDefaultLevelZone05max", 29u);
SettingT<GameSettingCollection> uDefaultLevelZone06min("uDefaultLevelZone06min", 30u);
SettingT<GameSettingCollection> uDefaultLevelZone06max("uDefaultLevelZone06max", 34u);
SettingT<GameSettingCollection> uDefaultLevelZone07min("uDefaultLevelZone07min", 35u);
SettingT<GameSettingCollection> uDefaultLevelZone07max("uDefaultLevelZone07max", 39u);
SettingT<GameSettingCollection> uDefaultLevelZone08min("uDefaultLevelZone08min", 40u);
SettingT<GameSettingCollection> uDefaultLevelZone08max("uDefaultLevelZone08max", 44u);
SettingT<GameSettingCollection> uDefaultLevelZone09min("uDefaultLevelZone09min", 45u);
SettingT<GameSettingCollection> uDefaultLevelZone09max("uDefaultLevelZone09max", 999u);

}  // namespace
