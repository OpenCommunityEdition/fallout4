#pragma once
#include "bsshader/bsshader.h"

class BSBloodSplatterShader;
class BSRenderPass;
class NiCamera;
class NiColorA;
class NiTexture;
template <class T> class NiPointer;

class BSBloodSplatterShader : public BSShader {
public:
    BSBloodSplatterShader();
    virtual ~BSBloodSplatterShader();
    virtual void RestoreTechnique(unsigned int auiCurrentPass);
    virtual bool SetupTechnique(unsigned int auiCurrentPass);
    virtual void SetupGeometry(BSRenderPass * apCurrentPass);
    virtual void RestoreGeometry(BSRenderPass *);
    virtual void GetTechniqueName(unsigned int auiTechniqueID, char * apBuffer, unsigned int auiBufferSize);
#ifdef BETAVERSION
    virtual void CreateVertexShader(unsigned int);
    virtual void CreatePixelShader(unsigned int);
#endif
    static void ComputeScreenSpaceLightLoc(NiCamera * apCamera);
    static void SetFlareOffsetScale(float afScale) { fFlareOffsetScale = afScale; }
    static void SetFlareMult(float afFlareMult) { fFlareMult = afFlareMult; }
    static void SetGlobalAlpha(float afAlpha) { fGlobalAlpha = afAlpha; }
    static float QGlobalAlpha() { return fGlobalAlpha; }
    static unsigned int GetTechniqueID(unsigned int auiPass);
protected:
    static unsigned int GetTechniqueCount();
public:
    static BSBloodSplatterShader * pInstance;
protected:
    static float fAlpha;
    static float fFlareMult;
    static float fGlobalAlpha;
    static float fFlareOffsetScale;
    static NiColorA LightLoc;
    static NiPointer<NiTexture> spDefaultFlareTexture;
    static int iAdaptedLightRenderTarget;
    unsigned int uiCurrentTechniqueID;  // 0x118
};
