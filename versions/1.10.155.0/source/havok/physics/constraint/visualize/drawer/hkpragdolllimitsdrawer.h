#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaycone.h"
#include "havok/common/visualize/shape/hkdisplayplane.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

class hkDebugDisplayHandler;
class hkTransformf;
class hkpRagdollLimitsData;

class hkpRagdollLimitsDrawer : public hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRagdollLimitsDrawer);
    void drawConstraint(const hkpRagdollLimitsData *, const hkTransformf &, const hkTransformf &, hkDebugDisplayHandler *, int, int);
protected:
    hkDisplayCone m_twistCone;
    hkDisplayCone m_planeCone1;
    hkDisplayCone m_planeCone2;
    hkDisplayPlane m_plane;
};
