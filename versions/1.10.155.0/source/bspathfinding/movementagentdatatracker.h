#pragma once
#include "bscore/bstsingleton.h"
#include "bspathfinding/imovementpathmanageragent.h"

class BSPathingRequest;
class BSPathingSolution;
class IMovementControllerDataTracker;
class MovementControllerNullDataTracker;
class MovementPathManagerNullTracker;
struct IMovementPathManagerAgent;
struct MovementUpdateDataSmallDelta;
template <class T, class U> class IMovementAgentDataTracker;
template <class T, class U> class MovementAgentNullTracker;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, class U>
class IMovementAgentDataTracker {
public:
    virtual ~IMovementAgentDataTracker() {}
    virtual void TrackAgentData(const T &, const U &) = 0;
private:
    IMovementAgentDataTracker(const IMovementAgentDataTracker<T, U> &);
public:
    IMovementAgentDataTracker() {}
private:
    const IMovementAgentDataTracker<T, U> & operator=(const IMovementAgentDataTracker<T, U> &);
};

template <class T, class U>
class MovementAgentNullTracker : public IMovementAgentDataTracker<T, U>, public BSTSingletonImplicit<MovementAgentNullTracker<T, U> > {
public:
    MovementAgentNullTracker() {}
    virtual ~MovementAgentNullTracker() {}
    virtual void TrackAgentData(const T &, const U &) {}
};

class IMovementControllerDataTracker {
public:
    virtual ~IMovementControllerDataTracker() {}
    virtual void TrackData(const MovementUpdateDataSmallDelta &) = 0;
private:
    IMovementControllerDataTracker(const IMovementControllerDataTracker &);
public:
    IMovementControllerDataTracker() {}
private:
    const IMovementControllerDataTracker & operator=(const IMovementControllerDataTracker &);
};

class MovementControllerNullDataTracker : public IMovementControllerDataTracker, public BSTSingletonImplicit<MovementControllerNullDataTracker> {
public:
    MovementControllerNullDataTracker() {}
    virtual ~MovementControllerNullDataTracker() {}
    virtual void TrackData(const MovementUpdateDataSmallDelta &) {}
};

class IMovementPathManagerDataTracker : public IMovementAgentDataTracker<IMovementPathManagerAgent, MovementPathManagerAgentReturnData::AGENT_RESULT> {
public:
    virtual void TrackPathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) = 0;
    virtual void TrackPathingRequestResult(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) = 0;
    IMovementPathManagerDataTracker() {}
    virtual ~IMovementPathManagerDataTracker() {}
};

class MovementPathManagerNullTracker : public IMovementPathManagerDataTracker, public BSTSingletonImplicit<MovementPathManagerNullTracker> {
public:
    MovementPathManagerNullTracker() {}
    virtual ~MovementPathManagerNullTracker() {}
    virtual void TrackAgentData(const IMovementPathManagerAgent &, const MovementPathManagerAgentReturnData::AGENT_RESULT &) {}
    virtual void TrackPathingRequest(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) {}
    virtual void TrackPathingRequestResult(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) {}
};
