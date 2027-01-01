#pragma once
#include <DirectXMath.h>
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/common/base/math/matrix/hkrotationf.h"
#include "havok/common/base/math/matrix/hktransformf.h"
#include "havok/common/base/math/qstransform/hkqstransformf.h"
#include "havok/common/base/math/quaternion/hkquaternionf.h"
#include "havok/common/base/math/vector/hksimdfloat32.h"
#include "havok/common/base/math/vector/hkvector4f.h"

// Havok works in meters. One unit of the game is 0.5625 inches.
namespace bhkConvert {

const float fPrevHkScaleSC = 10.0f;
const float fHkScaleSC = 1.0f;
const float fHk2BSScaleSC = fPrevHkScaleSC / fHkScaleSC * 6.999125f;
const __m128 vHk2BSScaleSC = {fHk2BSScaleSC, fHk2BSScaleSC, fHk2BSScaleSC, 0.0f};
const float fBS2HkScaleSC = 1.0f / fHk2BSScaleSC;
const __m128 vBS2HkScaleSC = {fBS2HkScaleSC, fBS2HkScaleSC, fBS2HkScaleSC, 0.0f};

}  // namespace bhkConvert

inline float HK2NI(float afhk) {
    return afhk * bhkConvert::fHk2BSScaleSC;
}

inline float NI2HK(float afBS) {
    return afBS * bhkConvert::fBS2HkScaleSC;
}

inline __m128 HK2NI(const __m128 &avBS) {
    return DirectX::XMVectorMultiply(avBS, bhkConvert::vHk2BSScaleSC);
}

inline __m128 NI2HK(const __m128 &avBS) {
    return DirectX::XMVectorMultiply(avBS, bhkConvert::vBS2HkScaleSC);
}

// The functions with NS in their name do not scale.
inline NiPoint3 &HK2NI(NiPoint3 &arNiP, const hkVector4f &arhkV) {
    arNiP.x = HK2NI(arhkV.getSimdAt(0).getReal());
    arNiP.y = HK2NI(arhkV.getSimdAt(1).getReal());
    arNiP.z = HK2NI(arhkV.getSimdAt(2).getReal());
    return arNiP;
}

inline NiPoint3 &HK2NINS(NiPoint3 &arNiP, const hkVector4f &arhkV) {
    arNiP.x = arhkV.getSimdAt(0).getReal();
    arNiP.y = arhkV.getSimdAt(1).getReal();
    arNiP.z = arhkV.getSimdAt(2).getReal();
    return arNiP;
}

inline NiPoint3A &HK2NI(NiPoint3A &arNiP, const hkVector4f &arhkV) {
    arNiP = HK2NI(arhkV.m_quad);
    return arNiP;
}

inline NiPoint3A &HK2NINS(NiPoint3A &arNiP, const hkVector4f &arhkV) {
    arNiP = arhkV.m_quad;
    return arNiP;
}

inline hkVector4f &NI2HK(hkVector4f &arhkV, const NiPoint3 &arNiP) {
    arhkV.m_quad.m128_f32[0] = NI2HK(arNiP.x);
    arhkV.m_quad.m128_f32[1] = NI2HK(arNiP.y);
    arhkV.m_quad.m128_f32[2] = NI2HK(arNiP.z);
    arhkV.m_quad.m128_f32[3] = 0.0f;
    return arhkV;
}

inline hkVector4f &NI2HKNS(hkVector4f &arhkV, const NiPoint3 &arNiP) {
    arhkV.m_quad.m128_f32[0] = arNiP.x;
    arhkV.m_quad.m128_f32[1] = arNiP.y;
    arhkV.m_quad.m128_f32[2] = arNiP.z;
    arhkV.m_quad.m128_f32[3] = 0.0f;
    return arhkV;
}

inline hkVector4f &NI2HK(hkVector4f &arhkV, const NiPoint3A &arNiP) {
    arhkV.m_quad = DirectX::XMVectorAndInt(NI2HK(arNiP), DirectX::g_XMMask3);
    return arhkV;
}

inline hkVector4f &NI2HKNS(hkVector4f &arhkV, const NiPoint3A &arNiP) {
    arhkV.m_quad = DirectX::XMVectorAndInt(arNiP, DirectX::g_XMMask3);
    return arhkV;
}

inline NiQuaternion &HK2NI(NiQuaternion &arNiQ, const hkQuaternionf &arhkQ) {
    arNiQ.SetX(arhkQ.m_vec.m_quad.m128_f32[0]);
    arNiQ.SetY(arhkQ.m_vec.m_quad.m128_f32[1]);
    arNiQ.SetZ(arhkQ.m_vec.m_quad.m128_f32[2]);
    arNiQ.SetW(arhkQ.m_vec.m_quad.m128_f32[3]);
    return arNiQ;
}

inline hkQuaternionf &NI2HK(hkQuaternionf &arhkQ, const NiQuaternion &arNiQ) {
    arhkQ.m_vec.m_quad.m128_f32[0] = arNiQ.GetX();
    arhkQ.m_vec.m_quad.m128_f32[1] = arNiQ.GetY();
    arhkQ.m_vec.m_quad.m128_f32[2] = arNiQ.GetZ();
    arhkQ.m_vec.m_quad.m128_f32[3] = arNiQ.GetW();
    return arhkQ;
}

inline NiMatrix3 &HK2NI(NiMatrix3 &arNiRot, const hkRotationf &arhkRot) {
    arNiRot.SetXMCol(0, DirectX::XMVectorAndInt(arhkRot.getColumn(0).m_quad, DirectX::g_XMMask3));
    arNiRot.SetXMCol(1, DirectX::XMVectorAndInt(arhkRot.getColumn(1).m_quad, DirectX::g_XMMask3));
    arNiRot.SetXMCol(2, DirectX::XMVectorAndInt(arhkRot.getColumn(2).m_quad, DirectX::g_XMMask3));
    return arNiRot;
}

inline hkRotationf &NI2HK(hkRotationf &arhkRot, const NiMatrix3 &arNiRot) {
    arhkRot.getColumn(0).m_quad = DirectX::XMVectorAndInt(arNiRot.QXMCol(0), DirectX::g_XMMask3);
    arhkRot.getColumn(1).m_quad = DirectX::XMVectorAndInt(arNiRot.QXMCol(1), DirectX::g_XMMask3);
    arhkRot.getColumn(2).m_quad = DirectX::XMVectorAndInt(arNiRot.QXMCol(2), DirectX::g_XMMask3);
    return arhkRot;
}

inline NiTransform &HK2NI(NiTransform &arNiTran, const hkTransformf &arhkTran) {
    HK2NI(arNiTran.m_Rotate, arhkTran.getRotation());
    __m128 v0 = DirectX::XMVectorAndInt(arNiTran.QTranslateScale(), DirectX::g_XMMaskW);
    __m128 v1 = HK2NI(arhkTran.getTranslation().m_quad);
    __m128 V = DirectX::XMVectorOrInt(v0, v1);
    arNiTran.SetTranslateScale(V);
    return arNiTran;
}

inline hkTransformf &NI2HK(hkTransformf &arhkTran, const NiTransform &arNiTran) {
    NI2HK(arhkTran.getRotation(), arNiTran.m_Rotate);
    __m128 v0 = NI2HK(arNiTran.QTranslateScale());
    hkVector4f V;
    V.m_quad = DirectX::XMVectorOrInt(v0, DirectX::g_XMIdentityR3);
    arhkTran.setTranslation(V);
    return arhkTran;
}

inline NiTransform &HK2NINS(NiTransform &arNiTran, const hkQsTransformf &arhkTran) {
    NiQuaternion niq;
    HK2NI(niq, arhkTran.getRotation());
    niq.Normalize();
    niq.ToRotation(arNiTran.m_Rotate);
    __m128 v0 = DirectX::XMVectorSplatX(arhkTran.m_scale.m_quad);
    __m128 v1 = DirectX::XMVectorAndInt(arhkTran.getTranslation().m_quad, DirectX::g_XMMask3);
    v0 = DirectX::XMVectorAndInt(v0, DirectX::g_XMMaskW);
    __m128 V = DirectX::XMVectorOrInt(v0, v1);
    arNiTran.SetTranslateScale(V);
    return arNiTran;
}

inline hkQsTransformf &NI2HKNS(hkQsTransformf &arhkTran, const NiTransform &arNiTran) {
    NiQuaternion niquat;
    niquat.FromRotation(arNiTran.m_Rotate);
    NI2HK(arhkTran.m_rotation, niquat);
    arhkTran.m_rotation.normalize();
    __m128 v0 = arNiTran.QTranslateScale();
    hkVector4f v1;
    v1.m_quad = DirectX::XMVectorSplatW(v0);
    hkVector4f hkpos;
    hkpos.m_quad = DirectX::XMVectorAndInt(v0, DirectX::g_XMMask3);
    arhkTran.setTranslation(hkpos);
    arhkTran.setScale(v1);
    return arhkTran;
}
