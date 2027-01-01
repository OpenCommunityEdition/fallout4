#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h"

void hkpLinearParametricCurve::setClosedLoop(hkBool aBool) {
    m_closedLoop = aBool;
}

float hkpLinearParametricCurve::getSmoothingFactor() const {
    return m_smoothingFactor;
}

void hkpLinearParametricCurve::setSmoothingFactor(float afValue) {
    m_smoothingFactor = afValue;
}
