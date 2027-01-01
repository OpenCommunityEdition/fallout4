#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/detection/detectionmanager.h"

extern DetectionManager *pDetectionManager;

void DetectionManager::Create() {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, false, __FILE__, __LINE__);
    DetectionManager *object = new DetectionManager;
    pDetectionManager = object;
}
