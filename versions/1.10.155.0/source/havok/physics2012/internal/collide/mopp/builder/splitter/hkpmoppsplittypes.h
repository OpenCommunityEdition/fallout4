#pragma once
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hkbasetypes.h"

class hkBool;
class hkVector4f;
class hkpMoppTreeInternalNode;
class hkpMoppTreeTerminal;

enum hkpMoppMeshType {
    HK_MOPP_MT_LANDSCAPE,
    HK_MOPP_MT_INDOOR,
};

struct hkpMoppExtent {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppExtent);
    float m_min;
    float m_max;
};

struct hkpMoppCompilerPrimitive {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppCompilerPrimitive);
    hkBool operator<(const hkpMoppCompilerPrimitive &) const;
    unsigned int m_primitiveID;
    unsigned int m_primitiveID2;
    hkpMoppExtent m_extent;
    unsigned int m_origPrimitiveID;
};

struct hkpMoppSplittingPlaneDirection {
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppSplittingPlaneDirection);
    hkVector4f m_direction;
    float m_cost;
    int m_index;
};

class hkpMoppAssemblerData {
public:
    enum hkpCutCommandType {
        HK_MOPP_NO_CUT,
        HK_MOPP_CUT8,
        HK_MOPP_CUT24,
    };
    enum hkpRescaleCommandType {
        HK_MOPP_NO_RESCALE,
        HK_MOPP_RESCALE,
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppAssemblerData);
    void init();
    hkBool m_isAssembled;
    hkBool m_scaleIsValid;
    hkEnum<hkpRescaleCommandType, signed char> m_rescaleCommandType;
    hkEnum<hkpCutCommandType, signed char> m_cutCommandType[3];
    int m_chunkId;
    int m_minCutPlanePosition[3];
    int m_maxCutPlanePosition[3];
    int m_assembledAddress;
};

class hkpMoppTreeNode {
public:
    struct hkpMopp3DOPExtents {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMopp3DOPExtents);
        hkpMoppExtent m_extent[3];
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppTreeNode);
    hkpMoppTreeInternalNode *toNode();
    hkpMoppTreeTerminal *toTerminal();
    void init();
    hkpMoppTreeInternalNode *m_parent;
    hkBool m_isTerminal;
    int m_numPrimitives;
    hkpMopp3DOPExtents m_extents;
    unsigned int m_minPrimitiveId;
    unsigned int m_maxPrimitiveId;
    int m_numProperties;
    unsigned int m_minPropertyValue[1];
    unsigned int m_maxPropertyValue[1];
    hkpMoppAssemblerData m_assemblerData;
};

class hkpMoppTreeTerminal : public hkpMoppTreeNode {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppTreeTerminal);
    hkpMoppCompilerPrimitive *m_primitive;
};

class hkpMoppBasicNode : public hkpMoppTreeNode {
public:
    struct hkpMoppCostInfo {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppCostInfo);
        float m_splitCost;
        float m_planeRightPositionCost;
        float m_primitiveIdSpread;
        float m_planeLeftPositionCost;
        float m_numUnBalancedCost;
        float m_planeDistanceCost;
        float m_absoluteMin;
        float m_absoluteMax;
        float m_directionCost;
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppBasicNode);
    const hkVector4f &getPlaneNormal() const { return *reinterpret_cast<const hkVector4f *>(m_plane); }
    const hkpMoppSplittingPlaneDirection *m_plane;
    float m_planeRightPosition;
    float m_planeLeftPosition;
    float m_bestOverallCost;
};

class hkpMoppTreeInternalNode : public hkpMoppBasicNode {
public:
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkpMoppTreeInternalNode);
    hkpMoppTreeNode *m_leftBranch;
    hkpMoppTreeNode *m_rightBranch;
    int m_numPrimitives;
};
