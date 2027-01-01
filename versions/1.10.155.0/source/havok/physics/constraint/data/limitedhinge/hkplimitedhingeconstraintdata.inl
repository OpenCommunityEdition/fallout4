#pragma once

inline hkBool hkpLimitedHingeConstraintData::isMotorEnabled() const {
    return m_atoms.m_angMotor.m_isEnabled;
}
