#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"
#include "havok/physics2012/dynamics/entity/hkpentity.h"
#include "havok/physics2012/dynamics/phantom/hkpphantom.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/physics/hkstepinfo.h"
#include "havok/source/physics2012/dynamics/constraint/chain/hkpconstraintchaininstance.h"
#include "havok/source/physics2012/dynamics/constraint/chain/hkpconstraintchaininstanceaction.h"

void hkpConstraintChainInstanceAction::applyAction(const hkStepInfo &arStepInfo) {}

hkpAction *hkpConstraintChainInstanceAction::clone(const hkArray<hkpEntity *, hkContainerHeapAllocator> &arArray,
                                                   const hkArray<hkpPhantom *, hkContainerHeapAllocator> &arArray2) const {
    return 0;
}

void hkpConstraintChainInstanceAction::entityRemovedCallback(hkpEntity *apEntity) {
    m_constraintInstance->entityRemovedCallback(apEntity);
}
