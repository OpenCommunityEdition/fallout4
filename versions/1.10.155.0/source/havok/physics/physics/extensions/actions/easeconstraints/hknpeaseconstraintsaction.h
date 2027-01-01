#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/physics/physics/extensions/actions/hknpaction.h"

class hknpConstraint;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpConstraintIdDiscriminant;
template <class T, int U, class V> struct hkHandle;

class hknpEaseConstraintsAction : public hknpArrayAction {
public:
    HK_DECLARE_CLASS_ALLOCATOR(hknpEaseConstraintsAction);
    hknpEaseConstraintsAction(const hknpWorld *, const hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> *, int);
    void loosenConstraints(const hknpWorld &);
    void restoreConstraints(const hknpWorld &, float);
    float getDuration() const;
    virtual hknpAction::Result applyAction(hknpWorld *, float);
protected:
    static void _saveLimits(hkArray<float, hkContainerHeapAllocator> &, const hknpConstraint &);
    static void _restoreLimits(const hknpWorld &, const hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> &, const hkArray<float, hkContainerHeapAllocator> &);
    static void _loosenConstraints(const hknpWorld &, const hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> &);
    static int _partiallyRestoreConstraint(const hknpConstraint &, float *, float);
    float m_duration;
    float m_timePassed;
    hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> m_constraintIds;
    hkArray<float, hkContainerHeapAllocator> m_originalLimits;
};
