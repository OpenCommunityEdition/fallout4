#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class BSPathingSolution;
class PathingRequestFly;
class PathingRequestFlyAction;
class PathingRequestFlyHover;
class PathingRequestFlyLand;
class PathingRequestFlyOrbit;
class PathingRequestFlyTakeOff;
class TESIdleForm;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace PathBuilderFlight {

class ActionInfo {
public:
    ActionInfo();
    const TESIdleForm * pIdle;  // 0x0
    NiPoint3 Translation;  // 0x8
    NiQuaternion Rotation;  // 0x14
    float fDuration;  // 0x24
    float fAverageSpeed;  // 0x28
};

class ActionPathData {
public:
    ActionPathData();
    NiPoint3 EntryDir;  // 0x0
    NiPoint3 EntryPos;  // 0xc
    NiPoint3 ActionDir;  // 0x18
    NiPoint3 ActionEndPos;  // 0x24
    float fEntryDist;  // 0x30
};

class PathBuilderFlyPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestFly, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

class PathBuilderFlyActionPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestFlyAction, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

class PathBuilderFlyHoverPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestFlyHover, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

class PathBuilderFlyOrbitPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestFlyOrbit, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

class PathBuilderFlyLandPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestFlyLand, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

class PathBuilderFlyTakeOffPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestFlyTakeOff, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

}  // namespace PathBuilderFlight
