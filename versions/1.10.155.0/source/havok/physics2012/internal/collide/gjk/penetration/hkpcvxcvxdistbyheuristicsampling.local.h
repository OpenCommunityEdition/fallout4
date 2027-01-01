#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/geometry/internal/types/hkcdvertex.h"

class hkSimdFloat32;

struct hkpCvxCvxDistByHeuristicSamplingSample {
    const hkSimdFloat32 getDistance() const;
    hkcdVertex m_vertexAinA;
    hkcdVertex m_vertexBinB;
    hkVector4f m_separatingNormalA;
};
