#pragma once
#include "bscore/bstarray.h"

class BSMultiBoundAABB;
class BSTArrayHeapAllocator;
class NiPoint3;
template <class T> class BSTArrayIterator;
template <class T> class NiPointer;

namespace `anonymous-namespace' {

struct SubBound {
    SubBound(NiPoint3 &);
    SubBound();
    bool AddPoint(NiPoint3 &);
    void Merge(`anonymous-namespace'::SubBound &);
    bool Contains(const NiPoint3 &) const;
    bool Intersects(const `anonymous-namespace'::SubBound &) const;
    BSMultiBoundAABB * CreateMultiBound(const float) const;
private:
    float fXMin;  // 0x0
    float fYMin;  // 0x4
    float fXMax;  // 0x8
    float fYMax;  // 0xc
};

class BoundBuilder {
public:
    BoundBuilder();
    void Coalesce(BSTArrayIterator<SubBound> &);
    void AddPoint(NiPoint3 &);
    void GetMultiBounds(BSTArray<NiPointer<BSMultiBoundAABB>, BSTArrayHeapAllocator> &, const float) const;
private:
    BSTArray<SubBound, BSTArrayHeapAllocator> rBoundsA;  // 0x0
};

}  // namespace `anonymous-namespace'
