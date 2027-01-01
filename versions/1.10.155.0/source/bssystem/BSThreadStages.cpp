#include "bssystem/bsthreadstages.h"

extern __declspec(thread) unsigned int uiThreadStageIndex;

void BSThreadStagesManager::SetLocalStageIndex(unsigned int auiIndex) {
    uiThreadStageIndex = auiIndex;
}

unsigned int BSThreadStagesManager::QLocalStageIndex() {
    return uiThreadStageIndex;
}
