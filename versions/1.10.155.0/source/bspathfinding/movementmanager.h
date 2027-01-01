#pragma once
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementselectidle.h"
#include "bssystem/bstsmartpointer.h"

class BSFixedString;
class BSPathingSolution;
class IMovementPlayIdleResult;
class MovementArbitrationAverageFloat;
class MovementArbitrationMaxWeightParameters;
class MovementArbitrationMaxWeightPoint;
class MovementArbitrationVectorAdd;
class MovementManager;
class MovementMessageBlocked;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class MovementManager : public BSTSingletonExplicit<MovementManager> {
public:
    MovementManager();
    ~MovementManager();
    static const BSFixedString CurrentMovementStateInterfaceName;
    BSTSmartPointer<MovementArbitrationVectorAdd, BSTSmartPointerIntrusiveRefCount> spVectorAdd;  // 0x0
    BSTSmartPointer<MovementArbitrationAverageFloat, BSTSmartPointerIntrusiveRefCount> spFloatAverage;  // 0x8
    BSTSmartPointer<MovementArbitrationMaxWeightPoint, BSTSmartPointerIntrusiveRefCount> spVectorMaxWeight;  // 0x10
    BSTSmartPointer<MovementArbitrationMaxWeightParameters, BSTSmartPointerIntrusiveRefCount> spParametersMaxWeight;  // 0x18
    BSTSmartPointer<MovementMessageBlocked, BSTSmartPointerIntrusiveRefCount> spMovementBlockedMessage;  // 0x20
    BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> spNullPlayIdleResult;  // 0x28
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spEmptySolution;  // 0x30
};
