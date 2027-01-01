#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectiondefs.h"

extern float fPriorityThresholds[6][2];

float ActorKnowledge::CalculatePriorityMinThreshold(DETECTION_PRIORITY aePriority) {
    return fPriorityThresholds[aePriority][0];
}

float ActorKnowledge::CalculatePriorityMaxThreshold(DETECTION_PRIORITY aePriority) {
    return fPriorityThresholds[aePriority][1];
}

void ActorKnowledge::CalculatePriorityThresholds(DETECTION_PRIORITY aePriority, float &arMinThreshold, float &arMaxThreshold) {
    arMinThreshold = fPriorityThresholds[aePriority][0];
    arMaxThreshold = fPriorityThresholds[aePriority][1];
}
