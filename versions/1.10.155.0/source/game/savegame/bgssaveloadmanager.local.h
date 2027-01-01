#pragma once
#include <windows.h>
#include "bscore/bsstring.h"
#include "bscore/bstevent.h"
#include "game/interface/uimessagedata.h"

class BGSSaveLoadManager;
template <class T, int U> class DynamicMemoryManagementPol;
template <class T> class BSTEventSource;
template <int T> class BSStaticStringT;
namespace LoadGameJob { struct Data; }
namespace PlayerDifficultySettingChanged { struct Event; }

namespace `anonymous-namespace' {

struct PlayerIDUpdater : public BSTEventSink<PlayerDifficultySettingChanged::Event> {
    virtual BSEventNotifyControl ProcessEvent(const PlayerDifficultySettingChanged::Event &, BSTEventSource<PlayerDifficultySettingChanged::Event> *);
};

}  // namespace `anonymous-namespace'

struct SavefileMetadata {
    SavefileMetadata();
    void FillDataFromFileName(const char * apSaveName);
    void FillDataFromDisplayName(const BSStaticStringT<260> &);
    void GetSaveCreationFileTime(_FILETIME &) const;
    unsigned int GetSaveNumber() const;
    unsigned __int64 GetPlayerID() const;
    bool QModded() const;
    bool QSurvival() const;
    static const unsigned int SavefileNameMaxLengthC;
    static const unsigned int CurrentFileNameVersionC;
    char FileNameA[260];  // 0x0
    _FILETIME CreationTimestamp;  // 0x104
    unsigned __int64 PlayerLevel;  // 0x110
    unsigned int FilenameVersion;  // 0x118
private:
    unsigned int SaveGameNumber;  // 0x11c
    unsigned __int64 PlayerID;  // 0x120
public:
    BSStringT<char, -1, DynamicMemoryManagementPol> PlayerName;  // 0x128
    BSStringT<char, -1, DynamicMemoryManagementPol> PlayerLocID;  // 0x138
    BSStringT<char, -1, DynamicMemoryManagementPol> PlayTime;  // 0x148
    bool IsValid;  // 0x158
    bool HasSaveNumber;  // 0x159
    bool NeedsSync;  // 0x15a
    bool Modded;  // 0x15b
    bool Survival;  // 0x15c
};

namespace `anonymous-namespace' {

class LoadGameMissingContentCallBack : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

class ObsoleteSaveCallback : public IMessageBoxCallback {
public:
    virtual void operator()(char);
};

}  // namespace `anonymous-namespace'

namespace LoadGameJob {

struct Data {
private:
    Data(const LoadGameJob::Data &);
public:
    Data(BGSSaveLoadManager & arManager, const char * apFileName, int aDeviceID, unsigned int aOutputStats, bool aCheckForMods, bool abIgnoreMissingContent);
    void LoadGame();
private:
    LoadGameJob::Data & operator=(const LoadGameJob::Data &);
public:
    BGSSaveLoadManager & rManager;  // 0x0
    const char * pFileName;  // 0x8
    int DeviceID;  // 0x10
    unsigned int OutputStats;  // 0x14
    bool _CheckForMods;  // 0x18
    bool bIgnoreMissingContent;  // 0x19
    bool bResult;  // 0x1a
};

}  // namespace LoadGameJob
