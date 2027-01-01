#pragma once
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"

class hknpConstraint;
class hknpConstraintManager;
class hknpWorld;
struct hknpConstraintIdDiscriminant;

class hknpConstraintManager {
public:
    class Iterator {
    public:
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Iterator);
        Iterator(const hknpConstraintManager &);
        void next();
        bool isValid() const { return m_index != 0x7FFFFFFF; }
        hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> getConstraintId() const;
        const hknpConstraint &getConstraint() const;
    private:
        const hknpConstraint *m_constraints;
        const unsigned int m_numConstraints;
        unsigned int m_index;
    };
    struct ConstraintOps {
        // The body ids of a constraint that is not used: the first is invalid, the second is the next one in the free list.
        static void invalidate(hknpConstraint &constraint) { constraint.m_bodyIdA = hknpBodyId(hknpBodyId::INVALID); }
        static void setNextId(hknpConstraint &constraint, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) { constraint.m_bodyIdB = hknpBodyId(id.value()); }
        static hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> getNextId(const hknpConstraint &constraint) { return hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>(constraint.m_bodyIdB.value()); }
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpConstraintManager);
    hknpConstraintManager(hknpWorld *, hknpConstraint *, unsigned int);
    ~hknpConstraintManager();
    unsigned int getCapacity() const { return m_capacity; }
    const hknpConstraint *getConstraintBuffer() const;
    hknpConstraint *accessConstraintBuffer() { return m_constraintBuffer; }
    bool isFull() const;
    hkBool relocateConstraintBuffer(hknpConstraint *, unsigned int);
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> allocateConstraint();
    void destroyConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id);
    int freeDestroyedConstraintIds();
    unsigned int getNumAllocatedConstraints() const { return m_numAllocatedConstraints; }
    Iterator getConstraintIterator() const;
    bool isConstraintValid(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) const;
    const hknpConstraint &getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) const;
    hknpConstraint &accessConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id);
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> getPeakConstraintId() const;
    void rebuildFreeList();
    void checkConsistency() const;
protected:
    hknpWorld *m_world;
    hknpConstraint *m_constraintBuffer;
    unsigned int m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_peakConstraintId;
};

#include "havok/physics/physics/dynamics/constraint/hknpconstraintmanager.inl"
