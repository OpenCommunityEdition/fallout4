#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclvectorbuffer.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothdata.h"
#include "havok/source/cloth/cloth/simcloth/hclsimclothinstance.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBuffer *hclSimClothInstance::createPreviousPositionsPlug() {
    hclBuffer *pCreateCurrentPositionsPlug = createCurrentPositionsPlug();
    pCreateCurrentPositionsPlug->m_positions.m_bufferStart = &m_particlePositionsPrevious[0];
    pCreateCurrentPositionsPlug->m_normals.m_bufferStart = 0;
    pCreateCurrentPositionsPlug->m_normals.m_numElements = 0;
    pCreateCurrentPositionsPlug->m_normals.m_stride = 0;
    return pCreateCurrentPositionsPlug;
}

void hclSimClothInstance::enableCollisionAabbsUpdate(bool abValue) {
    m_updateCollisionAabbs = abValue;
}

const hclSimClothData::OverridableSimulationInfo &hclSimClothInstance::getSimulationInfo() const {
    if (!m_overriddenSimulationInfo)
        return m_simClothData->m_simulationInfo;
    return *m_overriddenSimulationInfo;
}
