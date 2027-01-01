#include "havok/common/base/types/color/hkcolor.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

void hkpConstraintDrawer::drawPivots(int aiValue, int aiValue2) {
    m_primitiveDrawer.displayOrientedPoint(m_bodyAWPivot, m_RA, m_pivotSize * m_scale, hkColor::RED, aiValue, aiValue2);
    m_primitiveDrawer.displayOrientedPoint(m_bodyBWPivot, m_RB, m_pivotSize * m_scale, hkColor::WHITE, aiValue, aiValue2);
}

void hkpConstraintDrawer::setLineLength(float afValue) {
    m_lineLength = afValue;
}

void hkpConstraintDrawer::setArcRadius(float afValue) {
    m_arcRadius = afValue;
}

void hkpConstraintDrawer::setNumArcSegments(int aiValue) {
    m_numArcSegments = aiValue;
}

void hkpConstraintDrawer::setPivotSize(float afValue) {
    m_pivotSize = afValue;
}

void hkpConstraintDrawer::setArrowSize(float afValue) {
    m_arrowSize = afValue;
}

void hkpConstraintDrawer::setScale(float afValue) {
    m_scale = afValue;
}
