#pragma once

class BSPathingSolution;
class PathingRequestLOS;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace PathBuilderLOS {

class PathBuilderLOSPath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

}  // namespace PathBuilderLOS
