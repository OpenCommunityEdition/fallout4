#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"

class hknpConstraint;
class hknpWorld;
struct hkContainerHeapAllocator;
struct hknpConstraintIdDiscriminant;
template <class T, int U, class V> struct hkHandle;

class hknpEaseConstraintsAction : public hknpArrayAction {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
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
    float m_duration;  // 0x28
    float m_timePassed;  // 0x2c
    hkArray<hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>, hkContainerHeapAllocator> m_constraintIds;  // 0x30
    hkArray<float, hkContainerHeapAllocator> m_originalLimits;  // 0x40
};
