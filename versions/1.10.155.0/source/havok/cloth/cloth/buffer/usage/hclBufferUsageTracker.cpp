#include "havok/cloth/cloth/buffer/usage/hclbufferusagetracker.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/source/cloth/cloth/cloth/hclclothdata.h"
#include "havok/source/common/base/container/array/hkarray.h"

const hclClothData *hclBufferUsageTracker::getClothData() const {
    return m_clothData;
}

hkBool hclBufferUsageTracker::areTrianglesRead(unsigned int auiValue) const {
    return hkBool(m_bufferUsage[static_cast<int>(auiValue)].m_trianglesRead);
}
