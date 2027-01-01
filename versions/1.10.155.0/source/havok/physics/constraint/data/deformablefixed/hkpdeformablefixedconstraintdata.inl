#pragma once

inline void hkpDeformableFixedConstraintData::setAngularStrength(const hkSymmetricMatrix3Impl<float> &yieldStrength, const hkSymmetricMatrix3Impl<float> &ultimateStrength) {
    m_atoms.m_ang.setYieldStrength(yieldStrength);
    m_atoms.m_ang.setUltimateStrength(ultimateStrength);
}
