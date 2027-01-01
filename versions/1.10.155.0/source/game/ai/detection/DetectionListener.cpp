#include "game/ai/detection/detectionlistener.h"

void DetectionCollector::Finish() {
    uiFlags |= FINISHED;
    DetectionFinished();
}
