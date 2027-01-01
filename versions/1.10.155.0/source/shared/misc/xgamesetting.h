#pragma once
#include "bsmain/setting.h"
#ifdef BETAVERSION
#include "bscore/bsstring.h"
#endif

class Setting;
class TESFile;

class GameSettingCollection : public SettingCollectionMap<Setting> {
public:
    struct ReadWritePolicy {
        ReadWritePolicy(const GameSettingCollection::ReadWritePolicy & arPolicy);
        ReadWritePolicy(bool (*apRead)(TESFile *, Setting &), bool (*apWrite)(Setting &));
        const GameSettingCollection::ReadWritePolicy & operator=(const GameSettingCollection::ReadWritePolicy & arPolicy);
        bool (*pRead)(TESFile *, Setting &);  // 0x0
        bool (*pWrite)(Setting &);  // 0x8
    };
    virtual bool ReadSetting(TESFile * apFile, const char * apKey);
    GameSettingCollection();
    virtual bool Open(bool);
#ifdef BETAVERSION
    virtual unsigned int GetViewerStrings(BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSTArrayHeapAllocator> & arStringA);
#endif
    virtual bool WriteSetting(Setting & arSetting);
    virtual bool ReadSetting(Setting & arSetting);
    virtual bool Close();
    TESFile * File() { return static_cast<TESFile *>(pHandle); }
    static void InstallReadWritePolicy(const GameSettingCollection::ReadWritePolicy & arRWPolicy);
    static unsigned int iMapSize;
private:
    static GameSettingCollection::ReadWritePolicy RWPolicy;
};
