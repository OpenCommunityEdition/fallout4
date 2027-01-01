#include <xmmintrin.h>
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/physics/hkstepinfo.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpeventdispatcher.h"
#include "havok/source/physics/physics/dynamics/world/events/hknpevents.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/hknpcharactersurfaceinfo.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbody.h"
#include "havok/source/physics/physics/extensions/charactercontrol/rigidbody/hknpcharacterrigidbodylistener.h"
#include "havok/source/physics/physics/hknptypes.h"

void hknpCharacterRigidBody::onCollisionDetectedForwarder(const hknpEventHandlerInput &arHknpEventHandlerInput,
                                                          const hknpEvent &arHknpEvent) {
    onCollisionDetected(arHknpEventHandlerInput, arHknpEvent);
}

void hknpCharacterRigidBody::setListener(hknpCharacterRigidBodyListener *apHknpCharacterRigidBodyListener) {
    m_listener = apHknpCharacterRigidBodyListener;
}

void hknpCharacterRigidBody::onPostSolveSignal(hknpWorld *apHknpWorld) {
    if (m_listener)
        m_listener->onPostSolve(this);
}

hknpCharacterSurfaceInfo::SupportedState hknpCharacterRigidBody::findSupportingContacts(const hkStepInfo &arStepInfo,
                                                                                        hkArray<int, hkContainerHeapAllocator> &arArray) const {
    return findSupportingContacts(arStepInfo, arArray, m_manifold);
}

void hknpCharacterRigidBody::getGround(const hkArray<int, hkContainerHeapAllocator> &arArray,
                                       hknpCharacterSurfaceInfo &arHknpCharacterSurfaceInfo) const {
    getGround(arArray, arHknpCharacterSurfaceInfo, m_manifold);
}

void hknpCharacterRigidBody::setTransform(const hkTransformf &arTransformf) {
    m_world->setBodyTransform(m_bodyId, arTransformf, hknpActivationBehavior::ACTIVATE);
}

void hknpCharacterRigidBody::setLinearAccelerationToMassModifier(const hkVector4f &arVector4f) {
    m_acceleration = arVector4f;
}
