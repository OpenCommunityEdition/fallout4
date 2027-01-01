#pragma once
#include "bscore/bstarray.h"
#include "game/ai/detection/detectiondefs.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class ActorKnowledge;
class BSTArrayHeapAllocator;
template <class T> class NiPointer;

class DetectionListener : public NiRefObject {
public:
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge *) = 0;
    virtual void DetectionListenerAdded(ActorKnowledge *) {}
    virtual void DetectionListenerRemoved(ActorKnowledge *) {}
    virtual ~DetectionListener() {}
};

class DetectionCollector : public DetectionListener {
public:
    enum FLAG {
        STARTED = 1,
        FINISHED,
        DETECTED = 4,
        CHECK_DETECTED = 8,
    };
protected:
    virtual void DetectionFinished() = 0;
public:
    DetectionCollector(unsigned int auiFlags);
    virtual ~DetectionCollector();
    void Start();
    BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> * QActorKnowledgeArray();
    bool QFlag(int auiFlag) const { return (uiFlags & auiFlag) != 0; }

    void SetFlag(int auiFlag, bool abValue) {
        if (abValue)
            uiFlags |= auiFlag;
        else
            uiFlags &= ~auiFlag;
    }
protected:
    bool CheckFinished();
    void Finish();
    virtual DETECTION_PRIORITY DetectionUpdated(ActorKnowledge * apKnowledge);
    virtual void DetectionListenerAdded(ActorKnowledge *);
    BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> KnowledgeArray;  // 0x10
    unsigned int uiCount;  // 0x28
    unsigned int uiFlags;  // 0x2c
};
