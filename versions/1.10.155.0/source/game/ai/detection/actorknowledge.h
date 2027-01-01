#pragma once
#include <float.h>
#include <float.h>
#include <float.h>
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bsmain/bspointerhandle.h"
#include "game/ai/aitimer.h"
#include "game/ai/detection/detectiondefs.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/sharedenums.h"

class Actor;
class ActorKnowledge;
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSTArrayHeapAllocator;
class DetectionListener;
class DetectionState;
class IDebugText;
template <int T, int U> class BSUntypedPointerHandle;

class ActorKnowledge : public NiRefObject {
public:
    enum FLAGS {
        INVALID = 1,
        STANDARD_LISTENER,
        SHOULD_ATTACK_TARGET = 4,
    };
    ActorKnowledge(Actor * apOwner, Actor * apTarget);
    ActorKnowledge();
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QOwner() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QTarget() const;
    FIGHT_REACTION GetFightReaction();
    void ClearFightReaction();
    AITimeStamp QShouldAttackTargetTimeStamp() const;
    bool QShouldAttackTarget() const { return (iFlags >> 2) & 1; }
    void SetShouldAttackTarget(bool abValue);
    float GetDamagePerSecond();
    void ClearDamagePerSecond() { fDamagePerSecond = -FLT_MAX; }
    const NiPointer<DetectionState> & QDetectionState() const { return spDetectionState; }
    void AddDetectionListener(DetectionListener * apListener, DETECTION_PRIORITY aePriority);
    void RemoveDetectionListener(DetectionListener * apListener);
    DetectionState * RequestDetectionState(DETECTION_PRIORITY aePriority);
    AITimeStamp QDetectionQueuedTimeStamp();
    static void UpdateQueuedDetectionListeners();
    bool CheckUpdateDetectionState() const;
    void UpdateDetectionState(DetectionState * apState);
    void SetDetectionState(DetectionState * apState);
    void ClearDetectionState();
    bool QFlag(ActorKnowledge::FLAGS aeFlag) const { return (iFlags & aeFlag) != 0; }
    void SetFlag(ActorKnowledge::FLAGS aeFlag, bool abValue);
    unsigned int QDetectionListenerCount();
    bool IsQueued() const;
    bool IsValid() const;
    void SaveGame(BGSSaveFormBuffer * apSaveGameBuffer);
    void LoadGame(BGSLoadFormBuffer * apLoadGameBuffer);
    void InitLoadGame(BGSLoadFormBuffer *);
    void ForceAddDetectionListener(DetectionListener * apListener);
    void DisplayDebugText(IDebugText * apDebugText) const;
protected:
    void SetDetectionQueuedTimeStamp(float afTimeStamp);
    void UpdateDetectionListeners();
    void QueueDetectionRequest(AITimeStamp aePriority);
    void QueueDetectionRequest(DETECTION_PRIORITY aePriority);
    float CalculatePriorityMinThreshold(DETECTION_PRIORITY aePriority);
    float CalculatePriorityMaxThreshold(DETECTION_PRIORITY aePriority);
    void CalculatePriorityThresholds(DETECTION_PRIORITY aePriority, float & arMinThreshold, float & arMaxThreshold);
    FIGHT_REACTION CalculateFightReaction();
    float CalculateDamagePerSecond();
    static void QueueDetectionListenerUpdate(ActorKnowledge * apKnowledge);
    static BSSpinLock QueuedDetectionListenerLock;
    static BSTArray<NiPointer<ActorKnowledge>, BSTArrayHeapAllocator> QueuedDetectionListenerArray;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hOwner;  // 0x10
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;  // 0x14
    FIGHT_REACTION eFactionFightReaction;  // 0x18
    AITimeStamp fShouldAttackTargetTimeStamp;  // 0x1c
    float fDamagePerSecond;  // 0x20
    NiPointer<DetectionState> spDetectionState;  // 0x28
    BSTArray<NiPointer<DetectionListener>, BSTArrayHeapAllocator> ListenerArray;  // 0x30
    int iFlags;  // 0x48
    AITimeStamp fDetectionQueuedTimeStamp;  // 0x4c
    BSSpinLock Lock;  // 0x50
};
