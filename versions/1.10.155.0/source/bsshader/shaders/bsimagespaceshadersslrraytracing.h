#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderSSLRRaytracing : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRRaytracing();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
