#pragma once
#include "havok/cloth/cloth/operator/meshmeshdeform/hclmeshmeshdeformoperator.h"
#include "havok/cloth/setup/operator/deformer/hcldeformersetupinput.h"
#include "havok/common/base/container/array/hkarray.h"

class hclClothSetupExecution;
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

class MeshMeshDeformerSetupInput : public hclDeformerSetupInput {
public:
    MeshMeshDeformerSetupInput(hclClothSetupExecution &);
    virtual void getVertexTransformInfluences(unsigned short, hkArray<hclDeformerSetupInput::Influence, hkContainerHeapAllocator> &) const;
    hkArray<hkArray<hclMeshMeshDeformOperator::TriangleVertexPair, hkContainerTempAllocator>, hkContainerTempAllocator> m_vertexTriangleInfluences;
    hkArray<int, hkContainerHeapAllocator> m_vertexSelectionMap;
};

struct TriangleFCostPair {
    unsigned short m_triangleIndex;
    float m_fCost;
};

struct InfluencePathLengthPair {
    hclMeshMeshDeformOperator::TriangleVertexPair m_influence;
    float m_pathLength;
};
