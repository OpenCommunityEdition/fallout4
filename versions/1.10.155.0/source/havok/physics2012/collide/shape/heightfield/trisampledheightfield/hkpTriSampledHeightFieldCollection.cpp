#include "havok/physics2012/collide/shape/heightfield/sampledheightfield/hkpsampledheightfieldshape.h"
#include "havok/physics2012/collide/shape/heightfield/trisampledheightfield/hkptrisampledheightfieldcollection.h"
#include "havok/source/common/base/container/array/hkarray.h"

unsigned int hkpTriSampledHeightFieldCollection::getFirstKey() const {
    return 0;
}

unsigned int hkpTriSampledHeightFieldCollection::getCollisionFilterInfo(unsigned int auiValue) const {
    return 0;
}

void hkpTriSampledHeightFieldCollection::setWeldingInfo(unsigned int auiValue, short asValue) {
    const hkpSampledHeightFieldShape *pHeightFieldShape = getHeightFieldShape();
    m_weldingInfo[static_cast<__int64>(static_cast<int>((pHeightFieldShape->m_xRes - 1) * (auiValue >> 16) + ((auiValue >> 1) & 0x7FFF) + ((pHeightFieldShape->m_xRes - 1) * (auiValue >> 16) + ((auiValue >> 1) & 0x7FFF)))) | (auiValue & 1)] = asValue;
}

const hkpSampledHeightFieldShape *hkpTriSampledHeightFieldCollection::getHeightFieldShape() const {
    return m_heightfield;
}
