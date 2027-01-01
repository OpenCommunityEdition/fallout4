#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"
#include <float.h>

class NiMatrix3;
class NiQuatTransform;
class NiStream;

class NiQuatTransform {
public:
    NiQuatTransform(const NiPoint3 &kTranslate, const NiQuaternion &kRotate, float fScale)
        : m_kTranslate(kTranslate), m_kRotate(kRotate), m_fScale(fScale) {}
    NiQuatTransform() : m_kTranslate(INVALID_TRANSLATE), m_kRotate(INVALID_ROTATE), m_fScale(INVALID_SCALE) {}

    const NiPoint3 &GetTranslate() const { return m_kTranslate; }
    void SetTranslate(const NiPoint3 &kTranslate) {
#ifdef BETAVERSION
        if (!_isnan(kTranslate.x) && _finite(kTranslate.x) &&
            !_isnan(kTranslate.y) && _finite(kTranslate.y) &&
            !_isnan(kTranslate.z) && _finite(kTranslate.z))
#endif
            m_kTranslate = kTranslate;
    }
    const NiQuaternion &GetRotate() const { return m_kRotate; }
    void SetRotate(const NiMatrix3 &kRotate);
    void SetRotate(const NiQuaternion &kRotate) {
#ifdef BETAVERSION
        if (!_isnan(kRotate.m_fX) && _finite(kRotate.m_fX) &&
            !_isnan(kRotate.m_fY) && _finite(kRotate.m_fY) &&
            !_isnan(kRotate.m_fZ) && _finite(kRotate.m_fZ) &&
            !_isnan(kRotate.m_fW) && _finite(kRotate.m_fW))
#endif
            m_kRotate = kRotate;
    }
    float GetScale() const { return m_fScale; }
    void SetScale(float fScale) {
#ifdef BETAVERSION
        if (!_isnan(fScale) && _finite(fScale) && fScale > 1e-07f)
#endif
            m_fScale = fScale;
    }

    // A part that the animation does not set is invalid: -FLT_MAX in one of its numbers.
    bool IsTranslateValid() const { return m_kTranslate.x != -FLT_MAX; }
    bool IsRotateValid() const { return m_kRotate.m_fX != -FLT_MAX; }
    bool IsScaleValid() const { return m_fScale != -FLT_MAX; }
    bool IsTransformInvalid() const { return !IsScaleValid() && !IsRotateValid() && !IsTranslateValid(); }

    bool operator==(const NiQuatTransform &kTransform) const {
        return m_kTranslate == kTransform.m_kTranslate && m_kRotate == kTransform.m_kRotate && m_fScale == kTransform.m_fScale;
    }
    bool operator!=(const NiQuatTransform &kTransform) const { return !(*this == kTransform); }

    NiQuatTransform operator*(const NiQuatTransform &kTransform) const;
    void Invert(NiQuatTransform &kDest) const;
    void HierInvert(NiQuatTransform &kDest) const;
    NiQuatTransform HierApply(const NiQuatTransform &kTransform) const;
    void MakeInvalid() {
        SetTranslateValid(false);
        SetRotateValid(false);
        SetScaleValid(false);
    }

    void LoadBinary(NiStream &kStream);
    void SaveBinary(NiStream &kStream);
    void SetTranslateValid(bool bValid) {
        if (!bValid)
            m_kTranslate.x = -FLT_MAX;
    }
    void SetRotateValid(bool bValid) {
        if (!bValid)
            m_kRotate.m_fX = -FLT_MAX;
    }
    void SetScaleValid(bool bValid) {
        if (!bValid)
            m_fScale = -FLT_MAX;
    }

    static const NiPoint3 INVALID_TRANSLATE;
    static const NiQuaternion INVALID_ROTATE;
    static const float INVALID_SCALE;

    NiPoint3 m_kTranslate;
    NiQuaternion m_kRotate;
    float m_fScale;
#ifdef BETAVERSION
public:
    void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
};
