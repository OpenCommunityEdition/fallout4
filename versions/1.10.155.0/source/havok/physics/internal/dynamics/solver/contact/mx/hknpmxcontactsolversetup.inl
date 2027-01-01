#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"

namespace `anonymous-namespace' {

struct AngFrictionTempStruct {
    hkVector4f m_friction0cross0;  // 0x0
    hkVector4f m_friction1cross0;  // 0x10
    hkVector4f m_normal0;  // 0x20
    hkVector4f m_friction0cross1;  // 0x30
    hkVector4f m_friction1cross1;  // 0x40
    hkVector4f m_normal1;  // 0x50
};

}  // namespace `anonymous-namespace'
