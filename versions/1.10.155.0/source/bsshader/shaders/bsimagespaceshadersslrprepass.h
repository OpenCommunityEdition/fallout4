#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderSSLRPrepass : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRPrepass() : BSImagespaceShader("ISSSLRPrepass") {
        pTextures.SetSize(3);
        pTechniqueName = "BSImagespaceShaderSSLRPrepass";
        pFXFilename = "ISSSLRPrepass";

        TextureNamesA.Add("DepthSampler");
        TextureNamesA.Add("NormalSampler");
        TextureNamesA.Add("SSRMaskR_CubeMapG_EnvMapScaleBSampler");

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
