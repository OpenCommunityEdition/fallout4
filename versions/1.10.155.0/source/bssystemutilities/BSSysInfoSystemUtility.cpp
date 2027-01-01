#include "bssystemutilities/bssysinfosystemutility.h"

BSSysInfoSystemUtility::BSSysInfoSystemUtility() : eLanguage(LANGUAGE_UNKNOWN) {}

BSSysInfoSystemUtility::~BSSysInfoSystemUtility() {}

BSSysInfoSystemUtility::LANGUAGE BSSysInfoSystemUtility::GetEFIGSLanguage(BSSysInfoSystemUtility::LANGUAGE aLang) {
    if (aLang > LANGUAGE_SPANISH && aLang != LANGUAGE_JAPANESE)
        aLang = LANGUAGE_ENGLISH;
    return aLang;
}

void BSSysInfoSystemUtility::Initialize() {
    DoInitialize();
}

void BSSysInfoSystemUtility::Destroy() {
    eLanguage = LANGUAGE_UNKNOWN;
    DoDestroy();
}
