#pragma once
#include "bscore/bstpoint3.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BSGeometryConstructor;
template <class T> class BSTPointDefaultOps;

class BGSLOSQuadGrid : public NiRefObject {
public:
    virtual unsigned short GetQuadIndex(const BSTPoint3<int, BSTPointDefaultOps<int> > &) const = 0;
    virtual unsigned int GetQuadOffset(unsigned short) const = 0;
    virtual void CreateDebugGeometry(BSGeometryConstructor &, unsigned char *, unsigned short) const = 0;
    BGSLOSQuadGrid() : MinCorner(BSTPoint3<int, BSTPointDefaultOps<int> >::ZERO), MaxCorner(BSTPoint3<int, BSTPointDefaultOps<int> >::ZERO) {}
    virtual ~BGSLOSQuadGrid() {}
    const BSTPoint3<int, BSTPointDefaultOps<int> > & QMinCorner() const;
    const BSTPoint3<int, BSTPointDefaultOps<int> > & QMaxCorner() const;
    bool ContainsPoint(const BSTPoint3<int, BSTPointDefaultOps<int> > & arPoint) const;
protected:
    void SetMinCorner(const BSTPoint3<int, BSTPointDefaultOps<int> > & arMinCorner);
    void SetMaxCorner(const BSTPoint3<int, BSTPointDefaultOps<int> > & arMaxCorner);
public:
    static const unsigned int OVERLAPPING_QUAD_FLAG = 0x8000;
protected:
    BSTPoint3<int, BSTPointDefaultOps<int> > MinCorner;  // 0x10
    BSTPoint3<int, BSTPointDefaultOps<int> > MaxCorner;  // 0x1c
};

#include "shared/los/bgslosquadgrid.inl"
