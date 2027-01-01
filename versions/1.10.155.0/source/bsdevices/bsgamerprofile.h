#pragma once
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssavedatasystemutilityimage.h"

class BSGamerProfile;
class BSSaveDataSystemUtilityFile;

class BSGamerProfile {
public:
    enum PRESENCE {
        IN_MENU_PRESENCE,
        PLAYING_PRESENCE,
    };
    enum SAVE_DATA_TYPE {
        SAVE_DATA_SETTINGS,
        SAVE_DATA_CONTROLS,
        NUM_SAVE_DATA_TYPES,
    };
    struct UserIdList {
        int iUserId[4];  // 0x0
    };
    virtual ~BSGamerProfile();
    virtual void SaveControls(unsigned char *, unsigned int) = 0;
    virtual void LoadControls() = 0;
    virtual void SaveSettings() = 0;
    virtual void LoadSettings() = 0;
    virtual bool QRumbleDefault() = 0;
    virtual int GetInitialUser(int *) = 0;
    virtual int GetSignedInUsers(BSGamerProfile::UserIdList *) = 0;
    virtual bool UpdatePresence(BSGamerProfile::PRESENCE, const char *) = 0;
    virtual void SetPlayerLevel(unsigned int);
    virtual void UpdateGameProgression();
    static BSGamerProfile & QInstance();
    void SetSaveDataIconImage(BSGamerProfile::SAVE_DATA_TYPE, BSSaveDataSystemUtilityImage &);
    void SetSaveDataBackgroundImage(BSGamerProfile::SAVE_DATA_TYPE, BSSaveDataSystemUtilityImage &);
    void SetSaveDataCompleteCallback(void (*)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&));
    void SetLoadDataCompleteCallback(void (*)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&));
protected:
    BSGamerProfile();
    BSSaveDataSystemUtilityImage pSaveDataIconImages[2];  // 0x8
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[2];  // 0x38
    void (*pSaveDataCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);  // 0x68
    void (*pLoadDataCompleteCallback)(BSSaveDataSystemUtility::RESULT, BSSaveDataSystemUtilityFile *&);  // 0x70
    unsigned int iCurrentPlayerLevel;  // 0x78
};
