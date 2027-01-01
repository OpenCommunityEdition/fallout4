#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/physics/physics/dynamics/body/hknpbody.h"
#include "havok/source/physics/physics/dynamics/body/hknpbodyid.h"
#include "havok/source/physics/physics/dynamics/world/shapemanager/hknpshapemanager.h"

void hknpShapeManager::MutableShapeInfo::onShapeDestroyed() {
    deinit();
    m_shapeManager->m_isAnyShapeMutated = true;
}

hknpShapeManager::hknpShapeManager() : m_isAnyShapeMutated('\0') {
}

void hknpShapeManager::deregisterBodyWithMutableShape(hknpBody &body) {
    int shapeIndex = -1;
    for (int index = 0; index < m_mutableShapeInfos.getSize(); ++index) {
        if (m_mutableShapeInfos[index]->m_shape == body.m_shape) {
            shapeIndex = index;
            break;
        }
    }
    int iValue = shapeIndex;
    MutableShapeInfo *shapeInfo = m_mutableShapeInfos[iValue];
    int bodyIndex = -1;
    for (int otherIndex = 0; otherIndex < shapeInfo->m_bodyIds.getSize(); ++otherIndex) {
        if (shapeInfo->m_bodyIds[otherIndex] == body.m_id) {
            bodyIndex = otherIndex;
            break;
        }
    }
    int otherBodyIndex = bodyIndex;
    shapeInfo->m_bodyIds.removeAt(otherBodyIndex);
    if (shapeInfo->m_bodyIds.isEmpty()) {
        shapeInfo->deinit();
        m_mutableShapeInfos.removeAt(iValue);
        m_freeMutableShapeInfos._pushBack(hkContainerHeapAllocator::s_alloc, shapeInfo);
    }
}
