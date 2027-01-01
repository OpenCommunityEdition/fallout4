#pragma once
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"

struct hk4dGskCollideMatrices {
    hkTransformf m_wTa;
    hkTransformf m_wTb;
    hkTransformf m_aTb;
    hkVector4f m_plane;
    hkVector4f m_pointOnPlane;
    hkVector4f m_linearVel;
    hkVector4f m_angularVel[2];
    hkVector4f m_massCenterAinA;
    hkVector4f m_massCenterBinA;
};
