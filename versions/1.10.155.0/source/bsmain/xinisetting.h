#pragma once
#include "bsmain/setting.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif

class Setting;

class INISettingCollection : public SettingCollectionList<Setting> {
public:
    virtual bool Open(bool);
#ifdef BETAVERSION
    virtual unsigned int GetViewerStrings(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arStringA);
#endif
    virtual bool WriteSetting(Setting &arSetting);
    virtual bool ReadSetting(Setting &arSetting);
    virtual bool Close();
    static void MainKey(Setting &arSetting, char *apMainKey);
    static void SubKey(Setting &arSetting, char *apSubKey);
};

class LipSynchroSettingCollection : public INISettingCollection {
};
