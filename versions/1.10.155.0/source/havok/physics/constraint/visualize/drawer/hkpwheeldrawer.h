#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

class hkDebugDisplayHandler;
class hkTransformf;
class hkpWheelConstraintData;

class hkpWheelDrawer : public hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpWheelDrawer);
    void drawConstraint(const hkpWheelConstraintData *, const hkTransformf &, const hkTransformf &, hkDebugDisplayHandler *, int, int);
};
