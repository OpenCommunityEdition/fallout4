#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

class NiMatrix3;
class NiQuatTransform;
class NiStream;

class NiQuatTransform {
public:
    NiQuatTransform(const NiPoint3 &kTranslate, const NiQuaternion &kRotate, float fScale);
    NiQuatTransform();
    const NiPoint3 &GetTranslate() const { return m_kTranslate; }
    void SetTranslate(const NiPoint3 &kTranslate) {
        m_kTranslate.x = kTranslate.x;
        m_kTranslate.y = kTranslate.y;
        m_kTranslate.z = kTranslate.z;
    }
    const NiQuaternion &GetRotate() const { return m_kRotate; }
    void SetRotate(const NiMatrix3 &kRotate);
    void SetRotate(const NiQuaternion &kRotate) {
        m_kRotate.m_fW = kRotate.m_fW;
        m_kRotate.m_fX = kRotate.m_fX;
        m_kRotate.m_fY = kRotate.m_fY;
        m_kRotate.m_fZ = kRotate.m_fZ;
    }
    float GetScale() const { return m_fScale; }
    void SetScale(float fScale) { m_fScale = fScale; }
    bool IsTranslateValid() const;
    bool IsRotateValid() const;
    bool IsScaleValid() const;
    bool IsTransformInvalid() const;
    bool operator==(const NiQuatTransform &kTransform) const;
    bool operator!=(const NiQuatTransform &kTransform) const;
    NiQuatTransform operator*(const NiQuatTransform &kTransform) const;
    void Invert(NiQuatTransform &kDest) const;
    void HierInvert(NiQuatTransform &kDest) const;
    NiQuatTransform HierApply(const NiQuatTransform &kTransform) const;
    void MakeInvalid();
    void LoadBinary(NiStream &kStream);
    void SaveBinary(NiStream &kStream);
    void SetTranslateValid(bool bValid);
    void SetRotateValid(bool bValid);
    void SetScaleValid(bool bValid);
    static const NiPoint3 INVALID_TRANSLATE;
    static const NiQuaternion INVALID_ROTATE;
    static const float INVALID_SCALE;
    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
};
