#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderSSLRRaytracing : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRRaytracing() : BSImagespaceShader("ISSSLRRaytracing") {
        pTextures.SetSize(4);
        pTechniqueName = "BSImagespaceShaderSSLRRaytracing";
        pFXFilename = "ISSSLRRaytracing";

        TextureNamesA.Add("DepthSampler");
        TextureNamesA.Add("SSRRaySampler");
        TextureNamesA.Add("SSRDepthSampler");
        TextureNamesA.Add("ColorSampler");

        RESERVE_NAMES(PixelConstantNamesA, 3);
        PixelConstantNamesA.Add("ViewportSize");
        PixelConstantNamesA.Add("SSLRParams0");
        PixelConstantNamesA.Add("SSLRParams1");

        uiVersion = 0;
        Initialize();
    }
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
