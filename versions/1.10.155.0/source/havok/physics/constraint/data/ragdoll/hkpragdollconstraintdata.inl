#pragma once

inline hkBool hkpRagdollConstraintData::getConeLimitStabilization() const {
    return m_atoms.m_coneLimit.m_memOffsetToAngleOffset != 0;
}

inline hkBool hkpRagdollConstraintData::areMotorsEnabled() const {
    return m_atoms.m_ragdollMotors.m_isEnabled;
}
