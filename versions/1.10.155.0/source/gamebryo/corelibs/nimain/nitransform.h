#pragma once
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include <directxmath.h>

// A rotation, then a uniform scale, then a translation. Translation and scale are one vector.
class NiTransform {
public:
    NiTransform(const __m128 &col0, const __m128 &col1, const __m128 &col2, const __m128 &ts) : m_Rotate(col0, col1, col2), m_fScale(1.0f) {
        SetTranslateScale(ts);
    }
    NiTransform(const NiTransform &aRhs) : m_Rotate(aRhs.m_Rotate), m_fScale(1.0f) { SetTranslateScale(aRhs.QTranslateScale()); }
    NiTransform(const NiMatrix3 &arRotate, NiPoint3 aTranslate, float afScale)
        : m_Rotate(arRotate), m_Translate(aTranslate), m_fScale(afScale) {}
    NiTransform() : m_fScale(1.0f) {}
    void MakeIdentity();
    bool operator!=(const NiTransform &xform) const;
    NiPoint3A operator*(const NiPoint3A &arPoint) const;
    NiPoint3A operator*(const NiPoint3 &arPoint) const;
    NiTransform operator*(const NiTransform &arTransform) const;
    void Invert(NiTransform &arDest) const;
    static const NiPoint3A &QPlayerAdjust() { return PlayerAdjust; }
    static void SetPlayerAdjust(const NiPoint3 &arPos) { PlayerAdjust = arPos; }
    void InvertNonUniform(NiTransform &arDest) const;
    bool IsIdentity() const;
    void TransformPoints(unsigned short auiVerts, const float *apModel, float *apWorld) const;
    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(const __m128 &aXM) { _mm_store_ps(&m_Translate.x, aXM); }
    DirectX::XMMATRIX XMLoad() const {
        __m128 xmTranslateScale = QTranslateScale();
        __m128 xmScale = DirectX::XMVectorSplatW(xmTranslateScale);
        return DirectX::XMMATRIX(_mm_mul_ps(m_Rotate.QXMCol(0), xmScale), _mm_mul_ps(m_Rotate.QXMCol(1), xmScale),
                                 _mm_mul_ps(m_Rotate.QXMCol(2), xmScale),
                                 DirectX::XMVectorOrInt(_mm_and_ps(DirectX::g_XMMask3, xmTranslateScale), DirectX::g_XMIdentityR3));
    }

    void LoadBinary(NiStream &stream);
    void SaveBinary(NiStream &stream);
    bool CloseEnough(const NiTransform &arSrc, float afEpsilon) const;
    static NiPoint3A PlayerAdjust;
    static const NiTransform ZERO;
    static const NiTransform IDENTITY;
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

inline NiTransform NiTransform::operator*(const NiTransform &arTransform) const {
    __m128 xmTranslateScale = QTranslateScale();
    __m128 xmOther = arTransform.QTranslateScale();
    NiMatrix3 rotate = m_Rotate * arTransform.m_Rotate;
    // The scale of the other goes with its translation through the multiplication by this one's scale.
    __m128 xmResult = _mm_or_ps(_mm_and_ps(NiMatrix3ApplyToV4(m_Rotate, xmOther), DirectX::g_XMMask3), _mm_and_ps(DirectX::g_XMMaskW, xmOther));
    xmResult = _mm_mul_ps(xmResult, DirectX::XMVectorSplatW(xmTranslateScale));
    xmResult = _mm_add_ps(xmResult, _mm_and_ps(DirectX::g_XMMask3, xmTranslateScale));
    return NiTransform(rotate.QXMCol(0), rotate.QXMCol(1), rotate.QXMCol(2), xmResult);
}

inline NiPoint3A NiTransform::operator*(const NiPoint3 &arPoint) const {
    return (m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate);
}

inline NiPoint3A NiTransform::operator*(const NiPoint3A &arPoint) const {
    __m128 xmTranslateScale = QTranslateScale();
    return _mm_add_ps(_mm_mul_ps(NiMatrix3ApplyToV4(m_Rotate, arPoint), DirectX::XMVectorSplatW(xmTranslateScale)), xmTranslateScale);
}

inline void NiTransform::Invert(NiTransform &arDest) const {
    __m128 xmTranslateScale = QTranslateScale();
    __m128 xmTranslate = DirectX::XMVectorNegate(xmTranslateScale);
    m_Rotate.Transpose(arDest.m_Rotate);
    __m128 xmInvScale = DirectX::XMVectorReciprocal(DirectX::XMVectorSplatW(xmTranslateScale));
    xmTranslate = _mm_mul_ps(NiMatrix3ApplyToV4(arDest.m_Rotate, xmTranslate), xmInvScale);
    arDest.SetTranslateScale(DirectX::XMVectorSetW(xmTranslate, DirectX::XMVectorGetX(xmInvScale)));
}

inline void NiTransform::InvertNonUniform(NiTransform &arDest) const {
    m_Rotate.Inverse(arDest.m_Rotate);
    arDest.m_fScale = 1.0f / m_fScale;
    arDest.m_Translate = (arDest.m_Rotate * -m_Translate) * arDest.m_fScale;
}
