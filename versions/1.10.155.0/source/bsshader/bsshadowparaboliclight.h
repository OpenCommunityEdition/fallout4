#pragma once
#include "bsshader/bsshadowlight.h"

class BSCullingGroup;
class NiCamera;

class BSShadowParabolicLight : public BSShadowLight {
public:
    BSShadowParabolicLight(bool abOmni);
    virtual ~BSShadowParabolicLight();
    virtual bool UpdateCamerasI(const NiCamera * apViewCamera);
    virtual void Accumulate(BSCullingGroup *);
    virtual void Render(unsigned int auiIndexFlags);
    virtual bool GetNeedsClipPlanes() const { return true; }
    virtual bool GetIsParabolicLight() const { return true; }
    virtual bool GetIsDualParabolicLight() const { return uiShadowMapCount == 2; }
    static float QCurrentShadowMapRadius() { return fCurrentRenderRadius; }
    static float QCurrentShadowMapDir() { return fCurrentDir; }
    bool GetIsOmniLight() const { return uiShadowMapCount == 2; }
protected:
    virtual unsigned int GetPassExtraParam(unsigned int) const { return 0; }
    static float fCurrentRenderRadius;
    static float fCurrentDir;
};
