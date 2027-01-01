#pragma once
#include <directxmath.h>
#include <xmmintrin.h>
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiPoint3A;
class NiStream;
class NiTransform;

class NiTransform {
public:
    NiTransform(const NiTransform & aRhs);
    NiTransform(const __m128 & col0, const __m128 & col1, const __m128 & col2, const __m128 & ts);
    NiTransform(const NiMatrix3 & arRotate, NiPoint3 aTranslate, float afScale);
    NiTransform();
    void MakeIdentity();
    bool operator!=(const NiTransform & xform) const;
    NiPoint3A operator*(const NiPoint3A & arPoint) const;
    NiPoint3A operator*(const NiPoint3 & arPoint) const;
    NiTransform operator*(const NiTransform & arPoint) const;
    void Invert(NiTransform & arDest) const;
    static const NiPoint3A & QPlayerAdjust();
    static void SetPlayerAdjust(const NiPoint3 & arPos);
    void InvertNonUniform(NiTransform & arDest) const;
    bool IsIdentity() const;
    void TransformPoints(unsigned short auiVerts, const float * apModel, float * apWorld) const;
    __m128 QTranslateScale() const;
    void SetTranslateScale(const __m128 & aXM);
    DirectX::XMMATRIX XMLoad() const;
    void LoadBinary(NiStream & stream);
    void SaveBinary(NiStream & stream);
    bool CloseEnough(const NiTransform & arSrc, float afEpsilon) const;
    static NiPoint3A PlayerAdjust;
    static const NiTransform ZERO;
    static const NiTransform IDENTITY;
    NiMatrix3 m_Rotate;  // 0x0
    NiPoint3 m_Translate;  // 0x30
    float m_fScale;  // 0x3c
};
