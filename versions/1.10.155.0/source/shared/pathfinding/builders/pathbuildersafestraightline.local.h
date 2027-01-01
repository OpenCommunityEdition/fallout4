#pragma once

class BSPathingSolution;
class PathingRequestSafeStraightLine;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace PathBuilderSafeStraightLine {

class PathBuilderSafeStraightLinePath {
public:
    bool BuildPath(const BSTSmartPointer<PathingRequestSafeStraightLine, BSTSmartPointerIntrusiveRefCount> & aspRequest, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> & aspRetSolution) const;
};

}  // namespace PathBuilderSafeStraightLine
