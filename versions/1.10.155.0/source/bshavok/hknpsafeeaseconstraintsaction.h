#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/actions/easeconstraints/hknpeaseconstraintsaction.h"

class hknpBSWorld;
class hknpWorld;
struct hknpConstraintIdDiscriminant;
template <class T, int U, class V> struct hkHandle;

class hknpSafeEaseConstraintsAction : public hknpEaseConstraintsAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpSafeEaseConstraintsAction);
    hknpSafeEaseConstraintsAction(hknpBSWorld *apWorld, const hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *apIds, int apNumConstraintIds);
    virtual ~hknpSafeEaseConstraintsAction();
    void onConstraintDestroyedSignal(hknpWorld *, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
protected:
    hknpBSWorld *pWorld;
};
