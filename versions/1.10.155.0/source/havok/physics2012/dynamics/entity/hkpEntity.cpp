#include "havok/common/base/container/array/hksmallarray.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics2012/dynamics/constraint/hkpconstraintinstance.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/entity/hkpentity.local.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hkSmallArray<hkConstraintInternal> &hkpEntity::getConstraintMastersImpl() const {
    return m_constraintsMaster;
}

hkSmallArray<hkConstraintInternal> &hkpEntity::getConstraintMastersRwImpl() {
    return m_constraintsMaster;
}

const hkArray<hkpConstraintInstance *, hkContainerHeapAllocator> &hkpEntity::getConstraintSlavesImpl() const {
    return m_constraintsSlave;
}

namespace {

cmpLessConstraint::cmpLessConstraint(const hkpEntity *apEntity) : m_thisEntity(apEntity) {}

}  // namespace
