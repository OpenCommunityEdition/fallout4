#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

class hkDebugDisplayHandler;
class hkTransformf;
class hkpHingeConstraintData;

class hkpHingeDrawer : public hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpHingeDrawer);
    void drawConstraint(const hkpHingeConstraintData *, const hkTransformf &, const hkTransformf &, hkDebugDisplayHandler *, int, int);
};
