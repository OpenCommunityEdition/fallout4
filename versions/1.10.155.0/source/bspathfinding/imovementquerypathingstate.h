#pragma once
#include "bspathfinding/imovementinterface.h"

class BSFixedString;
class BSPathingRequest;
class BSPathingSolution;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

class IMovementQueryPathingState : public IMovementInterface {
public:
    enum REQUEST_QUERY_RESULT {
        REQUEST_QUERY_FALSE,
        REQUEST_QUERY_TRUE,
        REQUEST_QUERY_DONT_KNOW,
    };
    enum PATHING_STATE {
        PATHING_STATE_IDLE,
        PATHING_STATE_BUILDING,
        PATHING_STATE_PROCESSING,
        PATHING_STATE_COMPLETE,
        PATHING_STATE_COUNT,
    };
    enum REQUEST_STATE {
        REQUEST_STATE_INTERRUPTED = -1,
        REQUEST_STATE_FAILED,
        REQUEST_STATE_BUILDING,
        REQUEST_STATE_PROCESSING,
        REQUEST_STATE_COMPLETE,
        REQUEST_STATE_COUNT,
    };
    virtual bool GetCurrentRequest(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool GetCurrentPath(BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT DidRequestComplete(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT DidRequestFail(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT IsRequestProcessing(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual IMovementQueryPathingState::REQUEST_QUERY_RESULT IsRequestBuilding(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual IMovementQueryPathingState::PATHING_STATE GetCurrentPathingState() const = 0;
    virtual IMovementQueryPathingState::REQUEST_STATE GetRequestState(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &) const = 0;
    virtual bool DidPathingFail() const = 0;
    virtual bool IsPathingComplete() const = 0;
    virtual bool IsPathing() const = 0;
    virtual bool IsPathValid() const = 0;
    virtual bool IsWaitingOnPath() const = 0;
    IMovementQueryPathingState() {}
    virtual ~IMovementQueryPathingState() {}
    static const BSFixedString & QClassType() { return TypeString; }
    static const BSFixedString TypeString;
};
