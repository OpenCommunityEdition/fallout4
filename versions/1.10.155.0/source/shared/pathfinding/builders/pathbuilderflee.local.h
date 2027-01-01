#pragma once

class BSPathingSolution;
class PathingRequestFlee;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace PathBuilderFlee {

class PathBuilderFleePath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestFlee, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

}  // namespace PathBuilderFlee
