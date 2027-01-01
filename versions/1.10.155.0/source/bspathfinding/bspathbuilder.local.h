#pragma once
#include "bspathfinding/bspathfind.h"

class BSPathingRequest;
class BSPathingSolution;
struct BSFastNavmeshEdgeHandle;
struct BSNavmeshFlagFilters;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

namespace {

class PathBuilderBSPathingRequest {
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> &, BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> &) const;
};

struct CheckLineOfSightTriangleFlagFiltersAdapter : public BSPathing::CheckLineOfSightFilter {
private:
    CheckLineOfSightTriangleFlagFiltersAdapter(const CheckLineOfSightTriangleFlagFiltersAdapter &);
public:
    CheckLineOfSightTriangleFlagFiltersAdapter(const BSNavmeshFlagFilters &);
    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle &, const BSFastNavmeshEdgeHandle &);
private:
    const CheckLineOfSightTriangleFlagFiltersAdapter & operator=(const CheckLineOfSightTriangleFlagFiltersAdapter &);
    const BSNavmeshFlagFilters & rFlagFilters;  // 0x8
};

}  // namespace
