#pragma once
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstpriorityqueue.h"
#ifdef BETAVERSION
#include "game/ai/detection/detectiondefs.h"
#endif

class AITimeStamp;
class Actor;
class ActorKnowledge;
class ActorKnowledgeCompare;
class BSShadowLight;
class BSTArrayHeapAllocator;
class DetectionState;
class NiPoint3;
template <class T, class U> class BSTDefaultBinaryHeap;
template <class T> class NiPointer;

class ActorKnowledgeCompare {
public:
    bool operator()(const NiPointer<ActorKnowledge> & arElement1, const NiPointer<ActorKnowledge> & arElement2);
};

class DetectionManager {
public:
    static void Create();
    static void Destroy();
protected:
    void RunDetection(ActorKnowledge * apActorKnowledge);
public:
    void RunDetection();
    void Clear();
    bool CheckLightVisibility(BSShadowLight * apLight, Actor * apActor, const NiPoint3 & arLocation);
protected:
    DetectionManager();
    bool CanRunDetection(Actor & arActor, Actor & arTarget) const;
    void QueueDetectionRequest(ActorKnowledge * apActorKnowledge, AITimeStamp afTimeStamp);
#ifdef BETAVERSION
public:
    DetectionFormulaData DetectionStats;  // 0x0
protected:
#endif
    BSTPriorityQueue<NiPointer<ActorKnowledge>, ActorKnowledgeCompare, BSTDefaultBinaryHeap> DetectionQueue;  // 0x0
    BSSpinLock DetectionQueueLock;  // 0x18
    BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator> UpdatedDetectionStates;  // 0x20
    BSTArray<NiPointer<DetectionState>, BSTArrayHeapAllocator> DetectionStateCache;  // 0x38
};
