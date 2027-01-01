inline void NiPSysMeshEmitter::RemoveAllGeometryEmitters() {
    m_kGeomEmitterArray.RemoveAll();
    bGeomListChanged = true;
}

inline BSTriShape *NiPSysMeshEmitter::GetGeometryEmitter(unsigned int uiWhichEmitter) {
    if (uiWhichEmitter < m_kGeomEmitterArray.GetEffectiveSize()) {
        return m_kGeomEmitterArray.GetAt(uiWhichEmitter);
    }

    return 0;
}

inline NiGeometry *NiPSysMeshEmitter::GetNiGeometryEmitter(unsigned int uiWhichEmitter) {
    if (uiWhichEmitter < m_kNiGeomEmitterArray.GetSize()) {
        return m_kNiGeomEmitterArray.GetAt(uiWhichEmitter);
    }

    return 0;
}

inline unsigned int NiPSysMeshEmitter::GetNiGeometryEmitterArrayCount() {
    return m_kNiGeomEmitterArray.GetSize();
}

inline unsigned int NiPSysMeshEmitter::GetGeometryEmitterCount() {
    return m_kGeomEmitterArray.GetEffectiveSize();
}
