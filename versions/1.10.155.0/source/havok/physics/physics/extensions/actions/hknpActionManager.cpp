#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/extensions/actions/hknpactionmanager.local.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkrefptr.h"
#include "havok/source/physics/physics/dynamics/world/hknpstepinput.h"
#include "havok/source/physics/physics/dynamics/world/hknpworld.h"
#include "havok/source/physics/physics/extensions/actions/hknpaction.h"
#include "havok/source/physics/physics/extensions/actions/hknpactionmanager.h"

bool hknpActionManager::isActionAdded(hknpAction *action) const {
    return m_actions.indexOf(hkRefPtr<hknpAction>(action)) != -1;
}

namespace {

void hknpActionManagerEx::onPreCollide(hknpWorld *apHknpWorld, const hknpStepInput &arHknpStepInput) {
    applyActions(arHknpStepInput.m_deltaTime);
}

void hknpActionManagerEx::onWorldDestroyed(hknpWorld *apHknpWorld) {
    unsubscribeFromWorld();
}

void hknpActionManagerEx::onWorldShifted(hknpWorld *apHknpWorld, const hkVector4f &arVector4f) {
    for (int i = 0; i < m_actions.getSize(); ++i)
        m_actions[i]->onWorldShifted(arVector4f);
}

}  // namespace
