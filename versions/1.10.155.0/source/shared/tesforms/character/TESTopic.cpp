#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> bUseSeparatePlayerAddressTitle("bUseSeparatePlayerAddressTitle:General", false);
SettingT<GameSettingCollection> sTestTopicSetting("sTestTopicSetting", "");

namespace {

SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMr("sDefaultPlayerAddressDisplayMr", "Mister");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMr("sDefaultPlayerAddressFileMr", "Mister");
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMiss("sDefaultPlayerAddressDisplayMiss", "Miss");
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMiss("sDefaultPlayerAddressFileMiss", "Miss");

}  // namespace
