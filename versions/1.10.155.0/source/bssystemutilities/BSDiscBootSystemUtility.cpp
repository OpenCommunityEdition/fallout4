#include "bssystemutilities/bsdiscbootsystemutility.h"

BSDiscBootSystemUtility::BSDiscBootSystemUtility() : bMultilingual(false), iParentalLevel(-1), bAllowDiscEjectChange(false),
                                                 pNotificationCallback(0), bDiscBooted(false) {
    cTitleID[0] = 0;
}

BSDiscBootSystemUtility::~BSDiscBootSystemUtility() {}

void BSDiscBootSystemUtility::Destroy() {}
