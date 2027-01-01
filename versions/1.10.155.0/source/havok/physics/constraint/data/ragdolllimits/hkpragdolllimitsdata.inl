#pragma once

inline hkBool hkpRagdollLimitsData::getConeLimitStabilization() const {
    return m_atoms.m_coneLimit.m_memOffsetToAngleOffset != 0;
}
