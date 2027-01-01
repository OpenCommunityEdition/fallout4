#include "bssystemutilities/win32/bsgamedatasystemutility_win32.local.h"

BSWin32GameDataSystemUtility::BSWin32GameDataSystemUtility() {}

BSWin32GameDataSystemUtility::~BSWin32GameDataSystemUtility() {}

void BSWin32GameDataSystemUtility::FindAndRegisterDLC(bool AllowRegisteringDLC) {
    if (AllowRegisteringDLC)
        EnumerateDLCPackages(false);
}
