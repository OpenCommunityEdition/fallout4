#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class NiMatrix3;
class NiQuatTransform;
class NiStream;

class NiQuatTransform {
public:
    NiQuatTransform(const NiPoint3 & kTranslate, const NiQuaternion & kRotate, float fScale);
    NiQuatTransform();
    const NiPoint3 & GetTranslate() const;
    void SetTranslate(const NiPoint3 & kTranslate);
    const NiQuaternion & GetRotate() const;
    void SetRotate(const NiMatrix3 & kRotate);
    void SetRotate(const NiQuaternion & kRotate);
    float GetScale() const;
    void SetScale(float fScale);
    bool IsTranslateValid() const;
    bool IsRotateValid() const;
    bool IsScaleValid() const;
    bool IsTransformInvalid() const;
    bool operator==(const NiQuatTransform & kTransform) const;
    bool operator!=(const NiQuatTransform & kTransform) const;
    NiQuatTransform operator*(const NiQuatTransform & kTransform) const;
    void Invert(NiQuatTransform & kDest) const;
    void HierInvert(NiQuatTransform & kDest) const;
    NiQuatTransform HierApply(const NiQuatTransform & kTransform) const;
    void MakeInvalid();
    void LoadBinary(NiStream & kStream);
    void SaveBinary(NiStream & kStream);
    void SetTranslateValid(bool bValid);
    void SetRotateValid(bool bValid);
    void SetScaleValid(bool bValid);
    static const NiPoint3 INVALID_TRANSLATE;
    static const NiQuaternion INVALID_ROTATE;
    static const float INVALID_SCALE;
    NiPoint3 m_kTranslate;  // 0x0
    NiQuaternion m_kRotate;  // 0xc
    float m_fScale;  // 0x1c
};
