#include <xmmintrin.h>
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/utilities/visualdebugger/clothpickingaction/hclclothpickingaction.h"

hclClothPickingAction::hclClothPickingAction() :
    m_beingDragged(false),
    m_stiffness(1.0f) {
}

hkBool hclClothPickingAction::isActive() const {
    return m_beingDragged;
}

void hclClothPickingAction::startDragging(int aiValue) {
    m_particleIndex = aiValue;
}

void hclClothPickingAction::stopDragging() {
    m_beingDragged = false;
}

void hclClothPickingAction::dragTo(const hkVector4f &arVector4f) {
    m_beingDragged = true;
    m_currentGoalPos = arVector4f;
}
