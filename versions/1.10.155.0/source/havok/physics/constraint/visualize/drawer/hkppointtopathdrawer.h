#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

class hkDebugDisplayHandler;
class hkTransformf;
class hkpPointToPathConstraintData;

class hkpPointToPathDrawer : public hkpConstraintDrawer {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPointToPathDrawer);
    void drawConstraint(const hkpPointToPathConstraintData *, const hkTransformf &, const hkTransformf &, hkDebugDisplayHandler *, int, int);
};
