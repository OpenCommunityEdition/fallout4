#pragma once
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/base/types/hkhandle.h"
#include "havok/physics/physics/dynamics/constraint/hknpconstraint.h"

class hknpConstraint;
class hknpWorld;
class hkpSolverResults;
struct hkContainerHeapAllocator;
struct hknpConstraintIdDiscriminant;
struct hknpImmediateConstraintIdDiscriminant;
struct hknpIslandIdDiscriminant;
struct hknpSolverIdDiscriminant;
template <class T, T U, class V> struct hkHandle;
namespace hkTrait { template <bool B> struct TraitBool; }
namespace hknpConstraintAtomSolverSetup { struct ConstraintGroup; struct ConstraintState; struct ConstraintStates; }

class hknpJacobianHeaderSchema {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hknpJacobianHeaderSchema);
    void initHeader(hkpSolverResults *sr, int solverResultStriding, hknpConstraint *constraint);
private:
    unsigned char m_typeLittleEndian;
public:
    unsigned char m_solverResultStriding;
    hkFlags<hknpConstraint::FlagsEnum, unsigned char> m_flags;
private:
    unsigned char m_typeBigEndian;
public:
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_bodyASolverIndex;
    hkHandle<unsigned int, 2147483647, hknpSolverIdDiscriminant> m_bodyBSolverIndex;
    unsigned char m_cellIndexA;
    unsigned char m_cellIndexB;
    unsigned char m_isLinkFlipped;
    unsigned char m_schemaSizeDiv16;
    hkpSolverResults *m_solverResultInMainMemory;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;
    hkHandle<unsigned short, 65535, hknpImmediateConstraintIdDiscriminant> m_immediateConstraintId;
};

namespace hknpConstraintAtomSolverSetup {

struct ConstraintState {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintState);
    char operator==(const hkTrait::TraitBool<1> &) const;
    void setActive(unsigned short linkIndex) {
        m_linkIndex = linkIndex;
        m_islandIndex = 0xFFFF;
    }
    void setInactive(unsigned short islandIndex) {
        m_islandIndex = islandIndex;
        m_linkIndex = 0xFFFF;
    }
    unsigned short m_islandIndex;
    unsigned short m_linkIndex;
    hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId;
};

struct ConstraintStates : public hkArray<hknpConstraintAtomSolverSetup::ConstraintState, hkContainerHeapAllocator> {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintStates);
    ConstraintStates();
    void clearAndDeallocate();
    void init(const hknpWorld *world, const hknpConstraint *constraints, int numConstraints);
    void sortReactivated(hknpWorld *world, const hknpConstraint *constraints, const hkArray<hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant>, hkContainerHeapAllocator> &activatedIslandIds);
    int getFirstReactivatedIndex() const { return m_numActive; }
    int getLastReactivatedIndex() const { return m_numActive + m_numReactivated - 1; }
    int m_numActive;
    int m_numReactivated;
};

struct ConstraintGroup {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintGroup);
    char operator==(const hkTrait::TraitBool<1> &) const;
    int m_firstStateIndex;
    int m_lastStateIndex;
    unsigned int m_cost;
};

struct ConstraintGroups : public hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup, hkContainerHeapAllocator> {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(ConstraintGroups);
    void init(hknpWorld *world, const hknpConstraintAtomSolverSetup::ConstraintStates &states, int firstIndex, int lastIndex, const hknpConstraint *constraints);
};

}  // namespace hknpConstraintAtomSolverSetup
