#pragma once
#include "bsshader/shaders/bsimagespaceshader.h"

class BSRenderPass;
namespace BSGraphics { struct ShaderMacro; }

class BSImagespaceShaderGammaCorrect : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrect();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderGammaCorrectResize : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrectResize();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
};

class BSImagespaceShaderGammaLinearize : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaLinearize();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
};

class BSImagespaceShaderGammaCorrectLUT : public BSImagespaceShader {
public:
    BSImagespaceShaderGammaCorrectLUT();
    virtual BSGraphics::ShaderMacro * GetImagespaceFXMacros(BSGraphics::ShaderMacro * apMacros);
    virtual void SetupGeometry(BSRenderPass *);
};
