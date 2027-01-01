#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSRenderPass;
class BSTriShape;
class ImageSpaceEffectParam;

class BSImagespaceShaderSSLRPrepass : public BSImagespaceShader {
public:
    BSImagespaceShaderSSLRPrepass();
    virtual bool SetupTechnique(unsigned int);
    virtual void RestoreTechnique(unsigned int);
    virtual void SetupGeometry(BSRenderPass *apRenderPass) {}
    virtual void RestoreGeometry(BSRenderPass *apRenderPass) {}
    virtual void Render(BSTriShape *, ImageSpaceEffectParam *);
};
