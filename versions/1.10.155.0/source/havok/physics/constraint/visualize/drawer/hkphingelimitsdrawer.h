#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaysemicircle.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

class hkDebugDisplayHandler;
class hkTransformf;
class hkpHingeLimitsData;

class hkpHingeLimitsDrawer : public hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpHingeLimitsDrawer);
    void drawConstraint(const hkpHingeLimitsData *, const hkTransformf &, const hkTransformf &, hkDebugDisplayHandler *, int, int);
protected:
    hkDisplaySemiCircle m_angularLimit;
};
