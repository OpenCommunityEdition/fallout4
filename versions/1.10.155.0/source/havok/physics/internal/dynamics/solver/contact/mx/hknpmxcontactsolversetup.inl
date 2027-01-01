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
