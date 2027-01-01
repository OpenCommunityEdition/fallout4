#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bssystemutilities/bsdiscbootsystemutility.h"

BSDiscBootSystemUtility::BSDiscBootSystemUtility() : bMultilingual(false), iParentalLevel(-1), bAllowDiscEjectChange(false),
                                                 pNotificationCallback(0), bDiscBooted(false) {
    cTitleID[0] = 0;
}

BSDiscBootSystemUtility::~BSDiscBootSystemUtility() {}

void BSDiscBootSystemUtility::Initialize(const char *apcDefaultTitleID, unsigned int auiDefaultParentalLevel, bool abAllowDiscEjectChange) {
    Destroy();
    if (apcDefaultTitleID) {
        if (!cTitleID[0])
            BSstrcpy(cTitleID, 64, apcDefaultTitleID);
        BSstrcpy(cLeadTitleID, 64, apcDefaultTitleID);
    }
    if (iParentalLevel == -1)
        iParentalLevel = auiDefaultParentalLevel;
    bAllowDiscEjectChange = abAllowDiscEjectChange;
}

void BSDiscBootSystemUtility::Destroy() {}
