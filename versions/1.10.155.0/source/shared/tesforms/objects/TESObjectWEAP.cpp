#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"

SettingT<INISettingCollection> bLaserSights("bLaserSights:Combat", false);
SettingT<INISettingCollection> bAimSights("bAimSights:Combat", false);
SettingT<INISettingCollection> bForceNPCsUseAmmo("bForceNPCsUseAmmo:Combat", false);
SettingT<INISettingCollection> f1PArrowTiltUpAngle("f1PArrowTiltUpAngle:Combat", 2.0f);
SettingT<INISettingCollection> f3PArrowTiltUpAngle("f3PArrowTiltUpAngle:Combat", 2.5f);
SettingT<GameSettingCollection> fCombatSneakHandMult("fCombatSneakHandMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneak1HSwordMult("fCombatSneak1HSwordMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HDaggerMult("fCombatSneak1HDaggerMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HAxeMult("fCombatSneak1HAxeMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak1HMaceMult("fCombatSneak1HMaceMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneak2HSwordMult("fCombatSneak2HSwordMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneak2HAxeMult("fCombatSneak2HAxeMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneakBowMult("fCombatSneakBowMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakStaffMult("fCombatSneakStaffMult", 1.0f);
SettingT<GameSettingCollection> fCombatSneakGunMult("fCombatSneakGunMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakGrenadeMult("fCombatSneakGrenadeMult", 2.0f);
SettingT<GameSettingCollection> fCombatSneakMineMult("fCombatSneakMineMult", 2.0f);
SettingT<GameSettingCollection> fStaggerDaggerAR("fStaggerDaggerAR", 5.0f);
SettingT<GameSettingCollection> fStagger1WeapAR("fStagger1WeapAR", 10.0f);
SettingT<GameSettingCollection> fStagger2WeapAR("fStagger2WeapAR", 15.0f);
SettingT<GameSettingCollection> fStaggerBowAR("fStaggerBowAR", 5.0f);
