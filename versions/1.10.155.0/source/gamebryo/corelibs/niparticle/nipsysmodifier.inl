inline bool NiPSysModifier::UpdateModifier(float fTime, NiPSysData *pkData, NiPoint3 *apVerts, NiPoint3 *apNormals, NiColorA *apColors) {
    if (m_bActive) {
        return Update(fTime, pkData, apVerts, apNormals, apColors);
    }

    return true;
}
