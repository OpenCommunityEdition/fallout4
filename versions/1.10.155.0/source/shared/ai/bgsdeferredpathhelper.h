#pragma once
#include "bspathfinding/bspathingrequest.h"
#include "bspathfinding/bspathingsolution.h"
#include "bspathfinding/bspathmanager.h"
#include "bssystem/bstsmartpointer.h"

class Actor;
class BSActorPathingMessageQueue;
class BSPathingRequest;
class BSPathingSolution;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class BGSDeferredPathHelper {
public:
    BGSDeferredPathHelper() : bWaitingForPathResult(false) {}
    bool BuildDeferredPath(Actor & arActor, BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> & arspRequest, float afPredictionLookAheadTime, bool abForceBuild);
    bool CheckAndSetDeferredPath(Actor & arActor);
    bool CheckAndReturnDeferredPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspSolution);
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &QRequest() { return spRequest; }
private:
    BSTSmartPointer<BSActorPathingMessageQueue, BSTSmartPointerIntrusiveRefCount> spMessageQueue;  // 0x0
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;  // 0x8
    bool bWaitingForPathResult;  // 0x10
};
