#include "havok/cloth/cloth/operator/bonespaceskin/hclbonespaceskinoperator.h"
#include "havok/cloth/cloth/operator/deformer/bonespacedeformer/hclbonespacedeformer.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBoneSpaceSkinOperator::~hclBoneSpaceSkinOperator() {
}

void hclBoneSpaceSkinOperator::getTransformSetUsage(hclTransformSetUsageTracker &usage) const {
    int numTransforms = m_transformSubset.getSize();
    if (numTransforms > 0) {
        for (int i = 0; i < numTransforms; ++i)
            usage.flagTransformRead(m_transformSetIndex, m_transformSubset[i], hclTransformSetUsage::COMPONENT_TRANSFORM);
    } else {
        m_boneSpaceDeformer.flagTransformsRead(usage, m_transformSetIndex);
    }
}
