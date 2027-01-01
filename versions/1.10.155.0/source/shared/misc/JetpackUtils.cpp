#include "shared/misc/xgamesetting.h"

SettingT<GameSettingCollection> fJetpackThrustInital("fJetpackThrustInitial", 350.0f);
SettingT<GameSettingCollection> fJetpackThrustSustained("fJetpackThrustSustained", 85.0f);
SettingT<GameSettingCollection> fJetpackDrainIntial("fJetpackDrainInital", 45.0f);
SettingT<GameSettingCollection> fJetpackDrainSustained("fJetpackDrainSustained", 16.0f);
SettingT<GameSettingCollection> fJetpackTimeToSustained("fJetpackTimeToSustained", 0.6f);
SettingT<GameSettingCollection> fJetpackMinFuelRequired("fJetpackMinFuelRequired", 3.0f);
SettingT<GameSettingCollection> bJetpackInitialThrustOnlyOnTakeoff("bJetpackInitialThrustOnlyOnTakeoff", true);
