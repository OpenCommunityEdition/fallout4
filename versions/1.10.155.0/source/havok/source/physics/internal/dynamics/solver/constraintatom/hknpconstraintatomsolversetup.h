#pragma once
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/constraint/hknpconstraint.h"

class hknpConstraint;
class hknpWorld;
class hkpSolverResults;
struct hkContainerHeapAllocator;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;
struct hknpIslandIdDiscriminant;
struct hknpSolverIdDiscriminant;
template <class T, int U, class V> struct hkHandle;
namespace hkTrait { template <int T> struct TraitBool; }
namespace hknpConstraintAtomSolverSetup { struct ConstraintGroup; struct ConstraintState; struct ConstraintStates; }

class hknpJacobianHeaderSchema {
public:
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void initHeader(hkpSolverResults * sr, int solverResultStriding, hknpConstraint * constraint);
private:
    unsigned char m_typeLittleEndian;  // 0x0
public:
    unsigned char m_solverResultStriding;  // 0x1
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;  // 0x2
private:
    unsigned char m_typeBigEndian;  // 0x3
public:
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_bodyASolverIndex;  // 0x4
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_bodyBSolverIndex;  // 0x8
    unsigned char m_cellIndexA;  // 0xc
    unsigned char m_cellIndexB;  // 0xd
    unsigned char m_isLinkFlipped;  // 0xe
    unsigned char m_schemaSizeDiv16;  // 0xf
    hkpSolverResults * m_solverResultInMainMemory;  // 0x10
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;  // 0x18
    hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> m_immediateConstraintId;  // 0x1c
};

namespace hknpConstraintAtomSolverSetup {

struct ConstraintState {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    void setActive(unsigned short linkIndex);
    void setInactive(unsigned short islandIndex);
    unsigned short m_islandIndex;  // 0x0
    unsigned short m_linkIndex;  // 0x2
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;  // 0x4
};

struct ConstraintStates : public hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerHeapAllocator> {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    ConstraintStates();
    void clearAndDeallocate();
    void init(const hknpWorld * world, const hknpConstraint * constraints, int numConstraints);
    void sortReactivated(hknpWorld * world, const hknpConstraint * constraints, const hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator> & activatedIslandIds);
    int getFirstReactivatedIndex() const;
    int getLastReactivatedIndex() const;
    int m_numActive;  // 0x10
    int m_numReactivated;  // 0x14
};

struct ConstraintGroup {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    char operator==(const hkTrait::TraitBool<1> &) const;
    int m_firstStateIndex;  // 0x0
    int m_lastStateIndex;  // 0x4
    unsigned int m_cost;  // 0x8
};

struct ConstraintGroups : public hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup, hkContainerHeapAllocator> {
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    void init(hknpWorld * world, const hknpConstraintAtomSolverSetup::ConstraintStates & states, int firstIndex, int lastIndex, const hknpConstraint * constraints);
};

}  // namespace hknpConstraintAtomSolverSetup
