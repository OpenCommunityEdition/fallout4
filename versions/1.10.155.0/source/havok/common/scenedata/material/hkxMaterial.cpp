#include "havok/source/common/base/container/array/hkarray.h"
#include "havok/source/common/scenedata/material/hkxmaterial.h"

hkxMaterial::~hkxMaterial() {
}

unsigned int hkxMaterial::getProperty(int propertyName) const {
    int last = m_properties.getSize() - 1;
    __int64 index = last;
    if (last < 0)
        return 0xFFFFFFFF;
    const Property *property = &m_properties[index];
    do {
        if (property->m_key == propertyName)
            return property->m_value;
        --property;
        --index;
    } while (index >= 0);
    return 0xFFFFFFFF;
}
