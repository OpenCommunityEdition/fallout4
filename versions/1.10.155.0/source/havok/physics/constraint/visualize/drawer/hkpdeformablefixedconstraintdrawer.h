#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

class hkDebugDisplayHandler;
class hkTransformf;
class hkpDeformableFixedConstraintData;

class hkpDeformableFixedConstraintDrawer : public hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpDeformableFixedConstraintDrawer);
    void drawConstraint(const hkpDeformableFixedConstraintData *, const hkTransformf &, const hkTransformf &, hkDebugDisplayHandler *, int, int);
};
