#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/visualize/hkprocesscontext.h"
#include "havok/common/visualize/hkprocessfactory.h"
#include "havok/physics/physics/extensions/viewers/collisionskin/hknpcollisionskinviewer.h"
#include "havok/physics/physics/extensions/viewers/hknpviewer.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.hxx"
#include "havok/source/physics/physics/collide/shape/hknpshape.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldsignals.h"

void hknpCollisionSkinViewer::registerViewer(hkProcessFactory &arProcessFactory) {
    s_tag = arProcessFactory.registerProcess("NP Expanded Shapes", create);
}

hknpCollisionSkinViewer::hknpCollisionSkinViewer(const hkArray<hkProcessContext *, hkContainerHeapAllocator> &arArray) :
                                                 hknpViewer(arArray), m_showPreviousFrameTransform(false) {}

void hknpCollisionSkinViewer::removeWorld(hknpWorld *apHknpWorld) {
    apHknpWorld->m_signals.m_bodyAdded.unsubscribeAll(this);
    apHknpWorld->m_signals.m_bodyRemoved.unsubscribeAll(this);
    apHknpWorld->m_signals.m_bodyShapeChanged.unsubscribeAll(this);
    apHknpWorld->m_signals.m_bodySwitchStaticDynamic.unsubscribeAll(this);
}

void hknpCollisionSkinViewer::worldAddedCallback(hknpWorld *apHknpWorld) {
    addWorld(apHknpWorld);
}

void hknpCollisionSkinViewer::worldRemovedCallback(hknpWorld *apHknpWorld) {
    removeWorld(apHknpWorld);
}

void hknpCollisionSkinViewer::onBodyAddedSignal(hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId) {
    addBody(apHknpWorld, aHknpBodyId);
}

void hknpCollisionSkinViewer::onBodyRemovedSignal(hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId) {
    removeBody(apHknpWorld, aHknpBodyId);
}

void hknpCollisionSkinViewer::onBodyShapeSetSignal(hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId, hkRefPtr<const hknpShape> &arRefPtr) {
    removeBody(apHknpWorld, aHknpBodyId);
    addBody(apHknpWorld, aHknpBodyId);
}

void hknpCollisionSkinViewer::onBodySwitchStaticDynamicSignal(hknpWorld *apHknpWorld, hknpBodyId aHknpBodyId, bool abValue) {
    removeBody(apHknpWorld, aHknpBodyId);
    addBody(apHknpWorld, aHknpBodyId);
}
