#include "bscore/bsassert.h"
#include "bsmain/xinisetting.h"
#include "bssystemutilities/bssavedatasystemutility.h"
#include "bssystemutilities/bssavedatasystemutilityfile.h"
#include "gamebryo/corelibs/nisystem/nifile.h"

#undef BS_FILE
#define BS_FILE "BSSaveDataSystemUtility.cpp"

SettingT<INISettingCollection> iWarningMinimumDiskSpaceSize("iWarningMinimumDiskSpaceSize:SaveGame", 26214400);

BSSaveDataSystemUtility::~BSSaveDataSystemUtility() {}

void BSSaveDataSystemUtility::Initialize() {
    Destroy();
}

void BSSaveDataSystemUtility::Destroy() {
    pSaveDataEventCallback = 0;
    pSaveDataFile = 0;
}

bool BSSaveDataSystemUtility::GetCanSave() const {
    return DoGetCanSave();
}

bool BSSaveDataSystemUtility::ValidateUser() {
    return DoValidateUser();
}

bool BSSaveDataSystemUtility::ValidateUserAsync(void (*apfnCallback)(bool)) {
    return DoValidateUserAsync(apfnCallback);
}

unsigned __int64 BSSaveDataSystemUtility::GetFreeSpaceSize() const {
    return DoGetFreeSpaceSize();
}

BSSaveDataSystemUtilityFile *BSSaveDataSystemUtility::CreateUtilFile(const char *apString, NiFile::OpenMode aeOpenMode) {
    BSASSERT(115, false, "Should implement in child class.");
    return 0;
}
