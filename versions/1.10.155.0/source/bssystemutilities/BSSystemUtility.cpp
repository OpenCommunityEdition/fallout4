#include <functional>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bsdevices/bsinputdevice.h"
#include "bssystemutilities/bscachedrivesystemutility.h"
#include "bssystemutilities/bsdiscbootsystemutility.h"
#include "bssystemutilities/bsgamedatasystemutility.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssysinfosystemutility.h"
#include "bssystemutilities/bssystemutilitiesstrings.h"
#include "bssystemutilities/bssystemutility.h"

BSSystemUtility::BSSystemUtility() : pTitleNetworkId(0), pTitleNetworkSignature(0), pEventNotificationCallback(0),
                                 pFocusNotificationCallback(0), MainThreadID(0), bVisible(false), eRegion(SYSUTIL_REGION_UNKNOWN),
                                 bLostFocus(false), bExitApp(false), iRequireMinimumProcessor(0), UserEngaged(false),
                                 DLCNewlyInstalled(false) {
    memset(cTitle, 0, 128);
}

BSSystemUtility::~BSSystemUtility() {}

void BSSystemUtility::Initialize(const char *apcTitle, const char *apcDefaultTitleID, unsigned int auiDefaultParentalLevel,
    bool abAllowDiscEjectChange, bool abClearCacheDrive, const void *apTitleNetworkId, const void *apTitleNetworkSignature) {
    Destroy();
    if (apcTitle) {
        unsigned __int64 uilen = BSstrlen(apcTitle);
        unsigned __int64 maxLength = 127;
        uilen = uilen > maxLength ? maxLength : uilen;
        BSstrncpy(cTitle, apcTitle, uilen);
    }
    pTitleNetworkId = apTitleNetworkId;
    pTitleNetworkSignature = apTitleNetworkSignature;
    BSSysInfoSystemUtility::QInstance().Initialize();
    BSGameDataSystemUtility::QInstance().Initialize();
    BSDiscBootSystemUtility::QInstance().Initialize(apcDefaultTitleID, auiDefaultParentalLevel, abAllowDiscEjectChange);
    BSSaveDataSystemUtility::QInstance().Initialize();
    BSSystemUtilitiesStrings::QInstance().Initialize();
    BSCacheDriveSystemUtility::QInstance().Initialize(abClearCacheDrive);
    DoInitialize(apcTitle, apcDefaultTitleID, auiDefaultParentalLevel, abAllowDiscEjectChange, abClearCacheDrive);
}

void BSSystemUtility::Destroy() {
    UserEngaged = false;
    BSSysInfoSystemUtility::QInstance().Destroy();
    BSDiscBootSystemUtility::QInstance().Destroy();
    BSSaveDataSystemUtility::QInstance().Destroy();
    BSSystemUtilitiesStrings::QInstance().Destroy();
    BSGameDataSystemUtility::QInstance().Destroy();
    BSCacheDriveSystemUtility::QInstance().Destroy();
    memset(cTitle, 0, 128);
    bLostFocus = false;
    eRegion = SYSUTIL_REGION_UNKNOWN;
    pEventNotificationCallback = 0;
    pFocusNotificationCallback = 0;
    DoDestroy();
    iRequireMinimumProcessor = 0;
    DoRequireMinimumProcessorResources(false);
}

void BSSystemUtility::RequireMinimumProcessorResources(bool aRequire) {
    iRequireMinimumProcessor += aRequire ? 1 : -1;
    DoRequireMinimumProcessorResources(iRequireMinimumProcessor > 0);
}

bool BSSystemUtility::GetUserSignedIn() const {
    return DoGetUserSignedIn();
}

void BSSystemUtility::GetUserNameA(char *apBuffer, unsigned __int64 auiBufferSize) const {
    DoGetUserName(apBuffer, auiBufferSize);
}

bool BSSystemUtility::GetUserIcon(MemoryManager::AutoScrapBuffer &arImage, int &arWidth, int &arHeight) const {
    return DoGetUserIcon(arImage, arWidth, arHeight);
}

void BSSystemUtility::DisplaySelectUserDialog() {
    DoDisplaySelectUserDialog();
}

void BSSystemUtility::AuthenticateUser() {
    DoAuthenticateUser();
}

void BSSystemUtility::DisplaySelectUserDialogAsync(void (*apfnValidateCB)(bool)) {
    DoDisplaySelectUserDialogAsync(apfnValidateCB);
}

void BSSystemUtility::DisplayNoUserWarningDialog() {
    DoDisplayNoUserWarningDialog();
}

void BSSystemUtility::DisplayMarketplaceDialog(unsigned int aDLCIndex) {
    DoDisplayMarketplaceDialog(aDLCIndex);
}

bool BSSystemUtility::GetAdditionalContentIsOwned(unsigned int aDLCIndex) const {
    return DoGetAdditionalContentIsOwned(aDLCIndex);
}

bool BSSystemUtility::GetAdditionalContentIsInstalled(unsigned int aDLCIndex) const {
    return DoGetAdditionalContentIsInstalled(aDLCIndex);
}

bool BSSystemUtility::GetAdditionalContentIsAvailable(unsigned int aDLCIndex) const {
    return DoGetAdditionalContentIsAvailable(aDLCIndex);
}

bool BSSystemUtility::GetAdditionalContentIsDownloaded(unsigned int aDLCIndex) const {
    return DoGetAdditionalContentIsDownloaded(aDLCIndex);
}

bool BSSystemUtility::DeleteAdditionalContent(unsigned int aDLCIndex) {
    return DoDeleteAdditionalContent(aDLCIndex);
}

const char *BSSystemUtility::GetAdditionalContentDataPrefix(unsigned int aDLCIndex) const {
    return DoGetAdditionalContentDataPrefix(aDLCIndex);
}

bool BSSystemUtility::SetUserFromController(BSInputDevice *pDevice) {
    return DoSetUserFromController(pDevice);
}

void BSSystemUtility::Update() {
    DoUpdate();
}

void BSSystemUtility::SetLostFocus(bool abLostFocus) {
    if (abLostFocus != bLostFocus && pFocusNotificationCallback)
        pFocusNotificationCallback(abLostFocus);
    bLostFocus = abLostFocus;
}

void BSSystemUtility::ResumeDeferredSignOut() {
    DoResumeDeferredSignOut();
}
