#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IMovementSetGoal : public IMovementInterface {
public:
    virtual bool SetGoal(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void SetRequestRestrictions(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void SetPath(const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void ClearGoal() = 0;
    virtual void ForceRepath() = 0;
    virtual void ForcePathFailure() = 0;
    IMovementSetGoal() {}
    virtual ~IMovementSetGoal() {}
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
