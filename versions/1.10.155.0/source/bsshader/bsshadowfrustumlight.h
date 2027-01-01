#pragma once
#include "bsshader/bsshadowlight.h"

class BSCullingGroup;
class BSFadeNode;
class NiCamera;
class NiLight;
class NiPoint3;

class BSShadowFrustumLight : public BSShadowLight {
public:
    BSShadowFrustumLight(float afXFOV, float afYFOV, float afFalloffPower, float afNearClip, float afFarClip);
    virtual ~BSShadowFrustumLight();
    virtual void Accumulate(BSCullingGroup * apFullCuller);
    virtual void Render(unsigned int auiIndexFlags);
    virtual void SetLight(NiLight * apLight);
    virtual bool GetIsFrustumLight() const { return true; }
    void TransformWorldSpacePlanes();
    void GetFOV(float &, float &) const;
    void SetNearAndFarClip(float, float);
    void QNearAndFarClip(float & afNear, float & afFar) const {
        afNear = fNearClip;
        afFar = fFarClip;
    }
    void SetFocusObject(BSFadeNode * apFocusObj);
    BSFadeNode * QFocusObject() { return pFocusObject; }
    void UpdateCameraFocused(const NiPoint3 & aLightDirection, const NiPoint3 & aLightUp, const NiCamera * apWorldCamera);
protected:
    virtual bool UpdateCamerasI(const NiCamera * apViewCamera);
    float fNearClip;  // 0x200
    float fFarClip;  // 0x204
    BSFadeNode * pFocusObject;  // 0x208
};
