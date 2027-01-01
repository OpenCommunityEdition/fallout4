#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/cloth/cloth/cloth/hclclothinstance.h"
#include "havok/source/cloth/cloth/constraint/hclconstraintset.h"
#include "havok/source/cloth/cloth/operator/simulate/hclsimulateoperator.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/cloth/cloth/world/hclworld.h"
#include "havok/source/common/base/container/array/hkarray.h"

namespace {

int hexCharToInt(char c) {
    return static_cast<unsigned char>(c - 48) <= 9 ? c - 48 : static_cast<unsigned char>(c - 65) <= 5 ? c - 55 :
        static_cast<unsigned char>(c - 97) <= 5 ? c - 87 : -1;
}

}  // namespace

unsigned int hclSimulateOperator::spuElfsSupported() const {
    return 1;
}

void hclSimulateOperator::getBufferUsage(hclBufferUsageTracker &a_tracker) const {
    const hclSimClothData *simCloth = a_tracker.getClothData()->m_simClothDatas[m_simClothIndex];
    if (m_constraintExecution.getSize() > 0) {
        for (int i = 0; i < m_constraintExecution.getSize(); ++i) {
            int index = m_constraintExecution[i];
            if (index >= 0)
                const_cast<hclConstraintSet *>(simCloth->m_staticConstraintSets[index])->getBufferUsage(a_tracker);
        }
    } else {
        for (int j = 0; j < simCloth->m_staticConstraintSets.getSize(); ++j)
            const_cast<hclConstraintSet *>(simCloth->m_staticConstraintSets[j])->getBufferUsage(a_tracker);
    }
}

unsigned int hclSimulateOperator::_getStepTempMemorySize(const hclWorld *apHclWorld, const hclClothInstance *apHclClothInstance) const {
    return 0;
}

unsigned int hclSimulateOperator::_prepareStepTempMemory(const hclWorld *apHclWorld, const hclClothInstance *apHclClothInstance,
                                                         void *apBuffer) const {
    return 0;
}

unsigned int hclSimulateOperator::_getOperatorTempMemorySize(const hclClothInstance *container) const {
    hclSimClothInstance *node = container->m_simClothInstances[m_simClothIndex];
    const hclSimClothData *dims = node->m_simClothData;
    if (node->getSimulationInfo().m_pinchDetectionEnabled && node->isPinchDetectionRequired()) {
        unsigned int count = static_cast<unsigned short>(dims->m_maxPinchedParticleIndex - dims->m_minPinchedParticleIndex) + 1;
        unsigned int a = count * 3 << 4;
        unsigned int b = count + 15 & 0xFFFFFFF0;
        a = a + 127 & 0xFFFFFF80;
        b *= 3;
        return a + b;
    }
    return 0;
}
