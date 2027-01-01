#pragma once
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/behavior/behavior/driver/docking/target/hkbdockingtarget.h"

class hkbLineDockingTarget : public hkbDockingTarget {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hkbLineDockingTarget);
    hkbLineDockingTarget();
    virtual void getDockedTransform(const hkQsTransformf &, float, float, hkQsTransformf &);
    hkBool m_active;  // 0x10
    hkBool m_constrainRotation;  // 0x11
    float m_lineParam;  // 0x14
    hkQsTransformf m_endPointA;  // 0x20
    hkQsTransformf m_endPointB;  // 0x50
};
