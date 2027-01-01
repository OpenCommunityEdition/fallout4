#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectiondefs.h"
#include "game/ai/detection/detectionstate.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

extern float fPriorityThresholds[6][2];

BSSpinLock ActorKnowledge::QueuedDetectionListenerLock;
BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> ActorKnowledge::QueuedDetectionListenerArray;

void ActorKnowledge::SetDetectionState(DetectionState *apState) {
    spDetectionState = apState;
    if (ListenerArray.QSize() != 0)
        QueueDetectionListenerUpdate(this);
}

void ActorKnowledge::ClearDetectionState() {
    spDetectionState = 0;
}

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
