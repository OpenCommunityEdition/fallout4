#include "bsmain/xinisetting.h"

SettingT<INISettingCollection> sCreationsDownloadDirectory("sCreationsDownloadDirectory:Bethesda.net", "Creations");
SettingT<INISettingCollection> sCreationsInstallDirectory("sCreationsInstallDirectory:Bethesda.net", "");
SettingT<INISettingCollection> sCClubOKSoundFile("sCClubOKSoundFile:General", "UIMenuOK");
SettingT<INISettingCollection> sCClubCancelSoundFile("sCClubCancelSoundFile:General", "UIMenuCancel");
SettingT<INISettingCollection> sCClubFocusSoundFile("sCClubFocusSoundFile:General", "UIMenuFocus");
SettingT<INISettingCollection> sCClubTabLeftSoundFile("sCClubTabLeftSoundFile:General", "UIPipBoyRotaryHorizontalLeft");
SettingT<INISettingCollection> sCClubTabRightSoundFile("sCClubTabRightSoundFile:General", "UIPipBoyRotaryHorizontalRight");
SettingT<INISettingCollection> sCClubPopupSoundFile("sCClubPopupSoundFile:General", "UIMenuPopUpGeneric");
SettingT<INISettingCollection> sCClubPurchaseSoundFile("sCClubPurchaseSoundFile:General", "UILevelUpTextPerkIcon");
SettingT<INISettingCollection> fSteamPollInterval("fSteamPollInterval:Bethesda.net", 10.0f);
SettingT<INISettingCollection> fSteamPollDuration("fSteamPollDuration:Bethesda.net", 90.0f);
