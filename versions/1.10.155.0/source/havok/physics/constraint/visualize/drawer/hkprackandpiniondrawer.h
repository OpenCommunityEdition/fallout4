#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/visualize/shape/hkdisplaysemicircle.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

class hkDebugDisplayHandler;
class hkTransformf;
class hkpRackAndPinionConstraintData;

class hkpRackAndPinionDrawer : public hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpRackAndPinionDrawer);
    void drawConstraint(const hkpRackAndPinionConstraintData *, const hkTransformf &, const hkTransformf &, hkDebugDisplayHandler *, int, int);
protected:
    hkDisplaySemiCircle m_cogWheel;
};
