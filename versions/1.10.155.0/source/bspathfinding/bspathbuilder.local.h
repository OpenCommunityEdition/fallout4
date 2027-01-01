#pragma once
#include "bspathfinding/bspathfind.h"

class BSPathingRequest;
class BSPathingSolution;
struct BSFastNavmeshEdgeHandle;
struct BSNavmeshFlagFilters;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace `anonymous-namespace' {

class PathBuilderBSPathingRequest {
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const;
};

struct CheckLineOfSightTriangleFlagFiltersAdapter : public BSPathing::CheckLineOfSightFilter {
private:
    CheckLineOfSightTriangleFlagFiltersAdapter(const `anonymous-namespace'::CheckLineOfSightTriangleFlagFiltersAdapter &);
public:
    CheckLineOfSightTriangleFlagFiltersAdapter(const BSNavmeshFlagFilters &);
    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &);
private:
    const `anonymous-namespace'::CheckLineOfSightTriangleFlagFiltersAdapter & operator=(const `anonymous-namespace'::CheckLineOfSightTriangleFlagFiltersAdapter &);
    const BSNavmeshFlagFilters & rFlagFilters;  // 0x8
};

}  // namespace `anonymous-namespace'
