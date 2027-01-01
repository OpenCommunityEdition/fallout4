#include "havok/behavior/utilities/physics/interface/hkbragdollcontroller.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/container/pointermap/hkmap.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/animation/animation/rig/hkabone.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/driver/ragdoll/hkbragdolldriver.h"
#include "havok/source/behavior/utilities/physics/interface/hkbragdollinterface.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/container/pointermap/hkpointermap.h"

BSIRagdollDriverSingleton::BSIRagdollDriverSingleton() {}

BSIRagdollDriverSingleton::~BSIRagdollDriverSingleton() {}

void hkbRagdollDriver::setRagdollInterface(hkbRagdollInterface *ragdollInterface) {
    if (ragdollInterface)
        ragdollInterface->addReference();
    if (m_ragdollPoweredController) {
        m_ragdollPoweredController->removeReference();
        m_ragdollPoweredController = 0;
    }
    if (m_ragdollRigidBodyController) {
        m_ragdollRigidBodyController->removeReference();
        m_ragdollRigidBodyController = 0;
    }
    m_firstGenerateAfterRigidBodyControllerActive = true;
    m_firstGenerateAfterPoweredControllerActive = true;
    if (m_ragdollInterface) {
        if (m_autoAddRemoveRagdollToWorld && m_ragdollInterface->isInWorld())
            m_ragdollInterface->removeFromWorld();
        discardRagdollPoseWS();
        m_ragdollInterface->removeReference();
        m_ragdollInterface = 0;
    }
    if (ragdollInterface) {
        bool changed = ragdollInterface != m_ragdollInterface;
        m_ragdollInterface = ragdollInterface;
        m_firstGenerateAfterRagdollIsAddedToWorld = true;
        if (changed) {
            m_attachedRigidBodyToIndexMap.clear();
            const hkaSkeleton *skeleton = m_ragdollInterface->getSkeleton();
            m_ragdollInterface->setDisabledRigidBodiesSize(skeleton->m_bones.getSize());
        }
    }
}
