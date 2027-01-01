#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "game/ai/detection/actorknowledge.h"
#include "game/ai/detection/detectionmanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

extern DetectionManager *pDetectionManager;

bool ActorKnowledgeCompare::operator()(const NiPointer<ActorKnowledge> &arElement1, const NiPointer<ActorKnowledge> &arElement2) {
    return arElement1->QDetectionQueuedTimeStamp() > arElement2->QDetectionQueuedTimeStamp();
}

void DetectionManager::Create() {
    AutoMemContext tempMemContext(MC_GAME_SYSTEM, false, __FILE__, __LINE__);
    DetectionManager *object = new DetectionManager;
    pDetectionManager = object;
}
