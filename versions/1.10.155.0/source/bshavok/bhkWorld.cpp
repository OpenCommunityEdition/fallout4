#include "bshavok/bhkworld.h"
#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> fHavokWindMultiplier("fHavokWindMultiplier:HAVOK", 1500.0f);
SettingT<INISettingCollection> bEnableThreadSafetyChecks("bEnableThreadSafetyChecks:HAVOK", false);

namespace {

SettingT<INISettingCollection> bDebugMultithreaded("bDebugMultithreaded:HAVOK", false);
SettingT<INISettingCollection> bUseWorldLockS("bUseWorldLock:HAVOK", true);
SettingT<INISettingCollection> bEnableContactCaching("bEnableContactCaching:HAVOK", true);

}  // namespace

namespace BSClothJobs {

SettingT<INISettingCollection> uNumSimSettleSteps("uNumSimSettleSteps:Cloth", 10u);

}  // namespace BSClothJobs

SettingT<INISettingCollection> bhkWorld::bFindContactPointsOnAddS("bFindContactPointsOnAdd:HAVOK", false);
SettingT<INISettingCollection> fMaxWindActionTimingDifference("fMaxWindActionTimingDifference:HAVOK", 0.8f);
SettingT<INISettingCollection> fMaxRandomDelay("fMaxRandomDelay:HAVOK", -1.0f);
