#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics2012/dynamics/action/hkparrayaction.h"
#include "havok/physics2012/utilities/constraint/bilateral/hkpconstraintutils.h"

class hkBool;
class hkStepInfo;
class hkpAction;
class hkpConstraintInstance;
class hkpEntity;
class hkpPhantom;
struct hkContainerHeapAllocator;

class hkpEaseConstraintsAction : public hkpArrayAction {
public:
    struct CollectSupportedConstraints : public hkpConstraintUtils::CollectConstraintsFilter {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(CollectSupportedConstraints);
        virtual hkBool collectConstraint(hkpConstraintInstance *);
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpEaseConstraintsAction);
    hkpEaseConstraintsAction(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, unsigned __int64);
    virtual ~hkpEaseConstraintsAction();
    void loosenConstraints();
    void restoreConstraints(float);
    virtual void applyAction(const hkStepInfo &);
    virtual hkpAction *clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &, const hkArray<hkpPhantom *, hkContainerHeapAllocator> &) const;
    float getDuration() const;
protected:
    static void _saveLimits(hkArray<float, hkContainerHeapAllocator> &, const hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &);
    static void _restoreLimits(const hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &);
    static void _loosenConstraints(const hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &);
    static int _partiallyRestoreConstraint(hkpConstraintInstance *, float *, float);
    float m_duration;
    float m_timePassed;
    hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> m_originalConstraints;
    hkArray<float, hkContainerHeapAllocator> m_originalLimits;
};
