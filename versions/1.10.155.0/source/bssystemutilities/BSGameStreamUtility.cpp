#include "bssystemutilities/bsgamestreamutility.h"

BSGameStreamUtility::~BSGameStreamUtility() {}

void BSGameStreamUtility::doInitialize(bool aSkipStreamInstall, bool aFakeInstallEnabled, unsigned int aFakeInstallETA,
                                       unsigned int aFirstChunkId, unsigned int aLastChunkId, bool aSetHighInstallPriority,
                                       bool aEmulationMode) {
    SkipStreamInstall = aSkipStreamInstall;
    FirstChunkId = aFirstChunkId;
    LastChunkId = aLastChunkId;
    HighPriorityInstallation = aSetHighInstallPriority;
    EmulationMode = aEmulationMode;
}

void BSGameStreamUtility::doDestroy() {}

bool BSGameStreamUtility::IsChunkInstalled(unsigned int aChunkId) {
    return true;
}

float BSGameStreamUtility::doGetInstallProgress() {
    return 1.0f;
}
