#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h"

void hknpShapeManager::MutableShapeInfo::onShapeDestroyed() {
    deinit();
    m_shapeManager->m_isAnyShapeMutated = true;
}
