#pragma once

class BSPathingSolution;
class PathingRequest;
class PathingRequestRotate;
class PathingRequestStopMoving;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace {

class PathBuilderPathingRequest {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequest, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const;
};

class PathBuilderStopMovingPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestStopMoving, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const;
};

class PathBuilderRotatePath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestRotate, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const;
};

}  // namespace
