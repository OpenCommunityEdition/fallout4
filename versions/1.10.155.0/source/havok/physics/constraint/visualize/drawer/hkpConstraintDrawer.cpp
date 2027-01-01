#include "havok/common/base/types/color/hkcolor.h"
#include "havok/physics/constraint/visualize/drawer/hkpconstraintdrawer.h"

hkpConstraintDrawer::hkpConstraintDrawer() {
    m_numArcSegments = 24;
    m_pivotSize = 0.25f;
    m_arcRadius = 0.75f;
    m_lineLength = 1.0f;
    m_arrowSize = 1.0f;
    m_coneSize = 0.5f;
    m_planeSize = 0.25f;
    m_scale = 1.0f;
}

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
