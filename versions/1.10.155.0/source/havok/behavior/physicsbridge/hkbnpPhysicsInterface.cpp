#include <windows.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/common/visualize/hkvisualdebugger.h"
#include "havok/source/behavior/physicsbridge/hkbnpphysicsinterface.h"
#include "havok/source/common/base/container/blockstream/allocator/hkblockstreamallocator.h"
#include "havok/source/common/base/thread/criticalsection/hkcriticalsection.h"
#include "havok/source/common/base/thread/pool/hkthreadpool.h"
#include "havok/source/common/base/thread/task/hktaskqueue.h"
#include "havok/source/common/base/types/geometry/localframe/hklocalframe.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/common/base/types/hksignalslots.h"
#include "havok/source/common/base/types/properties/hksimpleproperty.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/dynamics/world/hknpworldsignals.h"

hkbnpPhysicsInterface::~hkbnpPhysicsInterface() {
    if (m_world.val()) {
        m_world->m_signals.m_bodyDestroyed.unsubscribeAll(this);
        m_world->m_signals.m_constraintDestroyed.unsubscribeAll(this);
        m_world->m_signals.m_bodyCreated.unsubscribeAll(this);
        delete m_criticalSection;
    }
    cleanUpHandles();
}

void hkbnpPhysicsInterface::addDefaultViewers(hkVisualDebugger *apVisualDebugger) {
    apVisualDebugger->addDefaultProcess("NP Shapes");
}

hkBool hkbnpPhysicsInterface::castRay(const hkVector4f &arVector4f, const hkVector4f &arVector4f2, float &arValue,
                                      hkVector4f &arVector4f3) {
    return castRay(arVector4f, arVector4f2, 0, arValue, arVector4f3);
}

const hkLocalFrame *hkbnpPhysicsInterface::getRigidBodyLocalFrameImpl(hkReferencedObject *apReferencedObject) const {
    return reinterpret_cast<const hkLocalFrame *>(getRigidBodyPropertyImpl(apReferencedObject, 0x1404).m_data);
}

void hkbnpPhysicsInterface::lock() {
    if (m_world)
        EnterCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_criticalSection));
}

void hkbnpPhysicsInterface::unlock() {
    if (m_world)
        LeaveCriticalSection(reinterpret_cast<_RTL_CRITICAL_SECTION *>(m_criticalSection));
}
