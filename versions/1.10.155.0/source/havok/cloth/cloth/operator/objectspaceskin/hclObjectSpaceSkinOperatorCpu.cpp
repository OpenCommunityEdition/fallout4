#include "havok/cloth/cloth/operator/deformer/objectspacedeformer/hclobjectspacedeformer.h"
#include "havok/cloth/cloth/operator/objectspaceskin/hclobjectspaceskinoperator.h"
#include "havok/cloth/cloth/transformset/usage/hcltransformsetusagetracker.h"
#include "havok/source/cloth/cloth/transformset/usage/hcltransformsetusage.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclObjectSpaceSkinOperator::~hclObjectSpaceSkinOperator() {
}

void hclObjectSpaceSkinOperator::getTransformSetUsage(hclTransformSetUsageTracker &deps) const {
    int count = m_transformSubset.getSize();
    if (count > 0) {
        for (int i = 0; i < count; ++i)
            deps.flagTransformRead(m_transformSetIndex, m_transformSubset[i], hclTransformSetUsage::COMPONENT_TRANSFORM);
    } else {
        m_objectSpaceDeformer.flagTransformsRead(deps, m_transformSetIndex);
    }
}
