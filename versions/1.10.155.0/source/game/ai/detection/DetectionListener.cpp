#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"

DetectionCollector::~DetectionCollector() {}

void DetectionCollector::Finish() {
    uiFlags |= FINISHED;
    DetectionFinished();
}

void DetectionCollector::DetectionListenerAdded(ActorKnowledge *apActorKnowledge) {
    ++uiCount;
}
