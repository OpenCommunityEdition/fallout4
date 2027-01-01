#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

class hkDebugDisplayHandler;
class hkTransformf;
class hkpStiffSpringConstraintData;

class hkpStiffSpringDrawer : public hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpStiffSpringDrawer);
    void drawConstraint(const hkpStiffSpringConstraintData *, const hkTransformf &, const hkTransformf &, hkDebugDisplayHandler *, int, int);
};
