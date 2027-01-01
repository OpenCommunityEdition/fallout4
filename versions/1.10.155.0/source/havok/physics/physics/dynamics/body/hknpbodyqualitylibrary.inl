#pragma once
#include "havok/physics/physics/dynamics/body/hknpbodyqualityid.h"

inline const hknpBodyQuality &hknpBodyQualityLibrary::getEntry(hknpBodyQualityId id) const {
    return m_qualities[id.value()];
}
