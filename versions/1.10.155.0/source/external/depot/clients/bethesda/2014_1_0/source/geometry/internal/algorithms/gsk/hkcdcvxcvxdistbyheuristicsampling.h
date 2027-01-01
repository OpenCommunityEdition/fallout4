#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/algorithms/gsk/hkcdgskimpl.h"
#include "havok/source/geometry/internal/types/hkcdvertex.h"

class hkSimdFloat32;
class hkTransformf;

struct hkcdCvxCvxDistByHeuristicSamplingSample {
    typedef void Shape;
    const hkSimdFloat32 getDistance();
    void init();
    void performSample(const hkcdGskBase::ShapeInterface * shapeInterface, const void * shapeA, const void * shapeB, const hkTransformf & aTb, const hkVector4f & direction);
    hkcdVertex m_vertexAinA;  // 0x0
    hkcdVertex m_vertexBinB;  // 0x10
    hkVector4f m_separatingNormalA;  // 0x20
};
