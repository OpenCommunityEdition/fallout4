#include "bsmain/xinisetting.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/tesresponse.h"

SettingT<INISettingCollection> TESResponse::sFileTypeGame("sFileTypeGame:Voice", "wav");
SettingT<INISettingCollection> TESResponse::sFileTypeSource("sFileTypeSource:Voice", "wav");
SettingT<INISettingCollection> TESResponse::sFileTypeLip("sFileTypeLip:Voice", "lip");
SettingT<INISettingCollection> TESResponse::sFileTypeLTF("sFileTypeLTF:Voice", "ltf");
SettingT<INISettingCollection> TESResponse::sFileTypeFUZ("sFileTypeFUZ:Voice", "fuz");
SettingT<GameSettingCollection> TESResponse::iStandardEmotionValue("iStandardEmotionValue", 0);
