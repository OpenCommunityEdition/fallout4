#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

namespace {

struct AngFrictionTempStruct {
    hkVector4f m_friction0cross0;
    hkVector4f m_friction1cross0;
    hkVector4f m_normal0;
    hkVector4f m_friction0cross1;
    hkVector4f m_friction1cross1;
    hkVector4f m_normal1;
};

}  // namespace

inline void hknpMxContactSolverSetup::BuildConfig::_resetAvgPoint() {
    m_numPoints = 1;
    m_previousImpulses = 0.0f;
    m_contactAvgPosition.setZero();
    m_M2.setZero();
    m_contactAvgNormal.setZero();
}
