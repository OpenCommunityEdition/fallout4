#pragma once
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

class hkMatrix3f;
struct hkGeometry;

struct InternalInertiaTensorComputer {
    void computeInertialTensorInternal(const hkSimdFloat32 &, const hkSimdFloat32 &, hkVector4f &, hkMatrix3f &);
    void compProjectionIntegrals(const hkVector4f *);
    void compFaceIntegrals(const hkVector4f *, const hkVector4f &);
    void compVolumeIntegrals(const hkGeometry *, const hkVector4f &);
    const hkVector4f forwardSubstitute(int, const hkVector4f &) const;
    const hkVector4f backSubstitute(int, const hkSimdFloat32 &, const hkSimdFloat32 &, const hkSimdFloat32 &) const;
    const hkVector4f backSubstitute(int, const hkVector4f &) const;
    static void compGeometryAabb(const float *, int, int, hkVector4f &, hkVector4f &);
    int m_C;
    hkSimdFloat32 m_P1;
    hkSimdFloat32 m_Pab;
    hkSimdFloat32 m_Paab;
    hkSimdFloat32 m_Pabb;
    hkVector4f m_P_a;
    hkVector4f m_P_b;
    hkSimdFloat32 m_Faab;
    hkSimdFloat32 m_Fbbc;
    hkSimdFloat32 m_Fcca;
    hkVector4f m_F_a;
    hkVector4f m_F_b;
    hkVector4f m_F_c;
    hkSimdFloat32 m_T0;
    hkVector4f m_T1;
    hkVector4f m_T2;
    hkVector4f m_TP;
};
