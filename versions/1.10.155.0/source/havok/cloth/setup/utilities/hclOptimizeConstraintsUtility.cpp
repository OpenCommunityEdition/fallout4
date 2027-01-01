#include "havok/cloth/setup/utilities/hcloptimizeconstraintsutility.h"
#include "havok/cloth/setup/utilities/hcloptimizeconstraintsutility.local.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/common/base/container/array/hkarray.h"

void hclOptimizeConstraintsUtility::optimizeLinkOrdering(hclClothData *apHclClothData,
                                                         hclOptimizeConstraintsUtility::LinkOptimizationMethod aeLinkOptimizationMethod) {
    for (int i = 0; i < apHclClothData->m_simClothDatas.getSize(); ++i)
        optimizeLinkOrdering(const_cast<hclSimClothData *>(apHclClothData->m_simClothDatas[i]), aeLinkOptimizationMethod);
}

FloodEntry::FloodEntry() {}

FloodEntry::FloodEntry(unsigned int auiValue, unsigned int auiValue2) : m_particleIndex(auiValue), m_depth(auiValue2) {}
