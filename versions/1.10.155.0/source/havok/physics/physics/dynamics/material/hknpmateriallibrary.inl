#pragma once

inline const hknpMaterial *hknpMaterialLibrary::getBuffer() const {
    return m_entries.getStorage().begin();
}

inline int hknpMaterialLibrary::getCapacity() const {
    return m_entries.getStorage().getSize();
}

inline const hknpMaterial &hknpMaterialLibrary::getEntry(hknpMaterialId id) const {
    return m_entries[id];
}
