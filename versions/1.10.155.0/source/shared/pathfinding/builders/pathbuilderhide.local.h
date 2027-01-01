#pragma once

class BSPathingSolution;
class PathingRequestHide;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace PathBuilderHide {

class PathBuilderHidePath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestHide, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

}  // namespace PathBuilderHide
