inline NiHalfSpaceBV::NiHalfSpaceBV(const NiHalfSpaceBV &kABV) {
    SetPlane(kABV.m_kPlane);
    m_kCenter = kABV.m_kCenter;
}

inline NiHalfSpaceBV::NiHalfSpaceBV(const NiPoint3 &kPoint, const NiPoint3 &kNormal) {
    m_kCenter = kPoint;

    NiPlane kPlane;
    kPlane.m_kNormal = kNormal;
    kPlane.m_fConstant = kNormal * kPoint;
    kPlane.m_fConstant /= kPlane.m_kNormal.UnitizeGetLength();
    m_kPlane = kPlane;
}

inline NiBoundingVolume *NiHalfSpaceBV::Create() const {
    return new NiHalfSpaceBV(NiPoint3::ZERO, NiPoint3::UNIT_Y);
}
