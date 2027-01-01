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
    bool CloseEnough(const NiTransform &arSrc, float afEpsilon) const {
        return m_Rotate.CloseEnough(arSrc.m_Rotate, afEpsilon) && m_Translate.CloseEnough(arSrc.m_Translate, afEpsilon) &&
               fabsf(m_fScale - arSrc.m_fScale) < afEpsilon;
    }
    static NiPoint3A PlayerAdjust;
    static const NiTransform ZERO;
    static const NiTransform IDENTITY;
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

inline NiTransform NiTransform::operator*(const NiTransform &arTransform) const {
    __m128 m1r0 = arTransform.m_Rotate.QXMCol(0);
    __m128 m0r0 = m_Rotate.QXMCol(0);
    __m128 m0r1 = m_Rotate.QXMCol(1);
    __m128 m0r2 = m_Rotate.QXMCol(2);
    __m128 m0ts = QTranslateScale();
    __m128 ssss = DirectX::XMVectorSplatW(m0ts);
    __m128 v0 = DirectX::XMVectorSplatX(m1r0);
    __m128 v1 = DirectX::XMVectorSplatY(m1r0);
    __m128 v2 = DirectX::XMVectorSplatZ(m1r0);
    __m128 m1r1 = arTransform.m_Rotate.QXMCol(1);
    v0 = _mm_mul_ps(v0, m0r0);
    v1 = _mm_mul_ps(v1, m0r1);
    v2 = _mm_mul_ps(v2, m0r2);
    v0 = _mm_add_ps(v0, v1);
    v0 = _mm_add_ps(v0, v2);

    v1 = DirectX::XMVectorSplatX(m1r1);
    v2 = DirectX::XMVectorSplatY(m1r1);
    __m128 v3 = DirectX::XMVectorSplatZ(m1r1);
    __m128 m1r2 = arTransform.m_Rotate.QXMCol(2);
    v1 = _mm_mul_ps(v1, m0r0);
    v2 = _mm_mul_ps(v2, m0r1);
    v3 = _mm_mul_ps(v3, m0r2);
    v1 = _mm_add_ps(v1, v2);
    v1 = _mm_add_ps(v1, v3);

    v2 = DirectX::XMVectorSplatX(m1r2);
    v3 = DirectX::XMVectorSplatY(m1r2);
    __m128 v4 = DirectX::XMVectorSplatZ(m1r2);
    __m128 m1r3 = arTransform.QTranslateScale();
    v2 = _mm_mul_ps(v2, m0r0);
    v3 = _mm_mul_ps(v3, m0r1);
    v4 = _mm_mul_ps(v4, m0r2);
    v2 = _mm_add_ps(v2, v3);
    v2 = _mm_add_ps(v2, v4);

    v3 = DirectX::XMVectorSplatX(m1r3);
    v4 = DirectX::XMVectorSplatY(m1r3);
    __m128 v5 = DirectX::XMVectorSplatZ(m1r3);
    v3 = _mm_mul_ps(v3, m0r0);
    v4 = _mm_mul_ps(v4, m0r1);
    v5 = _mm_mul_ps(v5, m0r2);
    v3 = _mm_add_ps(v3, v4);
    v3 = _mm_add_ps(v3, v5);

    // The scale of the other goes with its translation through the multiplication by this one's scale.
    v3 = _mm_and_ps(v3, DirectX::g_XMMask3);
    m0ts = _mm_and_ps(m0ts, DirectX::g_XMMask3);
    m1r3 = _mm_and_ps(DirectX::g_XMMaskW, m1r3);
    v3 = _mm_or_ps(v3, m1r3);
    v3 = _mm_mul_ps(v3, ssss);
    v3 = _mm_add_ps(v3, m0ts);
    return NiTransform(v0, v1, v2, v3);
}

inline NiPoint3A NiTransform::operator*(const NiPoint3 &arPoint) const {
    return (m_Rotate * arPoint) * m_fScale + NiPoint3A(m_Translate);
}

inline NiPoint3A NiTransform::operator*(const NiPoint3A &arPoint) const {
    __m128 vs = arPoint;
    __m128 mts = QTranslateScale();
    __m128 ssss = DirectX::XMVectorSplatW(mts);
    __m128 v0 = NiMatrix3ApplyToV4(m_Rotate, vs);
    v0 = _mm_mul_ps(v0, ssss);
    v0 = _mm_add_ps(v0, mts);
    return v0;
}

inline void NiTransform::Invert(NiTransform &arDest) const {
    __m128 v0 = m_Rotate.QXMCol(0);
    __m128 v1 = m_Rotate.QXMCol(1);
    __m128 v2 = m_Rotate.QXMCol(2);
    __m128 v3 = DirectX::g_XMIdentityR3;

    __m128 v4 = _mm_shuffle_ps(v0, v1, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 v5 = _mm_shuffle_ps(v0, v1, _MM_SHUFFLE(3, 2, 3, 2));
    __m128 v6 = _mm_shuffle_ps(v2, v3, _MM_SHUFFLE(1, 0, 1, 0));
    __m128 v7 = _mm_shuffle_ps(v2, v3, _MM_SHUFFLE(3, 2, 3, 2));
    __m128 v8 = QTranslateScale();

    v0 = _mm_shuffle_ps(v4, v6, _MM_SHUFFLE(2, 0, 2, 0));
    v1 = _mm_shuffle_ps(v4, v6, _MM_SHUFFLE(3, 1, 3, 1));
    v2 = _mm_shuffle_ps(v5, v7, _MM_SHUFFLE(2, 0, 2, 0));

    v3 = DirectX::XMVectorReciprocal(DirectX::XMVectorSplatW(v8));
    v8 = DirectX::XMVectorNegate(v8);

    v4 = DirectX::XMVectorSplatX(v8);
    v5 = DirectX::XMVectorSplatY(v8);
    v6 = DirectX::XMVectorSplatZ(v8);
    v4 = _mm_mul_ps(v4, v0);
    v5 = _mm_mul_ps(v5, v1);
    v6 = _mm_mul_ps(v6, v2);
    v4 = _mm_add_ps(v4, v5);
    v4 = _mm_add_ps(v4, v6);
    v4 = _mm_mul_ps(v4, v3);

    // the new scale in the place of w
    v4 = _mm_shuffle_ps(v4, v4, _MM_SHUFFLE(0, 2, 1, 3));
    v4 = _mm_move_ss(v4, v3);
    v4 = _mm_shuffle_ps(v4, v4, _MM_SHUFFLE(0, 2, 1, 3));

    arDest.m_Rotate.SetXMCol(0, v0);
    arDest.m_Rotate.SetXMCol(1, v1);
    arDest.m_Rotate.SetXMCol(2, v2);
    arDest.SetTranslateScale(v4);
}

inline void NiTransform::InvertNonUniform(NiTransform &arDest) const {
    m_Rotate.Inverse(arDest.m_Rotate);
    arDest.m_fScale = 1.0f / m_fScale;
    arDest.m_Translate = (arDest.m_Rotate * -m_Translate) * arDest.m_fScale;
}
