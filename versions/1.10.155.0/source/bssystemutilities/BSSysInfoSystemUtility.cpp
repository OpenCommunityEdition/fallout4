#include "bssystemutilities/bssysinfosystemutility.h"

BSSysInfoSystemUtility::BSSysInfoSystemUtility() : eLanguage(LANGUAGE_UNKNOWN) {}

BSSysInfoSystemUtility::~BSSysInfoSystemUtility() {}

void BSSysInfoSystemUtility::Initialize() {
    DoInitialize();
}

void BSSysInfoSystemUtility::Destroy() {
    eLanguage = LANGUAGE_UNKNOWN;
    DoDestroy();
}
