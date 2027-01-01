#pragma once

class BSPathingSolution;
class PathingRequestOptimalLocation;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace PathBuilderOptimalLocation {

class PathBuilderOptimalLocationPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestOptimalLocation, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

}  // namespace PathBuilderOptimalLocation
