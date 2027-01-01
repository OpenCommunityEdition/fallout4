#pragma once
#include "bscore/bstarray.h"
#include "sdk/directx/include/d3dx9math.h"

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
    NiNode * GenerateSplineGeom(int, float, bool, bool);
    BSTArray<NiPoint3, BSTArrayHeapAllocator> ControlPoints;  // 0x0
private:
    SPLINE_TYPE eSplineType;  // 0x18
    D3DXMATRIX fBasisMatrix;  // 0x1c
};
