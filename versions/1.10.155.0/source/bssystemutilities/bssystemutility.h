#pragma once
#include <functional>
#include "bscore/memorymanager.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "bssystemutilities/bsmsgdialogsystemutility.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssysinfosystemutility.h"

class BSCacheDriveSystemUtility;
class BSDiscBootSystemUtility;
class BSInputDevice;
class BSSystemUtilitiesStrings;
class BSSystemUtility;

enum SYSUTIL_REGION {
    SYSUTIL_REGION_UNKNOWN,
    SYSUTIL_REGION_NTSC,
    SYSUTIL_REGION_PAL,
};

class BSSystemUtility {
public:
    enum EVENT_NOTIFICATION {
        EVENT_NOTIFICATION_CURRENT_USER_SIGN_OUT_STARTED,
        EVENT_NOTIFICATION_CURRENT_USER_CHANGED,
        EVENT_NOTIFICATION_CURRENT_USER_CHANGED_FROM_PICKER,
        EVENT_NOTIFICATION_UTILITY_VISIBLE_BEGIN,
        EVENT_NOTIFICATION_UTILITY_VISIBLE_END,
        EVENT_NOTIFICATION_UTILITY_SYSTEM_MENU_OPEN,
        EVENT_NOTIFICATION_UTILITY_SYSTEM_MENU_CLOSE,
        EVENT_NOTIFICATION_USER_REQUEST_EXIT,
        EVENT_NOTIFICATION_GPU_ENTER_CONSTRAINED_MODE,
        EVENT_NOTIFICATION_GPU_ENTER_FULL_MODE,
        EVENT_NOTIFICATION_GPU_ENTER_FULL_WITH_EXTENDED_SYSTEM_RESERVE_MODE,
        EVENT_NOTIFICATION_UNKNOWN,
    };
    typedef void (*ValidateUserCallback)(bool);
    typedef void (*EventNotificationCallback)(BSSystemUtility::EVENT_NOTIFICATION);
    typedef void (*FocusNotificationCallback)(bool);
    typedef void (*UserAuthNotificationCallback)(int);
    virtual ~BSSystemUtility();
    virtual void GetAuthenticationInfo(char *& astrAuthID, unsigned __int64 & aAuthIDSize) {}
    virtual bool QHardwareDipSwitch(unsigned int) { return false; }
private:
    virtual void DoInitialize(const char *, const char *, unsigned int, bool, bool) {}
    virtual void DoDestroy() {}
    virtual void DoUpdate() {}
    virtual bool DoGetUserSignedIn() const { return true; }
    virtual void DoGetUserName(char * apBuffer, unsigned __int64 auiBufferSize) const {
        if (apBuffer) {
            if (auiBufferSize != 0)
                *apBuffer = 0;
        }
    }
    virtual bool DoGetUserIcon(MemoryManager::AutoScrapBuffer &, int &, int &) const { return false; }
    virtual void DoDisplaySelectUserDialog() {}
    virtual void DoDisplayNoUserWarningDialog() {}
    virtual void DoDisplaySelectUserDialogAsync(void (*apfnValidateCB)(bool)) {
        bool bUserEngaged = UserEngaged;
        UserEngaged = true;
        apfnValidateCB(bUserEngaged);
    }
    virtual void DoDisplayMarketplaceDialog(unsigned int) {}
    virtual bool DoGetAdditionalContentIsOwned(unsigned int) const { return false; }
    virtual bool DoGetAdditionalContentIsInstalled(unsigned int) const { return false; }
    virtual bool DoGetAdditionalContentIsAvailable(unsigned int) const { return false; }
    virtual bool DoGetAdditionalContentIsDownloaded(unsigned int) const { return false; }
    virtual bool DoDeleteAdditionalContent(unsigned int) { return false; }
    virtual const char * DoGetAdditionalContentDataPrefix(unsigned int) const { return ""; }
    virtual void DoRequireMinimumProcessorResources(bool) {}
    virtual bool DoSetUserFromController(BSInputDevice *) { return false; }
    virtual void DoResumeDeferredSignOut() {}
    virtual void DoAuthenticateUser() {}
public:
    static BSSystemUtility & QInstance();
    void Initialize(const char * apcTitle, const char * apcDefaultTitleID, unsigned int auiDefaultParentalLevel, bool abAllowDiscEjectChange, bool abClearCacheDrive, const void * apTitleNetworkId, const void * apTitleNetworkSignature);
    void Destroy();
    void Update();
    bool GetUserSignedIn() const;
    void GetUserNameA(char * apBuffer, unsigned __int64 auiBufferSize) const;
    bool GetUserIcon(MemoryManager::AutoScrapBuffer & arImage, int & arWidth, int & arHeight) const;
    void AuthenticateUser();
    bool QUserEngaged() const { return UserEngaged; }
    bool QUserDisengaged() const { return UserEngaged && !GetUserSignedIn(); }
    void DisengageUser() { UserEngaged = false; }
    bool CheckAndClearDLCNewlyInstalled() {
        bool bDLCNewlyInstalled = DLCNewlyInstalled;
        DLCNewlyInstalled = false;
        return bDLCNewlyInstalled;
    }
    void DisplaySelectUserDialog();
    void DisplaySelectUserDialogAsync(void (*apfnValidateCB)(bool));
    void DisplayNoUserWarningDialog();
    void DisplayMarketplaceDialog(unsigned int aDLCIndex);
    bool GetAdditionalContentIsOwned(unsigned int aDLCIndex) const;
    bool GetAdditionalContentIsAvailable(unsigned int aDLCIndex) const;
    bool GetAdditionalContentIsInstalled(unsigned int aDLCIndex) const;
    bool GetAdditionalContentIsDownloaded(unsigned int aDLCIndex) const;
    bool DeleteAdditionalContent(unsigned int aDLCIndex);
    const char * GetAdditionalContentDataPrefix(unsigned int aDLCIndex) const;
    bool SetUserFromController(BSInputDevice * pDevice);
    void ResumeDeferredSignOut();
    const char * QTitle();
    const void * QTitleNetworkId();
    const void * QTitleNetworkSignature();
    int QRegion();
    BSDiscBootSystemUtility & QDiscBootUtility();
    BSMsgDialogSystemUtility & QMsgDialogUtility() { return BSMsgDialogSystemUtility::QInstance(); }
    BSSaveDataSystemUtility & QSaveDataUtility() { return BSSaveDataSystemUtility::QInstance(); }
    BSSysInfoSystemUtility & QSystemInfoUtility() { return BSSysInfoSystemUtility::QInstance(); }
    BSSystemUtilitiesStrings & QSystemStringsUtility();
    BSGameDataSystemUtility & QGameDataUtility() { return BSGameDataSystemUtility::QInstance(); }
    BSCacheDriveSystemUtility & QCacheDriveUtility();
    void SetEventNotificationCallback(void (*apCallback)(BSSystemUtility::EVENT_NOTIFICATION)) { pEventNotificationCallback = apCallback; }
    void SetFocusNotificationCallback(void (*)(bool));
    void SetUserAuthNotificationCallback(void (*apCallback)(int)) { pUserAuthNotificationCallback = apCallback; }
    const unsigned int QMainThreadID() const { return MainThreadID; }
    const bool QVisible() const;
    void SetLostFocus(bool abLostFocus);
    const bool QLostFocus() const { return bLostFocus; }
    const bool QExitApp() const { return bExitApp; }
    void SetMainThreadID(unsigned int aMainThreadID) { MainThreadID = aMainThreadID; }
    void RequireMinimumProcessorResources(bool aRequire);
    void SetNoUserWarningCallback(std::function<void __cdecl(void)> val) { NoUserWarningDialog = val; }
protected:
    BSSystemUtility();
    void SetUserEngaged(bool aEngaged) { UserEngaged = aEngaged; }
    static const unsigned int BSSYSTEMUTILITY_MAX_TITLE_LENGTH;
    char cTitle[128];  // 0x8
    const void * pTitleNetworkId;  // 0x88
    const void * pTitleNetworkSignature;  // 0x90
    void (*pEventNotificationCallback)(BSSystemUtility::EVENT_NOTIFICATION);  // 0x98
    void (*pFocusNotificationCallback)(bool);  // 0xa0
    void (*pUserAuthNotificationCallback)(int);  // 0xa8
    unsigned int MainThreadID;  // 0xb0
    bool bVisible;  // 0xb4
    SYSUTIL_REGION eRegion;  // 0xb8
    bool bLostFocus;  // 0xbc
    bool bExitApp;  // 0xbd
    std::function<void __cdecl(void)> NoUserWarningDialog;  // 0xc0
private:
    int iRequireMinimumProcessor;  // 0xe0
    bool UserEngaged;  // 0xe4
protected:
    bool DLCNewlyInstalled;  // 0xe5
};
