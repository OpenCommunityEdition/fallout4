#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics/constraint/data/pointtopath/hkplinearparametriccurve.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/physics/constraint/data/pointtopath/hkpparametriccurve.h"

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

hkpParametricCurve *hkpLinearParametricCurve::clone() {
    hkpLinearParametricCurve *lpc = new hkpLinearParametricCurve;
    int numPoints = m_points.getSize();
    for (int i = 0; i < numPoints; ++i)
        lpc->addPoint(m_points[i]);
    lpc->m_closedLoop = m_closedLoop;
    lpc->m_dirNotParallelToTangentAlongWholePath.setXYZ_0(m_dirNotParallelToTangentAlongWholePath);
    lpc->m_distance = m_distance;
    lpc->m_smoothingFactor = m_smoothingFactor;
    return lpc;
}
