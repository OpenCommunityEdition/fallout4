#pragma once
#include "havok/cloth/setup/operator/deformer/hcldeformersetupinput.h"
#include "havok/common/base/container/array/hkarray.h"

class hclClothSetupExecution;
struct hkContainerHeapAllocator;

class SkinDeformerSetupInput : public hclDeformerSetupInput {
public:
    SkinDeformerSetupInput(hclClothSetupExecution &);
    void remapUsedTransform(const unsigned int);
    virtual void getVertexTransformInfluences(unsigned short, hkArray<hclDeformerSetupInput::Influence, hkContainerHeapAllocator> &) const;
    hkArray<int, hkContainerHeapAllocator> m_boneToTransform;
    hkArray<unsigned short, hkContainerHeapAllocator> m_usedTransformIndices;
    hkArray<int, hkContainerHeapAllocator> m_remappedTransformIndices;
};

enum SkinningAlgorithm {
    SKIN_LEGACY,
    SKIN_OBJECT_SPACE,
    SKIN_BONE_SPACE,
};
