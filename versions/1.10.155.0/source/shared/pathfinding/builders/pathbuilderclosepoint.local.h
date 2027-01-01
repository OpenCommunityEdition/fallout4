#pragma once

class BSPathingSolution;
class PathingRequestClosePoint;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

class PathBuilderClosePointPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestClosePoint, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const;
};

}  // namespace `anonymous-namespace'
