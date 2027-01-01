#pragma once
#include "bsmain/setting.h"

class Setting;

class INISettingCollection : public SettingCollectionList<Setting> {
public:
    virtual bool Open(bool);
    virtual bool WriteSetting(Setting & arSetting);
    virtual bool ReadSetting(Setting & arSetting);
    virtual bool Close();
    static void MainKey(Setting & arSetting, char * apMainKey);
    static void SubKey(Setting & arSetting, char * apSubKey);
};

class LipSynchroSettingCollection : public INISettingCollection {
};
