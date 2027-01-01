#include "havok/common/base/algorithm/sort/hksort.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/geometryutilities/mesh/hkmeshshape.h"
#include "havok/common/geometryutilities/mesh/indexedtransformset/hkindexedtransformset.h"
#include "havok/common/geometryutilities/mesh/skin/hkskinnedmeshshape.h"
#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/base/types/hkhandle.h"
#include "havok/source/common/base/types/hkrefptr.h"

void hkSkinnedMeshShape::computeMeshSectionMappings(hkArray<hkMeshBoneIndexMapping, hkContainerHeapAllocator> &boneSectionMappingsOut,
    hkArray<unsigned short, hkContainerHeapAllocator> &perSectionBoneMappingIndicesOut) {
    int numBoneSections = getNumBoneSections();
    boneSectionMappingsOut.setSize(numBoneSections);
    hkArray<const hkMeshShape *, hkContainerHeapAllocator> meshShapes;
    meshShapes.setSize(numBoneSections);
    hkArray<int, hkContainerHeapAllocator> sectionOffsets;
    sectionOffsets.setSize(numBoneSections);
    int numSections = 0;
    for (int i = 0; i < numBoneSections; ++i) {
        computeBoneSectionMapping(i, boneSectionMappingsOut[i]);
        BoneSection boneSection;
        getBoneSection(i, boneSection);
        hkMeshShape *meshShape = boneSection.m_meshBuffer.val();
        meshShapes[i] = meshShape;
        int j = i - 1;
        for (; j >= 0; --j) {
            if (meshShapes[j] == meshShape)
                break;
        }
        if (j >= 0) {
            sectionOffsets[i] = sectionOffsets[j];
        } else {
            sectionOffsets[i] = numSections;
            numSections += meshShape->getNumSections();
        }
    }
    perSectionBoneMappingIndicesOut.setSize(numSections, 65535);
    for (int iValue = getNumParts() - 1; iValue >= 0; --iValue) {
        Part part;
        getPart(iValue, part);
        hkHandle<unsigned short, 65535, BoneSetIdDiscriminant> boneSetId = part.m_boneSetId;
        int s = numBoneSections - 1;
        for (; s >= 0; --s) {
            BoneSection kBoneSection;
            getBoneSection(s, kBoneSection);
            short d = boneSetId.value() - kBoneSection.m_startBoneSetId.value();
            if (d >= 0 && d < kBoneSection.m_numBoneSets)
                break;
        }
        perSectionBoneMappingIndicesOut[sectionOffsets[s] + part.m_meshSectionIndex] = s;
    }
}

void hkStorageSkinnedMeshShape::getBoneSet(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> boneSetId,
    hkSkinnedMeshShape::BoneSet &boneSetOut) const {
    boneSetOut = m_boneSets[boneSetId.value()];
}

void hkStorageSkinnedMeshShape::getBoneSetBones(hkHandle<unsigned short, 65535, hkSkinnedMeshShape::BoneSetIdDiscriminant> boneSetId,
    hkArray<short, hkContainerHeapAllocator> &bonesOut) const {
    const hkSkinnedMeshShape::BoneSet &boneSet = m_boneSets[boneSetId.value()];
    bonesOut.setSize(0);
    bonesOut.append(&m_bonesBuffer[boneSet.m_boneBufferOffset], boneSet.m_numBones);
}

void hkStorageSkinnedMeshShape::sortParts() {
    int count = m_parts.getSize();
    if (count <= 1)
        return;
    hkAlgorithm::quickSortRecursive<hkSkinnedMeshShape::Part, bool (__cdecl *)(hkSkinnedMeshShape::Part const &,
        hkSkinnedMeshShape::Part const &)>(m_parts.begin(), 0, count - 1, hkSkinnedMeshShape::Part::less);
}
