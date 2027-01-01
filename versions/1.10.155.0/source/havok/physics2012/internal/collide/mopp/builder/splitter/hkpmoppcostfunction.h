#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/object/hkreferencedobject.h"
#include "havok/physics2012/internal/collide/mopp/builder/splitter/hkpmoppsplittypes.h"

struct hkpMoppSplittingPlaneDirection;

class hkpMoppCostFunction : public hkReferencedObject {
public:
    struct hkpMoppSplitCostParams {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppSplitCostParams);
        hkpMoppSplitCostParams(hkpMoppMeshType);
        float m_weightPrimitiveSplit;
        float m_weightPlaneDistance;
        float m_weightNumUnbalancedTriangles;
        float m_weightPlanePosition;
        float m_weightPrimitiveIdSpread;
        float m_queryErrorTolerance;
    };
    struct hkpPlaneRightParams {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPlaneRightParams);
        int m_currentDepth;
        int m_optimalDepth;
        float m_absoluteMin;
        float m_absoluteMax;
        float m_extentsInv;
        int m_currentNumPrimitivesRight;
        int m_numPrimitives;
        float m_numPrimitivesInv;
        float m_planeRightPosition;
        const hkpMoppSplittingPlaneDirection *m_plane;
        unsigned int m_minPrimitiveId;
        unsigned int m_maxPrimitiveId;
    };
    struct hkpPlanesParams : public hkpPlaneRightParams {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpPlanesParams);
        int m_numSplitPrimitives;
        int m_currentNumPrimitivesLeft;
        float m_planeLeftPosition;
    };
    HK_DECLARE_CLASS_ALLOCATOR(hkpMoppCostFunction);
    hkpMoppCostFunction(const hkpMoppSplitCostParams &);
    virtual ~hkpMoppCostFunction() {}
    void updateParams(const hkpMoppSplitCostParams &);
    float costPlaneRight(const hkpPlaneRightParams &);
    float extraCostPlaneLeft(const hkpPlanesParams &);
    float directionCost(const hkpPlaneRightParams &);
protected:
    float costUnbalancedPlaneRight(const hkpPlaneRightParams &);
    float costprimitiveIdSpread(const hkpPlaneRightParams &);
    float costUnbalancedPlaneLeft(const hkpPlanesParams &);
    float costPrimitiveSplits(const hkpPlanesParams &);
    float costPlaneDistance(const hkpPlanesParams &);
    float costNumUnBalanced(const hkpPlanesParams &);
    hkpMoppSplitCostParams m_userScaling;
};
