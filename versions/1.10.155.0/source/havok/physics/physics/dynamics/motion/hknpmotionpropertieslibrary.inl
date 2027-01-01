#pragma once

inline const hknpMotionProperties *hknpMotionPropertiesLibrary::getBuffer() const {
    return m_entries.getStorage().begin();
}

inline int hknpMotionPropertiesLibrary::getCapacity() const {
    return m_entries.getStorage().getCapacity();
}
