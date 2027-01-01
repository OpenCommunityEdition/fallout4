#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hkpLinearParametricCurve::setClosedLoop(hkBool aBool) {
    m_closedLoop = aBool;
}

hkBool hkpLinearParametricCurve::isClosedLoop() const {
    return m_closedLoop;
}

float hkpLinearParametricCurve::getStart() const {
    return 0.0f;
}

float hkpLinearParametricCurve::getEnd() const {
    return static_cast<float>(m_points.getSize() - 1);
}

float hkpLinearParametricCurve::getSmoothingFactor() const {
    return m_smoothingFactor;
}

void hkpLinearParametricCurve::setSmoothingFactor(float afValue) {
    m_smoothingFactor = afValue;
}
