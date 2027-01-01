#pragma once
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"

class hknpConstraint;
class hknpConstraintManager;
class hknpWorld;
struct hknpConstraintIdDiscriminant;

class hknpConstraintManager {
public:
    class Iterator {
    public:
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        Iterator(const hknpConstraintManager &);
        void next();
        bool isValid() const;
        hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> getConstraintId() const;
        const hknpConstraint & getConstraint() const;
    private:
        const hknpConstraint * m_constraints;  // 0x0
        const unsigned int m_numConstraints;  // 0x8
        unsigned int m_index;  // 0xc
    };
    struct ConstraintOps {
        static void invalidate(hknpConstraint &);
        static void setNextId(hknpConstraint &, hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
        static hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> getNextId(const hknpConstraint &);
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hknpConstraintManager(hknpWorld *, hknpConstraint *, unsigned int);
    ~hknpConstraintManager();
    unsigned int getCapacity() const;
    const hknpConstraint * getConstraintBuffer() const;
    hknpConstraint * accessConstraintBuffer();
    bool isFull() const;
    hkBool relocateConstraintBuffer(hknpConstraint *, unsigned int);
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> allocateConstraint();
    void destroyConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    int freeDestroyedConstraintIds();
    unsigned int getNumAllocatedConstraints() const;
    hknpConstraintManager::Iterator getConstraintIterator() const;
    bool isConstraintValid(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) const;
    const hknpConstraint & getConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> id) const;
    hknpConstraint & accessConstraint(hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant>);
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> getPeakConstraintId() const;
    void rebuildFreeList();
    void checkConsistency() const;
protected:
    hknpWorld * m_world;  // 0x0
    hknpConstraint * m_constraintBuffer;  // 0x8
    unsigned int m_capacity;  // 0x10
    hkBool m_constraintBufferIsUserOwned;  // 0x14
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_firstDestroyedConstraintId;  // 0x18
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_firstFreeConstraintId;  // 0x1c
    unsigned int m_numAllocatedConstraints;  // 0x20
    unsigned int m_numDestroyedConstraints;  // 0x24
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_peakConstraintId;  // 0x28
};
