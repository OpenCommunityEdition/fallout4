#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/common/base/container/hkcontainerallocators.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/common/base/container/array/hkarray.h"

hclBufferUsageTracker::hclBufferUsageTracker(const hclClothData *clothData) : m_clothData(clothData) {
    m_bufferUsage.setSize(clothData->m_bufferDefinitions.getSize());
    for (int i = 0; i < clothData->m_bufferDefinitions.getSize(); ++i)
        m_bufferUsage[i].setNumberOfVertices(clothData->m_bufferDefinitions[i]->m_numVertices);
}

const hclClothData *hclBufferUsageTracker::getClothData() const {
    return m_clothData;
}

hkBool hclBufferUsageTracker::areTrianglesRead(unsigned int auiValue) const {
    return hkBool(m_bufferUsage[static_cast<int>(auiValue)].m_trianglesRead);
}
