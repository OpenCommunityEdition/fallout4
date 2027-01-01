#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionlistener.h"

DetectionCollector::DetectionCollector(unsigned int auiFlags) : uiCount(0), uiFlags(auiFlags) {
}

DetectionCollector::~DetectionCollector() {}

bool DetectionCollector::CheckFinished() {
    return KnowledgeArray.QSize() == uiCount || (QFlag(DETECTED) && QFlag(CHECK_DETECTED));
}

void DetectionCollector::Finish() {
    uiFlags |= FINISHED;
    DetectionFinished();
}

void DetectionCollector::DetectionListenerAdded(ActorKnowledge *apActorKnowledge) {
    ++uiCount;
}
