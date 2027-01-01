#pragma once
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"

class hclDeformerSetupInput;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;

class hclBoneSpaceDeformerSetup {
public:
    static hkResult setupBoneSpaceDeformer(const hclDeformerSetupInput &, hclBoneSpaceDeformer &, hkArray<hclBoneSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> &, unsigned short);
    static hkResult setupBoneSpaceDeformer(const hclDeformerSetupInput &, hclBoneSpaceDeformer &, hkArray<hclBoneSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> &, unsigned short);
};
