#pragma once
#include <windows.h>
#include "bsmain/setting.h"

class Setting;

class RegSettingCollection : public SettingCollectionList<Setting> {
public:
    virtual bool Open(bool bWrite);
    virtual bool WriteSetting(Setting &arSetting);
    virtual bool ReadSetting(Setting &arSetting);
    virtual bool Close();
    HKEY__ *Handle() { return static_cast<HKEY__ *>(pHandle); }
    static unsigned int GetType(Setting &arSetting);
};
