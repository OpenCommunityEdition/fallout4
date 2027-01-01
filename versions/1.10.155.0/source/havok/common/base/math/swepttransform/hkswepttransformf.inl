#pragma once

__forceinline hkSimdFloat32 hkSweptTransformf::getBaseTimeSr() const {
    return m_centerOfMass0.getComponent<3>();
}

__forceinline float hkSweptTransformf::getBaseTime() const {
    return m_centerOfMass0.getComponent<3>().getReal();
}

__forceinline hkSimdFloat32 hkSweptTransformf::getInvDeltaTimeSr() const {
    return m_centerOfMass1.getComponent<3>();
}

__forceinline float hkSweptTransformf::getInvDeltaTime() const {
    return m_centerOfMass1.getComponent<3>().getReal();
}

__forceinline hkSimdFloat32 hkSweptTransformf::getInterpolationValue(const hkSimdFloat32 &t) const {
    return (t - getBaseTimeSr()) * getInvDeltaTimeSr();
}

__forceinline float hkSweptTransformf::getInterpolationValue(float t) const {
    return (t - getBaseTime()) * getInvDeltaTime();
}

__forceinline void hkSweptTransformf::_approxTransformAt(const hkSimdFloat32 &time, hkTransformf &transformOut) const {
    const hkSimdFloat32 t = getInterpolationValue(time);

    hkQuaternionf rotation;
    rotation.m_vec.setInterpolate(m_rotation0.m_vec, m_rotation1.m_vec, t);
    rotation.m_vec.normalize<4, HK_ACC_23_BIT, HK_SQRT_IGNORE>();
    transformOut.getRotation().set(rotation);

    hkVector4f &translation = transformOut.getTranslation();
    translation.setInterpolate(m_centerOfMass0, m_centerOfMass1, t);
    hkVector4f centerShift;
    centerShift._setRotatedDir(transformOut.getRotation(), m_centerOfMassLocal);
    translation.sub(centerShift);
}
