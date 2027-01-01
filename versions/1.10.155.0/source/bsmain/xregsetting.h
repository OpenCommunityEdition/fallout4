#pragma once
#include <windows.h>
#include "bsmain/setting.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif

class Setting;

class RegSettingCollection : public SettingCollectionList<Setting> {
public:
#ifdef BETAVERSION
    virtual unsigned int GetViewerStrings(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> &arStringA);
#endif
    virtual bool Open(bool bWrite);
    virtual bool WriteSetting(Setting &arSetting);
    virtual bool ReadSetting(Setting &arSetting);
    virtual bool Close();
    HKEY__ *Handle() { return static_cast<HKEY__ *>(pHandle); }
    static unsigned int GetType(Setting &arSetting);
};
