#pragma once
#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"

class hclDeformerSetupInput;
struct hkContainerHeapAllocator;
struct hkResult;
template <class T, class U> class hkArray;

class hclObjectSpaceDeformerSetup {
public:
    static hkResult setupObjectSpaceDeformer(hclDeformerSetupInput &, hclObjectSpaceDeformer &, hkArray<hclObjectSpaceDeformer::LocalBlockUnpackedPNTB, hkContainerHeapAllocator> &, unsigned short);
    static hkResult setupObjectSpaceDeformer(hclDeformerSetupInput &, hclObjectSpaceDeformer &, hkArray<hclObjectSpaceDeformer::LocalBlockPNTB, hkContainerHeapAllocator> &, unsigned short);
};
