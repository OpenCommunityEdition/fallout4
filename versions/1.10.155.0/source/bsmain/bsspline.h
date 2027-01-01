#pragma once
#include "bscore/bstarray.h"
#include "sdk/directx/include/d3dx9math.h"
#undef small // rpcndr.h defines it, Havok has variables of this name

class BSTArrayHeapAllocator;
class NiNode;
class NiPoint3;

enum SPLINE_TYPE {
    SPLINE_TYPE_BEZIER,
    SPLINE_TYPE_HERMITE,
    SPLINE_TYPE_CATMULLROM,
    SPLINE_TYPE_BSPLINE,
    SPLINE_TYPE_COUNT,
};

class BSSpline {
public:
    BSSpline(SPLINE_TYPE aeSplineType);
    BSSpline();
    ~BSSpline();
    void AddControlPoint(const NiPoint3 &);
    void RemoveLastControlPoint();
    int GetControlPointCount();
    NiNode *GenerateSplineGeom(int, float, bool, bool);
    BSTArray<NiPoint3, BSTArrayHeapAllocator> ControlPoints;
private:
    SPLINE_TYPE eSplineType;
    D3DXMATRIX fBasisMatrix;
};
