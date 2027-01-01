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
    virtual bool GetNeedsClipPlanes() const;
    virtual bool GetIsParabolicLight() const;
    virtual bool GetIsDualParabolicLight() const;
    static float QCurrentShadowMapRadius();
    static float QCurrentShadowMapDir();
    bool GetIsOmniLight() const;
protected:
    virtual unsigned int GetPassExtraParam(unsigned int) const;
    static float fCurrentRenderRadius;
    static float fCurrentDir;
};
