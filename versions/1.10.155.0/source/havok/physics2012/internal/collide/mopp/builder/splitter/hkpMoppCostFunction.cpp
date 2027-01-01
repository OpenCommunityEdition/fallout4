#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppcostfunction.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"

hkpMoppCostFunction::hkpMoppSplitCostParams::hkpMoppSplitCostParams(hkpMoppMeshType aeMoppMeshType) : m_weightPrimitiveSplit(1.0f),
                                                                    m_weightPlaneDistance(1.0f), m_weightNumUnbalancedTriangles(1.0f),
                                                                    m_weightPlanePosition(1.0f), m_weightPrimitiveIdSpread(1.0f),
                                                                    m_queryErrorTolerance(0.5f) {}

void hkpMoppCostFunction::updateParams(const hkpMoppCostFunction::hkpMoppSplitCostParams &arMoppSplitCostParams) {
    m_userScaling = arMoppSplitCostParams;
}

hkpMoppCostFunction::hkpMoppCostFunction(const hkpMoppCostFunction::hkpMoppSplitCostParams &arMoppSplitCostParams) :
                                         m_userScaling(HK_MOPP_MT_LANDSCAPE) {
    updateParams(arMoppSplitCostParams);
}
