#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"

class hkQsTransformf;

class hkbPlaneDockingTarget : public hkbDockingTarget {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbPlaneDockingTarget);
    hkbPlaneDockingTarget(const hkVector4f &);
    virtual void getDockedTransform(const hkQsTransformf &, float, float, hkQsTransformf &);
    hkBool m_active;  // 0x10
    hkVector4f m_plane;  // 0x20
};
