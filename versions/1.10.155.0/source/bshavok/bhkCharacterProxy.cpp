#include "bscore/bsassert.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bshavok/bhkcharacterproxy.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/geometry/aabb16/hkaabb16.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodymanager.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/charactercontrol/proxy/hknpcharacterproxy.h"

#undef BS_FILE
#define BS_FILE "bhkCharacterProxy.cpp"

void hknpBSCharacterProxy::RemoveEntityListeners() {
    AutoMemContext memContext(MC_HAVOK_CONTROLLER, true, BS_FILE, 23);
    BSASSERT(26, false, "hknpBSCharacterProxy::RemoveEntityListeners()");
}

hknpBSCharacterProxy::~hknpBSCharacterProxy() {
    if (m_world) {
        if (m_subscribedToWorld)
            m_subscribedToWorld = false;
        m_world->removeReference();
        m_world = 0;
    }
    m_bodyId = 0x7FFFFFFF;
}

const hknpBSWorld *bhkCharacterProxy::GethknpBSWorld() const {
    hknpBSWorld *world = static_cast<hknpBSWorld *>(spProxyNP.val());
    if (world)
        return reinterpret_cast<const hknpBSWorld *>(world->m_bodyManager.getPreviousAabbs().begin());
    return world;
}

void bhkCharacterProxy::GatherCollectorCollisionObjects(BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> &arColObjA) const {
    m_ignoredCollisionStartCollector.GatherCollisionObjects(arColObjA);
}

void bhkCharacterProxy::ClearCollectorCollisionData() {
    m_ignoredCollisionStartCollector.ClearCollisionData();
}
